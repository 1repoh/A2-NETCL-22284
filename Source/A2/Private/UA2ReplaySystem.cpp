// @reconstructed
// NOTE: UA2ReplaySystem (bin1 #7, then bin1 #8). Original source Replays/A2ReplaySystem.cpp.
// NOTE: Done: Tick 0x145487560 (pool flush, recorder call, playback loop with the inlined UReplayBuffer::TickPlayback, frame decode/apply), ApplyFrame 0x145483e50 control flow (counts, hidden-player filter, pool resizes, ball transforms/scale, counters).
// NOTE: Done: the renderer pool template ResizeReplayRendererPool (0x145451b50 / 0x145451d10 / 0x1453d2820), FReplayFrame default ctor 0x145454e10.
// NOTE: Done (bin1 #8): full non-reflected layout (ctor 0x1452f3ba0 via member initializers), Record* UFUNCTIONs, Initialize 0x145469560, OnWorldBeginPlay 0x1454726e0, TickRecording 0x145482110,
// NOTE:   Start/Stop/RestartRecordingToFile 0x145484e50/0x145485d80/0x145484fb0, LoadReplay 0x14546dce0, Register/UnregisterBall, GetReplayDirectory/GetNewReplayFileName/FindReplayFiles.
// NOTE: Done (bin1 #9): TickRecording records real players (UA2PlayerEntity::FillReplayPlayer 0x145427ef0) and balls (ADiscEntity filter 0x145373ae0 + fill 0x145371030);
// NOTE:   RegisterPlayer 0x1453f2e90 / UnregisterPlayer 0x145404120 (called by UA2PlayerEntity BeginPlay/EndPlay).
// NOTE: Done (bin1 #10): ApplyFrame drives the player renderers: BuildRendererState 0x14548be10, bClearCosmetics / bColorsFromPlayerName overrides,
// NOTE:   APlayerRenderer::PushReplicatedState 0x1454152f0 / UpdateFloorPlane 0x1454364e0 / SetNameTag 0x145440d50.
// NOTE: Done (agent C): ApplyFrame's spectator pushes (0x14549e4d0, 0x1454c7350), file association 0x14547b300, the replay ImGui window
// NOTE:   0x14547c950 + its RegisterWindow, LoadReplay -> UReplayBuffer::LoadFromFile 0x14546d5e0.
// NOTE: Left: TickRecording's per-entity fills for spectators (0x145455010/0x145456f60).
#include "UA2ReplaySystem.h"
#include "UReplayBuffer.h"
#include "APlayerRenderer.h"
#include "ASpectatorRenderer.h"
#include "A2ReplaySystemLog.h"
#include "ADiscEntity.h"
#include "UA2PlayerEntity.h"
#include "UA2SpectatorEntity.h"
#include "ASpectatorCameraManagerPawn.h"
#include "GameFramework/PlayerState.h"
#include "UA2GameUserSettings.h"
#include "UA2FeatureFlagSubsystem.h"
#include "UReplaySubsystemSettings.h"
#include "Engine/Engine.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformProcess.h"
#include "Misc/NetworkVersion.h"
#include "Misc/Paths.h"
#include "Misc/Crc.h"
#include "Misc/ScopeLock.h"
#include "UObject/Package.h"
#include "UCameraLoader.h"
#include "UImGuiManager.h"
#include "imgui.h"

#if PLATFORM_WINDOWS
#include "Windows/AllowWindowsPlatformTypes.h"
#include <winreg.h>
#include "Windows/HideWindowsPlatformTypes.h"
#endif

namespace
{
#if PLATFORM_WINDOWS
	// 0x145483870: HKCU\<KeyPath>: <ValueName> (default value when empty) = Value (REG_SZ).
	bool SetCurrentUserRegistryString(const FString& KeyPath, const FString& ValueName, const FString& Value)
	{
		HKEY Key;
		if (RegCreateKeyExW(HKEY_CURRENT_USER, *KeyPath, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &Key, nullptr) != ERROR_SUCCESS)
		{
			return false;
		}
		const LSTATUS Status = RegSetValueExW(Key, ValueName.Len() > 0 ? *ValueName : nullptr, 0, REG_SZ, (const BYTE*)*Value, (Value.Len() + 1) * sizeof(TCHAR));
		RegCloseKey(Key);
		return Status == ERROR_SUCCESS;
	}
#endif

	// 0x14547b300 (Extension, Description, OpenCommand, Icon): per-user Windows file association. The ProgID is the description without
	// spaces: Software\Classes\<ext>\OpenWithProgIds: <ProgID> = "", Software\Classes\<ProgID> = Description, ...\DefaultIcon = Icon,
	// ...\shell\open\command = OpenCommand.
	bool RegisterFileAssociation(const FString& Extension, const FString& Description, const FString& OpenCommand, const FString& Icon)
	{
#if PLATFORM_WINDOWS
		const FString ProgId = Description.Replace(TEXT(" "), TEXT(""), ESearchCase::CaseSensitive); // 0x140fcad80
		if (!SetCurrentUserRegistryString(FString(TEXT("Software\\Classes\\")) + Extension + FString(TEXT("\\OpenWithProgIds")), ProgId, FString(TEXT(""))))
		{
			return false;
		}
		if (!SetCurrentUserRegistryString(FString(TEXT("Software\\Classes\\")) + ProgId, FString(TEXT("")), Description))
		{
			return false;
		}
		if (!SetCurrentUserRegistryString(FString(TEXT("Software\\Classes\\")) + ProgId + TEXT("\\DefaultIcon"), FString(TEXT("")), Icon))
		{
			return false;
		}
		return SetCurrentUserRegistryString(FString(TEXT("Software\\Classes\\")) + ProgId + TEXT("\\shell\\open\\command"), FString(TEXT("")), OpenCommand);
#else
		return false;
#endif
	}
}

