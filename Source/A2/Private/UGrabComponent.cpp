// @reconstructed
// NOTE: Done: GetGrabbedObject (inline thunk 0x1434b6c80), ForceRelease (0x1454abeb0), ProcessRelease (0x1454bd460),
// NOTE: ProcessGrab (0x1454bcae0), TryGrab (0x1454d1240), ReleaseGrabbed (0x1454d14e0), GrabOrSwap (0x1454abe20).
// NOTE: Done (bin1 #4): FindOverrideGrabbable 0x1454bb270, FindBestGrabbable 0x1454bae40, GetGrabbableForPrimitive 0x1454ad800,
// NOTE: ComputeGrabOffset 0x1454a4970, ClaimLocalPhysicsOwnership 0x145448600; IsOwningActor is a direct call (friend grant).
// NOTE: Done: AttachGrabbable 0x1454bb3e0, DetachGrabbable 0x1454a8f10 (the throw). Done: CanReachPrimitive 0x1454b2250 (grab edge check: two 3x3 line-trace grids);
// NOTE: Climb begin/end are AVRPawn::BeginClimb 0x1454dd820 / EndClimb 0x1454e7470 (done). Done (bin1 #5): grabbable +0x260 bIsPooledGrabbable (pool return, child skip).
// NOTE: Config keys: dword_149C54F34 = "canHold", dword_149C54DEC = "enableEnemyPlayerGrab" (read directly at GetConfigValues(this) + A2ConfigKeys::<key>.Offset + 1, as shipping does).
// NOTE: Findings: 0x143d2cae0 = APlayerController::PlayHapticEffect; 0x1454ec8e0 = AVRPawn::GripBroken; 0x145430b60 =
// NOTE: UA2PhysicsSync::IsOwningActor; 0x1454dd7a0 = AVRPawn::AttemptTakeOwnershipProp impl; 0x145493200 = FindComponentByClass
// NOTE: <UGrabbableComponent>; 0x145493520 = World->GetSubsystem<UGrabbableComponentCache>(); grab haptic scale = hapticScale.
// NOTE: Done (pawn helper #8): IsClimbing 0x1454B0AF0, IsHolding 0x1454B31A0, IsHoldingChannel15Object 0x1454B31B0, GetHandLocation 0x1454ADA50 (called by AVRPawn).
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "UA2PhysicsSync.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "Haptics/HapticFeedbackEffect_Base.h"
#include "Engine/World.h"
#include "ADiscEntity.h"
#include "AGrabbableActor.h"
#include "UGrabbableReference.h"
#include "UGrabbableComponentCache.h"
#include "UA2Config.h"
#include "A2ConfigSchema.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SplineMeshComponent.h"
#include "UPropMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UGrabConfig.h"

// shipping 0x1454B0AF0 (pawn helper #8)
bool UGrabComponent::IsClimbing() const
{
	return currentGrabbable != nullptr && currentGrabbable->bIsClimbable;
}

// shipping 0x1454B31A0 (pawn helper #8)
bool UGrabComponent::IsHolding() const
{
	return currentGrabbable != nullptr;
}

// shipping 0x1454B31B0 (pawn helper #8): owner vtable +0x6F0 = FindComponentByClass, primitive vtable +0x5A0 = GetCollisionObjectType
bool UGrabComponent::IsHoldingChannel15Object() const
{
	if (currentGrabbable == nullptr)
	{
		return false;
	}
	const UPrimitiveComponent* Primitive = currentGrabbable->GetOwner()->FindComponentByClass<UPrimitiveComponent>();
	return Primitive != nullptr && Primitive->GetCollisionObjectType() == (ECollisionChannel)15;
}

// shipping 0x1454ADA50 (pawn helper #8): reads HandScene ComponentToWorld translation (+0x1F0)
FVector UGrabComponent::GetHandLocation() const
{
	return HandScene->GetComponentLocation();
}

