// @reconstructed
// NOTE: Done: ctor (0x145496200), BeginPlay (slot 114, 0x1454a0ab0), Tick (slot 158, 0x1454cc880), OnOverlapBegin/End.
// NOTE: Done (bin1c): UpdateOverlappingPawns (0x14549ee40); mc #37 added the AVRPawn bSlidingAllowed/bEnableThrusters writes and
// NOTE:   fixed the loop exits: shipping returns after the call on the two InvertGravity paths past TransitionZone, not elsewhere.
// NOTE:   Zones use Ratio = clamp(dist / scaled radius); DisableReorientation and Cancel*Axis are not read there.
// NOTE: Findings: OverlappingPawns (+0x2C8) is a non-reflected TArray<AVRPawn*>; the end-overlap removes this actor's
// NOTE:   gravity modifier, keyed by GetName(), from the pawn's UA2GravityComponent.
#include "AGravitySphereActor.h"
#include "AVRPawn.h"
#include "UA2GravityComponent.h"
#include "Components/SphereComponent.h"

// shipping 0x145496200
AGravitySphereActor::AGravitySphereActor()
{
	ArenaZone = 0.2f;
	TransitionZone = 0.3f;
	ThrusterZone = 0.35f;
	CancelYAxis = true;
	CollisionProfileName = FName(TEXT("OverlapAllDynamic"));
	gravity = 850.0f;
	PrimaryActorTick.bCanEverTick = true;
	bAsyncPhysicsTickEnabled = false;

	sphereTrigger = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere Trigger"));

	OnActorBeginOverlap.AddDynamic(this, &AGravitySphereActor::OnOverlapBegin);
	OnActorEndOverlap.AddDynamic(this, &AGravitySphereActor::OnOverlapEnd);
	SetTickGroup(TG_PostPhysics);
}

// slot 114, shipping 0x1454a0ab0
void AGravitySphereActor::BeginPlay()
{
	Super::BeginPlay();
	sphereTrigger->SetCollisionProfileName(CollisionProfileName, true);
}

// slot 158, shipping 0x1454cc880
void AGravitySphereActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateOverlappingPawns();
}

// shipping 0x14549ee40
void AGravitySphereActor::UpdateOverlappingPawns()
{
	const FVector SphereCenter = sphereTrigger->GetComponentLocation();
	const float InvRadius = 1.f / sphereTrigger->GetScaledSphereRadius();
	for (AVRPawn* Pawn : OverlappingPawns)
	{
		const FVector Delta = Pawn->GetActorLocation() - SphereCenter;
		const float Distance = Delta.Size();
		const FVector Direction = Delta.GetSafeNormal();
		const float Ratio = FMath::Clamp(InvRadius * Distance, 0.f, 1.f);
		const float Strength = Ratio * gravity;

		FA2Gravity Gravity;
		Gravity.GravityDir = Direction;
		Gravity.GravityScale = 0.f;
		Gravity.bInitialized = false;
		Gravity.bIsAdditive = false;
		// AVRPawn bSlidingAllowed (+0x1C88) / bEnableThrusters (+0x1C89): shipping only stores when the value changes
		// (`cmp byte [pawn+0x1C88],..; jne; mov byte [..], v`), kept as compare-then-store.
		if (Ratio <= ArenaZone)
		{
			if (!Pawn->bSlidingAllowed) { Pawn->bSlidingAllowed = true; }
			if (!Pawn->bEnableThrusters) { Pawn->bEnableThrusters = true; }
			Gravity.bAffectsOrientation = false;
			Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
			continue;
		}
		Gravity.bAffectsOrientation = true;
		const bool bSlidingAllowed = !DisableSlidingOutsideArenaZones;
		if (Ratio <= TransitionZone)
		{
			if (Pawn->bSlidingAllowed != bSlidingAllowed) { Pawn->bSlidingAllowed = bSlidingAllowed; }
			if (!Pawn->bEnableThrusters) { Pawn->bEnableThrusters = true; }
			Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
			continue;
		}
		if (Ratio <= ThrusterZone)
		{
			if (InvertGravity)
			{
				// 0x14549f3b0: this path leaves the loop after the call (falls through to the epilogue at 0x14549f519)
				if (Pawn->bSlidingAllowed != bSlidingAllowed) { Pawn->bSlidingAllowed = bSlidingAllowed; }
				if (Pawn->bEnableThrusters != AllowThrustersInGravZones) { Pawn->bEnableThrusters = AllowThrustersInGravZones; }
				Gravity.GravityScale = Strength;
				Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
				return;
			}
			// 0x14549f1f2
			if (Pawn->bSlidingAllowed != bSlidingAllowed) { Pawn->bSlidingAllowed = bSlidingAllowed; }
			if (!Pawn->bEnableThrusters) { Pawn->bEnableThrusters = true; }
			Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
			continue;
		}
		if (InvertGravity)
		{
			// 0x14549f461: this path also leaves the loop after the call
			if (Pawn->bSlidingAllowed != bSlidingAllowed) { Pawn->bSlidingAllowed = bSlidingAllowed; }
			if (!Pawn->bEnableThrusters) { Pawn->bEnableThrusters = true; }
			Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
			return;
		}
		// 0x14549f2c4: loops back (0x14549f394)
		if (Pawn->bSlidingAllowed != bSlidingAllowed) { Pawn->bSlidingAllowed = bSlidingAllowed; }
		if (Pawn->bEnableThrusters != AllowThrustersInGravZones) { Pawn->bEnableThrusters = AllowThrustersInGravZones; }
		Gravity.GravityScale = Strength;
		Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
	}
}

// native thunk 0x145326ed0
void AGravitySphereActor::OnOverlapBegin(AActor* overlappedActor, AActor* otherActor)
{
	if (AVRPawn* Pawn = Cast<AVRPawn>(otherActor))
	{
		OverlappingPawns.AddUnique(Pawn);
	}
}

// native thunk 0x145326fa0
void AGravitySphereActor::OnOverlapEnd(AActor* overlappedActor, AActor* otherActor)
{
	if (AVRPawn* Pawn = Cast<AVRPawn>(otherActor))
	{
		OverlappingPawns.Remove(Pawn);
		Pawn->GravityComponent->RemoveGravityModifier(GetName());
	}
}