namespace
{
	// 0x145455010: FReplaySpectator(const FReplicatedTransformData& Transform, APlayerState* PlayerState).
	FReplaySpectator MakeReplaySpectator(const FReplicatedTransformData& Transform, APlayerState* PlayerState)
	{
		FReplaySpectator Spectator;
		if (PlayerState != nullptr)
		{
			if (!PlayerState->IsSpectator()) // +0x2A2 bit 1
			{
				UE_LOG(LogTemp, Error, TEXT("PlayerState is not a spectator")); // record 0x14856c068
			}
			Spectator.PlayerId = PlayerState->GetPlayerId();         // +0x29C
			Spectator.PlayerName = PlayerState->GetPlayerName();     // 0x143d79590
			Spectator.bIsLocalPlayer = PlayerState->HasLocalNetOwner(); // vtable +0x2D0
			Spectator.Ping = PlayerState->GetCompressedPing();       // +0x2A0
		}
		else
		{
			Spectator.PlayerId = 0;
			Spectator.PlayerName = TEXT("Replay");
			Spectator.bIsLocalPlayer = true;
			Spectator.Ping = 0;
		}
		Spectator.Transform.Position = Transform.position;
		Spectator.Transform.Rotation = Transform.rotation.Quaternion(); // 0x141099650
		return Spectator;
	}
}

// global 0x149c5cc80
UA2ReplaySystem* UA2ReplaySystem::Instance = nullptr;

// 0x145454e10. Shipping inlines it in UA2ReplaySystem::Tick, UReplayBuffer::GetFrameAtTimestampCopy / GetFrameAtTimeSecondsCopy
// and UInstantReplaySubsystem 0x145473880 (word 0x0A00 = {Interpolated 0, ReplayVersion 10}).
FReplayFrame::FReplayFrame()
	: ReplayVersion(10)
	, GameVersion(FNetworkVersion::GetNetworkCompatibleChangelist()) // 0x14110bc80
{
}

// native thunk 0x1452f6f00, impl 0x14547af10 (+0x13C = RecordingFrame.GameState.GameClock)
void UA2ReplaySystem::RecordGameTime(float GameTime)
{
	RecordingFrame.GameState.GameClock = GameTime;
}

// native thunk 0x1452f6f80, impl 0x143b637c0 (COMDAT-folded setter; +0x134 = RecordingFrame.GameState.Team1Score)
void UA2ReplaySystem::RecordTeam1Score(int32 Score)
{
	RecordingFrame.GameState.Team1Score = Score;
}

// native thunk 0x1452f7010, impl 0x14547af20 (+0x138 = RecordingFrame.GameState.Team2Score)
void UA2ReplaySystem::RecordTeam2Score(int32 Score)
{
	RecordingFrame.GameState.Team2Score = Score;
}

// 0x145469560. Shipping does not call Super::Initialize.
void UA2ReplaySystem::Initialize(FSubsystemCollectionBase& Collection)
{
	LiveBuffer = NewObject<UReplayBuffer>(GetTransientPackage()); // 0x1412cf6a0 / 0x1454513c0
	LiveBuffer->InitInMemory(); // 0x14547ec30
	bInitialized = true;
	Instance = this;

	const FString ExePath = FPaths::ConvertRelativePathToFull(FString(FPlatformProcess::ExecutablePath())).Replace(TEXT("/"), TEXT("\\")); // 0x141153480 / 0x141102b40 / 0x140fcaf90
	const FString IconPath = FString::Printf(TEXT("%s,0"), *ExePath);
	const FString OpenCommand = FString::Printf(TEXT("\"%s\" -LoadReplay=\"%%1\""), *ExePath);
	if (RegisterFileAssociation(FString(TEXT(".a2replay")), FString(TEXT("Orion Drift Replay")), OpenCommand, IconPath)) // 0x14547b300
	{
		UE_LOG(LogTemp, Log, TEXT("File association registered successfully.")); // :52, record 0x14856aa50
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to register file association.")); // :56, record 0x14856ab10
	}
}

// 0x1454726e0. Shipping does not call Super::OnWorldBeginPlay.
void UA2ReplaySystem::OnWorldBeginPlay(UWorld& InWorld)
{
	const UReplaySubsystemSettings* Settings = GetDefault<UReplaySubsystemSettings>();
	PlayerRendererClass = Settings->PlayerRendererBP;       // +0x38
	SpectatorRendererClass = Settings->SpectatorRendererBP; // +0x40
	BallRendererClass = Settings->BallRendererBP;           // +0x48

	if (UImGuiManager* ImGuiManager = GetWorld()->GetSubsystem<UImGuiManager>())
	{
		ImGuiManager->RegisterWindow(GImGuiPath_GameplayReplay, this, FSimpleDelegate::CreateUObject(this, &UA2ReplaySystem::DrawReplayWindow),
			FImGuiWindowInstanceNameDelegate()); // 0x1445c1f80
	}

	UnknownD8 = FindReplayFiles(); // 0x1454688a0, assigned with 0x1411840a0

	GameUserSettings = Cast<UA2GameUserSettings>(GEngine->GetGameUserSettings());
	if (GameUserSettings)
	{
		ReplayFileSaveRate = 1.0f / GameUserSettings->ReplayFileSaveInterval; // +0x15C
	}

	bool bLoadedReplay = false;
	UA2FeatureFlagSubsystem* FeatureFlags = GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>(); // 0x1453cf6c0
	if (!FeatureFlags)
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to get feature flag subsystem.")); // :119, record 0x14856abe8
	}
	else
	{
		FA2FeatureFlag LoadReplayFlag;
		FeatureFlags->GetFeatureFlag(FName("LoadReplay"), LoadReplayFlag); // 0x145370290
		if (LoadReplayFlag.Defined)
		{
			const FString ReplayPath = LoadReplayFlag.StringVal;
			if (!ReplayPath.IsEmpty())
			{
				LoadReplay(ReplayPath); // 0x14546dce0
				bLoadedReplay = true;
			}
		}
	}

	// Shipping reads bRecordOnStartup (+0x178) without a null check on GameUserSettings.
	if (!bLoadedReplay && GameUserSettings->bRecordOnStartup)
	{
		StartRecordingToFile(GetNewReplayFileName()); // 0x145468100 / 0x145484e50
	}
}

