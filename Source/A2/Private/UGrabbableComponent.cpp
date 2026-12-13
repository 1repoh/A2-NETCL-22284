// @reconstructed
// NOTE: done: ctor (0x145499c40), GetLifetimeReplicatedProps (push-based, 0x1454af000), BeginPlay (0x1454a2340),
// NOTE: EndPlay (0x1454aa2c0; shipping does NOT call Super::EndPlay), all 7 UFUNCTIONs.
// NOTE: The four conveyor/climb queries forward to TFunction members at +0x2E0/+0x320/+0x360/+0x3A0 (64 bytes each).
// NOTE: Ctor bit sets: +0x42 bit1 = PrimaryComponentTick.bCanEverTick=false; +0x191 |= 0x60 = bUseAttachParentBound and
// NOTE: bComputeFastLocalBounds. Unknown float at +0x3E0 defaults to -1.
#include "UGrabbableComponent.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "UGrabComponent.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"

// ctor 0x145499c40 (FObjectInitializer::Get -> default ctor)
UGrabbableComponent::UGrabbableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bUseAttachParentBound = true;
	bComputeFastLocalBounds = true;
	ClimbableMaxPushOffSpeed = 300.f;
	bAllowOverrideGrab = false;
	bGrabbedByLeftHand = false;
	bGrabbedByPlayer = 0;
	bIsMineLocally = false;
	Grabber = nullptr;
	GrabBubbleRadius = 32.f;
	InterpSpeed = 20.f;
	MaxOverrideLocalOwnerPingSeconds = 0.5f;
	UnknownFloat3E0 = -1.f;
	SetIsReplicatedByDefault(true);
}

// slot 62, 0x1454af000
void UGrabbableComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UGrabbableComponent, bIsFrozen, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UGrabbableComponent, bDisableGrabbing, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UGrabbableComponent, bAllowPaddling, Params);
}

// slot 118, 0x1454a2340
void UGrabbableComponent::BeginPlay()
{
	Super::BeginPlay();
	if (bIsClimbable)
	{
		SetIsReplicated(false);
	}
}

// slot 119, 0x1454aa2c0
void UGrabbableComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// NOTE: no Super::EndPlay call in shipping.
	if (Grabber)
	{
		Grabber->ReleaseGrabbed(false);
		OnReleased.Broadcast(Grabber);
	}
}

// native thunk 0x145326970, impl 0x1454acb30
FVector UGrabbableComponent::GetConveyorVelocity(const FVector& Pos, const FVector& PlayerVelocity) const
{
	if (ConveyorVelocityFunc)
	{
		return ConveyorVelocityFunc(Pos, PlayerVelocity);
	}
	return FVector::ZeroVector;
}

// native thunk 0x145326a80, impl 0x1454aebb0
bool UGrabbableComponent::GetIsConveyorGrindRail() const
{
	if (!IsConveyorGrindRailFunc)
	{
		return false;
	}
	return IsConveyorGrindRailFunc();
}

// native thunk 0x145326ab0, impl 0x1454aec00
bool UGrabbableComponent::GetIsGrabConveyor() const
{
	if (!IsGrabConveyorFunc)
	{
		return false;
	}
	return IsGrabConveyorFunc();
}

// native thunk 0x145327160, impl 0x1454ba150
void UGrabbableComponent::OnRep_DisableGrabbing()
{
	if (bDisableGrabbing)
	{
		if (UGrabComponent* GrabComp = Grabber)
		{
			GrabComp->ReleaseGrabbed(true);
			if (GrabComp->Pawn->vrController)
			{
				GrabComp->Pawn->vrController->PlayHapticEffect(GrabComp->hapticForceRelease, GrabComp->isLeftHand ? EControllerHand::Left : EControllerHand::Right, 1.f, false);
				GrabComp->Pawn->GripBroken(GrabComp->isLeftHand);
			}
		}
	}
}

// native thunk 0x145327a30, impl 0x1454c2780
void UGrabbableComponent::SetAllowPaddling(bool bAllow)
{
	bAllowPaddling = bAllow;
	MARK_PROPERTY_DIRTY_FROM_NAME(UGrabbableComponent, bAllowPaddling, this);
}

// native thunk 0x145327e30, impl 0x1454c4e60
void UGrabbableComponent::SetGrabbingDisabled(bool bDisabled)
{
	if (bDisabled)
	{
		if (UGrabComponent* GrabComp = Grabber)
		{
			GrabComp->ReleaseGrabbed(true);
			if (AVRPlayerController* PC = GrabComp->Pawn->vrController)
			{
				PC->PlayHapticEffect(GrabComp->hapticForceRelease, GrabComp->isLeftHand ? EControllerHand::Left : EControllerHand::Right, 1.f, false);
				GrabComp->Pawn->GripBroken(GrabComp->isLeftHand);
			}
		}
	}
	bDisableGrabbing = bDisabled;
	MARK_PROPERTY_DIRTY_FROM_NAME(UGrabbableComponent, bDisableGrabbing, this);
}

// native thunk 0x145327f50, impl 0x1454c9f80
bool UGrabbableComponent::ShouldEndClimb(const FVector& Pos) const
{
	if (!ShouldEndClimbFunc)
	{
		return false;
	}
	return ShouldEndClimbFunc(Pos);
}
