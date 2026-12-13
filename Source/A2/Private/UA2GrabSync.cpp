// @reconstructed
// NOTE: done: ctor (0x14535fc50), BeginPlay (0x145363b80), OnGrab (0x1453744e0), OnRelease (0x145374a90). Tick slot = default.
// NOTE: sub_14371DC70 = GetOwnerRole(); sub_145361B00 = FMulticastScriptDelegate AddUnique (AddUniqueDynamic).
#include "UA2GrabSync.h"
#include "AVRPawn.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"

UA2GrabSync::UA2GrabSync()
{
	PrimaryComponentTick.bCanEverTick = false;
	bSyncRelease = false;
}

void UA2GrabSync::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwnerRole() == ROLE_Authority)
	{
		if (UGrabbableComponent* Grabbable = GetOwner()->FindComponentByClass<UGrabbableComponent>())
		{
			Grabbable->OnGrabbed.AddUniqueDynamic(this, &UA2GrabSync::OnGrab);
			if (bSyncRelease)
			{
				Grabbable->OnReleased.AddUniqueDynamic(this, &UA2GrabSync::OnRelease);
			}
			grabbableComponent = Grabbable;
		}
	}
}

// native thunk 0x1452e3ea0
void UA2GrabSync::OnGrab(UGrabComponent* grabComponent)
{
	if (grabComponent)
	{
		if (AVRPawn* Pawn = Cast<AVRPawn>(grabComponent->GetOwner()))
		{
			Pawn->ServerBroadcastGrabbed(grabbableComponent, grabComponent->isLeftHand);
		}
	}
}

// native thunk 0x1452e42f0
void UA2GrabSync::OnRelease(UGrabComponent* grabComponent)
{
	if (grabComponent)
	{
		if (AVRPawn* Pawn = Cast<AVRPawn>(grabComponent->GetOwner()))
		{
			Pawn->ServerBroadcastReleased(grabbableComponent, grabComponent->isLeftHand);
		}
	}
}