// 0x14547b2b0
void UA2ReplaySystem::RegisterBall(ADiscEntity* Ball)
{
	RecordedBalls.Add(Ball);
}

// 0x14548d4e0
void UA2ReplaySystem::UnregisterBall(ADiscEntity* Ball)
{
	RecordedBalls.Remove(Ball);
}

// 0x1453f2e90 (folded body: Add to the TArray at this+0x30; no uniqueness check)
void UA2ReplaySystem::RegisterPlayer(UA2PlayerEntity* Player)
{
	RecordedPlayers.Add(Player);
}

// 0x145404120 (folded body: Remove all matches from the TArray at this+0x30)
void UA2ReplaySystem::UnregisterPlayer(UA2PlayerEntity* Player)
{
	RecordedPlayers.Remove(Player);
}

// 0x145468770. FOLDERID_Documents ({FDD39AD0-...} at 0x148e8a460 in 0x1411641e0 = FPlatformProcess::UserDir()).
// The three components are ANSI literals (0x14804bbb0 "Another Axiom", 0x14738c3a0 "A2", 0x14856ae08 "Replays"), combined with a 4-view FPaths::Combine (0x141101310).
FString UA2ReplaySystem::GetReplayDirectory()
{
	return FPaths::Combine(FString(FPlatformProcess::UserDir()), FString("Another Axiom"), FString("A2"), FString("Replays"));
}

// 0x145468100
FString UA2ReplaySystem::GetNewReplayFileName()
{
	const FString Extension(".a2replay");
	return FPaths::Combine(GetReplayDirectory(), FDateTime::UtcNow().ToString(TEXT("%Y-%m-%d_%H-%M-%S")) + Extension); // 0x1410f37c0 / 0x140fc2a60
}

// 0x1454688a0
TArray<FString> UA2ReplaySystem::FindReplayFiles()
{
	const FString Pattern = FPaths::Combine(GetReplayDirectory(), FString("*.a2replay*"));
	UE_LOG(LogA2ReplaySystem, Log, TEXT("List replays")); // :516, record 0x14856ae38
	TArray<FString> Files;
	IFileManager::Get().FindFiles(Files, *Pattern, true, false); // vtable +0x78
	return Files;
}

// 0x145484e50
void UA2ReplaySystem::StartRecordingToFile(const FString& FileName)
{
	if (bLogRecordingStart)
	{
		UE_LOG(LogA2ReplaySystem, Log, TEXT("Starting replay recording")); // :387, record 0x14856ad58
	}
	if (ReplayWriteFile)
	{
		StopRecordingToFile(); // 0x145485d80
	}
	ReplayWriteFile = NewObject<UReplayBuffer>(GetTransientPackage());
	UReplayBuffer* WriteFile = ReplayWriteFile;
	WriteFile->bIsInMemory = false;
	WriteFile->Buffer.Empty();
	WriteFile->FileName = FileName;
	WriteFile->FileWriter = TUniquePtr<FArchive>(IFileManager::Get().CreateFileWriter(*FileName, 0)); // vtable +0x20
	if (WriteFile->FileWriter)
	{
		WriteFile->StartTimestamp = FDateTime::UtcNow();
	}
	else
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Couldn't open replay file to write: %s"), *FileName); // ReplayBuffer.cpp:345, record 0x14856b590
		ReplayWriteFile = nullptr;
	}
}

// 0x145484fb0
void UA2ReplaySystem::RestartRecordingToFile()
{
	StartRecordingToFile(GetNewReplayFileName());
}

// 0x145485d80
void UA2ReplaySystem::StopRecordingToFile()
{
	if (bLogRecordingStart)
	{
		UE_LOG(LogA2ReplaySystem, Log, TEXT("Stopping replay recording")); // :411, record 0x14856adb0
	}
	if (ReplayWriteFile)
	{
		if (ReplayWriteFile->FileWriter)
		{
			ReplayWriteFile->FileWriter->GetArchiveName(); // vtable +0x18; shipping discards the result
			ReplayWriteFile->FileWriter->Flush();          // vtable +0x1F0
			ReplayWriteFile->FileWriter->Close();          // vtable +0x1F8
			ReplayWriteFile->FileWriter.Reset();
		}
		ReplayWriteFile = nullptr;
		NextReplayFileName = GetNewReplayFileName(); // +0x188
	}
}

// 0x14546dce0
void UA2ReplaySystem::LoadReplay(const FString& Path)
{
	UReplayBuffer* Replay = NewObject<UReplayBuffer>(GetTransientPackage());
	Replay->LoadFromFile(Path, bInitialized, Unknown7C); // 0x14546d5e0 (+0x78, +0x7C)
	PlaybackReplays.Add(Replay);
	Replay->bIsPlaying = true; // +0x2EA
}

