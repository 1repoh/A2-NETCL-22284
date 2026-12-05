// @reconstructed
// NOTE: Done: all 6 UFUNCTIONs (BallInCup 0x1453dc340, OnGoalBeginOverlap 0x1453f0410, SetCupVisibility 0x1453f4d50,
// NOTE:   SetEnableArrowIndicator 0x1453f4d60, SetEnableHUDIndicator 0x1453f4d70, SetOutlineVisibility 0x1453f5670).
// NOTE: Left: the UNetEventsManager send in BallInCup (0x1453d3d80: event name, int Score, ADiscEntity*) -> TODO(ida).
// NOTE:   ULuauBehavior game-virtual overrides (not declared by ULuauBehavior yet): slot 197 0x1453f6180, slot 200 0x145398290.
// NOTE: Findings: 0x1453ce560/0x1453ce720/0x1453ce8e0/0x1453ceaa0 = the sparse-delegate Broadcast bodies;
// NOTE:   0x145326240 = FGolfCupDelegate broadcast; 0x140fc2c10 = FString operator+.
#include "UGolfCupComponent.h"
#include "ADiscEntity.h"
#include "UPrefabComponent.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"

// native thunk 0x145326590, impl 0x1453dc340
void UGolfCupComponent::BallInCup(int32 Score, ADiscEntity* Entity)
{
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_Client)
	{
		UNetEventsManager* NetEventsManager = UWorld::GetSubsystem<UNetEventsManager>(GetWorld());
		const FString EventName = ObjectPrefabComponent->NetworkGUId + FString(TEXT("_GolfCupComponent_BallInCup"));
		// TODO(ida 0x1453d3d80): NetEventsManager sends EventName with (Score, Entity) to the clients (multicast counterpart
		//   OnBallInCup_Multicast). The send helper isn't declared on UNetEventsManager yet.
		(void)NetEventsManager;
		(void)EventName;
		OnBallInCup_Server.Broadcast(this, Score, Entity);
	}
}

// native thunk 0x145326c70, impl 0x1453f0410: shipping only evaluates Cast<ADiscEntity>(OtherActor) and discards it.
void UGolfCupComponent::OnGoalBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor)
	{
		Cast<ADiscEntity>(OtherActor);
	}
}

// native thunk 0x145327b50, impl 0x1453f4d50
void UGolfCupComponent::SetCupVisibility(bool Show)
{
	OnSetCupVisibility.Broadcast(Show);
}

// native thunk 0x145327c80, impl 0x1453f4d60
void UGolfCupComponent::SetEnableArrowIndicator(bool Enable)
{
	OnSetEnableArrowIndicator.Broadcast(Enable);
}

// native thunk 0x145327da0, impl 0x1453f4d70
void UGolfCupComponent::SetEnableHUDIndicator(bool Enable)
{
	OnSetEnableHUDIndicator.Broadcast(Enable);
}

// native thunk 0x145327ec0, impl 0x1453f5670
void UGolfCupComponent::SetOutlineVisibility(bool Show)
{
	OnSetOutlineVisibility.Broadcast(Show);
}
