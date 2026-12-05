// @reconstructed
// NOTE: Done: ctor 0x1453d8c70, GetLifetimeReplicatedProps 0x1453eab80, BeginPlay 0x1453e13f0, TickComponent 0x145401740,
// NOTE:   OnRep_IsBlocking (inline in thunk), OnRep_IsStunned 0x1453f0fb0, Server_SetBlocking_Implementation (slot 149, 0x1453f4ac0).
// NOTE: Non-reflected StunTimer (+0xDC) declared; UStunnerComponent::Server_Stun writes it.
#include "UStunnableComponent.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "Components/SphereComponent.h"
#include "Net/UnrealNetwork.h"

UStunnableComponent::UStunnableComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	stunnerDistanceForBlocking = 30.f;
	timeStayStunned = 2.f;
	timeGracePeriod = 3.f;
	isStunned = false;
	isBlocking = false;
	StunTimer = -100.f;
	SetIsReplicatedByDefault(true);

	collider = CreateDefaultSubobject<USphereComponent>(TEXT("StunnableCollider"));
	collider->ComponentTags.Add(TEXT("Stunnable"));
}

// slot 62, 0x1453eab80
void UStunnableComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UStunnableComponent, isStunned);
	DOREPLIFETIME(UStunnableComponent, isBlocking);
}

// slot 118, 0x1453e13f0
void UStunnableComponent::BeginPlay()
{
	Super::BeginPlay();
	if (GetOwner() && collider)
	{
		// rules constant 0x149543bb8 = {SnapToTarget x3, bWeldSimulatedBodies=false}
		collider->AttachToComponent(GetOwner()->GetRootComponent(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false));
	}
}

// slot 121, 0x145401740
void UStunnableComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		StunTimer -= DeltaTime;
		if (isStunned && StunTimer <= 0.f)
		{
			isStunned = false;
		}
	}
}

// native thunk 0x145342be0 (impl inlined)
void UStunnableComponent::OnRep_IsBlocking()
{
	if (isBlocking)
	{
		onStartedBlocking.Broadcast();
	}
}

// native thunk 0x145342c00, impl 0x1453f0fb0
void UStunnableComponent::OnRep_IsStunned()
{
	if (isStunned)
	{
		onStunnedDelegate.Broadcast();
		AVRPawn* Pawn = Cast<AVRPawn>(GetOwner());
		if (Pawn && Pawn->IsLocallyControlled())
		{
			Pawn->vrController->PlayHapticEffect(hapticStunned, EControllerHand::Left, 1.f, false);
			Pawn->vrController->PlayHapticEffect(hapticStunned, EControllerHand::Right, 1.f, false);
		}
	}
}

// native thunk 0x145342f00, slot 149 0x1453f4ac0
void UStunnableComponent::Server_SetBlocking_Implementation(bool shouldBlock)
{
	isBlocking = shouldBlock;
}