// 0x145487560
void UA2ReplaySystem::Tick(float DeltaTime)
{
	ResizeReplayRendererPool<APlayerRenderer>(GetWorld(), NumPlayerRenderersUsed, PlayerRenderers, PlayerRendererClass); // 0x145451b50
	ResizeReplayRendererPool<ASpectatorRenderer>(GetWorld(), NumSpectatorRenderersUsed, SpectatorRenderers, SpectatorRendererClass); // 0x145451d10
	ResizeReplayRendererPool<AActor>(GetWorld(), NumBallRenderersUsed, BallRenderers, BallRendererClass); // 0x1453d2820
	NumPlayerRenderersUsed = 0;
	NumSpectatorRenderersUsed = 0;
	NumBallRenderersUsed = 0;

	TickRecording(DeltaTime); // 0x145482110

	FReplayFrame Frame;
	for (UReplayBuffer* Replay : PlaybackReplays)
	{
		Replay->TickPlayback(DeltaTime); // inlined 0x145488810
		if (Replay->GetFrameAtTimestamp(Replay->PlaybackTimestamp, Frame, Replay->PlaybackOptions.bInterpolate)) // 0x145465ba0, +0x308
		{
			ApplyFrame(Frame, Replay->PlaybackOptions); // 0x145483e50, +0x2F0
		}
	}
}

// 0x145482110
void UA2ReplaySystem::TickRecording(float DeltaTime)
{
	FScopeLock Lock(&RecordingLock); // EnterCriticalSection(+0xF0) ... LeaveCriticalSection
	const uint64 PreviousFrameCounter = LastRecordFrameCounter;
	LastRecordFrameCounter = GFrameCounter; // 0x1496d9500
	if (PreviousFrameCounter == 0)
	{
		return;
	}

	// Players: valid entities fill consecutive slots (IsValid = not null and not RF_MirroredGarbage 0x40000000).
	RecordingFrame.Players.SetNum(RecordedPlayers.Num()); // 0x145483620
	int32 NumPlayers = 0;
	for (UA2PlayerEntity* Player : RecordedPlayers)
	{
		if (IsValid(Player))
		{
			Player->FillReplayPlayer(RecordingFrame.Players[NumPlayers++]); // 0x145427ef0
		}
	}
	RecordingFrame.Players.SetNum(NumPlayers);

	RecordingFrame.Balls.SetNum(RecordedBalls.Num()); // 0x145483550
	int32 NumBalls = 0;
	for (ADiscEntity* Ball : RecordedBalls)
	{
		if (IsValid(Ball) && Ball->ShouldRecordInReplay()) // 0x145373ae0
		{
			Ball->FillReplayBall(RecordingFrame.Balls[NumBalls++]); // 0x145371030
		}
	}
	RecordingFrame.Balls.SetNum(NumBalls);

	RecordingFrame.Spectators.SetNum(RecordedSpectators.Num()); // 0x1454836d0
	int32 NumSpectators = 0;
	for (UA2SpectatorEntity* Spectator : RecordedSpectators)
	{
		if (IsValid(Spectator))
		{
			FReplaySpectator& Slot = RecordingFrame.Spectators[NumSpectators++];
			Slot = MakeReplaySpectator(Spectator->LocalData, Spectator->Pawn->GetPlayerState()); // 0x145455010 + move-assign 0x145456f60
		}
	}
	RecordingFrame.Spectators.SetNum(NumSpectators);

	RecordingFrame.Time = FDateTime::UtcNow(); // 0x1410eb0a0
	LiveBuffer->RecordFrame(RecordingFrame); // 0x145490290
	LiveBuffer->SetPlaybackTimestamp(RecordingFrame.Time, true); // inlined clamp into [Start, End]

	if (ReplayWriteFile)
	{
		const float SaveInterval = GameUserSettings ? GameUserSettings->ReplayFileSaveInterval : 0.033f; // +0x15C
		float Accumulator = FileSaveAccumulator;
		if (Accumulator > SaveInterval)
		{
			ReplayWriteFile->RecordFrame(RecordingFrame);
			Accumulator = FileSaveAccumulator;
			if (Accumulator > SaveInterval * 10.0f)
			{
				FileSaveAccumulator = 0.0f;
				Accumulator = 0.0f;
			}
			if (Accumulator > SaveInterval)
			{
				do
				{
					Accumulator -= SaveInterval;
				}
				while (Accumulator > SaveInterval);
				FileSaveAccumulator = Accumulator;
			}
		}
		FileSaveAccumulator = Accumulator + DeltaTime;

		GetWorld(); // 0x143f835a0, result unused in shipping
		// MaximumReplayDuration (+0x17C) is read without a null check. Shipping computes the span inline in float and truncates it to
		// 32 bits ((uint32)(int32)floor(Seconds * 1e7f + 0.5f)); FTimespan::FromSeconds is the source-level form.
		if (ReplayWriteFile->StartTimestamp + FTimespan::FromSeconds(GameUserSettings->MaximumReplayDuration) < FDateTime::UtcNow())
		{
			RestartRecordingToFile(); // 0x145484fb0
		}
	}

	// Empty(OldNum) on each array (Num = 0, then ResizeTo(OldNum) when Max != OldNum: 0x14547efd0 / 0x1410661f0 / 0x1410f1890).
	RecordingFrame.Players.Empty(RecordingFrame.Players.Num());
	RecordingFrame.Spectators.Empty(RecordingFrame.Spectators.Num());
	RecordingFrame.Balls.Empty(RecordingFrame.Balls.Num());
}

