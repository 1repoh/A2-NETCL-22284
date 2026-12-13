// @reconstructed
// NOTE: Done: ctor 0x1454d71f0 (subobjects, reflected defaults and the non-reflected movement state), SetControllerState (0x1454dba80),
// NOTE:   BeginPlay, Tick, IsNetRelevantFor, PossessedBy, UnPossessed, and the locomotion step UpdateMovement 0x145504760 with its helpers
// NOTE:   0x1454f5cb0, 0x1454e67d0, 0x1454e6a90, 0x1454e6d60, 0x1454e63c0, 0x1454e6150, 0x1454fcdb0, 0x1454f5f50, 0x1454f16f0, 0x1454e50f0,
// NOTE:   0x1454f0140, 0x1454e84f0, 0x1454e81e0 (root move through FSafeMoveUtil::SafeMoveUpdatedComponent 0x1454c1800).
// NOTE: Not referenced by any cooked asset. The locomotion is a port of the Gorilla Tag hand locomotion (helper names follow it).
#include "AVRGorillaPawn.h"
#include "Components/SphereComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/World.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Net/VoiceConfig.h"

namespace GorillaPawn
{
	// Inlined everywhere (the same expression as 0x1410a5050): V minus N * (V | N), N not normalized.
	static FORCEINLINE FVector ProjectOnPlane(const FVector& V, const FVector& N)
	{
		return FVector::VectorPlaneProject(V, N);
	}

	// Inlined: N * ((V | N) / (N | N)), the projection on an unnormalized direction.
	static FORCEINLINE FVector ProjectOnTo(const FVector& V, const FVector& N)
	{
		return N * ((V | N) / (N | N));
	}

	// The trace parameters built in 0x1454e50f0 and before the unstick checks of 0x145504760: tag "VictoreCore Trace", the owner (+0x148)
	// ignored (ctor 0x143700fd0 with bTraceComplex true, then the byte stores +0x10 / +0x13 clear bTraceComplex / bReturnPhysicalMaterial),
	// AddIgnoredActor(this) 0x143707600, AddIgnoredComponent(rootCollision) 0x143707700.
	static FCollisionQueryParams MakeTraceParams(const AVRGorillaPawn* Pawn)
	{
		FCollisionQueryParams Params(FName(TEXT("VictoreCore Trace")), true, Pawn->GetOwner());
		Params.bTraceComplex = false;
		Params.bReturnPhysicalMaterial = false;
		Params.AddIgnoredActor(Pawn);
		Params.AddIgnoredComponent(Pawn->rootCollision);
		return Params;
	}
}

// shipping 0x1454d71f0 (0x75a bytes)
AVRGorillaPawn::AVRGorillaPawn()
{
	// reflected defaults (+0x470..+0x484)
	maxThrusterSpeed = 500.0f;      // 0x43FA0000
	maxBigBoosterSpeed = 500.0f;    // 0x43FA0000
	smallThrusterStrength = 4.0f;   // 0x40800000
	bigBoosterStrength = 1.0f;      // 0x3F800000
	brakeStrength = 6.0f;           // 0x40C00000
	smoothTurnSpeed = 300.0f;       // 0x43960000

	// Non-reflected state: the header initializers hold the ctor's stores (+0x4A0 0, +0x4C0 3.4, identity transforms +0x4D0..+0x5EF, the
	// five FHitResult() (0x1432e8260) at +0x620..+0xAF7, +0x5F0..+0x618, +0xAF8 / +0xB88 zero, +0xB30 / +0xBAC 0.03, +0xB68 0, +0xBA0 1,
	// +0xBA4..+0xBB0, +0xBB4..+0xBBF 0, +0xBC0..+0xBC4 0, +0xDC4 6). VelocityHistory gets six zero vectors (Reserve 6, then six Adds).
	VelocityHistory.Reserve(6);
	for (int32 Index = 0; Index < 6; ++Index)
	{
		VelocityHistory.Add(FVector::ZeroVector);
	}

	PrimaryActorTick.bCanEverTick = true; // byte +0x3A |= 2
	bReplicates = true;                   // byte +0x63 |= 8
	SetReplicatingMovement(false);        // 0x14551e480(this, 0)
	bOnlyRelevantToOwner = false;         // byte +0x60 &= ~4

	// same pattern as AVRPawn's root sphere
	rootCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	rootCollision->InitSphereRadius(10.0f); // +0x540 = 10.0f
	rootCollision->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName, true); // vtable +0x738
	rootCollision->CanCharacterStepUpOn = ECB_No;  // byte +0x283 = 0
	rootCollision->SetShouldUpdatePhysicsVolume(true);
	rootCollision->SetCanEverAffectNavigation(false);
	RootComponent = rootCollision;

	head = CreateDefaultSubobject<USceneComponent>(TEXT("Head"));
	head->SetupAttachment(rootCollision); // 0x1457f3690(comp, parent, NAME_None)
	leftHand = CreateDefaultSubobject<USceneComponent>(TEXT("LeftHand"));
	leftHand->SetupAttachment(rootCollision);
	rightHand = CreateDefaultSubobject<USceneComponent>(TEXT("RightHand"));
	rightHand->SetupAttachment(rootCollision);

	voipTalker = CreateDefaultSubobject<UVOIPTalker>(TEXT("VOIPTalker"));
	voipTalker->Settings.ComponentToAttachTo = head; // talker +0xA8

	SafeMoveUtil.Init(MOVECOMP_NoFlags, rootCollision); // 0x1454c9350(+0x4A8, 0, rootCollision)
}

