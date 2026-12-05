// @reconstructed
// NOTE: done: ctor (0x145496450), BeginPlay (slot 114, 0x1454a0ae0), OnOverlapBegin (0x1454b83a0), OnOverlapEnd (0x1454b8b50).
// NOTE: The modifier key is GetNameSafe(GetOuter()) + GetNameSafe(this). Pawns use AVRPawn::GravityComponent directly; props go
// NOTE: through UPropMovementComponent's lazy gravity-component getter 0x1453ea790 (non-reflected, not declared in that
// NOTE: class's header; mirrored here by GetPropGravityComponent).
#include "AGravityVolumeActor.h"
#include "Components/BoxComponent.h"
#include "AVRPawn.h"
#include "UA2GravityComponent.h"
#include "UPropMovementComponent.h"

namespace
{
	// shipping 0x1453ea790 (UPropMovementComponent member): cached lookup of the owner's UA2GravityComponent.
	// TODO(theo): move onto UPropMovementComponent as a member (shipping 0x1453ea790) and drop this mirror.
	UA2GravityComponent* GetPropGravityComponent(UPropMovementComponent* PropMovement)
	{
		if (PropMovement->gravityComponent == nullptr)
		{
			UA2GravityComponent* Found = Cast<UA2GravityComponent>(PropMovement->GetOwner()->FindComponentByClass(UA2GravityComponent::StaticClass()));
			if (Found == nullptr)
			{
				return nullptr;
			}
			PropMovement->gravityComponent = Found;
		}
		return PropMovement->gravityComponent;
	}
}

// ctor 0x145496450
AGravityVolumeActor::AGravityVolumeActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsAdditive = true;
	boxTrigger = nullptr;
	CollisionProfileName = FName(TEXT("OverlapOnlyPawnAndProp"));
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	gravity = 0.f;

	boxTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Trigger"));
	boxTrigger->SetMobility(EComponentMobility::Static);
	boxTrigger->SetCollisionProfileName(CollisionProfileName, true);
	SetRootComponent(boxTrigger);

	OnActorBeginOverlap.AddDynamic(this, &AGravityVolumeActor::OnOverlapBegin);
	OnActorEndOverlap.AddDynamic(this, &AGravityVolumeActor::OnOverlapEnd);
}

// slot 114, 0x1454a0ae0
void AGravityVolumeActor::BeginPlay()
{
	Super::BeginPlay();
	if (boxTrigger->GetCollisionProfileName() != CollisionProfileName)
	{
		boxTrigger->SetCollisionProfileName(CollisionProfileName, true);
	}
}

// native thunk 0x14532c350, impl 0x1454b83a0
void AGravityVolumeActor::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor == this)
	{
		return;
	}

	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsValid(Pawn))
	{
		UA2GravityComponent* GravityComp = Pawn->GravityComponent;
		FA2Gravity Gravity;
		Gravity.GravityDir = GetActorUpVector();
		Gravity.GravityScale = gravity;
		Gravity.bAffectsOrientation = false;
		Gravity.bInitialized = false;
		Gravity.bIsAdditive = bIsAdditive;
		GravityComp->SetGravityModifier(*(GetNameSafe(GetOuter()) + GetName()), Gravity);
		return;
	}

	if (IsValid(OtherActor))
	{
		UPropMovementComponent* PropMovement = Cast<UPropMovementComponent>(OtherActor->FindComponentByClass(UPropMovementComponent::StaticClass()));
		if (PropMovement != nullptr)
		{
			if (UA2GravityComponent* GravityComp = GetPropGravityComponent(PropMovement))
			{
				FA2Gravity Gravity;
				Gravity.GravityDir = GetActorUpVector();
				Gravity.GravityScale = gravity;
				Gravity.bAffectsOrientation = false;
				Gravity.bInitialized = false;
				Gravity.bIsAdditive = bIsAdditive;
				GravityComp->SetGravityModifier(*(GetNameSafe(GetOuter()) + GetName()), Gravity);
			}
		}
	}
}

// native thunk 0x14532c8e0, impl 0x1454b8b50
void AGravityVolumeActor::OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor == this || OtherActor == nullptr)
	{
		return;
	}

	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsValid(Pawn))
	{
		Pawn->GravityComponent->RemoveGravityModifier(*(GetNameSafe(GetOuter()) + GetNameSafe(this)));
		return;
	}

	if (IsValid(OtherActor))
	{
		UPropMovementComponent* PropMovement = Cast<UPropMovementComponent>(OtherActor->FindComponentByClass(UPropMovementComponent::StaticClass()));
		if (PropMovement != nullptr)
		{
			if (UA2GravityComponent* GravityComp = GetPropGravityComponent(PropMovement))
			{
				GravityComp->RemoveGravityModifier(*(GetNameSafe(GetOuter()) + GetNameSafe(this)));
			}
		}
	}
}
