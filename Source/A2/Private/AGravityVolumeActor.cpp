// @reconstructed
// NOTE: done: ctor (0x145496450), BeginPlay (slot 114, 0x1454a0ae0), OnOverlapBegin (0x1454b83a0), OnOverlapEnd (0x1454b8b50).
// NOTE: The modifier key is GetNameSafe(GetOuter()) + GetNameSafe(this). Pawns use AVRPawn::GravityComponent directly; props go
// NOTE: through UPropMovementComponent::GetGravityComponent 0x1453ea790 (lazy cached lookup).
#include "AGravityVolumeActor.h"
#include "Components/BoxComponent.h"
#include "AVRPawn.h"
#include "UA2GravityComponent.h"
#include "UPropMovementComponent.h"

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
			if (UA2GravityComponent* GravityComp = PropMovement->GetGravityComponent() /* 0x1453ea790 */)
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
			if (UA2GravityComponent* GravityComp = PropMovement->GetGravityComponent() /* 0x1453ea790 */)
			{
				GravityComp->RemoveGravityModifier(*(GetNameSafe(GetOuter()) + GetNameSafe(this)));
			}
		}
	}
}