// 0x1454dba80
void AVRGorillaPawn::SetControllerState(FVRControllerState State, const FVector& HeadDelta)
{
	if (IsLocallyControlled())
	{
		ControllerState = State;
		ControllerHeadDelta = HeadDelta;
	}
}

// slot 114, 0x1454dddd0
void AVRGorillaPawn::BeginPlay()
{
	Super::BeginPlay(); // APawn::BeginPlay 0x143c83ce0
	bFirstFrame = true;             // +0xBA0
	VelocityIndex = 0;              // +0xDC0
	Velocity = FVector::ZeroVector; // +0x488
	bRightHandSlide = false;        // +0xD20
	bLeftHandSlide = false;         // +0xD03
	if (IsLocallyControlled()) // vtable +0x7D8
	{
		head->SetVisibility(false, true); // 0x1437f2740 (tail call), the local player never sees its own head
	}
}

// slot 158, 0x14550b630
void AVRGorillaPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // AActor::Tick 0x14351f760
	if (IsLocallyControlled())
	{
		const FVRControllerState StateCopy = ControllerState; // 0x110 bytes from +0x320
		const FVector HeadDeltaCopy = ControllerHeadDelta;    // +0x430
		UpdateMovement(StateCopy, HeadDeltaCopy, DeltaSeconds); // 0x145504760
	}
}

// slot 160, 0x140b9c1f0 (shared "return true")
bool AVRGorillaPawn::IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const
{
	return true;
}

// slot 245, 0x1454f5e60
void AVRGorillaPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController); // 0x143ca1c70
	UE_LOG(LogTemp, Display, TEXT("Pawn %s got possesed by controller %s. Attaching!"), *GetName(), *NewController->GetName()); // verbosity >= 4
	// rules 0x149543bb8 = {SnapToTarget x3, bWeldSimulatedBodies false}, socket NAME_None (0x1435f6070)
	NewController->AttachToActor(this, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false), NAME_None);
	AddTickPrerequisiteActor(NewController); // vtable +0x370
}

// slot 246, 0x14550ba90
void AVRGorillaPawn::UnPossessed()
{
	Super::UnPossessed(); // 0x143cb4200 (clears Controller +0x2D0, so the branch below never runs in practice)
	if (AController* CurrentController = GetController())
	{
		RemoveTickPrerequisiteActor(CurrentController); // vtable +0x380 (tail jump)
	}
}

// Inlined five times in 0x145504760: rootCollision / leftHand / rightHand ComponentToWorld (+0x1D0, 0x60 bytes each) into the caches.
void AVRGorillaPawn::CacheComponentTransforms()
{
	RootTransform = rootCollision->GetComponentTransform();  // +0x4D0
	LeftHandTransform = leftHand->GetComponentTransform();   // +0x590
	RightHandTransform = rightHand->GetComponentTransform(); // +0x530
}

// 0x1454f5cb0: the hand transform's rotation applied to the offset, scaled by Scale (+0x614), plus its translation.
FVector AVRGorillaPawn::PositionWithOffset(const FTransform& HandTransform, const FVector& Offset) const
{
	return HandTransform.GetRotation().RotateVector(Offset) * (double)Scale + HandTransform.GetTranslation();
}

// 0x1454e67d0: the offset hand position, pulled back onto the MaxArmLength * Scale sphere around rootCollision's ComponentToWorld
// translation when it is farther away.
FVector AVRGorillaPawn::GetCurrentHandPosition(const FTransform& HandTransform, const FVector& Offset) const
{
	const FVector HeadPosition = rootCollision->GetComponentTransform().GetTranslation(); // +0x1F0
	if ((PositionWithOffset(HandTransform, Offset) - HeadPosition).Size() < (double)(MaxArmLength * Scale))
	{
		return PositionWithOffset(HandTransform, Offset);
	}
	const FVector Direction = (PositionWithOffset(HandTransform, Offset) - HeadPosition).GetSafeNormal();
	return Direction * (double)MaxArmLength * (double)Scale + HeadPosition;
}

// 0x1454e6a90: GetCurrentHandPosition inlined for the left hand (LeftHandTransform +0x590, LeftHandOffset +0xCE8).
FVector AVRGorillaPawn::CurrentLeftHandPosition() const
{
	return GetCurrentHandPosition(LeftHandTransform, LeftHandOffset);
}

// 0x1454e6d60: the same for the right hand (RightHandTransform +0x530, RightHandOffset +0xCD0).
FVector AVRGorillaPawn::CurrentRightHandPosition() const
{
	return GetCurrentHandPosition(RightHandTransform, RightHandOffset);
}

// 0x1454e63c0: LocalPosition through the hit component's ComponentToWorld (weak pointer +0xD8); ZeroVector without a component.
FVector AVRGorillaPawn::HitComponentTransformPosition(const FHitResult& Hit, const FVector& LocalPosition) const
{
	if (const UPrimitiveComponent* Component = Hit.Component.Get())
	{
		return Component->GetComponentTransform().TransformPosition(LocalPosition);
	}
	return FVector::ZeroVector;
}

