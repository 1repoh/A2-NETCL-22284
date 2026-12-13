// @reconstructed
// NOTE: done: ctor 0x145360cb0 (default ctor, bCanEverTick), BeginPlay 0x145364210, TickComponent (slot 121, jmp to parent),
// NOTE:   OnThrown (thunk 0x145304290, impl 0x145374d60).
// NOTE: BeginPlay's net check is 0x14371dc70 (owner InternalGetNetMode) == NM_Client.
// NOTE: shipping writes grabbableComponent only after binding OnThrown on the found component.
#include "UA2ThrowSync.h"
#include "AVRPawn.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"

// ctor 0x145360cb0
UA2ThrowSync::UA2ThrowSync()
{
	PrimaryComponentTick.bCanEverTick = true;
}

// slot 118, 0x145364210
void UA2ThrowSync::BeginPlay()
{
	Super::BeginPlay();

	if (IsNetMode(NM_Client))
	{
		if (UGrabbableComponent* Found = GetOwner()->FindComponentByClass<UGrabbableComponent>())
		{
			Found->OnThrown.AddDynamic(this, &UA2ThrowSync::OnThrown);
			grabbableComponent = Found;
		}
	}
}

// slot 121, 0x142f44ce0 (tail-jumps to UActorComponent::TickComponent)
void UA2ThrowSync::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// native thunk 0x145304290, impl 0x145374d60
void UA2ThrowSync::OnThrown(UGrabComponent* grabComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity)
{
	if (grabComponent)
	{
		if (AVRPawn* Pawn = Cast<AVRPawn>(grabComponent->GetOwner()))
		{
			Pawn->ServerBroadcastThrown(grabbableComponent, throwVelocity, throwAngularVelocity, grabComponent->isLeftHand);
		}
	}
}
