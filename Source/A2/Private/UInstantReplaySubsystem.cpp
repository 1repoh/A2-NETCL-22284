// @reconstructed
// NOTE: Done: StartInstantReplayFromBP (0x145484d80), StartInstantReplay 0x145484b00, ctor 0x14532a920 (config pointers), Tick 0x145487810
// NOTE:   (pool resizes, RemoveAll 0x1454516f0, state machine, notable-player filter, ball arena filter + transforms), FindNotablePlayers 0x145473880.
// NOTE: Done (bin1 #10): Tick's per-player renderer push (UA2ReplaySystem::BuildRendererState 0x14548be10, TeamIndex = -1,
// NOTE:   APlayerRenderer::PushReplicatedState 0x1454152f0, UpdateFloorPlane 0x1454364e0).
// NOTE: Done (bin1 #8): SaveInstantReplay -> SaveLiveReplay 0x145482840 (+ inlined UReplayBuffer::SaveToFile).
// NOTE: Finding (shipping bug, kept): StartInstantReplay adds the playback to InstantReplays first and then runs FindNotablePlayers on the LOCAL
// NOTE:   copy, so the stored entry's NotablePlayerIndices stays empty and Tick renders no players.
// NOTE: SHIPPING BEHAVIOR (replay #1, reproduced on purpose): the instant replay starts, ticks and ends (WaitingToStart -> Playing -> Finished -> removed)
// NOTE:   but draws nothing. Its UReplayBuffer comes from CopyFrom 0x145464400, which never copies FrameTimestampList (+0x38), and
// NOTE:   GetFrameAtTimestamp 0x145465ba0 returns false while that list is empty (0x145465bf5). See the NOTEs in StartInstantReplay and Tick.
// NOTE: Finding: FindNotablePlayers keeps a never-filled "previous frame"; its LineBatcher debug draw loop can never run (count = Min(0, Balls.Num())).
// NOTE: The real vtable is 0x1484fcbf8 (UTickableWorldSubsystem); tickable slots 96+ (0x14345ec10 ...) not reviewed.
// NOTE: Done (bin1b): slot 91 OnWorldBeginPlay (0x145472a80). Done (bin1c): slot 88 Initialize (0x14546a540).
#include "UInstantReplaySubsystem.h"
#include "AInstantReplaySubsystemBridge.h"
#include "APlayerRenderer.h"
#include "UA2ReplaySystem.h"
#include "UReplayBuffer.h"
#include "UReplaySubsystemSettings.h"
#include "UA2Config.h"
#include "A2ConfigSchema.h"
#include "A2Log.h"
#include "A2ReplaySystemLog.h"
#include "Subsystems/SubsystemCollection.h"
#include "Components/LineBatchComponent.h"
#include "Engine/World.h"
#include "UA2FeatureFlagSubsystem.h"
#include "Engine/Engine.h"
#include "UObject/Package.h"
#include "Misc/Paths.h"

// ctor 0x14532a920
UInstantReplaySubsystem::UInstantReplaySubsystem()
{
	CfgNotablePlayerDistance = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::notablePlayerDistance); // +0x48, 0x149C54FAC
	CfgEnabled = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enabled); // +0x50, 0x149C54FB4
	CfgPlayOnGoal = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::playOnGoal); // +0x58, 0x149C54FB0
	CfgHighQuality = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::highQuality); // +0x60, 0x149C54FB8
}

// native thunk 0x14532d490
// impl 0x145484d80
void UInstantReplaySubsystem::StartInstantReplayFromBP(int32 Arena)
{
	UA2FeatureFlagSubsystem* FeatureFlags = GEngine ? GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>() : nullptr;
	if (!FeatureFlags)
	{
		return;
	}
	FA2FeatureFlag Flag;
	FeatureFlags->GetFeatureFlag(FName("EnableInstantReplay"), Flag);
	if (Flag.Defined && Flag.BoolVal)
	{
		FInstantReplayParams Params; // {4.0, 1.0} from xmmword_14856E2F0, then qword 0x3F000000 = {0.5f, 0.0f}
		Params.SecondsBefore = 4.0;
		Params.SecondsAfter = 1.0;
		Params.StartDelay = 0.5f;
		Params.EndDelay = 0.0f;
		Params.Arena = Arena;
		StartInstantReplay(Params);
	}
}