// shipping 0x1454BD4B0 (IDA-verified). 0x1438D6250 = UEngineTypes::ConvertToObjectType; 0x143A2F770 =
// UKismetSystemLibrary::SphereOverlapComponents (radius = grabQueryRadius +0xF0, loaded at 0x1454bd6bc). potentialGrabs (+0x188) is
// Reset first and used as the output array. The location is HandScene (+0xD0) ComponentToWorld.TransformPosition(grabSphereOffset +0xF8).
void UGrabComponent::UpdatePotentialGrabs(bool bIncludeStatic)
{
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldDynamic));
	if (bIncludeStatic)
	{
		ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));
	}
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType((ECollisionChannel)15));
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(GetOwner()); // +0x98
	potentialGrabs.Reset();
	const FVector QueryLocation = HandScene->GetComponentTransform().TransformPosition(grabSphereOffset);
	TArray<UPrimitiveComponent*> Overlaps;
	UKismetSystemLibrary::SphereOverlapComponents(this, QueryLocation, grabQueryRadius, ObjectTypes, nullptr, ActorsToIgnore, Overlaps);
	potentialGrabs.Append(Overlaps);
}

// shipping 0x1454BCC10 (IDA-verified). Only for a held object whose owner's first primitive has object type 15 (vtable +0x5A0):
// physics velocities zeroed (0x145406830 = FindComponentByClass<UPrimitiveComponent>, vtable +0x708 / +0x718), then the owner is
// moved to Inverse(GrabOffset) * HandScene ComponentToWorld: swept location (0x14351A8C0 = SetActorLocation(.., true, &Hit, None)) then
// rotation (0x14351B7A0 = SetActorRotation(FQuat, None)). On a blocking hit (+0xAD bit 0) the remaining move is slid along Hit.Normal
// (+0x40) with a 0.001 push-out and swept again; 1600 = (40 cm)^2 from the hand breaks the grip (ReleaseGrabbed 0x1454D14E0).
void UGrabComponent::UpdateHeldObject()
{
	if (currentGrabbable == nullptr)
	{
		return;
	}
	AActor* HeldActor = currentGrabbable->GetOwner(); // +0x98
	UPrimitiveComponent* Primitive = HeldActor->FindComponentByClass<UPrimitiveComponent>();
	if (Primitive == nullptr || Primitive->GetCollisionObjectType() != (ECollisionChannel)15)
	{
		return;
	}
	UPrimitiveComponent* PhysicsPrimitive = HeldActor->FindComponentByClass<UPrimitiveComponent>(); // 0x145406830, unchecked
	PhysicsPrimitive->SetPhysicsLinearVelocity(FVector::ZeroVector, false, NAME_None);
	PhysicsPrimitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector, false, NAME_None);

	const FTransform& HandTransform = HandScene->GetComponentTransform();
	const FTransform Target = GrabOffset.Inverse() * HandTransform;
	FHitResult Hit;
	HeldActor->SetActorLocation(Target.GetLocation(), true, &Hit, ETeleportType::None);
	HeldActor->SetActorRotation(Target.GetRotation(), ETeleportType::None);
	if (Hit.bBlockingHit)
	{
		const FVector Current = HeldActor->GetActorLocation();
		const FVector Delta = Target.GetLocation() - Current;
		const FVector Slide = Delta - Hit.Normal * (Delta | Hit.Normal);
		HeldActor->SetActorLocation(Current + Slide + Hit.Normal * (double)0.001f, true, nullptr, ETeleportType::None);
		if ((float)FVector::DistSquared(HeldActor->GetActorLocation(), HandTransform.GetLocation()) > 1600.0f)
		{
			ReleaseGrabbed(false);
		}
	}
}

// native thunk 0x1453268a0
// impl 0x1454abeb0
void UGrabComponent::ForceRelease(bool startingNewGrab, bool doForcedHaptics)
{
	ReleaseGrabbed(startingNewGrab);
	if (doForcedHaptics && Pawn->vrController)
	{
		Pawn->vrController->PlayHapticEffect(hapticForceRelease, isLeftHand ? EControllerHand::Left : EControllerHand::Right, 1.f, false);
		Pawn->GripBroken(isLeftHand);
	}
}

