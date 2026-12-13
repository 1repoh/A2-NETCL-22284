#include "AA2RedCoinTimedQuestActor.h"
#include "AA2RedCoinActor.h"
#include "UA2SoundComponent.h"
#include "UA2VisualEffectsSubsystem.h"
#include "Engine/World.h"
#include "AA2ProgressionButtonActor.h"
#include "UA2QuestProgressComponent.h"
#include "UA2CosmeticLoadout.h"
#include "UClientProgression.h"
#include "UPrefabComponent.h"
#include "USandboxEngine.h"
#include "UPrefabLODSystem.h"
#include "AVRPawn.h"


// 0x14547af30
void AA2RedCoinTimedQuestActor::OnRedCoinCollected(AA2RedCoinActor* Coin)
{
	if (Coin == nullptr)
	{
		return;
	}
	ActiveRedCoins.Remove(Coin); // +0x348 (stable compaction)
	UA2VisualEffectsSubsystem* Effects = GetWorld() != nullptr ? GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>() : nullptr; // 0x1453b8600
	const FTransform CoinTransform = Coin->GetRootComponent() != nullptr ? Coin->GetRootComponent()->GetComponentTransform() : FTransform::Identity;
	auto PlaceEffect = [&CoinTransform](FA2VisualEffectsMeshProperties& Properties)
	{
		// the coin's rotation and location, scaled by the effect's initial scale
		Properties.Transform = FTransform(CoinTransform.GetRotation(), CoinTransform.GetLocation(), FVector((double)Properties.InitialScale));
	};
	if (ActiveRedCoins.Num() <= 0)
	{
		if (Coin->RedCoinSoundComponent != nullptr)
		{
			Coin->RedCoinSoundComponent->PostAkEvent(CompleteSound.Get()); // +0x410, vtable +0x600
		}
		if (Effects != nullptr)
		{
			PlaceEffect(CompleteMeshEffectProperties); // +0x420
			Effects->AddMeshEffect(CompleteMeshEffectProperties); // 0x1454fd2b0
		}
		CompleteQuestFromUniqueClientInteraction(); // slot 229
		return;
	}
	if (Coin->RedCoinSoundComponent != nullptr)
	{
		// The RTPC value register is not set by the overlap caller in shipping; the number of coins collected so far is used.
		Coin->RedCoinSoundComponent->SetRTPCValue(CollectedRtpc, (float)(RedCoins.Num() - ActiveRedCoins.Num()), 0, FString()); // 0x1452e5b50
		Coin->RedCoinSoundComponent->PostAkEvent(CollectedSound.Get()); // +0x370
	}
	if (Effects != nullptr)
	{
		PlaceEffect(CollectedMeshEffectProperties); // +0x380
		Effects->AddMeshEffect(CollectedMeshEffectProperties);
	}
}

// 0x145453b70 (AA2TimedQuestActor ctor 0x145453e60 first)
AA2RedCoinTimedQuestActor::AA2RedCoinTimedQuestActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	DoubleTickSoundDuration = 7.f; // +0x340
	Duration = 10.f;               // +0x344
	CollectedMeshEffectProperties.InitialScale = 50.f; // +0x380
	CollectedMeshEffectProperties.LifeSpan = 0.2f;
	CollectedMeshEffectProperties.Transform = FTransform::Identity;
	CompleteMeshEffectProperties.InitialScale = 50.f;  // +0x420
	CompleteMeshEffectProperties.LifeSpan = 0.2f;
	CompleteMeshEffectProperties.Transform = FTransform::Identity;
	RedCoinTimedQuestSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("RedCoinTimedQuestSound")); // +0x4D0
	RedCoinTimedQuestSoundComponent->SetupAttachment(RootComponent);
}

// slot 227, 0x145470450: the base visibility / collision update (inlined in shipping), then the progression button follows the quest
// (its OnLocalQuestUpdated body is the same code, 0x145470390).
void AA2RedCoinTimedQuestActor::OnLocalQuestUpdated(const FAARuntimeQuestState& Quest)
{
	Super::OnLocalQuestUpdated(Quest);
	if (IsValid(Button)) // +0x360
	{
		Button->OnLocalQuestUpdated(Quest);
	}
}

