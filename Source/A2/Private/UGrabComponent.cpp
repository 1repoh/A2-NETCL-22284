// @reconstructed
// NOTE: Done: GetGrabbedObject (inline thunk 0x1434b6c80), ForceRelease (0x1454abeb0), ProcessRelease (0x1454bd460),
// NOTE: ProcessGrab (0x1454bcae0), TryGrab (0x1454d1240), ReleaseGrabbed (0x1454d14e0), GrabOrSwap (0x1454abe20).
// NOTE: Done (bin1 #4): FindOverrideGrabbable 0x1454bb270, FindBestGrabbable 0x1454bae40, GetGrabbableForPrimitive 0x1454ad800,
// NOTE: ComputeGrabOffset 0x1454a4970, ClaimLocalPhysicsOwnership 0x145448600; IsOwningActor is a direct call (friend grant).
// NOTE: Left (TODO bodies): AttachGrabbable 0x1454bb3e0, DetachGrabbable 0x1454a8f10, CanReachPrimitive 0x1454b2250 (line traces);
// NOTE: AVRPawn climb begin/end 0x1454dd820 / 0x1454e7470 (not declared by AVRPawn). Done (bin1 #5): grabbable +0x260 bIsPooledGrabbable (pool return, child skip).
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
		// TODO(ida 0x1454dd820): AVRPawn climb-begin check (Pawn, grabbable, this), not declared on AVRPawn. Shipping returns false
		// here when it fails; until it is reconstructed the climb is treated as failed.
		const bool bClimbStarted = false;
		if (!bClimbStarted)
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
		// TODO(ida 0x1454e7470): AVRPawn climb-end (Pawn, this, bStartingNewGrab), not declared on AVRPawn.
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
	// TODO(ida 0x1454b2250): builds hand-space axes from HandScene's world rotation (FVector Forward/Right/Up constants
	// 0x1494BC370 / 0x1494BC310 / 0x1494BC340, mirrored when !isLeftHand), then runs UWorld::LineTraceSingleByChannel probes
	// (FCollisionQueryParams from 0x143700fd0) toward Primitive and returns whether one reaches it. Only called when
	// bRequireGrabLineOfSight (+0x198) is set. Not reconstructed: treated as reachable.
	return true;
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

// shipping 0x1454bb3e0
void UGrabComponent::AttachGrabbable(UGrabbableComponent* Grabbable)
{
	// TODO(ida 0x1454bb3e0): attach / physics-hold setup for a non-climbable grab (size 0xf60). When the grabbable's
	// bFixedGrabPoint (+0x257) is set, GrabOffset (+0x120) = inverse of Grabbable->GetRelativeTransform() (re-inverted when
	// isLeftHand); otherwise it is derived from HandScene and the owner's root transform. Rest not reconstructed yet.
	(void)Grabbable;
}

// shipping 0x1454a8f10
void UGrabComponent::DetachGrabbable(UGrabbableComponent* Grabbable, bool bStartingNewGrab)
{
	// TODO(ida 0x1454a8f10): release of a non-climbable grab (size 0x8a9; uses UPrimitiveComponent and UPropMovementComponent,
	// 0x145493250 = owner->FindComponentByClass<UPropMovementComponent>()).
	(void)Grabbable;
	(void)bStartingNewGrab;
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