// native thunk 0x1434b6c80 (inline)
UGrabbableComponent* UGrabComponent::GetGrabbedObject() const
{
	return currentGrabbable;
}


// native thunk 0x145327830
// impl 0x1454bcae0
void UGrabComponent::ProcessGrab(bool validGrabInput, bool validReleaseInput, bool overrideGrab)
{
	if (validReleaseInput)
	{
		bGrabLatched = false;
	}
	if (queuedToGrabPhysics)
	{
		if (QueuedGrabTime + 0.5f <= GetWorld()->TimeSeconds)
		{
			queuedToGrabPhysics = nullptr;
		}
		else if (queuedToGrabPhysics->IsOwningActor())
		{
			// 0x145493200 = FindComponentByClass<UGrabbableComponent>
			UGrabbableComponent* Grabbable = queuedToGrabPhysics->GetOwner()->FindComponentByClass<UGrabbableComponent>();
			if (Grabbable && !Grabbable->bDisableGrabbing)
			{
				GrabOrSwap(Grabbable);
			}
			queuedToGrabPhysics = nullptr;
		}
	}
	if (validGrabInput && !bGrabLatched)
	{
		if (currentGrabbable)
		{
			if (overrideGrab)
			{
				UGrabbableComponent* Grabbable = FindOverrideGrabbable(false);
				if (Grabbable && !Grabbable->bDisableGrabbing)
				{
					ReleaseGrabbed(true);
					TryGrab(Grabbable);
				}
			}
		}
		else
		{
			UGrabbableComponent* Grabbable = FindBestGrabbable();
			if (Grabbable && !Grabbable->bDisableGrabbing)
			{
				TryGrab(Grabbable);
			}
		}
	}
}

// native thunk 0x145327960
// impl 0x1454bd460
void UGrabComponent::ProcessRelease(bool validReleaseInput)
{
	if (currentGrabbable && validReleaseInput)
	{
		ReleaseGrabbed(false);
	}
}

// native thunk 0x145328110
// impl 0x1454d1240
bool UGrabComponent::TryGrab(UGrabbableComponent* grabbable)
{
	AActor* GrabbableOwner = grabbable->GetOwner();
	UA2PhysicsSync* Sync = GrabbableOwner->FindComponentByClass<UA2PhysicsSync>(); // AActor vfunc +0x6F0
	const bool bQueueGrab = Sync && Sync->bRecentlyHeld;
	if (Sync)
	{
		if (queuedToGrabPhysics && Sync == queuedToGrabPhysics && !Sync->IsOwningActor())
		{
			return false;
		}
		if (!Sync->IsOwningActor())
		{
			Pawn->AttemptTakeOwnershipProp(GrabbableOwner, Sync->PhysicsSyncRepData.owningActor, Sync->PhysicsSyncRepData.timestamp, true, isLeftHand);
			if (bQueueGrab)
			{
				queuedToGrabPhysics = Sync;
				QueuedGrabTime = GetWorld()->TimeSeconds;
				return false;
			}
			ClaimLocalPhysicsOwnership(Sync); // shipping passes GetOwner() in rdx too; the callee never reads it
		}
		if (Sync == queuedToGrabPhysics)
		{
			queuedToGrabPhysics = nullptr;
		}
	}

	if (grabbable->bIsGrabbed && grabbable->Grabber && grabbable->Grabber != this)
	{
		grabbable->Grabber->ReleaseGrabbed(true);
	}
	GrabOffset = ComputeGrabOffset(grabbable);
	if (grabbable->bIsClimbable)
	{
		if (!Pawn->BeginClimb(grabbable, this)) // 0x1454dd820
		{
			return false;
		}
		grabbable->OnBeginClimb.Broadcast(this);
	}
	else
	{
		AttachGrabbable(grabbable);
	}
	if (!currentGrabbable)
	{
		currentGrabbable = grabbable;
		Pawn->ReleaseMagnetHands(isLeftHand, !isLeftHand, false);
	}
	if (Pawn->vrController)
	{
		Pawn->vrController->PlayHapticEffect(hapticGrab, isLeftHand ? EControllerHand::Left : EControllerHand::Right, hapticScale, false);
	}
	grabbable->Grabber = this;
	grabbable->bIsGrabbed = true;
	grabbable->OnGrabbed.Broadcast(this);
	return currentGrabbable != nullptr;
}