// 0x1454e6150: the hit's ImpactPoint (+0x28) in the hit component's space (inverse rotation, safe reciprocal scale); ZeroVector without one.
FVector AVRGorillaPawn::HitComponentInverseTransformPosition(const FHitResult& Hit) const
{
	if (const UPrimitiveComponent* Component = Hit.Component.Get())
	{
		return Component->GetComponentTransform().InverseTransformPosition(Hit.ImpactPoint);
	}
	return FVector::ZeroVector;
}

// 0x1454fcdb0 (this, LeftThrusterValue, RightThrusterValue, DeltaSeconds): each held thruster pushes along its hand's forward vector
// (0x1437f1400) by 100 * value * smallThrusterStrength * DeltaSeconds; the result is clamped to max(|Velocity|, maxThrusterSpeed).
void AVRGorillaPawn::ApplyThrusters(float LeftThrust, float RightThrust, float DeltaSeconds)
{
	if (!(LeftThrust > 0.f) && !(RightThrust > 0.f))
	{
		return;
	}
	FVector Thrust = FVector::ZeroVector;
	if (LeftThrust > 0.f)
	{
		const FVector Forward = leftHand->GetForwardVector();
		Thrust += Forward * 100.0 * (double)LeftThrust * ((double)DeltaSeconds * (double)smallThrusterStrength);
	}
	if (RightThrust > 0.f)
	{
		const FVector Forward = rightHand->GetForwardVector();
		Thrust += Forward * 100.0 * (double)RightThrust * ((double)smallThrusterStrength * (double)DeltaSeconds);
	}
	const FVector OldVelocity = Velocity;
	FVector NewVelocity = OldVelocity + Thrust;
	const float Limit = (float)FMath::Max(OldVelocity.Size(), (double)maxThrusterSpeed);
	if (NewVelocity.Size() > (double)Limit)
	{
		NewVelocity = NewVelocity.GetSafeNormal() * (double)Limit;
	}
	Velocity += NewVelocity - OldVelocity;
}

// 0x1454f5f50 (this, bBigBooster, DeltaSeconds unused): one bigBoosterStrength kick along the head's forward vector per press, clamped to
// max(|Velocity|, maxBigBoosterSpeed); bBigBoosterHeld (+0x4A0) blocks repeats until the button is released.
void AVRGorillaPawn::ApplyBigBooster(bool bPressed)
{
	if (bBigBoosterHeld)
	{
		if (bPressed)
		{
			return;
		}
		bBigBoosterHeld = false;
	}
	if (!bPressed)
	{
		return;
	}
	const FVector Forward = head->GetForwardVector();
	const FVector OldVelocity = Velocity;
	FVector NewVelocity = Forward * (double)bigBoosterStrength + OldVelocity;
	const float Limit = (float)FMath::Max(OldVelocity.Size(), (double)maxBigBoosterSpeed);
	if (NewVelocity.Size() > (double)Limit)
	{
		NewVelocity = NewVelocity.GetSafeNormal() * (double)Limit;
	}
	Velocity += NewVelocity - OldVelocity;
	bBigBoosterHeld = true;
}

// 0x1454f16f0 (this, TestRadius, &CheckPosition, bAcceptFirstQuery, &OutRadius): shrinks OutRadius while WorldDynamic actors overlap
// (UKismetSystemLibrary::SphereOverlapActors 0x143a2f580, the owner ignored, results in OverlapActors +0xDF0): x0.99 per overlapping try,
// x0.995 on success, at most 100 tries and never below 0.75 * TestRadius. With bAcceptFirstQuery the first query is accepted unseen
// (true, radius unchanged).
bool AVRGorillaPawn::MaxSphereSizeForNoOverlap(float TestRadius, const FVector& CheckPosition, bool bAcceptFirstQuery, float& OutRadius)
{
	OutRadius = TestRadius;
	const float MinimumRadius = TestRadius * 0.75f;
	int32 Attempts = 0;
	while (MinimumRadius < OutRadius)
	{
		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
		ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldDynamic)); // 0x1438d6250(1)
		TArray<AActor*> ActorsToIgnore;
		ActorsToIgnore.Add(GetOwner()); // +0x148
		OverlapActors.Reset();
		UKismetSystemLibrary::SphereOverlapActors(GetWorld(), CheckPosition, OutRadius, ObjectTypes, nullptr, ActorsToIgnore, OverlapActors);
		if (bAcceptFirstQuery)
		{
			return true;
		}
		if (OverlapActors.Num() <= 0)
		{
			OutRadius = OutRadius * 0.995f;
			return true;
		}
		++Attempts;
		OutRadius = OutRadius * 0.99000001f;
		if (Attempts >= 100)
		{
			return false;
		}
	}
	return false;
}