// 0x145483e50
void UA2ReplaySystem::ApplyFrame(const FReplayFrame& Frame, const FReplayPlaybackOptions& Options)
{
	int32 NumPlayers = Frame.Players.Num();
	const int32 NumSpectators = Options.bShowSpectators ? Frame.Spectators.Num() : 0;
	const int32 NumBalls = Options.bShowBalls ? Frame.Balls.Num() : 0;
	if (NumPlayers > 1000 || NumSpectators > 1000)
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("MORE THAN 1000 players in current frame. Something probably went wrong and this count is incorrect.")); // A2ReplaySystem.cpp:147
		return;
	}

	for (int32 NameIndex = 0; NameIndex < Options.HiddenPlayerNames.Num(); ++NameIndex)
	{
		const FString& HiddenName = Options.HiddenPlayerNames[NameIndex];
		// Verified (bin1 #10, rule 3a): inlined FString::operator== (Stricmp call 0x145483f27; Num compare, Num+OtherNum == 1, else Stricmp 0x140ff44f0 == 0),
		// first match wins, a found name subtracts one player.
		const FReplayPlayer* Hidden = Frame.Players.FindByPredicate([&HiddenName](const FReplayPlayer& Player) { return Player.PlayerName == HiddenName; });
		if (Hidden != nullptr)
		{
			--NumPlayers;
		}
	}

	ResizeReplayRendererPool<APlayerRenderer>(GetWorld(), FMath::Max(NumPlayerRenderersUsed + NumPlayers, PlayerRenderers.Num()), PlayerRenderers, PlayerRendererClass);
	ResizeReplayRendererPool<ASpectatorRenderer>(GetWorld(), FMath::Max(NumSpectatorRenderersUsed + NumSpectators, SpectatorRenderers.Num()), SpectatorRenderers, SpectatorRendererClass);
	ResizeReplayRendererPool<AActor>(GetWorld(), FMath::Max(NumBallRenderersUsed + NumBalls, BallRenderers.Num()), BallRenderers, BallRendererClass);

	// Shipping walks the first NumPlayers entries of Frame.Players (NumPlayers already has the hidden ones subtracted).
	int32 NumSkipped = 0;
	for (int32 PlayerIndex = 0; PlayerIndex < NumPlayers; ++PlayerIndex)
	{
		const FReplayPlayer& Player = Frame.Players[PlayerIndex];
		// Verified (bin1 #10, rule 3a): same inlined FString::operator== (Stricmp call 0x145484090) over HiddenPlayerNames, match -> skip count + 1.
		const bool bHidden = Options.HiddenPlayerNames.ContainsByPredicate([&Player](const FString& Name) { return Name == Player.PlayerName; });
		if (bHidden)
		{
			++NumSkipped;
		}
		else
		{
			// Both locals are default-constructed inline (FReplicatedFrequentData 0x1452ecbb0 / FA2PlayerCosmeticsFragment 0x1452ec720 bodies).
			FReplicatedFrequentData Data;
			FA2PlayerCosmeticsFragment Cosmetics;
			BuildRendererState(Player, Data, Cosmetics); // 0x14548be10
			if (Options.bClearCosmetics) // +0x20
			{
				Cosmetics.CosmeticMeshMetadataName = FName(""); // ANSI "" 0x14733bb60, FName_Ansi 0x14113a1b0
				Cosmetics.CosmeticMaterialMetadata.BaseColor = FLinearColor(1.f, 1.f, 1.f, 1.f); // xmmword 0x14735cb50
				Cosmetics.CosmeticMaterialMetadata.MaskColor1 = FLinearColor(1.f, 1.f, 1.f, 1.f);
				Cosmetics.CosmeticMaterialMetadata.MaskColor2 = FLinearColor(1.f, 1.f, 1.f, 1.f);
				Cosmetics.CosmeticMaterialMetadata.MaskColor3 = FLinearColor(1.f, 1.f, 1.f, 1.f);
				Cosmetics.CosmeticMaterialMetadata.MaskAtlasUVOffsets = FVector2D(0.0, 0.0); // 16-byte zero store at fragment +0x60
			}
			else if (Options.bColorsFromPlayerName) // +0x21
			{
				Cosmetics.CosmeticMeshMetadataName = FName("");
				// Inlined FCrc::StrCrc32 (table 0x1494bcb50, 4 byte steps per TCHAR) over *PlayerName, then
				// FLinearColor::MakeRandomSeededColor 0x1410921e0 with seeds Crc, Crc+1, Crc+2, Crc+3.
				const uint32 Crc = FCrc::StrCrc32(*Player.PlayerName);
				Cosmetics.CosmeticMaterialMetadata.BaseColor = FLinearColor::MakeRandomSeededColor(Crc);
				Cosmetics.CosmeticMaterialMetadata.MaskColor1 = FLinearColor::MakeRandomSeededColor(Crc + 1);
				Cosmetics.CosmeticMaterialMetadata.MaskColor2 = FLinearColor::MakeRandomSeededColor(Crc + 2);
				Cosmetics.CosmeticMaterialMetadata.MaskColor3 = FLinearColor::MakeRandomSeededColor(Crc + 3);
				Cosmetics.CosmeticMaterialMetadata.MaskAtlasUVOffsets = FVector2D(0.0, 0.0);
			}
			// Shipping re-reads the pool slot for each call (PlayerRenderers[+0xC8 + index - skipped]).
			PlayerRenderers[NumPlayerRenderersUsed + PlayerIndex - NumSkipped]->PushReplicatedState(Data, Cosmetics); // 0x1454152f0
			PlayerRenderers[NumPlayerRenderersUsed + PlayerIndex - NumSkipped]->UpdateFloorPlane();                  // 0x1454364e0
			PlayerRenderers[NumPlayerRenderersUsed + PlayerIndex - NumSkipped]->SetNameTag(Player.PlayerName);       // 0x145440d50 (FString by value)
		}
	}

	for (int32 SpectatorIndex = 0; SpectatorIndex < NumSpectators; ++SpectatorIndex)
	{
		ASpectatorRenderer* Renderer = SpectatorRenderers[SpectatorIndex + NumSpectatorRenderersUsed];
		const FReplaySpectator& Spectator = Frame.Spectators[SpectatorIndex];
		FReplicatedTransformData Data;
		Data.position = Spectator.Transform.Position;
		Data.rotation = Spectator.Transform.Rotation.Rotator(); // 0x14109d8d0
		Renderer->SetSpectatorTransform(Data);               // 0x14549e4d0
		Renderer->SetSpectatorName(Spectator.PlayerName);    // 0x1454c7350
	}

	for (int32 BallIndex = 0; BallIndex < NumBalls; ++BallIndex)
	{
		AActor* BallRenderer = BallRenderers[BallIndex + NumBallRenderersUsed];
		const FReplayBall& Ball = Frame.Balls[BallIndex];
		BallRenderer->SetActorLocationAndRotation(Ball.Transform.Position, Ball.Transform.Rotation, false, nullptr, ETeleportType::None); // 0x14351aa70
		BallRenderer->SetActorScale3D(FVector(Ball.Size * BallRendererScale)); // 0x14351b830
	}

	NumPlayerRenderersUsed += NumPlayers;
	NumSpectatorRenderersUsed += NumSpectators;
	NumBallRenderersUsed += NumBalls;
}