// 0x145484b00
void UInstantReplaySubsystem::StartInstantReplay(const FInstantReplayParams& Params)
{
	if (*CfgPlayOnGoal)
	{
		UE_LOG(LogA2ReplaySystem, Warning, TEXT("Starting instant replay")); // InstantReplaySubsystem.cpp:46, record 0x14856b290
		UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>(); // 0x145358580
		UReplayBuffer* Replay = NewObject<UReplayBuffer>(GetTransientPackage()); // 0x1454513c0
		Replay->CopyFrom(ReplaySystem->LiveBuffer); // 0x145464400
		// NOTE (shipping behavior): CopyFrom copies Buffer/FramePositionList/KeyframeIndexList/Start/End but not FrameTimestampList (+0x38),
		// and nothing fills it later: its only writer, RecordFrame 0x145490290, is called only from UA2ReplaySystem::TickRecording
		// (0x145482369 live buffer, 0x145482406 file buffer). So every GetFrameAtTimestamp on this copy fails (0x145465bf5).
		const FDateTime Now = FDateTime::UtcNow(); // 0x1410eb0a0
		const FDateTime StartTime = Now - FTimespan::FromSeconds(Params.SecondsBefore);
		const FDateTime EndTime = Now + FTimespan::FromSeconds(Params.SecondsAfter);
		Replay->SetPlaybackTimestamp(StartTime, true); // inlined 0x1454837f0

		FInstantReplayPlayback Playback;
		Playback.StartDelay = Params.StartDelay;
		Playback.EndDelay = Params.EndDelay;
		Playback.StartTime = StartTime;
		Playback.EndTime = EndTime;
		Playback.Replay = Replay;
		Playback.State = EInstantReplayPlaybackState::WaitingToStart;
		Playback.Arena = Params.Arena;
		InstantReplays.Add(Playback); // element copy of the TSet: 0x14177d670
		FindNotablePlayers(Playback); // 0x145473880: shipping passes the LOCAL (rdx = rbp-0x49), not the stored entry
	}
}

// 0x145473880
void UInstantReplaySubsystem::FindNotablePlayers(FInstantReplayPlayback& Playback)
{
	Playback.NotablePlayerIndices.Empty();
	FReplayFrame PreviousFrame; // never written in shipping
	FReplayFrame Frame;
	for (FDateTime Time = Playback.StartTime; Time < Playback.EndTime; Time += FTimespan::FromSeconds(1.0)) // step constant 0x147aa16a8 = 1e7 + 0.5
	{
		Playback.Replay->GetFrameAtTimestamp(Time, Frame, true); // 0x145465ba0, result ignored
		for (int32 BallIndex = 0; BallIndex < FMath::Min(PreviousFrame.Balls.Num(), Frame.Balls.Num()); ++BallIndex)
		{
			// Shipping keeps a second guard that folds to BallIndex < 0 (PreviousFrame.Balls.Num() == 0). Written as that bound.
			if (BallIndex < PreviousFrame.Balls.Num())
			{
				GetWorld()->LineBatcher->DrawLine(PreviousFrame.Balls[BallIndex].Transform.Position, Frame.Balls[BallIndex].Transform.Position,
					FLinearColor(1.f, 1.f, 1.f, 1.f), 1, 2.0f, (float)(Playback.StartTime - Playback.EndTime).GetTotalSeconds(), 0); // vtable +0xA08
			}
		}

		for (int32 PlayerIndex = 0; PlayerIndex < Frame.Players.Num(); ++PlayerIndex)
		{
			if (!Playback.NotablePlayerIndices.Contains(PlayerIndex))
			{
				const FReplayPlayer& Player = Frame.Players[PlayerIndex];
				for (const FReplayBall& Ball : Frame.Balls)
				{
					if (Playback.Arena == -1
						|| (Ball.Arena == Playback.Arena && FVector::Dist(Ball.Transform.Position, Player.Root.Position) < *CfgNotablePlayerDistance))
					{
						Playback.NotablePlayerIndices.Add(PlayerIndex); // 0x1410a6460
					}
				}
			}
		}
	}
}

