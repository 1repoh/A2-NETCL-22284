// @reconstructed
// NOTE: Done: all 10 UFUNCTIONs, ctor 0x1454993e0 (ictor 0x1453217d0) incl. the 45 HardcodedShotTargets (stack table recovered from
// NOTE:   the disassembly; the last Z = 90.0 from 0x147366fe8).
// NOTE: Left (TODO ida, same pattern as the other ULuauBehavior components):
// NOTE:   - Luau property bag (ULuauBehavior +0x288, lookup 0x14463FE20, setters bool 0x1446443B0 / number 0x144643F30 / string 0x144644120)
// NOTE:     used by LuaEnable/LuaDisable/SetDifficulty/SetMostSavesOnDifficulty;
// NOTE:   - ctor: ULuauBehavior +0x360 FString = "goalieTraining" and the "default__goalieTraining*" property defaults (+0x370);
// NOTE:   - ULuauBehavior game-virtual slots (not declared by ULuauBehavior yet): 195 0x1454b6430, 203 0x1454b4160 (Luau bindings);
// NOTE:     199 0x145391110 and 202 0x1453a4110 are shared Super thunks.
// NOTE: Slot 118 (BeginPlay) / 119 (EndPlay) are shared jump thunks to the parent implementations, so they are not overridden here.
// NOTE: GetRelevantPawn/PlayerHasJoined: the last VerifiedTicketHolders entry of the slot's TicketManager, else Player.
#include "UGoalieTrainingComponent.h"
#include "AAxGameState.h"
#include "ADiscEntity.h"
#include "AModuleSlot.h"
#include "AObjectPoolingManager.h"
#include "ATicketManager.h"
#include "AVRPawn.h"
#include "Engine/World.h"

// 0x1454993e0 (ictor 0x1453217d0; ULuauBehavior default ctor 0x1446c0250)
UGoalieTrainingComponent::UGoalieTrainingComponent()
{
	HardcodedShotTargets = {
		FVector(200.0, 1495.0, 60.0),
		FVector(210.0, 1495.0, 120.0),
		FVector(220.0, 1495.0, 175.0),
		FVector(225.0, 1495.0, 195.0),
		FVector(150.0, 1495.0, 225.0),
		FVector(115.0, 1495.0, 240.0),
		FVector(65.0, 1495.0, 240.0),
		FVector(15.0, 1495.0, 240.0),
		FVector(-35.0, 1495.0, 240.0),
		FVector(-90.0, 1495.0, 240.0),
		FVector(-140.0, 1495.0, 240.0),
		FVector(-185.0, 1495.0, 205.0),
		FVector(-230.0, 1495.0, 185.0),
		FVector(-210.0, 1495.0, 120.0),
		FVector(-190.0, 1495.0, 55.0),
		FVector(-190.0, 1495.0, 55.0),
		FVector(-130.0, 1495.0, 55.0),
		FVector(-55.0, 1495.0, 55.0),
		FVector(5.0, 1495.0, 55.0),
		FVector(80.0, 1495.0, 55.0),
		FVector(140.0, 1495.0, 55.0),
		FVector(185.0, 1495.0, 55.0),
		FVector(185.0, 1495.0, 100.0),
		FVector(185.0, 1495.0, 170.0),
		FVector(185.0, 1495.0, 200.0),
		FVector(110.0, 1495.0, 200.0),
		FVector(45.0, 1495.0, 200.0),
		FVector(-30.0, 1495.0, 200.0),
		FVector(-95.0, 1495.0, 200.0),
		FVector(-145.0, 1495.0, 200.0),
		FVector(-190.0, 1495.0, 200.0),
		FVector(-190.0, 1495.0, 155.0),
		FVector(-130.0, 1495.0, 155.0),
		FVector(-70.0, 1495.0, 155.0),
		FVector(-15.0, 1495.0, 155.0),
		FVector(55.0, 1495.0, 155.0),
		FVector(120.0, 1495.0, 155.0),
		FVector(170.0, 1495.0, 155.0),
		FVector(170.0, 1495.0, 90.0),
		FVector(95.0, 1495.0, 90.0),
		FVector(30.0, 1495.0, 90.0),
		FVector(-25.0, 1495.0, 90.0),
		FVector(-80.0, 1495.0, 90.0),
		FVector(-130.0, 1495.0, 90.0),
		FVector(-185.0, 1495.0, 90.0),
	};

	bIsEnabled = false;
	GoalieDifficulty = -1;
	MostSavesOnEasy = -1;
	MostSavesOnMedium = -1;
	MostSavesOnHard = -1;
	MostSavesOnZen = -1;

	// TODO(ULuauBehavior +0x360 FString, not declared yet) = TEXT("goalieTraining");  (Luau component type name)
	// TODO(ida 0x1454993e0): register the Luau property defaults "default__goalieTrainingEnabled", "..Difficulty",
	//   "..MostSavesOn{Easy,Medium,Hard,Zen}", "..HighScorePlayer{Easy,Medium,Hard,Zen}" in ULuauBehavior's property map (+0x370).
}