// 0x14548be10 (callers: ApplyFrame 0x1454842aa, UInstantReplaySubsystem::Tick 0x1454880d1). Inverse of the recording fills
// FReplayPlayer::SetFromReplicatedData 0x145483950 / SetFromCosmetics 0x145482f80. Not written (stay default): timestamps, ping, CommsData,
// lowerBodyColliding, slide brake/paddling, bCanHoldBall, tackleGeneration, headToFloorDistance, CurrentBigChinDistance, boostPercentage;
// PartyId, EquippedItems, PreferredTeam, CustomTeam.
void UA2ReplaySystem::BuildRendererState(const FReplayPlayer& Player, FReplicatedFrequentData& OutData, FA2PlayerCosmeticsFragment& OutCosmetics)
{
	OutData = FReplicatedFrequentData();           // 0x1452ecbb0 into a temp, 0x110-byte copy
	OutCosmetics = FA2PlayerCosmeticsFragment();   // 0x1452ec720 into a temp, move-assign (EquippedItems moved, temp freed)

	OutData.root.position = Player.Root.Position;                                                    // +0x10 <- +0x20
	OutData.root.rotation = Player.Root.Rotation.Rotator();                                          // FQuat::Rotator 0x14109d8d0
	// Inlined VectorQuaternionInverse (sign masks 0x147362d60/0x147362d70 = (-1,-1,-1,1)) then VectorQuaternionMultiply2(Quat1 = inverse root, Quat2 = head).
	OutData.hmdRotation = (Player.Root.Rotation.Inverse() * Player.Head.Rotation).Rotator();         // +0x40
	OutData.leftHand.position = Player.LeftHand.Position;                                            // +0x58 <- +0xA0
	OutData.leftHand.rotation = Player.LeftHand.Rotation.Rotator();
	OutData.rightHand.position = Player.RightHand.Position;                                          // +0x88 <- +0xE0
	OutData.rightHand.rotation = Player.RightHand.Rotation.Rotator();
	OutData.baseVelocity = Player.Velocity;                                                          // +0xB8 <- +0x120
	OutData.leftThrusterActive = Player.bLeftThrusterActive;
	OutData.rightThrusterActive = Player.bRightThrusterActive;
	OutData.isShielding = false;                                                                     // word store 0 at +0xD3
	OutData.isStunned = false;
	OutData.isBraking = Player.bIsBraking;
	OutData.isBigBoosting = Player.bIsBigBoosting;
	OutData.leftClimbing = Player.bLeftClimbing;
	OutData.rightClimbing = Player.bRightClimbing;
	OutData.leftColliding = Player.bLeftColliding;
	OutData.rightColliding = Player.bRightColliding;
	OutData.leftSliding = Player.bLeftSliding;
	OutData.rightSliding = Player.bRightSliding;
	OutData.leftHandPose = Player.LeftHandPoseBits;
	OutData.rightHandPose = Player.RightHandPoseBits;
	OutData.climbingActor = nullptr;                                                                 // qword 0 at +0xE8
	OutData.localClimbOffset = Player.LocalClimbOffset;                                              // +0xF0 <- +0x168

	OutCosmetics.TeamIndex = (int8)Player.TeamIndex;                                                 // low byte of +0x13C
	// FName(int32 Len, const TCHAR*, FNAME_Add) 0x141139f60 on the raw character array (Len = Num - 1, or 0 when empty).
	OutCosmetics.CosmeticMeshMetadataName = FName(Player.CosmeticMeshMetadataName.Len(), Player.CosmeticMeshMetadataName.GetCharArray().GetData(), FNAME_Add);

	FA2CosmeticMaterialMetadata Metadata; // 0x14535e9b0; only its TeamLogoIndex (+0x68) survives into the output
	Metadata.BaseColor = Player.CosmeticMaterialMetadata.BaseColor;
	Metadata.MaskColor1 = Player.CosmeticMaterialMetadata.MaskColor1;
	Metadata.MaskColor2 = Player.CosmeticMaterialMetadata.MaskColor2;
	Metadata.MaskColor3 = Player.CosmeticMaterialMetadata.MaskColor3;
	Metadata.MaskAtlasUVOffsets = Player.CosmeticMaterialMetadata.MaskAtlasUVOffsets;
	Metadata.LogoAtlasUVOffsets = Player.CosmeticMaterialMetadata.LogoAtlasUVOffsets;
	OutCosmetics.CosmeticMaterialMetadata = Metadata;

	// Default FTeamColor (inlined: 0xFF61697F / 0xFF050506 / 0 / "NoPreference" 0x148035250), overwritten by a 0x1C-byte copy of PlayerColor.
	FTeamColor TeamColor;
	TeamColor.Primary = Player.PlayerColor.Primary;
	TeamColor.Secondary = Player.PlayerColor.Secondary;
	TeamColor.TeamLogoIndex = Player.PlayerColor.TeamLogoIndex;
	TeamColor.TeamName = Player.PlayerColor.TeamName;
	TeamColor.TeamRowId = Player.PlayerColor.TeamRowId;
	OutCosmetics.CurrentTeamColor = TeamColor;                                                       // +0xD0

	OutCosmetics.RoleColor = Player.RoleColor;                                                       // +0xEC <- +0x208
}