// FTickableGameObject::Tick, shipping 0x145487810 (entered with the this+0x30 subobject)
void UInstantReplaySubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime); // empty in shipping (folded to UObject::StaticRegisterNativesUObject)

	TSubclassOf<APlayerRenderer> RendererClass = *CfgHighQuality ? InstantReplayPlayerRendererClass : InstantReplayPlayerRendererClassLQ;
	ResizeReplayRendererPool<APlayerRenderer>(GetWorld(), NumPlayerRenderersUsed, PlayerRenderers, RendererClass); // 0x145451b50
	ResizeReplayRendererPool<AActor>(GetWorld(), NumBallRenderersUsed, BallRenderers, InstantReplayBallRendererClass); // 0x1453d2820
	NumPlayerRenderersUsed = 0;
	NumBallRenderersUsed = 0;

	FReplayFrame Frame;
	InstantReplays.RemoveAll([](const FInstantReplayPlayback& Playback) // 0x1454516f0
	{
		return Playback.State == EInstantReplayPlaybackState::Finished && Playback.EndDelay <= 0.0f;
	});

	for (int32 Index = 0; Index < InstantReplays.Num(); ++Index)
	{
		FInstantReplayPlayback& Playback = InstantReplays[Index];
		switch (Playback.State)
		{
		case EInstantReplayPlaybackState::NotPlaying:
			UE_LOG(LogA2, Warning, TEXT("Instant Replay NotPlaying")); // InstantReplaySubsystem.cpp:156, record 0x14856b340
			break;
		case EInstantReplayPlaybackState::WaitingToStart:
			if (Playback.StartDelay <= 0.0f)
			{
				Playback.State = EInstantReplayPlaybackState::Playing;
				Playback.Replay->SetPlaybackTimestamp(Playback.StartTime, true); // inlined 0x1454837f0
			}
			else
			{
				Playback.StartDelay -= DeltaTime;
			}
			break;
		case EInstantReplayPlaybackState::Playing:
			Playback.Replay->bIsPlaying = true;
			Playback.Replay->TickPlayback(DeltaTime); // 0x145488810
			if (Playback.Replay->PlaybackTimestamp > Playback.EndTime || Playback.Replay->PlaybackTimestamp >= Playback.Replay->EndTimestamp)
			{
				Playback.State = EInstantReplayPlaybackState::Finished;
			}
			break;
		case EInstantReplayPlaybackState::Finished:
			Playback.EndDelay -= DeltaTime;
			break;
		}

		Playback.Replay->GetFrameAtTimestamp(Playback.Replay->PlaybackTimestamp, Frame, true); // 0x145465ba0, result ignored
		// NOTE (shipping behavior, where shipping stops drawing): this call returns false for every instant replay (empty FrameTimestampList,
		// early return 0x145465bf5; see StartInstantReplay), so Frame stays the empty default and no player or ball renderer below gets data.

		TArray<FReplayPlayer> NotablePlayers;
		for (const int32 PlayerIndex : Playback.NotablePlayerIndices)
		{
			if (PlayerIndex < Frame.Players.Num())
			{
				NotablePlayers.Add(Frame.Players[PlayerIndex]); // copy ctor 0x14531cf50
			}
		}

		NumPlayerRenderersUsed += NotablePlayers.Num();
		ResizeReplayRendererPool<APlayerRenderer>(GetWorld(), FMath::Max(PlayerRenderers.Num(), NumPlayerRenderersUsed), PlayerRenderers,
			*CfgHighQuality ? InstantReplayPlayerRendererClass : InstantReplayPlayerRendererClassLQ); // inlined 0x145451b50

		for (int32 PlayerIndex = 0; PlayerIndex < NotablePlayers.Num(); ++PlayerIndex)
		{
			// Shipping indexes the pool from 0 for every playback entry (not offset by earlier entries).
			FReplicatedFrequentData Data;          // default bodies inlined (0x1452ecbb0 / 0x1452ec720)
			FA2PlayerCosmeticsFragment Cosmetics;
			UA2ReplaySystem::BuildRendererState(NotablePlayers[PlayerIndex], Data, Cosmetics); // 0x14548be10
			Cosmetics.TeamIndex = -1;                                                          // byte store 0xFF at 0x1454880e0
			PlayerRenderers[PlayerIndex]->PushReplicatedState(Data, Cosmetics);                // 0x1454152f0
			PlayerRenderers[PlayerIndex]->UpdateFloorPlane();                                  // 0x1454364e0 (no name tag here)
		}

		const int32 Arena = Playback.Arena;
		// Verified (bin1 #10, rule 3a): inlined RemoveAll keeps runs where Ball.Arena (+0x58) == Playback.Arena (+0x78), i.e. removes !=.
		Frame.Balls.RemoveAll([Arena](const FReplayBall& Ball) { return Ball.Arena != Arena; });
		NumBallRenderersUsed += Frame.Balls.Num();
		ResizeReplayRendererPool<AActor>(GetWorld(), FMath::Max(BallRenderers.Num(), NumBallRenderersUsed), BallRenderers, InstantReplayBallRendererClass); // inlined 0x1453d2820

		for (int32 BallIndex = 0; BallIndex < Frame.Balls.Num(); ++BallIndex)
		{
			BallRenderers[BallIndex]->SetActorLocation(Frame.Balls[BallIndex].Transform.Position, false, nullptr, ETeleportType::None); // 0x14351a8c0
			BallRenderers[BallIndex]->SetActorRotation(Frame.Balls[BallIndex].Transform.Rotation, ETeleportType::None); // 0x14351b7a0
		}
	}
}

