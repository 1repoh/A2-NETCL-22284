// @reconstructed
// NOTE: Done: control flow of TriggerEventWithInt (0x1453ca2c0) and EventCompleteWithDiscArgument (0x14539ef70).
// NOTE: (mc helper #44) the event-name source is the prefab node's Idx (NetworkedObjectPrefab.h: GetPrefabNode(RootRef.Id)->GetData()
// NOTE:   0x1447236C0, data +0x10) + "_EventComponent_OnServer" / "_EventComponent_Multicast"; TriggerEventWithInt is real (SendEvent<int32>).
// NOTE: Left (TODO ida): the UNetEventsManager send 0x145384750 (net ref id), the non-Iris path 0x143BBB0F0 (NetDriver+400),
// NOTE:   GetLocalPosition (ObjectPrefabComponent-><sub-object +0x230>->vfunc +72), and the FLuaRef variants
// NOTE:   TriggerEventWithData / TriggerMulticastEventWithData (impl callees not in the decomp).
#include "UEventComponent.h"
#include "UNetEventsManager.h"
#include "NetworkedObjectPrefab.h"
#include "Engine/World.h"
#include "Engine/NetDriver.h"
#include "GameFramework/Actor.h"

// native thunk 0x14531e080, impl 0x14539ef70
void UEventComponent::EventCompleteWithDiscArgument(ADiscEntity* Disc)
{
	UWorld* World = GetWorld();
	UNetEventsManager* NetEventsManager = World->GetSubsystem<UNetEventsManager>();
	if (World->GetNetDriver() != nullptr && false /* TODO(ida 0x14539ef70): NetDriver byte +0x841 (Iris replication enabled) */)
	{
		// TODO(ida 0x141E7DFC0): NetRefHandle = ReplicationBridge->GetReplicatedRefHandle(Disc) (masked to 60 bits);
		// TODO(ida 0x145384750): NetEventsManager-><send>(<EventName> + "_EventComponent_Multicast", NetRefHandle);
		(void)NetEventsManager;
	}
	else if (World->GetNetDriver() != nullptr)
	{
		// TODO(ida 0x143BBB0F0): call on NetDriver+400 with Disc.
	}
}

// native thunk 0x14531e4f0 (inline)
FVector UEventComponent::GetLocalPosition()
{
	// TODO(ida 0x14531e4f0): returns ObjectPrefabComponent-><object at +0x230>->vfunc(+72) (an FVector).
	return FVector::ZeroVector;
}

// native thunk 0x14531fbf0
void UEventComponent::TriggerEventWithData(const FLuaRef& Ref)
{
	// TODO(ida 0x14531fbf0): impl callee not present in the decomp.
}

// native thunk 0x14531fd00, impl 0x1453ca2c0
void UEventComponent::TriggerEventWithInt(int32 IntegerArg)
{
	AActor* Owner = GetOwner();
	if (Owner != nullptr && Owner->GetLocalRole() == ROLE_Authority)
	{
		UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
		const FString EventSuffix = FString("_EventComponent_OnServer"); // FString_Ansi
		// <prefab Idx> (GetData 0x1447236c0, data +0x10) + suffix (operator+ 0x140fc2c10); SendEvent<int32> 0x145383720.
		NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + EventSuffix, IntegerArg);
	}
}

// native thunk 0x14531fd90
void UEventComponent::TriggerMulticastEventWithData(const FLuaRef& Ref)
{
	// TODO(ida 0x14531fd90): impl callee not present in the decomp.
}