// 0x145466080
bool UA2ReplaySystem::GetAllFrames(TArray<FReplayFrame>& OutFrames, bool bLive, bool bPlayback)
{
	FScopeLock Lock(&RecordingLock); // +0xF0
	OutFrames.Reset();
	if (bLive)
	{
		FReplayFrame Frame; // 0x145454e10 defaults (version, network changelist)
		if (!LiveBuffer->GetFrameAtTimestamp(LiveBuffer->PlaybackTimestamp, Frame, false)) // +0xE8, +0x1D8
		{
			return false;
		}
		OutFrames.Add(MoveTemp(Frame));
	}
	if (bPlayback)
	{
		for (UReplayBuffer* Replay : PlaybackReplays) // +0x88
		{
			FReplayFrame Frame;
			if (Replay->GetFrameAtTimestamp(Replay->PlaybackTimestamp, Frame, true))
			{
				OutFrames.Add(MoveTemp(Frame));
			}
		}
	}
	return true;
}

// 0x145465700 (decomp of this pass)
bool UA2ReplaySystem::GetLiveFrame(FReplayFrame& OutFrame)
{
	FScopeLock Lock(&RecordingLock); // EnterCriticalSection(+0xF0)
	return LiveBuffer->GetFrameAtTimestamp(LiveBuffer->PlaybackTimestamp, OutFrame, false); // 0x145465ba0 (+0xE8, +0x1D8)
}

namespace
{
	// 0x147fd55f4 / 0x147fd5574: the Font Awesome play (U+F04B) / pause (U+F04C) glyphs, UTF-8.
	const char* ReplayPlayIcon = "\xef\x81\x8b";
	const char* ReplayPauseIcon = "\xef\x81\x8c";
}