// shipping 0x145482a40: tail-calls 0x145482840(this, 30.0f)
void UInstantReplaySubsystem::SaveInstantReplay()
{
	SaveLiveReplay(30.0f);
}

// 0x145482840 (bin1 #8). The save itself is UReplayBuffer::SaveToFile, inlined here in shipping (ReplayBuffer.cpp:408/415).
void UInstantReplaySubsystem::SaveLiveReplay(float Seconds)
{
	UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>(); // 0x143f835a0 / 0x145358580; no null check in shipping
	const FString Extension(".a2replay");
	const FString Path = FPaths::Combine(UA2ReplaySystem::GetReplayDirectory(), FString("InstantReplays"),
		FDateTime::UtcNow().ToString(TEXT("%Y-%m-%d_%H-%M-%S")) + Extension); // 0x145468770 / 0x1410f37c0 / 3-view Combine 0x141101310
	ReplaySystem->LiveBuffer->SaveToFile(Path);
	(void)Seconds;
}

// slot 88, shipping 0x14546a540
void UInstantReplaySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Collection.InitializeDependency(UA2ReplaySystem::StaticClass()); // 0x143f84d50
	const UReplaySubsystemSettings* Settings = GetDefault<UReplaySubsystemSettings>();
	InstantReplayPlayerRendererClassLQ = Settings->InstantReplayPlayerRendererBPLQ;
	InstantReplayPlayerRendererClass = Settings->InstantReplayPlayerRendererBP;
	InstantReplayBallRendererClass = Settings->InstantReplayBallRendererBP;
}

// slot 91, shipping 0x145472a80 (no Super call in shipping)
void UInstantReplaySubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	if (InWorld.GetNetMode() != NM_Client)
	{
		FActorSpawnParameters SpawnParams;
		Bridge = InWorld.SpawnActor<AInstantReplaySubsystemBridge>(AInstantReplaySubsystemBridge::StaticClass(), SpawnParams);
	}
}