namespace
{
	AModuleSlot* FindOwningSlot(const UActorComponent* Component)
	{
		AActor* Owner = Component->GetOwner();
		if (Owner != nullptr && Owner->GetAttachParentActor() != nullptr)
		{
			return Cast<AModuleSlot>(Owner->GetAttachParentActor());
		}
		return nullptr;
	}

	// Last verified ticket holder of the slot, if it is an AVRPawn.
	AVRPawn* GetLastVerifiedPawn(AModuleSlot* Slot)
	{
		ATicketManager* TicketManager = Slot->TicketManager;
		if (TicketManager != nullptr && TicketManager->VerifiedTicketHolders.Num() != 0)
		{
			const TScriptInterface<ITicketHolder>& Holder = TicketManager->VerifiedTicketHolders.Last();
			if (Holder.GetObject() != nullptr && Holder.GetInterface() != nullptr)
			{
				return Cast<AVRPawn>(Holder.GetInterface()->_getUObject());
			}
		}
		return nullptr;
	}
}

// native thunk 0x145322940 (inlined)
void UGoalieTrainingComponent::EndBecausePlayerLeft()
{
	BlueprintEndBecausePlayerLeft.Broadcast();
}

// native thunk 0x145322b20, impl 0x1454afcf0
AVRPawn* UGoalieTrainingComponent::GetRelevantPawn()
{
	if (Slot == nullptr)
	{
		AActor* Owner = GetOwner();
		if (Owner != nullptr && Owner->GetAttachParentActor() != nullptr)
		{
			Slot = FindOwningSlot(this);
		}
	}
	if (Slot == nullptr || Slot->TicketManager == nullptr)
	{
		return nullptr;
	}
	if (AVRPawn* VerifiedPawn = GetLastVerifiedPawn(Slot))
	{
		return VerifiedPawn;
	}
	return Player;
}

// native thunk 0x145322b50, impl 0x1454b0280
void UGoalieTrainingComponent::GetSlot()
{
	AActor* Owner = GetOwner();
	if (Owner != nullptr && Owner->GetAttachParentActor() != nullptr)
	{
		Slot = FindOwningSlot(this);
	}
}

// native thunk 0x145322ba0, impl 0x1454b58c0
void UGoalieTrainingComponent::LuaDisable()
{
	// TODO(ida 0x14463FE20 / 0x1446443B0): Luau property bag (+0x288): FName("goalieTrainingEnabled") = false
}

// native thunk 0x145322bc0, impl 0x1454b5a00
void UGoalieTrainingComponent::LuaEnable()
{
	// TODO(ida 0x14463FE20 / 0x1446443B0): Luau property bag (+0x288): FName("goalieTrainingEnabled") = true
}