// 0x1454e50f0 (this, &Start, Radius, &Movement, &OutFinal, &OutHit): WorldDynamic sphere sweep (UWorld::SweepSingleByChannel 0x14372b6c0)
// with the no-overlap radius, then line traces (LineTraceSingleByChannel 0x14371e2d0) keep the end point out of walls. Every hit is also
// stored in LastHitInfo (+0x620). Shipping passes an uninitialized FQuat as the sweep rotation (irrelevant for a sphere): identity here.
bool AVRGorillaPawn::CollisionsSphereCast(const FVector& StartPosition, float SphereRadius, const FVector& MovementVector, FVector& OutFinalPosition, FHitResult& OutHit)
{
	MaxSphereSizeForNoOverlap(SphereRadius, StartPosition, false, MaxSphereSize1); // +0xB10
	const FCollisionQueryParams Params = GorillaPawn::MakeTraceParams(this);
	FHitResult SweepHit;
	if (GetWorld()->SweepSingleByChannel(SweepHit, StartPosition, StartPosition + MovementVector, FQuat::Identity, ECC_WorldDynamic,
		FCollisionShape::MakeSphere(MaxSphereSize1), Params))
	{
		LastHitInfo = SweepHit;
		OutHit = SweepHit;
		OutFinalPosition = OutHit.Normal * (double)SphereRadius + OutHit.ImpactPoint;
		FHitResult LineHit;
		if (GetWorld()->LineTraceSingleByChannel(LineHit, StartPosition, OutFinalPosition, ECC_WorldDynamic, Params))
		{
			LastHitInfo = LineHit;
			OutFinalPosition = MovementVector.GetSafeNormal() * (double)LastHitInfo.Distance + StartPosition;
		}
		MaxSphereSizeForNoOverlap(SphereRadius, OutFinalPosition, false, MaxSphereSize2); // +0xB14
		FHitResult SecondSweepHit;
		if (GetWorld()->SweepSingleByChannel(SecondSweepHit, StartPosition, OutFinalPosition, FQuat::Identity, ECC_WorldDynamic,
			FCollisionShape::MakeSphere(FMath::Min(MaxSphereSize1, MaxSphereSize2)), Params))
		{
			LastHitInfo = SecondSweepHit;
			OutFinalPosition = (OutFinalPosition - StartPosition).GetSafeNormal() * (double)LastHitInfo.Distance + StartPosition;
			OutHit = LastHitInfo;
		}
		FHitResult SecondLineHit;
		if (GetWorld()->LineTraceSingleByChannel(SecondLineHit, StartPosition, OutFinalPosition, ECC_WorldDynamic, Params))
		{
			LastHitInfo = SecondLineHit;
			OutHit = SecondLineHit;
			OutFinalPosition = StartPosition;
		}
		return true;
	}
	FHitResult LineHit;
	if (GetWorld()->LineTraceSingleByChannel(LineHit, StartPosition, StartPosition + MovementVector, ECC_WorldDynamic, Params))
	{
		LastHitInfo = LineHit;
		OutHit = LineHit;
		OutFinalPosition = StartPosition;
		return true;
	}
	OutFinalPosition = MovementVector + StartPosition;
	OutHit = FHitResult();
	return false;
}

// 0x1454f0140 (this, &Start, Radius, &Movement, &OutEnd, bSingleHand, &OutSlip, &OutHit): CollisionsSphereCast into TempIterativeHit
// (+0x718); on a hit the rest of the movement is projected onto the hit plane (ImpactNormal), scaled by the slip (0.001 for a single hand,
// else DefaultSlideFactor) and cast again from the first stop, then from the projected point to the original target.
bool AVRGorillaPawn::IterativeCollisionSphereCast(const FVector& StartPosition, float SphereRadius, const FVector& MovementVector, FVector& OutEndPosition,
	bool bSingleHand, float& OutSlipPercentage, FHitResult& OutHit)
{
	OutSlipPercentage = DefaultSlideFactor; // +0x618
	if (!CollisionsSphereCast(StartPosition, SphereRadius, MovementVector, OutEndPosition, TempIterativeHit))
	{
		OutHit = TempIterativeHit;
		OutEndPosition = FVector::ZeroVector;
		return false;
	}
	FirstPosition = OutEndPosition; // +0xB18
	OutHit = TempIterativeHit;
	float Slip = DefaultSlideFactor;
	SlideFactor = Slip; // +0xB30
	if (bSingleHand)
	{
		Slip = 0.001f;
	}
	const FVector Target = MovementVector + StartPosition;
	OutSlipPercentage = Slip;
	const FVector Normal = OutHit.ImpactNormal; // +0x58
	const FVector ToTarget = Target - FirstPosition;
	const double Along = ToTarget | Normal;
	MovementToProjectedAboveCollisionPlane = (ToTarget - Normal * Along) * (double)Slip; // +0xB38
	if (CollisionsSphereCast(FirstPosition, SphereRadius, MovementToProjectedAboveCollisionPlane, OutEndPosition, TempIterativeHit))
	{
		OutHit = TempIterativeHit;
		return true;
	}
	const FVector ProjectedStart = FirstPosition + MovementToProjectedAboveCollisionPlane;
	if (CollisionsSphereCast(ProjectedStart, SphereRadius, Target - ProjectedStart, OutEndPosition, TempIterativeHit))
	{
		OutHit = TempIterativeHit;
		return true;
	}
	OutEndPosition = FVector::ZeroVector;
	return false;
}

