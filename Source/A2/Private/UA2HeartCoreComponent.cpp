// @reconstructed
// NOTE: done: ReceiveGripAction (impl 0x1454bda80), ResetBall (thunk 0x1452e9470).
// NOTE: left: HandleCoreGrabbed (0x1454b76d0) and HandleCoreReleased (0x1454b74f0), which are grab/release state handlers,
// NOTE: plus ctor/virtuals (there's no virtuals file for this class). The int at +0x528 gates both UFUNCTIONs (<= 0).
// NOTE: bin2 #5: +0x528 renamed ExclusionVolumeCount; added Enter/LeaveExclusionVolume (0x1454b12a0 / 0x1454a6b60, complete) and
// NOTE:   SetExcluded (0x1454c6be0, partial: the +0x260 timer, +0x54A flag, renderer-scale restore and +0x1C30 toggle are TODO).
#include "UA2HeartCoreComponent.h"
#include "UBallSpawnerComponent.h"
#include "UGrabComponent.h"
#include "UA2SoundComponent.h"

// native thunk 0x1452e9270
void UA2HeartCoreComponent::ReceiveGripAction(AVRPawn* GripOwner, UGrabComponent* Grabber, bool ActionState)
{
	if (ExclusionVolumeCount <= 0 && Grabber)
	{
		const EControllerHand Hand = Grabber->isLeftHand ? EControllerHand::Left : EControllerHand::Right;
		if (InInner.FindChecked(Hand))
		{
			if (ActionState)
			{
				ActiveGrabber = Grabber;
				HandleCoreGrabbed(Grabber);
			}
			else
			{
				HandleCoreReleased();
			}
		}
	}
}

// native thunk 0x1452e9470
void UA2HeartCoreComponent::ResetBall() const
{
	if (ExclusionVolumeCount <= 0 && HeartBallSpawner)
	{
		HeartBallSpawner->ResetHeartBall_Server();
	}
}

// shipping 0x1454b12a0
void UA2HeartCoreComponent::EnterExclusionVolume()
{
	if (++ExclusionVolumeCount == 1)
	{
		SetExcluded(true);
	}
}

// shipping 0x1454a6b60
void UA2HeartCoreComponent::LeaveExclusionVolume()
{
	if (ExclusionVolumeCount <= 0 || --ExclusionVolumeCount <= 0)
	{
		bExcluded = false;
	}
}

// shipping 0x1454c6be0
void UA2HeartCoreComponent::SetExcluded(bool bNewExcluded)
{
	bExcluded = bNewExcluded;
	if (bNewExcluded)
	{
		// TODO(ida 0x1454c6be0): GetWorld()->GetTimerManager().ClearTimer(<non-reflected FTimerHandle at +0x260>).
		SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback());
		// TODO(ida 0x1454c6be0): byte +0x54A = false; if (OwningPawn) 0x1437f0be0(OwningPawn->GetRenderer()->(+0x2E0 component),
		//   <FVector at +0x560>) (probably SetRelativeScale3D: restores the pulse scale; unconfirmed).
		SoundComponent->PostAkEvent(ResetAudioEvent, 0, FOnAkPostEventCallback());
		// TODO(ida 0x1454c6be0): if (OwningPawn && OwningPawn +0x1C30 component) 0x143d3a000(comp, false); then again with true.
	}
}

void UA2HeartCoreComponent::HandleCoreGrabbed(UGrabComponent* Grabber)
{
	// TODO(ida 0x1454b76d0)
}

void UA2HeartCoreComponent::HandleCoreReleased()
{
	// TODO(ida 0x1454b74f0)
}
