// @reconstructed
// NOTE: Done: ctor 0x1453d8db0, GetLifetimeReplicatedProps 0x1453eac50, TickComponent 0x1454017a0, Server_Stun_Implementation
// NOTE:   (slot 190, 0x1453f4ae0), Server_Activate_Implementation (slot 191, 0x1453f4ab0). BeginPlay is the shared Super thunk.
// NOTE: Left: the writers of the non-reflected OwnerStunnable (+0x258) and ActiveTimeRemaining (+0x260) were not found (TODO).
#include "UStunnerComponent.h"
#include "UStunnableComponent.h"
#include "Net/UnrealNetwork.h"

UStunnerComponent::UStunnerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	isLeftHand = true;
	stunRadius = 25.f;
	stunnerActive = false;
	SetIsReplicatedByDefault(true);
	ActiveTimeRemaining = -1.f;
}

// slot 62, 0x1453eac50
void UStunnerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UStunnerComponent, stunnerActive);
}

// slot 121, 0x1454017a0
void UStunnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (ActiveTimeRemaining > 0.f)
	{
		ActiveTimeRemaining -= DeltaTime;
		if (ActiveTimeRemaining <= 0.f)
		{
			stunnerActive = false;
			Server_Activate(false);
		}
	}
}

// native thunk 0x145342de0, slot 191 0x1453f4ab0
void UStunnerComponent::Server_Activate_Implementation(bool shouldActivate)
{
	stunnerActive = shouldActivate;
}

// native thunk 0x1452df1c0, slot 190 0x1453f4ae0
void UStunnerComponent::Server_Stun_Implementation(AActor* actor)
{
	UStunnableComponent* Target = actor->FindComponentByClass<UStunnableComponent>();
	if (Target == nullptr)
	{
		return;
	}
	// A blocking target turns the stun back on this stunner's own stunnable.
	UStunnableComponent* Victim = Target->isBlocking ? OwnerStunnable : Target;
	if (-Victim->timeGracePeriod >= Victim->StunTimer)
	{
		Victim->isStunned = true;
		Victim->StunTimer = Victim->timeStayStunned;
	}
}