// native thunk 0x1453232b0, impl 0x1454bc3a0
void UGoalieTrainingComponent::PlayerHasJoined()
{
	if (Slot == nullptr)
	{
		AActor* Owner = GetOwner();
		if (Owner != nullptr && Owner->GetAttachParentActor() != nullptr)
		{
			Slot = FindOwningSlot(this);
		}
	}
	if (Slot == nullptr || Slot->TicketManager == nullptr)
	{
		Player = nullptr;
		return;
	}
	if (AVRPawn* VerifiedPawn = GetLastVerifiedPawn(Slot))
	{
		Player = VerifiedPawn;
	}
	// else: Player keeps its current value
}

// native thunk 0x1453234c0, impl 0x1454c0a30
ADiscEntity* UGoalieTrainingComponent::RequestTrainingBallAtLocation(const FVector& Location, const FVector& Rotation)
{
	AAxGameState* GameState = Cast<AAxGameState>(GetWorld()->GetGameState()); // 0x1453ea630
	AObjectPoolingManager* PoolingManager = GameState->ObjectPoolingManager;        // 0x141c12470 (no null check on the game state)
	if (PoolingManager == nullptr)
	{
		return nullptr;
	}

	USceneComponent* SlotRoot = ModuleSlot->GetRootComponent();
	const FTransform& SlotTransform = SlotRoot != nullptr ? SlotRoot->GetComponentTransform() : FTransform::Identity;
	const FRotator WorldRotation = (SlotTransform.GetRotation() * Rotation.Rotation().Quaternion()).Rotator();
	const FVector WorldLocation = SlotTransform.TransformPosition(Location);

	ADiscEntity* Ball = PoolingManager->RequestTrainingBallAtLocation(WorldLocation, WorldRotation);
	if (Ball == nullptr)
	{
		return nullptr;
	}
	Ball->ModuleSlot = ModuleSlot;
	return Ball;
}

// native thunk 0x145323940, impl 0x1454c46a0
void UGoalieTrainingComponent::SetDifficulty(int32 NewDifficulty)
{
	// TODO(ida 0x14463FE20 / 0x144643F30): Luau property bag (+0x288): FName("goalieTrainingDifficulty") = (float)NewDifficulty
	(void)NewDifficulty;
}

// native thunk 0x1453239d0, impl 0x1454c70a0
void UGoalieTrainingComponent::SetMostSavesOnDifficulty(int32 Difficulty, int32 NewMostSaves, const FString& PlayerName)
{
	const TCHAR* MostSavesKey = nullptr;
	const TCHAR* HighScorePlayerKey = nullptr;
	switch (Difficulty)
	{
	case 1: MostSavesKey = TEXT("goalieTrainingMostSavesOnEasy");   HighScorePlayerKey = TEXT("goalieTrainingHighScorePlayerEasy");   break;
	case 2: MostSavesKey = TEXT("goalieTrainingMostSavesOnMedium"); HighScorePlayerKey = TEXT("goalieTrainingHighScorePlayerMedium"); break;
	case 3: MostSavesKey = TEXT("goalieTrainingMostSavesOnHard");   HighScorePlayerKey = TEXT("goalieTrainingHighScorePlayerHard");   break;
	case 4: MostSavesKey = TEXT("goalieTrainingMostSavesOnZen");    HighScorePlayerKey = TEXT("goalieTrainingHighScorePlayerZen");    break;
	default:
		UE_LOG(LogTemp, Warning, TEXT("UGoalieTrainingComponent::SetMostSavesOnDifficulty --- invalid difficulty argument"));
		return;
	}
	// TODO(ida 0x14463FE20 / 0x144643F30 / 0x144644120): Luau property bag (+0x288):
	//   FName(MostSavesKey) = (float)NewMostSaves; FName(HighScorePlayerKey) = PlayerName.
	(void)MostSavesKey; (void)HighScorePlayerKey; (void)NewMostSaves; (void)PlayerName;
}

// native thunk 0x145323d90 (inlined)
void UGoalieTrainingComponent::SpawnNextBallOnServer()
{
	SpawnNextBall.Broadcast();
}