// slot 229, 0x14545f050: the timer stops, OnRedCoinTimedQuestEndedLocally (+0x330, 0x1452f58f0) reports success for the unique client's
// pawn, its quest progress is reset (0x1446915a0) and the unique client is cleared.
void AA2RedCoinTimedQuestActor::CompleteQuestFromUniqueClientInteraction()
{
	bUniqueClientTimerRunning = false; // +0x328
	OnRedCoinTimedQuestEndedLocally.Broadcast(this, true, UniqueClient.VRPawn); // +0x320
	if (IsValid(UniqueClient.VRPawn))
	{
		QuestProgressComponent->SetProgressFromLocalClient(UniqueClient.VRPawn, 0);
	}
	UniqueClient.VRPawn = nullptr;
}

// slot 230, 0x145463ee0: the timer stops, the failure is reported, every still active coin is collected away (0x145485e80) and the list
// emptied; at a valid pawn the quest sound component moves there and plays the fail sound; the unique client is cleared.
void AA2RedCoinTimedQuestActor::FailQuestFromUniqueClient()
{
	bUniqueClientTimerRunning = false;
	OnRedCoinTimedQuestEndedLocally.Broadcast(this, false, UniqueClient.VRPawn);
	for (AA2RedCoinActor* Coin : ActiveRedCoins) // +0x348
	{
		if (IsValid(Coin))
		{
			Coin->Collect();
		}
	}
	ActiveRedCoins.Empty();
	if (IsValid(UniqueClient.VRPawn))
	{
		RedCoinTimedQuestSoundComponent->SetWorldLocation(UniqueClient.VRPawn->GetActorLocation()); // +0x4D0, 0x1437f29c0
		RedCoinTimedQuestSoundComponent->PostAkEvent(FailSound.Get()); // vtable +0x600, +0x4B0
	}
	UniqueClient.VRPawn = nullptr;
}

// slot 232, 0x14548aca0: the base timer / widget update (inlined in shipping); the coins tick every second, every half second once
// DoubleTickSoundDuration is reached (when the coins also switch their material parameter 0 to 1 once); past Duration the running quest
// is stopped (end reason 2) and the run fails (vtable slot 230).
void AA2RedCoinTimedQuestActor::TickUniqueClientTimer(float DeltaSeconds)
{
	Super::TickUniqueClientTimer(DeltaSeconds);
	TickSoundTimer += DeltaSeconds;
	auto PlayTick = [this]()
	{
		TickSoundTimer = 0.f;
		for (AA2RedCoinActor* Coin : ActiveRedCoins)
		{
			if (IsValid(Coin))
			{
				Coin->RedCoinSoundComponent->PostAkEvent(TickSound.Get()); // +0x2B8, +0x4C8
			}
		}
	};
	if (DoubleTickSoundDuration <= UniqueClient.Time) // +0x340, +0x318
	{
		if (!bDoubleTickStarted)
		{
			bDoubleTickStarted = true;
			for (AA2RedCoinActor* Coin : ActiveRedCoins)
			{
				Coin->CosmeticLoadout->SetMaterialScalarParameter((EA2CosmeticMaterialScalarParam)0, 1.0f); // +0x2B0
			}
		}
		if (TickSoundTimer >= 0.5f)
		{
			PlayTick();
		}
	}
	else if (TickSoundTimer >= 1.0f)
	{
		PlayTick();
	}
	if (Duration <= UniqueClient.Time) // +0x344
	{
		if (UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>()) // 0x1446849a0
		{
			const FGuid& QuestID = QuestProgressComponent->QuestID; // +0x2B8 -> +0xC4
			if (Progression->IsQuestRunning(QuestID)) // 0x14546acb0
			{
				Progression->StopQuest(QuestID, (EQuestDelegateEndReason)2);
			}
		}
		FailQuestFromUniqueClient();
	}
}
