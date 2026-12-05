// @reconstructed
// NOTE: Both UFUNCTIONs done. ConnectToGrabbable spawns a UGrabbableReference proxy that forwards to this conveyor's
// NOTE:   GrabbableComponent and snaps it onto the given scene component.
// NOTE: ctor 0x1453d6d90 done 1:1 (mc #47): "Path" USplineComponent = root, SetMobility(Static) once (vslot 181);
// NOTE:   "GrabbableComponent" attached to RootComponent, bIsClimbable = true; MaxDrawDistance 2500, Speed 1, no tick.
// NOTE: overrides.json lists BeginPlay 0x1453dda90 and EndPlay 0x1453e82e0 for this class; not reconstructed here (outside the ctor sweep).
#include "AGrabConveyor.h"
#include "UGrabbableReference.h"
#include "UGrabbableComponent.h"
#include "Components/SplineComponent.h"

// shipping 0x1453d6d90 (ictor 0x145325950). Default ctor: AActor::AActor() 0x1434ee930 is called with `this` only.
AGrabConveyor::AGrabConveyor()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~0x02

	// member defaults, in store order
	MaxDrawDistance = 2500.0f;         // +0x298 = 0x451C4000
	bGrindRail = false;                // word +0x2CC = 0
	bAutomaticallyMergeMesh = false;

	SplineComponent = CreateDefaultSubobject<USplineComponent>("Path"); // FName(ANSI) 0x14113a1b0, CDSO 0x1412cb380 (required, not transient)
	SplineComponent->SetMobility(EComponentMobility::Static);          // vslot 181 (+0x5A8), edx = 0
	SetRootComponent(SplineComponent);                                  // 0x14351e670

	GrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>("GrabbableComponent");
	GrabbableComponent->SetupAttachment(RootComponent); // 0x1437f3690, parent = this+0x1A8 (RootComponent), socket NAME_None
	GrabbableComponent->bIsClimbable = true;            // +0x261 = 1

	Speed = 1.0f; // +0x2C8 = 0x3F800000 (last store)
}

// native thunk 0x1453266f0, impl 0x1453e6400
void AGrabConveyor::ConnectToGrabbable(USceneComponent* SceneComponent)
{
	if (SceneComponent != nullptr)
	{
		UGrabbableReference* Reference = NewObject<UGrabbableReference>(this);
		Reference->BaseGrabbable = GrabbableComponent;
		Reference->bFollowRefEvenIfAlreadyGrabbed = true;
		Reference->RegisterComponent();
		Reference->AttachToComponent(SceneComponent, FAttachmentTransformRules::SnapToTargetNotIncludingScale, NAME_None);
	}
}

// native thunk 0x145326b20 (inlined: returns the byte at +0x2CC)
bool AGrabConveyor::IsGrindRail()
{
	return bGrindRail;
}