// 0x1454e84f0 (this, &HandTransform, &HandOffset, &LastHandPosition, bWasHandSlide, bWasHandTouching, &OutPush, &OutSlip, &bOutSlide,
// &InOutSlideNormal, &bOutColliding, &OutMaterialIndex): the hand's travel since the last step (pressed down a slope while sliding), cast
// from the last position with MinimumRaycastDistance * Scale as a single hand; a hit gives the push displacement that moves the body. The
// caller does not use the shipping return value.
void AVRGorillaPawn::FirstHandIteration(const FTransform& HandTransform, const FVector& HandOffset, const FVector& InLastHandPosition, bool bWasHandSlide,
	bool bWasHandTouching, FVector& OutPushDisplacement, float& OutHandSlipPercentage, bool& bOutHandSlide, FVector& InOutSlideNormal,
	bool& bOutHandColliding, int32& OutMaterialTouchIndex)
{
	OutPushDisplacement = FVector::ZeroVector;
	const FVector CurrentHandPosition = GetCurrentHandPosition(HandTransform, HandOffset);
	DistanceTraveled = CurrentHandPosition - InLastHandPosition; // +0xB50
	if (!bDidAJump && bWasHandSlide && (FVector::UpVector | InOutSlideNormal) > 0.0)
	{
		// Project(-SlideAverageNormal * StickDepth * Scale, Down)
		const FVector Stick = SlideAverageNormal * (double)StickDepth * (double)Scale;
		const double Amount = -(Stick | FVector::DownVector) / (FVector::DownVector | FVector::DownVector);
		DistanceTraveled += FVector::DownVector * Amount;
	}
	if (IterativeCollisionSphereCast(InLastHandPosition, MinimumRaycastDistance * Scale, DistanceTraveled, FinalPosition, true, SlipPercentage, LastHitInfo))
	{
		if (bWasHandTouching && DefaultSlideFactor >= SlipPercentage)
		{
			OutPushDisplacement = InLastHandPosition - GetCurrentHandPosition(HandTransform, HandOffset);
		}
		else
		{
			OutPushDisplacement = FinalPosition - GetCurrentHandPosition(HandTransform, HandOffset);
		}
		OutHandSlipPercentage = SlipPercentage;
		bOutHandSlide = IceThreshold < SlipPercentage;
		InOutSlideNormal = LastHitInfo.ImpactNormal; // +0x678
		bOutHandColliding = true;
		OutMaterialTouchIndex = 0;
		LastHitInfoHand = LastHitInfo;
		return;
	}
	OutHandSlipPercentage = 0.f;
	bOutHandSlide = false;
	InOutSlideNormal = FVector::UpVector;
	bOutHandColliding = false;
	OutMaterialTouchIndex = 0;
}

// 0x1454e81e0 (this, ret, &HandTransform, &HandOffset, &LastHandPosition, bSingleHand, bIsHandTouching, &bOutColliding, bIsHandSlide,
// &bOutSlide, CurrentMaterialIndex, &OutMaterialIndex): the hand's final position after the body moved (cast into JunkHit +0xA00).
FVector AVRGorillaPawn::FinalHandPosition(const FTransform& HandTransform, const FVector& HandOffset, const FVector& InLastHandPosition, bool bSingleHand,
	bool bIsHandTouching, bool& bOutHandColliding, bool bIsHandSlide, bool& bOutHandSlide, int32 CurrentMaterialIndex, int32& OutMaterialTouchIndex)
{
	bOutHandColliding = bIsHandTouching;
	bOutHandSlide = bIsHandSlide;
	OutMaterialTouchIndex = CurrentMaterialIndex;
	DistanceTraveled = GetCurrentHandPosition(HandTransform, HandOffset) - InLastHandPosition;
	if (IterativeCollisionSphereCast(InLastHandPosition, MinimumRaycastDistance * Scale, DistanceTraveled, FinalPosition, bSingleHand, SlipPercentage, JunkHit))
	{
		bOutHandColliding = true;
		bOutHandSlide = IceThreshold < SlipPercentage;
		OutMaterialTouchIndex = 0;
		LastHitInfoHand = JunkHit;
		return FinalPosition;
	}
	return GetCurrentHandPosition(HandTransform, HandOffset);
}