// 0x14547c950: the "Gameplay/Replay (F6)" debug window (registered by OnWorldBeginPlay).
void UA2ReplaySystem::DrawReplayWindow()
{
	FString& ReadReplayPath = Pad_0198; // +0x198 the "Read" path
	if (NextReplayFileName.Len() <= 0) // +0x188
	{
		NextReplayFileName = GetNewReplayFileName(); // 0x145468100
	}
	ImGui::InputText("Write", 256, NextReplayFileName); // 0x1445c56b0
	if (ReplayWriteFile != nullptr) // +0x118
	{
		ImGui::SameLine();
		if (ImGui::Button("Close"))
		{
			StopRecordingToFile();          // 0x145485d80
			UnknownD8 = FindReplayFiles();  // 0x1454688a0
		}
	}
	else
	{
		ImGui::SameLine();
		if (ImGui::Button("Record"))
		{
			StartRecordingToFile(NextReplayFileName); // 0x145484e50
		}
	}
	ImGui::SameLine();
	ImGui::Checkbox("Record at startup", &GameUserSettings->bRecordOnStartup); // +0x1A8 -> +0x178 (no null check)
	if (ImGui::IsItemHovered())
	{
		ImGui::BeginTooltip();
		ImGui::TextUnformatted("Starts replay recording when the game starts.\nWarning! This could take a lot of storage space.");
		ImGui::EndTooltip();
	}
	if (ImGui::IsItemDeactivatedAfterEdit())
	{
		GameUserSettings->SaveSettings(); // vtable +0x300
	}
	if (ImGui::Button("Open Replays Folder"))
	{
		const FString Url = FString(TEXT("file://")) + FPaths::ConvertRelativePathToFull(GetReplayDirectory()); // 0x141102b40
		FPlatformProcess::LaunchURL(*Url, nullptr, nullptr); // 0x14115c360
	}
	ImGui::SameLine();
	if (ImGui::Button("Refresh List"))
	{
		UnknownD8 = FindReplayFiles();
	}
	ImGui::SameLine();
	ImGui::Checkbox("Preload into Memory", &bInitialized); // +0x78
	ImGui::SameLine();
	ImGui::SetNextItemWidth(150.0f);
	ImGui::InputFloat("Subsample Playback", &Unknown7C, 0.0f, 0.0f, "%.3f", 0); // +0x7C
	ImGui::SameLine();
	ImGui::SetNextItemWidth(150.0f);
	if (ImGui::InputFloat("Replay file save Hz", &ReplayFileSaveRate, 1.0f, 10.0f, "%.1f Hz", 0)) // +0x80
	{
		if (GameUserSettings != nullptr)
		{
			ReplayFileSaveRate = FMath::Max(FMath::Min(ReplayFileSaveRate, 240.0f), 1.0f);
			GameUserSettings->ReplayFileSaveInterval = 1.0f / ReplayFileSaveRate; // +0x15C
			GameUserSettings->SaveConfig(CPF_Config, nullptr, GConfig, true);    // 0x1433382d0
		}
		else
		{
			UE_LOG(LogA2ReplaySystem, Error, TEXT("GameUserSettings is null")); // :620, record 0x14856ae88
		}
	}

	static int32 SelectedReplayFileIndex = -1; // 0x149c5cdbc
	if (ImGui::BeginListBox("Select Replay File to Load", ImVec2(0.0f, 0.0f)))
	{
		for (int32 FileIndex = UnknownD8.Num() - 1; FileIndex >= 0; --FileIndex) // newest last on disk -> listed first
		{
			const bool bSelected = SelectedReplayFileIndex == FileIndex;
			if (ImGui::Selectable(TCHAR_TO_UTF8(*FPaths::GetCleanFilename(UnknownD8[FileIndex])), bSelected, 0, ImVec2(0.0f, 0.0f))) // 0x141109f40
			{
				SelectedReplayFileIndex = FileIndex;
				ReadReplayPath = FPaths::Combine(GetReplayDirectory(), UnknownD8[FileIndex]); // +0x198
				LoadReplay(ReadReplayPath); // 0x14546dce0
			}
			if (bSelected)
			{
				ImGui::SetItemDefaultFocus();
			}
		}
		ImGui::EndListBox();
	}
	if (ReadReplayPath.Len() <= 0)
	{
		ReadReplayPath = FPaths::Combine(GetReplayDirectory(), FString("replay.a2replay"));
	}
	ImGui::InputText("Read", 256, ReadReplayPath);
	ImGui::SameLine();
	if (ImGui::Button("Load"))
	{
		UReplayBuffer* Replay = NewObject<UReplayBuffer>(GetTransientPackage()); // 0x1412cf6a0 / 0x1454513c0
		Replay->LoadFromFile(ReadReplayPath, bInitialized, Unknown7C); // 0x14546d5e0
		PlaybackReplays.Add(Replay);
		Replay->bIsPlaying = true; // +0x2EA
	}
	ImGui::NewLine(); // 0x144500700

	for (int32 ReplayIndex = 0; ReplayIndex < PlaybackReplays.Num(); ++ReplayIndex)
	{
		ImGui::PushID(ReplayIndex);
		UReplayBuffer* Replay = PlaybackReplays[ReplayIndex];
		const FString BaseName = FPaths::GetBaseFilename(Replay->FileName); // 0x141109e20, +0x1F0
		bool bKeepOpen = true;
		if (ImGui::CollapsingHeader(TCHAR_TO_UTF8(*BaseName), &bKeepOpen, ImGuiTreeNodeFlags_DefaultOpen))
		{
			ImGui::SetItemTooltip("%s", TCHAR_TO_UTF8(*Replay->FileName));
			ImGui::Indent();
			if (ImGui::Button(Replay->bIsPlaying ? ReplayPauseIcon : ReplayPlayIcon)) // 0x1480d5574 / 0x1480d55f4
			{
				Replay->bIsPlaying = !Replay->bIsPlaying;
			}
			ImGui::SetItemTooltip(Replay->bIsPlaying ? "Pause" : "Play");
			ImGui::SameLine();
			float PlaybackSeconds = (float)((double)(Replay->PlaybackTimestamp - Replay->StartTimestamp).GetTicks() * 0.0000001); // +0x1D8 - +0x1E0
			ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x);
			if (ImGui::SliderFloat("Playback Time (s)", &PlaybackSeconds, 0.0f,
				(float)((double)(Replay->EndTimestamp - Replay->StartTimestamp).GetTicks() * 0.0000001), "%.3f s", 0))
			{
				Replay->bIsPlaying = false;
				Replay->PlaybackTimestamp = Replay->StartTimestamp + FTimespan((int64)FMath::FloorToDouble((double)(PlaybackSeconds * 10000000.0f + 0.5f)));
			}
			ImGui::PopItemWidth();
			ImGui::BeginHorizontal("Replay Speed", ImVec2(0.0f, 0.0f), -1.0f); // 0x144435e70 (stack layout)
			if (ImGui::Button("0.5x"))
			{
				Replay->PlaybackRate = 0.5f; // +0x318
			}
			ImGui::SetItemTooltip("Play back at half speed");
			if (ImGui::Button("1x"))
			{
				Replay->PlaybackRate = 1.0f;
			}
			ImGui::SetItemTooltip("Reset speed");
			if (ImGui::Button("2x"))
			{
				Replay->PlaybackRate = 2.0f;
			}
			ImGui::SetItemTooltip("Play back at 2x speed");
			ImGui::DragFloat("Playback Speed", &Replay->PlaybackRate, 0.005f, 0.0f, 0.0f, "%.3f", 0); // 0x144486440
			ImGui::EndHorizontal(); // 0x14448e7a0
			ImGui::Checkbox("Show Spectators", &Replay->PlaybackOptions.bShowSpectators); // +0x2F0
			ImGui::SameLine();
			ImGui::Checkbox("Show Balls", &Replay->PlaybackOptions.bShowBalls); // +0x2F1
			ImGui::SameLine();
			ImGui::Checkbox("Hide Cosmetics", &Replay->PlaybackOptions.bClearCosmetics); // +0x310
			ImGui::SameLine();
			ImGui::Checkbox("Random Cosmetics", &Replay->PlaybackOptions.bColorsFromPlayerName); // +0x311
			ImGui::SameLine();
			ImGui::Checkbox("Interpolate", &Replay->PlaybackOptions.bInterpolate); // +0x308
			FString HiddenPlayers;
			bool bFirst = true;
			for (const FString& HiddenName : Replay->PlaybackOptions.HiddenPlayerNames) // +0x2F8
			{
				if (!bFirst)
				{
					HiddenPlayers += TEXT(",");
				}
				bFirst = false;
				HiddenPlayers += HiddenName;
			}
			ImGui::InputText("Hidden Players", 256, HiddenPlayers);
			if (ImGui::IsItemHovered())
			{
				ImGui::BeginTooltip();
				ImGui::TextUnformatted("Comma separated list of player names to hide. e.g. Player1,Player2,Player3");
				ImGui::EndTooltip();
			}
			HiddenPlayers.ParseIntoArray(Replay->PlaybackOptions.HiddenPlayerNames, TEXT(","), true); // 0x140fc7ec0
			ImGui::Unindent();
		}
		if (!bKeepOpen)
		{
			PlaybackReplays.RemoveAt(ReplayIndex); // memmove + shrink (0x140fb56b0)
		}
		ImGui::PopID();
	}
}

// 0x145471380: jmp UWorldSubsystem::GetWorld (0x143f835a0); the result is unused.
void UA2ReplaySystem::OnServerReplaySettingsChanged()
{
	GetWorld();
}
