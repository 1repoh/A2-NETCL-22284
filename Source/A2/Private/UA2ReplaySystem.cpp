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
// NOTE: Left: ApplyFrame's spectator pushes (0x14549e4d0, 0x1454c7350); TickRecording's per-entity fills
// NOTE:   for spectators (0x145455010/0x145456f60); file association 0x14547b300; ImGui hook 0x1445c1f80; UReplayBuffer file loader 0x14546d5e0.
#include "UA2ReplaySystem.h"
#include "UReplayBuffer.h"
#include "APlayerRenderer.h"
#include "ASpectatorRenderer.h"
#include "A2ReplaySystemLog.h"
#include "ADiscEntity.h"
#include "UA2PlayerEntity.h"
#include "UA2SpectatorEntity.h"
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
	// TODO(ida 0x14547b300): shipping registers the Windows file association here (0x3dc bytes, not decoded):
	//   if (0x14547b300(FString(".a2replay"), FString("Orion Drift Replay"), OpenCommand, IconPath))
	//       UE_LOG(LogTemp, Log, TEXT("File association registered successfully."));  // :52, record 0x14856aa50
	//   else UE_LOG(LogTemp, Error, TEXT("Failed to register file association."));     // :56, record 0x14856ab10
	(void)IconPath;
	(void)OpenCommand;
}

// 0x1454726e0. Shipping does not call Super::OnWorldBeginPlay.
void UA2ReplaySystem::OnWorldBeginPlay(UWorld& InWorld)
{
	const UReplaySubsystemSettings* Settings = GetDefault<UReplaySubsystemSettings>();
	PlayerRendererClass = Settings->PlayerRendererBP;       // +0x38
	SpectatorRendererClass = Settings->SpectatorRendererBP; // +0x40
	BallRendererClass = Settings->BallRendererBP;           // +0x48

	// TODO(ida 0x1445c1f80): GetWorld()->GetSubsystem<UImGuiManager>() (0x1445be300) then 0x1445c1f80(ImGui, *(int32*)0x1495df8f0, this,
	// delegate {TWeakObjectPtr(this), 0x14547c950}) registers a debug UI callback. UImGuiManager's API isn't declared yet.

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
	// TODO(ida 0x14546d5e0): Replay->LoadFromFile(Path, bInitialized) (UReplayBuffer file loader, third argument = +0x78). Not decoded,
	// so the replay stays empty and GetFrameAtTimestamp returns false for it.
	(void)Path;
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
			// TODO(ida 0x145455010 / 0x145456f60): Slot = FReplaySpectator(Spectator->LocalData (+0xD0), Spectator->Pawn (+0x100)->PlayerState (+0x2B8)).
			// 0x145455010 is an FReplaySpectator(transform, APlayerState*) ctor: PlayerId = PS+0x29C, PlayerName = 0x143d79590(PS), bIsLocalPlayer =
			// PS vtable +0x2D0, Ping = PS+0x2A0, "Replay" name and an error log 0x14856c068 when PS is null. Not reconstructed yet.
			(void)Slot;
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
		// TODO(ida 0x14549e4d0, 0x1454c7350): 0x14549e4d0(Renderer, {Spectator.Transform.Position, Spectator.Transform.Rotation.Rotator()})
		// (transform setter), then 0x1454c7350(Renderer, Spectator.PlayerName). Not declared on ASpectatorRenderer yet.
		(void)Renderer;
		(void)Spectator;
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
