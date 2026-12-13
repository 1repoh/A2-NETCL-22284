// @reconstructed
// NOTE: Done: all 6 UFUNCTIONs (BallInCup 0x1453dc340, OnGoalBeginOverlap 0x1453f0410, SetCupVisibility 0x1453f4d50,
// NOTE:   SetEnableArrowIndicator 0x1453f4d60, SetEnableHUDIndicator 0x1453f4d70, SetOutlineVisibility 0x1453f5670).
// NOTE: BallInCup sends SendEvent<int32, ADiscEntity*> (0x1453d3d80); slot 197 0x1453f6180 listens and fires OnBallInCup_Multicast,
// NOTE:   slot 200 0x145398290 drops the listeners.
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
		if (NetEventsManager != nullptr)
		{
			NetEventsManager->SendEvent(EventName, Score, Entity); // SendEvent<int32, ADiscEntity*> 0x1453d3d80
		}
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

// slot 197, 0x1453f6180
void UGolfCupComponent::LuauSlot197_BindServerData()
{
	Super::LuauSlot197_BindServerData(); // 0x1446fa440
	if (UNetEventsManager* NetEventsManager = GetWorld() != nullptr ? GetWorld()->GetSubsystem<UNetEventsManager>() : nullptr) // 0x146712e20
	{
		// AddListener<int32, ADiscEntity*> 0x1453d2cd0 on "<prefab NetworkGUId (+0x438 -> +0x248)>_GolfCupComponent_BallInCup"
		NetEventsManager->AddListener<int32, ADiscEntity*>(this, &UGolfCupComponent::HandleBallInCupMulticast,
			ObjectPrefabComponent->NetworkGUId + FString(TEXT("_GolfCupComponent_BallInCup")));
	}
}

// slot 200, 0x145398290
void UGolfCupComponent::LuauSlot200_UnbindNetVars()
{
	if (UNetEventsManager* NetEventsManager = GetWorld() != nullptr ? GetWorld()->GetSubsystem<UNetEventsManager>() : nullptr)
	{
		NetEventsManager->RemoveObjectListeners(this); // 0x1446dc440
	}
	Super::LuauSlot200_UnbindNetVars();
}

// 0x1453dc430: every machine fires the multicast delegate (+0x460)
void UGolfCupComponent::HandleBallInCupMulticast(int32 Score, ADiscEntity* Entity)
{
	OnBallInCup_Multicast.Broadcast(this, Score, Entity); // 0x145326240
}

// ctor 0x1453d80e0 (shipping; ULuauBehavior() 0x1446c0250 first)
UGolfCupComponent::UGolfCupComponent()
{
	ComponentName = FString("golfCup"); // +0x360
}