// shipping 0x1454d14e0
bool UGrabComponent::ReleaseGrabbed(bool bStartingNewGrab)
{
	if (!currentGrabbable)
	{
		return false;
	}
	if (currentGrabbable->bIsClimbable)
	{
		Pawn->EndClimb(this, bStartingNewGrab); // 0x1454e7470
		currentGrabbable->OnEndClimb.Broadcast(this);
	}
	else
	{
		DetachGrabbable(currentGrabbable, bStartingNewGrab);
	}
	UGrabbableComponent* Grabbable = currentGrabbable;
	if (Grabbable->Grabber == this)
	{
		Grabbable->OnReleased.Broadcast(this);
		Grabbable->Grabber = nullptr;
		Grabbable->bIsGrabbed = false;
	}
	bGrabLatched = true;
	if (currentGrabbable && currentGrabbable->bIsPooledGrabbable)
	{
		// Pooled grabbable actors go back to the pool (shipping does not null-check the Cast).
		UGrabbableComponentCache* Cache = GetWorld()->GetSubsystem<UGrabbableComponentCache>(); // 0x145493520
		AGrabbableActor* Actor = Cast<AGrabbableActor>(currentGrabbable->GetOwner());
		Actor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform); // 0x1434fc190, rules dword_149543BC0
		Cache->GrabPool.Add(Actor);
	}
	currentGrabbable = nullptr;
	return true;
}

// shipping 0x1454abe20
bool UGrabComponent::GrabOrSwap(UGrabbableComponent* Grabbable)
{
	if (currentGrabbable)
	{
		if (currentGrabbable == Grabbable)
		{
			return true;
		}
		ReleaseGrabbed(false);
		if (Pawn->vrController)
		{
			Pawn->vrController->PlayHapticEffect(hapticForceRelease, isLeftHand ? EControllerHand::Left : EControllerHand::Right, 1.f, false);
			Pawn->GripBroken(isLeftHand);
		}
	}
	return TryGrab(Grabbable);
}

// shipping 0x1454bb270
UGrabbableComponent* UGrabComponent::FindOverrideGrabbable(bool bForce)
{
	// UA2Config bool "canHold" (offset global dword_149C54F34)
	const bool bAllowDiscOverride = *A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::canHold) || bForce;
	for (UPrimitiveComponent* Primitive : potentialGrabs)
	{
		if (!Primitive)
		{
			continue;
		}
		UGrabbableComponent* Grabbable = GetGrabbableForPrimitive(Primitive);
		if (!Grabbable || !Grabbable->bAllowOverrideGrab || Grabbable->bIsFrozen)
		{
			continue;
		}
		const bool bGrabbableNow = !Grabbable->bDisableGrabbing && Grabbable->UnknownFloat3E0 <= GetWorld()->TimeSeconds;
		if (!bGrabbableNow && !Grabbable->bAllowPaddling)
		{
			continue;
		}
		if (!bAllowDiscOverride)
		{
			continue;
		}
		if (ADiscEntity* Disc = Cast<ADiscEntity>(Grabbable->GetOwner()))
		{
			if (!Disc->bIsPersonalBall)
			{
				return Grabbable;
			}
			if (Disc->PlayerWhoSpawnedThisBall && Disc->PlayerWhoSpawnedThisBall->PlayerIndex == Pawn->PlayerIndex)
			{
				return Grabbable;
			}
		}
	}
	return nullptr;
}

