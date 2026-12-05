// @reconstructed
// NOTE: Done: all 10 native UFUNCTIONs. GetRelevantPawn 0x1454afe00, GetSlot 0x1454b02f0, PlayerHasJoined 0x1454bc4d0,
// NOTE: RequestTrainingBallAtLocation 0x1454c0a30, SetMostGoalsOnDifficulty 0x1454c6df0 (log message/branches),
// NOTE: EndBecausePlayerLeft 0x1454a9b90 (= BlueprintEndBecausePlayerLeft.Broadcast()), SpawnNextBallOnServer (inline SpawnNextBall.Broadcast()).
// NOTE: Left: Luau network-table writes (0x14463fe20 field lookup on the behavior's network table at +0x288, then 0x1446443b0 bool /
// NOTE: 0x144643f30 number / 0x144644120 string setters). These aren't declared in SandboxEngine, so they're TODOs with the exact field names.
// NOTE: Findings: 0x1435045b0 = AActor::GetAttachParentActor; 0x1410a23a0 = FVector::Rotation; 0x141c12470 = AAxGameState ObjectPoolingManager getter.
// NOTE: Original source: A2/Private/Training/ShootingTrainingComponent.cpp.
#include "UShootingTrainingComponent.h"
#include "ADiscEntity.h"
#include "AObjectPoolingManager.h"
#include "AAxGameState.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "UTicketHolder.h"
#include "AVRPawn.h"
#include "Engine/World.h"

// native thunk 0x14533d970
// impl 0x1454a9b90
void UShootingTrainingComponent::EndBecausePlayerLeft()
{
	BlueprintEndBecausePlayerLeft.Broadcast();
}

// native thunk 0x14533db40
// impl 0x1454afe00
AVRPawn* UShootingTrainingComponent::GetRelevantPawn()
{
	if (!Slot)
	{
		GetSlot();
	}
	if (!Slot || !Slot->TicketManager)
	{
		return nullptr;
	}
	const TArray<TScriptInterface<ITicketHolder>>& Holders = Slot->TicketManager->VerifiedTicketHolders;
	if (Holders.Num() != 0)
	{
		const TScriptInterface<ITicketHolder>& LastHolder = Holders.Last();
		if (LastHolder.GetObject() && LastHolder.GetInterface())
		{
			if (AVRPawn* Pawn = Cast<AVRPawn>(LastHolder.GetInterface()->_getUObject()))
			{
				return Pawn;
			}
		}
	}
	return Player;
}

// native thunk 0x14533db90
// impl 0x1454b02f0
void UShootingTrainingComponent::GetSlot()
{
	AActor* Owner = GetOwner();
	if (Owner && Owner->GetAttachParentActor())
	{
		Slot = Cast<AModuleSlot>(Owner->GetAttachParentActor());
	}
}

// native thunk 0x14533e300
// impl 0x1454b5960
void UShootingTrainingComponent::LuaDisable()
{
	// TODO(ida 0x1454b5960): network table field "shootingTrainingEnabled" = false (0x14463fe20 / 0x1446443b0).
}

// native thunk 0x14533e320
// impl 0x1454b5aa0
void UShootingTrainingComponent::LuaEnable()
{
	// TODO(ida 0x1454b5aa0): network table field "shootingTrainingEnabled" = true (0x14463fe20 / 0x1446443b0).
}

// native thunk 0x14533e340
// impl 0x1454bc4d0
void UShootingTrainingComponent::PlayerHasJoined()
{
	if (!Slot)
	{
		GetSlot();
	}
	if (!Slot || !Slot->TicketManager)
	{
		Player = nullptr;
		return;
	}
	const TArray<TScriptInterface<ITicketHolder>>& Holders = Slot->TicketManager->VerifiedTicketHolders;
	if (Holders.Num() != 0)
	{
		const TScriptInterface<ITicketHolder>& LastHolder = Holders.Last();
		if (LastHolder.GetObject() && LastHolder.GetInterface())
		{
			if (AVRPawn* Pawn = Cast<AVRPawn>(LastHolder.GetInterface()->_getUObject()))
			{
				Player = Pawn;
				return;
			}
		}
	}
	// Shipping keeps the current Player otherwise.
}

// native thunk 0x1453234c0
// impl 0x1454c0a30
ADiscEntity* UShootingTrainingComponent::RequestTrainingBallAtLocation(const FVector& Location, const FVector& Rotation)
{
	AAxGameState* GameState = GetWorld() ? Cast<AAxGameState>(GetWorld()->GetGameState()) : nullptr;
	AObjectPoolingManager* PoolingManager = GameState ? GameState->ObjectPoolingManager.Get() : nullptr;
	if (!PoolingManager)
	{
		return nullptr;
	}
	USceneComponent* SlotRoot = ModuleSlot->GetRootComponent();
	const FTransform SlotTransform = SlotRoot ? SlotRoot->GetComponentTransform() : FTransform::Identity;
	const FRotator WorldRotation = (SlotTransform.GetRotation() * Rotation.Rotation().Quaternion()).Rotator();
	const FVector WorldLocation = SlotTransform.TransformPosition(Location);
	ADiscEntity* Ball = PoolingManager->RequestTrainingBallAtLocation(WorldLocation, WorldRotation);
	if (!Ball)
	{
		return nullptr;
	}
	Ball->ModuleSlot = ModuleSlot;
	return Ball;
}

// native thunk 0x14533efe0
// impl 0x1454c4760
void UShootingTrainingComponent::SetDifficulty(int32 NewDifficulty)
{
	// TODO(ida 0x1454c4760): network table field "shootingTrainingDifficulty" = (float)NewDifficulty (0x14463fe20 / 0x144643f30).
}

// native thunk 0x14533fb10
// impl 0x1454c6df0
void UShootingTrainingComponent::SetMostGoalsOnDifficulty(int32 Difficulty, int32 NewMostGoals, const FString& PlayerName)
{
	const TCHAR* MostGoalsField = nullptr;
	const TCHAR* HighScorePlayerField = nullptr;
	switch (Difficulty)
	{
	case 1:
		MostGoalsField = TEXT("shootingTrainingMostGoalsOnEasy");
		HighScorePlayerField = TEXT("shootingTrainingHighScorePlayerEasy");
		break;
	case 2:
		MostGoalsField = TEXT("shootingTrainingMostGoalsOnMedium");
		HighScorePlayerField = TEXT("shootingTrainingHighScorePlayerMedium");
		break;
	case 3:
		MostGoalsField = TEXT("shootingTrainingMostGoalsOnHard");
		HighScorePlayerField = TEXT("shootingTrainingHighScorePlayerHard");
		break;
	case 4:
		MostGoalsField = TEXT("shootingTrainingMostGoalsOnZen");
		HighScorePlayerField = TEXT("shootingTrainingHighScorePlayerZen");
		break;
	default:
		UE_LOG(LogTemp, Warning, TEXT("UShootingTrainingComponent::SetMostGoalsOnDifficulty --- invalid difficulty argument"));
		return;
	}
	// TODO(ida 0x1454c6df0): network table writes: field MostGoalsField = (float)NewMostGoals (0x144643f30),
	// then field HighScorePlayerField = PlayerName (0x144644120).
	(void)MostGoalsField;
	(void)HighScorePlayerField;
}

// native thunk 0x14533ff20 (body inlined in the thunk)
void UShootingTrainingComponent::SpawnNextBallOnServer()
{
	SpawnNextBall.Broadcast();
}