// 0x145504760
void AVRGorillaPawn::UpdateMovement(const FVRControllerState& State, const FVector& HeadDelta, float DeltaSeconds)
{
	// Tracked poses (SetRelativeLocationAndRotation 0x1437f0390): the head only rotates, the hands take location and rotation.
	head->SetRelativeLocationAndRotation(FVector::ZeroVector, State.HeadRotation);
	leftHand->SetRelativeLocationAndRotation(State.LeftHandLocation, State.LeftHandRotation);
	rightHand->SetRelativeLocationAndRotation(State.RightHandLocation, State.RightHandRotation);
	if (bFirstFrame)
	{
		bFirstFrame = false;
		LastLeftHandPosition = leftHand->GetComponentTransform().GetTranslation();
		LastRightHandPosition = rightHand->GetComponentTransform().GetTranslation();
		const FVector RootLocation = rootCollision->GetComponentTransform().GetTranslation();
		LastHeadPosition = RootLocation;
		LastOpenHeadPosition = RootLocation;
	}
	const float GameTime = GetGameTimeSinceCreation(); // 0x143506b70
	GameTimeBC = GameTime;
	FrameDeltaTime = DeltaSeconds;
	GameTimeB4 = GameTime;
	if (DeltaSeconds > 0.1f)
	{
		FrameDeltaTime = 0.05f; // 0x3D4CCCCD
	}

	// Thrusters / brake / big booster use the unclamped DeltaSeconds, gravity the clamped step.
	ApplyThrusters(State.LeftThrusterValue, State.RightThrusterValue, DeltaSeconds); // +0xC4 / +0xD4
	if (State.bBrake) // +0xE0 bit 1
	{
		Velocity = FMath::VInterpTo(Velocity, FVector::ZeroVector, DeltaSeconds, brakeStrength); // UKismetMathLibrary::VInterpTo body
	}
	ApplyBigBooster(State.bBigBooster); // +0xE0 bit 0
	const double Dt = FrameDeltaTime;
	Velocity = FVector::DownVector * (double)(Gravity * 100.0f) * Dt + Velocity;

	// Root move: the head-set delta rotated into actor space plus the velocity step, swept (FSafeMoveUtil +0x4A8, 0x1454c1800).
	const FVector MoveDelta = GetActorQuat().RotateVector(HeadDelta) + Velocity * Dt;
	FHitResult MoveHit;
	SafeMoveUtil.SafeMoveUpdatedComponent(MoveDelta, rootCollision->GetComponentQuat(), true, MoveHit, ETeleportType::None);
	CacheComponentTransforms();
	RigidBodyMovement = FVector::ZeroVector;
	LeftHandPushDisplacement = FVector::ZeroVector;
	RightHandPushDisplacement = FVector::ZeroVector;
	UnknownC40 = FVector::ZeroVector;
	{
		const FHitResult HandHit = LastHitInfoHand; // copy 0x1434efda0
		HitSurfaceWorldPoint = HitComponentTransformPosition(HandHit, HitSurfaceLocalPoint);
	}
	MovingSurfaceMovement = FVector::ZeroVector;

	// Hands that touched last step hold the body: a small downward settle (pressed into slopes), and sliding hands carry it along.
	const FVector Location = RootTransform.GetTranslation();
	FVector NewLocation = Location;
	if (!bDidAJump)
	{
		if (bWasLeftHandTouching || bWasRightHandTouching)
		{
			NewLocation = FVector::DownVector * (double)(Gravity * 50.0f) * Dt * Dt * (double)Scale + Location;
			if ((SlideAverageNormal | DenormalizedVelocityAverage) <= 0.0 && (SlideAverageNormal | FVector::DownVector) <= 0.0)
			{
				const double Depth = FMath::Min(GorillaPawn::ProjectOnTo(DenormalizedVelocityAverage, SlideAverageNormal).Size() * Dt,
					(double)(Scale * StickDepth));
				NewLocation -= GorillaPawn::ProjectOnTo(SlideAverageNormal * Depth, FVector::DownVector);
			}
		}
		if (bWasLeftHandSlide || bWasRightHandSlide)
		{
			NewLocation += SlideVelocity * Dt;
			SlideVelocity = FVector::DownVector * (double)(Gravity * 100.0f) * Dt + SlideVelocity;
		}
	}
	if ((NewLocation - Location).Size() > 2.220446049250313e-16) // DBL_EPSILON
	{
		SetActorLocation(NewLocation, false, nullptr, ETeleportType::None); // 0x14351a8c0
	}
	CacheComponentTransforms();

	// First hand pass: the push displacements of the touching hands move the body (averaged).
	FirstHandIteration(LeftHandTransform, LeftHandOffset, MovingSurfaceMovement + LastLeftHandPosition, bWasLeftHandSlide, bWasLeftHandTouching,
		LeftHandPushDisplacement, LeftHandSlipPercentage, bLeftHandSlide, LeftHandSlideNormal, bLeftHandColliding, LeftHandMaterialTouchIndex);
	FirstHandIteration(RightHandTransform, RightHandOffset, MovingSurfaceMovement + LastRightHandPosition, bWasRightHandSlide, bWasRightHandTouching,
		RightHandPushDisplacement, RightHandSlipPercentage, bRightHandSlide, RightHandSlideNormal, bRightHandColliding, RightHandMaterialTouchIndex);
	NumHandsTouching = 0;
	RigidBodyMovement = FVector::ZeroVector;
	int32 TouchCount = 0;
	if (bLeftHandColliding || bWasLeftHandTouching)
	{
		RigidBodyMovement += LeftHandPushDisplacement;
		TouchCount = ++NumHandsTouching;
	}
	if (bRightHandColliding || bWasRightHandTouching)
	{
		RigidBodyMovement += RightHandPushDisplacement;
		TouchCount = ++NumHandsTouching;
	}
	if (TouchCount != 0)
	{
		RigidBodyMovement *= 1.0 / (double)TouchCount;
	}

	// Head (root sphere) collision: the body move is cast from the last head position; a stuck head falls back to the last open position.
	const float HeadRadius = rootCollision->GetScaledSphereRadius() * (Scale * 0.9f);
	if (!MaxSphereSizeForNoOverlap(HeadRadius, LastHeadPosition, true, MaxSphereSize1))
	{
		LastHeadPosition = LastOpenHeadPosition;
	}
	const FVector HeadLocation = RootTransform.GetTranslation();
	if (IterativeCollisionSphereCast(LastHeadPosition, HeadRadius, HeadLocation + RigidBodyMovement - LastHeadPosition, FinalPosition, false,
		SlipPercentage, JunkHit))
	{
		RigidBodyMovement = FinalPosition - HeadLocation;
	}
	if (MaxSphereSizeForNoOverlap(HeadRadius, RigidBodyMovement + LastHeadPosition, true, MaxSphereSize1))
	{
		if (rootCollision->GetScaledSphereRadius() * (Scale * 0.74249995f) < MaxSphereSize1)
		{
			LastOpenHeadPosition = HeadLocation + RigidBodyMovement;
		}
	}
	else
	{
		LastHeadPosition = LastOpenHeadPosition;
		RigidBodyMovement = LastHeadPosition - HeadLocation;
	}
	if (RigidBodyMovement != FVector::ZeroVector)
	{
		SetActorLocation(RigidBodyMovement + HeadLocation, false, nullptr, ETeleportType::None);
		CacheComponentTransforms();
	}
	LastHeadPosition = RootTransform.GetTranslation();

	// Final hand pass.
	bNotBothHandsTouching = (!bLeftHandColliding && !bWasLeftHandTouching) || (!bRightHandColliding && !bWasRightHandTouching);
	LastLeftHandPosition = FinalHandPosition(LeftHandTransform, LeftHandOffset, MovingSurfaceMovement + LastLeftHandPosition, bNotBothHandsTouching,
		bLeftHandColliding, bLeftHandColliding, bLeftHandSlide, bLeftHandSlide, LeftHandMaterialTouchIndex, LeftHandMaterialTouchIndex);
	LastRightHandPosition = FinalHandPosition(RightHandTransform, RightHandOffset, MovingSurfaceMovement + LastRightHandPosition, bNotBothHandsTouching,
		bRightHandColliding, bRightHandColliding, bRightHandSlide, bRightHandSlide, RightHandMaterialTouchIndex, RightHandMaterialTouchIndex);

	// Velocity history (VelocityHistorySize entries) and its average.
	VelocityIndex = (VelocityIndex + 1) % VelocityHistorySize;
	const FVector CurrentLocation = RootTransform.GetTranslation();
	const double InvDt = 1.0 / (double)FrameDeltaTime;
	CurrentVelocity = (CurrentLocation - LastPosition - MovingSurfaceMovement) * InvDt;
	VelocityHistory.GetData()[VelocityIndex] = CurrentVelocity;
	DenormalizedVelocityAverage = FVector::ZeroVector;
	for (int32 Index = 0; Index < VelocityHistory.Num(); ++Index)
	{
		DenormalizedVelocityAverage += VelocityHistory[Index];
	}
	DenormalizedVelocityAverage *= 1.0 / (double)VelocityHistorySize;
	LastPosition = CurrentLocation;
	bDidAJump = false;

	if (bRightHandSlide || bLeftHandSlide)
	{
		// Sliding: average slide normal / slip, steer the slide velocity along the single sliding hand's forward direction, keep it off
		// the surface and bounded; the body velocity is dropped while sliding.
		float SlipSum = 0.f;
		int32 SlideCount = 0;
		SlideAverageNormal = FVector::ZeroVector;
		NumHandsTouching = 0;
		AverageSlipPercentage = 0.f;
		if (bLeftHandSlide)
		{
			SlideAverageNormal += LeftHandSlideNormal.GetSafeNormal();
			SlideCount = ++NumHandsTouching;
			SlipSum = LeftHandSlipPercentage + AverageSlipPercentage;
			AverageSlipPercentage = SlipSum;
		}
		if (bRightHandSlide)
		{
			SlideAverageNormal += RightHandSlideNormal.GetSafeNormal();
			SlideCount = ++NumHandsTouching;
			SlipSum = AverageSlipPercentage + RightHandSlipPercentage;
			AverageSlipPercentage = SlipSum;
		}
		SlideAverageNormal = SlideAverageNormal.GetSafeNormal();
		AverageSlipPercentage = SlipSum / (float)SlideCount;
		if (SlideCount == 1)
		{
			SurfaceDirection = bRightHandSlide
				? GorillaPawn::ProjectOnPlane(RightHandTransform.GetRotation().GetForwardVector(), RightHandSlideNormal)
				: GorillaPawn::ProjectOnPlane(LeftHandTransform.GetRotation().GetForwardVector(), LeftHandSlideNormal);
			const double Control = SlideControl; // +0x600
			const FVector Direction = SurfaceDirection.GetSafeNormal();
			const double Speed = SlideVelocity.Size();
			// Shipping steers with a lerp (not a slerp) toward +/- the surface direction, then projects the slide velocity onto the result.
			const FVector SteerTarget = (SlideVelocity | SurfaceDirection) <= 0.0 ? -(Direction * Speed) : Direction * Speed;
			const FVector Steered = (SteerTarget - SlideVelocity) * Control + SlideVelocity;
			SlideVelocity = Steered * ((SlideVelocity | Steered) / (Steered | Steered));
		}
		if (bWasLeftHandSlide || bWasRightHandSlide)
		{
			if (!((SlideAverageNormal | SlideVelocity) > 0.0))
			{
				SlideVelocity = GorillaPawn::ProjectOnPlane(SlideVelocity, SlideAverageNormal);
			}
		}
		else
		{
			SlideVelocity = (SlideAverageNormal | Velocity) > 0.0 ? Velocity : GorillaPawn::ProjectOnPlane(Velocity, SlideAverageNormal);
		}
		const double SlideSpeed = SlideVelocity.Size();
		const double AverageSpeed = DenormalizedVelocityAverage.Size();
		SlideVelocity = SlideVelocity.GetSafeNormal() * FMath::Min(SlideSpeed, FMath::Max(AverageSpeed + AverageSpeed, 50.0));
		Velocity = FVector::ZeroVector;
	}
	else if (bLeftHandColliding || bRightHandColliding) // word +0xD00
	{
		if (bTurnedThisFrame)
		{
			Velocity = Velocity.GetSafeNormal() * FMath::Min(Velocity.Size(), 200.0);
		}
		else
		{
			Velocity = FVector::ZeroVector;
		}
	}
	else if (bWasLeftHandSlide || bWasRightHandSlide)
	{
		Velocity = (SlideVelocity | SlideAverageNormal) > 0.0 ? SlideVelocity : GorillaPawn::ProjectOnPlane(SlideVelocity, SlideAverageNormal);
	}

	// Jumps from the hand velocity average.
	if ((bRightHandColliding || bLeftHandColliding) && !bDisableMovement && !bTurnedThisFrame && !bDidAJump)
	{
		if (bRightHandSlide || bLeftHandSlide)
		{
			if (GorillaPawn::ProjectOnTo(DenormalizedVelocityAverage, SlideAverageNormal).Size() > (double)SlideVelocityLimit
				&& (DenormalizedVelocityAverage | SlideAverageNormal) > 0.0)
			{
				const double SlideAlong = GorillaPawn::ProjectOnTo(SlideVelocity, SlideAverageNormal).Size();
				const double AverageAlong = GorillaPawn::ProjectOnTo(DenormalizedVelocityAverage, SlideAverageNormal).Size();
				if (AverageAlong > SlideAlong)
				{
					bLeftHandSlide = false;
					bRightHandSlide = false;
					bDidAJump = true;
					const FVector JumpDirection = SlideAverageNormal.GetSafeNormal();
					const double JumpSpeed = FMath::Min(AverageAlong * (double)JumpMultiplier, (double)MaxJumpSpeed);
					Velocity = JumpDirection * JumpSpeed + GorillaPawn::ProjectOnPlane(SlideVelocity, SlideAverageNormal);
				}
			}
		}
		else
		{
			const double AverageSpeed = DenormalizedVelocityAverage.Size();
			if (AverageSpeed > (double)(Scale * VelocityLimit))
			{
				const FVector JumpDirection = DenormalizedVelocityAverage.GetSafeNormal();
				bDidAJump = true;
				const double JumpSpeed = FMath::Min((double)JumpMultiplier * AverageSpeed, (double)MaxJumpSpeed);
				Velocity = JumpDirection * JumpSpeed;
			}
		}
	}

	// Unstick: a colliding hand that drifted UnStickDistance from its last position is released when nothing blocks the line from the
	// body to it (LineTraceSingleByChannel 0x14371e2d0, WorldDynamic, into UnstickHit +0x908).
	const FCollisionQueryParams Params = GorillaPawn::MakeTraceParams(this);
	UnstickHit = FHitResult();
	if (bLeftHandColliding)
	{
		if ((CurrentLeftHandPosition() - (MovingSurfaceMovement + LastLeftHandPosition)).Size() > (double)(Scale * UnStickDistance))
		{
			if (!GetWorld()->LineTraceSingleByChannel(UnstickHit, RootTransform.GetTranslation(), CurrentLeftHandPosition(), ECC_WorldDynamic, Params))
			{
				LastLeftHandPosition = CurrentLeftHandPosition();
				bLeftHandColliding = false;
			}
		}
	}
	UnstickHit = FHitResult();
	if (bRightHandColliding)
	{
		if ((CurrentRightHandPosition() - (MovingSurfaceMovement + LastRightHandPosition)).Size() > (double)(Scale * UnStickDistance))
		{
			if (!GetWorld()->LineTraceSingleByChannel(UnstickHit, RootTransform.GetTranslation(), CurrentRightHandPosition(), ECC_WorldDynamic, Params))
			{
				LastRightHandPosition = CurrentRightHandPosition();
				bRightHandColliding = false;
			}
		}
	}

	Velocity = MovingSurfaceMovement * (1.0 / (double)FrameDeltaTime) + Velocity;
	MovingSurfaceMovement = FVector::ZeroVector;
	// Hands drawn at their resolved positions (SetWorldLocationAndRotation 0x1437f2de0) with the cached tracked rotations.
	leftHand->SetWorldLocationAndRotation(LastLeftHandPosition, LeftHandTransform.GetRotation());
	rightHand->SetWorldLocationAndRotation(LastRightHandPosition, RightHandTransform.GetRotation());
	bWasLeftHandTouching = bLeftHandColliding;
	bWasRightHandTouching = bRightHandColliding;
	bWasLeftHandSlide = bLeftHandSlide;
	bWasRightHandSlide = bRightHandSlide;
	bTurnedThisFrame = false;
	const FHitResult HandHit = LastHitInfoHand; // copy 0x1434efda0
	HitSurfaceLocalPoint = HitComponentInverseTransformPosition(HandHit);
	LastHitImpactPoint = LastHitInfoHand.ImpactPoint; // +0x838
}