// shipping 0x1454bae40
UGrabbableComponent* UGrabComponent::FindBestGrabbable()
{
	if (UGrabbableComponent* OverrideGrabbable = FindOverrideGrabbable(false))
	{
		return OverrideGrabbable;
	}

	for (UPrimitiveComponent* Primitive : potentialGrabs)
	{
		if (!Primitive)
		{
			continue;
		}

		// "TeamOnly" actors / components are only grabbable by the team whose index is also a tag on them.
		bool bBlockedByTeamTag = false;
		if (Primitive->GetOwner()->ActorHasTag(FName("TeamOnly"))
			&& !Primitive->GetOwner()->ActorHasTag(FName(FStringView(FString::FromInt(Pawn->GetPawnTeamIndex())))))
		{
			bBlockedByTeamTag = true;
		}
		if (!bBlockedByTeamTag && Primitive->ComponentHasTag(FName("TeamOnly"))
			&& !Primitive->ComponentHasTag(FName(FStringView(FString::FromInt(Pawn->GetPawnTeamIndex())))))
		{
			bBlockedByTeamTag = true;
		}
		if (bBlockedByTeamTag)
		{
			continue;
		}

		// UA2Config bool "enableEnemyPlayerGrab" (dword_149C54DEC): otherwise other pawns are only grabbable by teammates.
		if (AVRPawn* OtherPawn = Cast<AVRPawn>(Primitive->GetOwner()))
		{
			if (!*A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableEnemyPlayerGrab)
				&& OtherPawn->GetPawnTeamIndex() != Pawn->GetPawnTeamIndex())
			{
				continue;
			}
		}
		// UA2Config bool "canHold" (dword_149C54F34) gates holding discs.
		if (Cast<ADiscEntity>(Primitive->GetOwner()) && !*A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::canHold))
		{
			continue;
		}

		UGrabbableComponent* Grabbable = GetGrabbableForPrimitive(Primitive);
		if (!Grabbable)
		{
			// Plain static / spline meshes get a pooled AGrabbableActor snapped onto them.
			if (!Primitive->IsA(UStaticMeshComponent::StaticClass()) && !Primitive->IsA(USplineMeshComponent::StaticClass()))
			{
				continue;
			}
			if (bRequireGrabLineOfSight && !CanReachPrimitive(Primitive))
			{
				continue;
			}
			UGrabbableComponentCache* Cache = GetWorld()->GetSubsystem<UGrabbableComponentCache>(); // 0x145493520
			// NOTE: shipping does not handle an empty pool: it dereferences a null grabbable below.
			Grabbable = Cache->GrabPool.Num() != 0 ? Cache->GrabPool.Pop()->grabbableComp.Get() : nullptr;
			Grabbable->GetOwner()->AttachToComponent(Primitive, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
			Grabbable->GetOwner()->SetActorLocation(HandScene->GetComponentLocation());
		}
		if (!Grabbable->bIsFrozen && !Grabbable->bDisableGrabbing && Grabbable->UnknownFloat3E0 <= GetWorld()->TimeSeconds)
		{
			return Grabbable;
		}
	}
	return nullptr;
}

// shipping 0x1454ad800: the grabbable attached directly below a primitive (or the grabbable a UGrabbableReference points at).
UGrabbableComponent* UGrabComponent::GetGrabbableForPrimitive(UPrimitiveComponent* Primitive) const
{
	TArray<USceneComponent*> Children;
	Primitive->GetChildrenComponents(false, Children);
	for (USceneComponent* Child : Children)
	{
		if (UGrabbableComponent* Grabbable = Cast<UGrabbableComponent>(Child))
		{
			if (!Grabbable->bIsPooledGrabbable) // +0x260
			{
				return Grabbable;
			}
		}
		else if (UGrabbableReference* Reference = Cast<UGrabbableReference>(Child))
		{
			if (Reference->BaseGrabbable && (Reference->bFollowRefEvenIfAlreadyGrabbed || !Reference->BaseGrabbable->bIsGrabbed))
			{
				return Reference->BaseGrabbable;
			}
		}
	}
	return nullptr;
}

// shipping 0x1454b2250 (size 0xc4c)
bool UGrabComponent::CanReachPrimitive(UPrimitiveComponent* Primitive)
{
	if (!Primitive)
	{
		return false;
	}
	// Hand frame from HandScene (+0xD0) ComponentToWorld. Axes are FVector::RightVector (0x1494BC370, negated for the right hand),
	// UpVector (0x1494BC310) and ForwardVector (0x1494BC340); the fallback for a degenerate projection is ZeroVector (0x1494BC2E0).
	const FTransform& HandTransform = HandScene->GetComponentTransform();
	const FQuat HandQuat = HandTransform.GetRotation();
	FVector TraceAxis = HandQuat.RotateVector(FVector::RightVector);
	if (!isLeftHand) // +0xEC
	{
		TraceAxis = -TraceAxis;
	}
	const FVector UpAxis = HandQuat.RotateVector(FVector::UpVector);
	const FVector ForwardAxis = HandQuat.RotateVector(FVector::ForwardVector);

	// 0x145760fd0: FCollisionQueryParams(FName("GrabEdgeCheck Trace"), bTraceComplex true, IgnoreActor = GetOwner()), then shipping clears
	// bTraceComplex (+0x10) and bReturnPhysicalMaterial (+0x13) directly.
	FCollisionQueryParams Params(FName(TEXT("GrabEdgeCheck Trace")), true, GetOwner());
	Params.bTraceComplex = false;
	Params.bReturnPhysicalMaterial = false;

	// 3 x 3 grid around the hand: 7 cm apart along Forward, 5 cm along Up, starting at -7 Forward / -6 Up.
	const FVector GridStart = HandTransform.GetLocation() - ForwardAxis * 3.5 - UpAxis * 3.5 - ForwardAxis * 3.5 - UpAxis * 2.5;
	const FVector TraceDelta = TraceAxis * 12.699999809265137; // (double)12.7f

	// Pass 1: the first grid probe along the hand's side that touches Primitive (UPrimitiveComponent::LineTraceComponent, vtable +0x9B0).
	FHitResult SurfaceHit;
	bool bTouched = false;
	for (int32 Row = 0; Row < 3 && !bTouched; ++Row)
	{
		for (int32 Column = 0; Column < 3; ++Column)
		{
			const FVector Start = GridStart + ForwardAxis * 7.0 * (double)Row + UpAxis * 5.0 * (double)Column;
			SurfaceHit = FHitResult();
			if (Primitive->LineTraceComponent(SurfaceHit, Start, Start + TraceDelta, Params))
			{
				bTouched = true;
				break;
			}
		}
	}
	if (!bTouched)
	{
		return false;
	}

	// Pass 2: the same grid laid onto the touched plane, traced back into it against the world (ECC_WorldStatic). When all nine probes
	// land on the same flat plane (within 2.5 cm, normals within 5 degrees) there is no edge to hold on to.
	const FVector Normal = SurfaceHit.Normal;
	const double PlaneDistance = FVector::DotProduct(SurfaceHit.ImpactPoint, Normal);
	const FVector PlaneForward = (ForwardAxis - Normal * FVector::DotProduct(ForwardAxis, Normal)).GetSafeNormal() * 7.0;
	const FVector PlaneUp = (UpAxis - Normal * FVector::DotProduct(UpAxis, Normal)).GetSafeNormal() * 5.0;
	const FVector BackTrace = Normal * 32.70000076293945; // (double)32.7f
	int32 NumFlat = 0;
	for (int32 Row = 0; Row < 3; ++Row)
	{
		for (int32 Column = 0; Column < 3; ++Column)
		{
			FVector Start = GridStart + PlaneForward * (double)Row + PlaneUp * (double)Column;
			const float Height = (float)(FVector::DotProduct(Normal, Start) - PlaneDistance);
			if (Height < 0.0000000099999999)
			{
				Start += Normal * (double)(float)(FMath::Abs(Height) + 1.0); // lift the probe in front of the plane
			}
			FHitResult Hit;
			if (GetWorld()->LineTraceSingleByChannel(Hit, Start, Start - BackTrace, ECC_WorldStatic, Params, FCollisionResponseParams::DefaultResponseParam)) // 0x14377e2d0
			{
				const float HitHeight = (float)(FVector::DotProduct(Normal, Hit.ImpactPoint) - PlaneDistance);
				if (FMath::Abs(HitHeight) < 2.5f && FVector::DotProduct(Normal, Hit.ImpactNormal) > 0.9961946948320953)
				{
					++NumFlat;
				}
			}
		}
	}
	return NumFlat < 9;
}
// shipping 0x1454a4970
FTransform UGrabComponent::ComputeGrabOffset(UGrabbableComponent* Grabbable)
{
	// Hand pose expressed in the grabbable owner's actor space, unit scale.
	const FTransform& OwnerTransform = Grabbable->GetOwner()->GetActorTransform();
	const FTransform& HandTransform = HandScene->GetComponentTransform();
	return FTransform(OwnerTransform.InverseTransformRotation(HandTransform.GetRotation()),
		OwnerTransform.InverseTransformPosition(HandTransform.GetTranslation()));
}

// shipping 0x1454bb3e0 (IDA-verified; 0xf60 bytes, almost all inlined FTransform::Inverse / multiply). GrabOffset (+0x120):
// - bFixedGrabPoint (+0x257): Inverse(Grabbable->GetRelativeTransform()), inverted back for the left hand (+0xEC);
// - otherwise the hand pose in the owner's space: HandScene (+0xD0) ComponentToWorld * Inverse(owner root ComponentToWorld, or Identity),
//   with FTransform's negative-scale (matrix) path.
// FTransform::Inverse returns Identity for a nearly-zero scale (the 1e-8 compares). Then the held object stops moving: primitive linear
// velocity 0 (vtable +0x708) and, for a UPropMovementComponent (0x145493250), Velocity / AngularVelocity 0 and bSimulationEnabled off.
void UGrabComponent::AttachGrabbable(UGrabbableComponent* Grabbable)
{
	if (Grabbable->bFixedGrabPoint)
	{
		GrabOffset = Grabbable->GetRelativeTransform().Inverse();
		if (isLeftHand)
		{
			GrabOffset = GrabOffset.Inverse();
		}
	}
	else
	{
		GrabOffset = HandScene->GetComponentTransform() * Grabbable->GetOwner()->GetActorTransform().Inverse();
	}

	AActor* GrabbableOwner = Grabbable->GetOwner();
	if (UPrimitiveComponent* Primitive = GrabbableOwner->FindComponentByClass<UPrimitiveComponent>())
	{
		Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector, false, NAME_None);
		if (UPropMovementComponent* PropMovement = GrabbableOwner->FindComponentByClass<UPropMovementComponent>())
		{
			PropMovement->Velocity = FVector::ZeroVector;        // +0xC0
			PropMovement->AngularVelocity = FVector::ZeroVector; // +0x4E0
			PropMovement->bSimulationEnabled = false;            // +0x252 &= ~0x04
		}
	}
}

// shipping 0x1454a8f10 (IDA-verified; the throw). Velocity from the controller's GetThrowVelocity 0x145510660 (history window
// activeGrabConfig->historyMaxTime and allowReleaseDampening when useHistory, else (double)0.002f and no dampening), in cm (x100,
// 0x1495DF4EC) and rotated by the pawn's actor rotation (UKismetMathLibrary::GreaterGreater_VectorRotator); plus the spin of the
// grab point around the object's origin. Fast throws are boosted toward throwSpeedMultiplier, then the three caps apply.
void UGrabComponent::DetachGrabbable(UGrabbableComponent* Grabbable, bool bStartingNewGrab)
{
	AActor* GrabbableOwner = Grabbable->GetOwner(); // +0x98, unchecked
	UPrimitiveComponent* Primitive = GrabbableOwner->FindComponentByClass<UPrimitiveComponent>();
	UPropMovementComponent* PropMovement = GrabbableOwner->FindComponentByClass<UPropMovementComponent>(); // 0x145493250
	FVector ControllerVelocity = FVector::ZeroVector;
	FVector AngularVelocity = FVector::ZeroVector;
	FVector ThrowVelocity = FVector::ZeroVector;
	const FVector OwnerLocation = GrabbableOwner->GetActorLocation();
	const FVector HandLocation = HandScene->GetComponentLocation(); // +0xD0

	AVRPlayerController* Controller = Pawn->vrController; // +0x1C30
	UGrabConfig* Config = Controller != nullptr ? Controller->activeGrabConfig.Get() : nullptr; // +0xAC8
	if (Config != nullptr)
	{
		const double TimeFromPast = Config->useHistory ? (double)Config->historyMaxTime : (double)0.002f;
		const bool bApplyDampening = Config->useHistory && Config->allowReleaseDampening;
		Controller->GetThrowVelocity(TimeFromPast, isLeftHand, bApplyDampening, ControllerVelocity, AngularVelocity);
		ControllerVelocity *= (double)100.0f; // 0x1495DF4EC (MomentumTransferRange, 100)
		const FVector WorldControllerVelocity = Pawn->GetActorRotation().RotateVector(ControllerVelocity);
		FVector Throw = (AngularVelocity ^ (HandLocation - OwnerLocation)) * (double)Config->angVelIntoLinVelThrowMulti
			+ WorldControllerVelocity * (double)Config->linVelThrowMulti;
		const double ThrowSpeed = Throw.Size();
		if (ThrowSpeed > ThrowBoostStartSpeed) // +0xB4
		{
			const float Boost = (((float)ThrowSpeed - ThrowBoostStartSpeed) / (ThrowBoostFullSpeed - ThrowBoostStartSpeed)) * (Config->throwSpeedMultiplier - 1.0f) + 1.0f;
			Throw *= (double)(Boost >= 1.0f ? FMath::Min(Boost, Config->throwSpeedMultiplier) : 1.0f);
		}
		Throw = Throw.GetClampedToMaxSize(MaxThrowContributionSpeed);                       // +0xAC (inline GetSafeNormal * cap)
		ThrowVelocity = Throw + Pawn->PawnVelocity.GetClampedToMaxSize(MaxPawnVelocityContribution); // +0xDF0, +0xB0
		ThrowVelocity = ThrowVelocity.GetClampedToMaxSize(MaxThrowSpeed);                   // +0xA8
	}

	if (Primitive != nullptr && !bStartingNewGrab)
	{
		if (PropMovement != nullptr)
		{
			PropMovement->bSimulationEnabled = true;          // +0x252 |= 0x04
			PropMovement->bShouldUpdate = true;               // +0x122
			PropMovement->Velocity = ThrowVelocity;           // +0xC0
			PropMovement->AngularVelocity = -AngularVelocity; // +0x4E0
		}
		else
		{
			Primitive->SetSimulatePhysics(true); // vtable +0x6A0
		}
		Primitive->SetPhysicsLinearVelocity(ThrowVelocity, false, NAME_None);               // vtable +0x708
		Primitive->SetPhysicsAngularVelocityInRadians(-AngularVelocity, false, NAME_None); // vtable +0x718
	}
	Grabbable->OnThrown.Broadcast(this, ThrowVelocity, -AngularVelocity); // +0x2D0 (0x1453261f0)
}

// shipping 0x145448600 (UA2PhysicsSync member in shipping)
void UGrabComponent::ClaimLocalPhysicsOwnership(UA2PhysicsSync* Sync)
{
	if (Sync->HasLocalAuthority())
	{
		return;
	}
	if (Sync->GetOwner()->GetLocalRole() != ROLE_Authority && Sync->primitiveComp)
	{
		Sync->primitiveComp->SetSimulatePhysics(Sync->bSavedSimulatePhysics);
		if (Sync->primitiveComp->BodyInstance.bNotifyRigidBodyCollision != Sync->bSavedNotifyRigidBodyCollision)
		{
			Sync->primitiveComp->SetNotifyRigidBodyCollision(Sync->bSavedNotifyRigidBodyCollision);
		}
	}
	Sync->LocalOwnerPingOverride = Sync->GetWorld()->TimeSeconds;
}

// ctor 0x145499b20 (shipping; UActorComponent() first). +0xA8..+0xB8 throw caps come from the header initializers.
UGrabComponent::UGrabComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	hapticScale = 1.f;       // +0xE8
	grabQueryRadius = 50.f;  // +0xF0
	// GrabOffset (+0x120) = identity (FTransform default ctor)
}
