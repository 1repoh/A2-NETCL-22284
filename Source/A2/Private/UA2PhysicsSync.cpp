// @reconstructed
// NOTE: done: ctor, GetLifetimeReplicatedProps, BeginPlay, EndPlay, TickComponent, SetComponentTickEnabled, all 4 UFUNCTIONs, SetOwnershipData (0x1454410f0).
// NOTE: left (IDA was offline): BuildLatestData 0x145425040, ApplyServerData 0x145415b30, the +0x178 container (sub_140FBE2D0/sub_140FDA4B0), UA2LODComponent +0xAC/+0xB0
// NOTE:   (non-reflected distance / in-range flag) used by the bForceLODSimOff check, the global bool qword_149C5CA08 (likely a CVar),
// NOTE:   BeginPlay's helper-collision setup (sub_145406830/sub_14379C3D0/sub_143CAC7E0/sub_143839BC0).
// NOTE: finding: the component registers itself into FA2PhysicsSyncFragment of its owner's UA2Entity Mass entity and turns off its own
// NOTE:   component tick; SetComponentTickEnabled toggles FA2PhysicsSyncTickDisabledTag instead (ticked by UA2PhysicsSyncProcessor).
// NOTE: finding: PhysicsSyncRepData is marked dirty via push model (sub_141e33770, rep index 2).
#include "UA2PhysicsSync.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "AVRPawn.h"
#include "APlayerRenderer.h"
#include "AA2PhysicsSyncHelper.h"
#include "UA2Entity.h"
#include "UA2LODComponent.h"
#include "UGrabbableComponent.h"
#include "UPropMovementComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SphereComponent.h"
#include "MassEntitySubsystem.h"
#include "MassEntityView.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

// shipping AA2PhysicsSyncHelper 0x1454416a0 (inlined here as a file helper; disassembled)
static void SetHelperSimulationEnabled(AA2PhysicsSyncHelper* Helper, bool bEnabled)
{
	Helper->PropMovement->bSimulationEnabled = bEnabled;
	Helper->PropMovement->bShouldUpdate = bEnabled;
	Helper->SphereComp->SetActive(bEnabled, false);
	Helper->PropMovement->SetComponentTickEnabled(bEnabled);
}

UA2PhysicsSync::UA2PhysicsSync()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	ForceLODSimOffAboveDistance = 3000.f;
	SleepBelowSpeed = 10.f;
	FullyThrownAboveDistance = 250.f;
	PossessionChangeAboveSpeed = 400.f;
	maxOverrideLocalOwnerPingSeconds = 0.5f;
	LerpCorrectionMinDistanceThreshold = 20.f;
	LerpCorrectionMaxDistanceThreshold = 400.f;
	catchupRate = 2.5f;
	maxExtrapolationTime = 0.5f;

	SetIsReplicatedByDefault(true); // sub_143728090(this, true)
}

void UA2PhysicsSync::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	// TODO(ida 0x1454256c0): the params struct has byte +8 set; probably bIsPushBased (property is marked dirty via push model).
	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2PhysicsSync, PhysicsSyncRepData, Params);
}

void UA2PhysicsSync::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	LODComponent = Cast<UA2LODComponent>(Owner->FindComponentByClass(UA2LODComponent::StaticClass()));
	grabbableComp = Cast<UGrabbableComponent>(Owner->FindComponentByClass(UGrabbableComponent::StaticClass()));
	propMovement = Cast<UPropMovementComponent>(Owner->FindComponentByClass(UPropMovementComponent::StaticClass()));
	primitiveComp = Cast<UPrimitiveComponent>(Owner->GetRootComponent());

	bool bRegisteredWithEntity = false;
	UA2Entity* Entity = Cast<UA2Entity>(Owner->FindComponentByClass(UA2Entity::StaticClass()));
	if (Entity && Entity->MassHandle.IsSet())
	{
		UMassEntitySubsystem* EntitySubsystem = Entity->GetWorld()->GetSubsystem<UMassEntitySubsystem>();
		if (EntitySubsystem && Entity->MassHandle.IsSet())
		{
			FMassEntityView View(EntitySubsystem->GetMutableEntityManager(), Entity->MassHandle);
			if (FA2PhysicsSyncFragment* Fragment = View.GetFragmentDataPtr<FA2PhysicsSyncFragment>())
			{
				Fragment->Component = this;
				UActorComponent::SetComponentTickEnabled(false);
				bRegisteredWithEntity = true;
			}
		}
	}
	if (!bRegisteredWithEntity)
	{
		UE_LOG(LogTemp, Error, TEXT("Init of physics sync failed on %s, no mass entity -- tick will not be enabled"), *Owner->GetName());
	}

	if (propMovement)
	{
		AddTickPrerequisiteComponent(propMovement);
	}

	if (primitiveComp)
	{
		bSavedSimulatePhysics = primitiveComp->BodyInstance.bSimulatePhysics;
		bSavedNotifyRigidBodyCollision = primitiveComp->BodyInstance.bNotifyRigidBodyCollision;
	}

	if (physicsSyncHelperClass && physicsSyncHelperClass->IsChildOf(AA2PhysicsSyncHelper::StaticClass()))
	{
		UWorld* World = GetWorld();
		if (World && World->GetNetMode() == NM_Client)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			const FVector SpawnLocation = Owner->GetActorLocation();
			physicsSyncHelper = World->SpawnActor<AA2PhysicsSyncHelper>(physicsSyncHelperClass.Get(), SpawnLocation, FRotator::ZeroRotator, SpawnParams);
			if (physicsSyncHelper)
			{
				// TODO(ida 0x145406830 / 0x14379c3d0 / 0x143cac7e0 / 0x143839bc0): fetches the owner's and the helper's primitive
				// components, runs an unidentified setup on both, disables physics + an unidentified body-instance flag on the helper's,
				// and when both are USphereComponents copies the sphere radius onto the helper's sphere (SetSphereRadius(..., true)).
				if (physicsSyncHelper->SphereComp)
				{
					physicsSyncHelper->SphereComp->SetSimulatePhysics(false);
				}
				SetHelperSimulationEnabled(physicsSyncHelper, false);
				AddTickPrerequisiteActor(physicsSyncHelper);
			}
			else
			{
				physicsSyncHelper = nullptr;
			}
		}
	}

	if (PhysicsSyncRepData.position.IsNearlyZero(0.0001f))
	{
		PhysicsSyncRepData.position = Owner->GetActorLocation();
	}

	if (Owner->GetLocalRole() != ROLE_Authority)
	{
		OnRep_Data();
	}
}

void UA2PhysicsSync::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (physicsSyncHelper)
	{
		GetWorld()->DestroyActor(physicsSyncHelper);
	}
}

void UA2PhysicsSync::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bFullyThrown && PhysicsSyncRepData.isHolding)
	{
		AActor* Owner = GetOwner();
		LastOwnershipTimestamp = PhysicsSyncRepData.timestamp;
		if (Owner->GetLocalRole() == ROLE_Authority)
		{
			Owner->ForceNetUpdate();
		}
	}

	bool bCheckThrowDistance = false;
	if (PhysicsSyncRepData.isHolding)
	{
		TimeSinceReleased = 0.0;
		bFullyThrown = false;
		bRecentlyHeld = true;
		TimeSinceHeld += GetWorld()->GetDeltaSeconds();
		bCheckThrowDistance = true;
	}
	else
	{
		if (TimeSinceReleased <= 0.0)
		{
			ReleaseTimestamp = PhysicsSyncRepData.timestamp;
		}
		TimeSinceHeld = 0.0;
		TimeSinceReleased += GetWorld()->GetDeltaSeconds();
		bRecentlyHeld = TimeSinceReleased <= 0.2000000029802322;
		bCheckThrowDistance = !bFullyThrown;
	}

	if (bCheckThrowDistance && !PhysicsSyncRepData.isHolding && PhysicsSyncRepData.owningActor)
	{
		const FVector Delta = GetOwner()->GetActorLocation() - PhysicsSyncRepData.owningActor->GetActorLocation();
		if (Delta.Size() >= FullyThrownAboveDistance)
		{
			bFullyThrown = true;
		}
	}

	if (propMovement->bSimulationEnabled)
	{
		SleepTimer = 0.f;
	}
	else
	{
		SleepTimer += DeltaTime;
	}

	if (HasLocalAuthority())
	{
		UPropMovementComponent* Movement = propMovement;
		if (bAllowSleep && Movement && Movement->bSimulationEnabled)
		{
			const float Threshold = SleepBelowSpeed;
			const FVector SurfaceSpin = Movement->AngularVelocity * Movement->EffectiveRadius;
			if (FMath::Abs(Movement->Velocity.X) <= Threshold && FMath::Abs(Movement->Velocity.Y) <= Threshold && FMath::Abs(Movement->Velocity.Z) <= Threshold
				&& FMath::Abs(SurfaceSpin.X) <= Threshold && FMath::Abs(SurfaceSpin.Y) <= Threshold && FMath::Abs(SurfaceSpin.Z) <= Threshold)
			{
				if (++SleepFrameCounter > SleepFramesThreshold)
				{
					Movement->bSimulationEnabled = false;
					// TODO(ida 0x140fda4b0): resets the +0x178 container
				}
			}
			else
			{
				SleepFrameCounter = 0;
			}
		}
		else
		{
			SleepFrameCounter = 0;
		}

		const FVector CurrentLocation = propMovement->UpdatedComponent->GetComponentLocation();
		if (propMovement->bSimulationEnabled
			|| PhysicsSyncRepData.simulationEnabled
			|| FMath::Abs(CurrentLocation.X - PhysicsSyncRepData.position.X) > 0.01099999994039536
			|| FMath::Abs(CurrentLocation.Y - PhysicsSyncRepData.position.Y) > 0.01099999994039536
			|| FMath::Abs(CurrentLocation.Z - PhysicsSyncRepData.position.Z) > 0.01099999994039536)
		{
			UWorld* World = GetWorld();
			if (World && World->GetNetMode() == NM_Client)
			{
				if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
				{
					LocalPawn->Server_SendPhysicsPropData(GetOwner(), BuildLatestData());
				}
			}
			else
			{
				ApplyServerData(BuildLatestData());
			}
		}
		return;
	}

	// TODO(ida 0x1454abeb0): grabbableComp non-reflected flag at +0x262 and object at +0x268: Fn(obj, true, true)

	switch (SyncMode)
	{
	case 1:
		if (currentHand)
		{
			GetOwner()->SetActorLocationAndRotation(currentHand->GetComponentLocation(), currentHand->GetComponentRotation());
		}
		break;

	case 2:
	{
		AActor* Owner = GetOwner();
		const FVector CurrentLocation = Owner->GetActorLocation();
		const FVector TargetLocation = PhysicsSyncRepData.position;
		if (FVector::DistSquared(TargetLocation, CurrentLocation) <= 62500.0)
		{
			const float Alpha = FMath::Min(DeltaTime * LerpToRepDataRate, 1.0f);
			const FVector NewLocation = CurrentLocation + (TargetLocation - CurrentLocation) * Alpha;
			const FQuat TargetQuat = PhysicsSyncRepData.rotation.Quaternion();
			const FQuat NewQuat = FQuat::Slerp(Owner->GetActorQuat(), TargetQuat, Alpha);
			Owner->SetActorLocationAndRotation(NewLocation, NewQuat.Rotator());
		}
		else
		{
			Owner->SetActorLocationAndRotation(TargetLocation, PhysicsSyncRepData.rotation.Quaternion(), false, nullptr, ETeleportType::TeleportPhysics);
		}
		break;
	}

	case 0:
		if (physicsSyncHelper && bLerpToHelper)
		{
			const FVector HelperLocation = physicsSyncHelper->GetActorLocation();
			const FVector NewLocation = FMath::VInterpTo(GetOwner()->GetActorLocation(), HelperLocation, DeltaTime, catchupRate);
			GetOwner()->SetActorLocation(NewLocation);
			if (FVector::Dist(NewLocation, HelperLocation) <= SnapToHelperDistance)
			{
				GetOwner()->SetActorLocation(HelperLocation);
				bLerpToHelper = false;
			}
		}
		break;

	default:
		break;
	}
}

void UA2PhysicsSync::SetComponentTickEnabled(bool bEnabled)
{
	UA2Entity* Entity = Cast<UA2Entity>(GetOwner()->FindComponentByClass(UA2Entity::StaticClass()));
	UMassEntitySubsystem* EntitySubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (!Entity || !Entity->MassHandle.IsSet() || !EntitySubsystem)
	{
		Super::SetComponentTickEnabled(bEnabled);
		return;
	}

	FMassEntityHandle Handle;
	if (UMassEntitySubsystem* EntityOwnerSubsystem = Entity->GetWorld()->GetSubsystem<UMassEntitySubsystem>())
	{
		FMassEntityView View(EntityOwnerSubsystem->GetMutableEntityManager(), Entity->MassHandle);
		Handle = View.GetEntity();
	}

	FMassEntityManager& EntityManager = EntitySubsystem->GetMutableEntityManager();
	// TODO(ida 0x14475d370 / 0x144745380): names inferred from usage (enabled -> remove the "tick disabled" tag).
	if (bEnabled)
	{
		EntityManager.RemoveTagFromEntity(Handle, FA2PhysicsSyncTickDisabledTag::StaticStruct());
	}
	else
	{
		EntityManager.AddTagToEntity(Handle, FA2PhysicsSyncTickDisabledTag::StaticStruct());
	}
}

void UA2PhysicsSync::SetOwnershipData(AActor* NewOwner, bool bIsHolding, bool bIsLeftHandHeld, double Timestamp)
{
	PhysicsSyncRepData.timestamp = Timestamp;
	PhysicsSyncRepData.owningActor = NewOwner;
	PhysicsSyncRepData.isHolding = bIsHolding;
	PhysicsSyncRepData.isLeftHandHeld = bIsLeftHandHeld;
	OwnershipChangeWorldTime = GetWorld()->TimeSeconds;
	LastOwnershipTimestamp = PhysicsSyncRepData.timestamp;
	AActor* Owner = GetOwner();
	if (Owner->GetLocalRole() == ROLE_Authority)
	{
		Owner->ForceNetUpdate();
	}
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PhysicsSync, PhysicsSyncRepData, this);
}

// shipping 0x145430a70 (from disassembly)
bool UA2PhysicsSync::HasLocalAuthority() const
{
	bool bResult = false;
	// Shipping calls UWorld::GetFirstPlayerController twice (0x145430ab9 null test, 0x145430ada ->Pawn compare).
	if (PhysicsSyncRepData.owningActor && GetWorld()->GetFirstPlayerController()
		&& PhysicsSyncRepData.owningActor == GetWorld()->GetFirstPlayerController()->GetPawn())
	{
		bResult = true;
	}
	else
	{
		// A local ownership claim (world time stored in LocalOwnerPingOverride) counts for maxOverrideLocalOwnerPingSeconds.
		bResult = LocalOwnerPingOverride > GetWorld()->TimeSeconds - maxOverrideLocalOwnerPingSeconds;
	}
	if (PhysicsSyncRepData.owningActor == nullptr && GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		bResult = true;
	}
	return bResult;
}

FReplicatedPhysicsObjectData UA2PhysicsSync::BuildLatestData() const
{
	// TODO(ida 0x145425040): builds the current physics state (timestamp/owner/transform/velocities/counters)
	return PhysicsSyncRepData;
}

void UA2PhysicsSync::ApplyServerData(const FReplicatedPhysicsObjectData& Data)
{
	// TODO(ida 0x145415b30): server/standalone path that stores Data into PhysicsSyncRepData
}

// native thunk 0x1452ef410, impl 0x145430b60
bool UA2PhysicsSync::IsOwningActor()
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (!LocalPawn)
	{
		return false;
	}
	AVRPawn* OwningPawn = Cast<AVRPawn>(PhysicsSyncRepData.owningActor);
	return OwningPawn == AVRPawn::GetLocalInstanceWithWorld(GetWorld());
}

// native thunk 0x1452ef7a0, impl 0x145436e20
void UA2PhysicsSync::OnRep_Data()
{
	// 0x145436e20: `test rcx, rcx` then bHasBegunPlay (+0x93 & 0x10); no RF_MirroredGarbage test, so this is not IsValid(this).
	if (this == nullptr || !HasBegunPlay())
	{
		return;
	}

	if (LocalOwnerPingOverride > 0.0f && AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
	{
		if (Cast<AVRPawn>(PhysicsSyncRepData.owningActor) == AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
		{
			LocalOwnerPingOverride = -1.0f;
		}
	}

	if (HasLocalAuthority() || bAllowAuthorityOverride)
	{
		if (GetOwner()->GetLocalRole() != ROLE_Authority && primitiveComp)
		{
			primitiveComp->SetSimulatePhysics(bSavedSimulatePhysics);
			if (primitiveComp->BodyInstance.bNotifyRigidBodyCollision != bSavedNotifyRigidBodyCollision)
			{
				primitiveComp->SetNotifyRigidBodyCollision(bSavedNotifyRigidBodyCollision);
			}
		}
		return;
	}

	if (GetOwner()->GetLocalRole() != ROLE_Authority && primitiveComp)
	{
		primitiveComp->SetSimulatePhysics(false);
		if (primitiveComp->BodyInstance.bNotifyRigidBodyCollision)
		{
			primitiveComp->SetNotifyRigidBodyCollision(false);
		}
	}

	AVRPawn* OwningPawn = Cast<AVRPawn>(PhysicsSyncRepData.owningActor);
	bool bOwnerChanged = false;
	if (PhysicsSyncRepData.owningActor != currentOwner)
	{
		LastHitsCount = 0;
		bOwnerChanged = true;
		currentOwner = PhysicsSyncRepData.owningActor;
	}

	bool bLODSimOff = bForceLODSimOff;
	if (!bLODSimOff && LODComponent)
	{
		// TODO(UA2LODComponent non-reflected +0xAC float distance / +0xB0 bool): shipping sets bLODSimOff when
		// ForceLODSimOffAboveDistance < LODComponent[+0xAC] || !LODComponent[+0xB0].
	}
	bool bSimOff = false;
	// TODO(ida qword_149C5CA08): global bool (likely a CVar) that disables LOD sim-off when set
	bSimOff = bLODSimOff;

	if (OwningPawn && PhysicsSyncRepData.isHolding && OwningPawn->GetRenderer())
	{
		if (propMovement)
		{
			propMovement->bSimulationEnabled = false;
		}
		if (physicsSyncHelper)
		{
			SetHelperSimulationEnabled(physicsSyncHelper, false);
		}
		if (primitiveComp)
		{
			primitiveComp->Deactivate();
		}
		currentHand = PhysicsSyncRepData.isLeftHandHeld ? OwningPawn->GetRenderer()->lHand : OwningPawn->GetRenderer()->rHand;
		bLerpToHelper = false;
		SyncMode = 1;
		return;
	}

	if (!PhysicsSyncRepData.simulationEnabled || bSimOff)
	{
		if (propMovement)
		{
			propMovement->bSimulationEnabled = false;
		}
		if (physicsSyncHelper)
		{
			SetHelperSimulationEnabled(physicsSyncHelper, false);
		}
		if (primitiveComp)
		{
			primitiveComp->Deactivate();
		}
		SyncMode = 2;
		return;
	}

	if (!propMovement)
	{
		return;
	}

	propMovement->bSimulationEnabled = true;
	propMovement->bShouldUpdate = true;
	if (primitiveComp)
	{
		primitiveComp->Activate(false);
	}

	float ExtrapolationTime = 0.f;
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client && AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
	{
		const float Diff = (float)AVRPawn::GetLocalInstanceWithWorld(GetWorld())->GetDiffFromServerTime(PhysicsSyncRepData.timestamp);
		ExtrapolationTime = FMath::Max(FMath::Min(maxExtrapolationTime, Diff), 0.f);
	}

	FVector SimulatedLocation = PhysicsSyncRepData.position;
	if (physicsSyncHelper)
	{
		if (propMovement->bSimulationEnabled)
		{
			SetHelperSimulationEnabled(physicsSyncHelper, true);
		}
		AA2PhysicsSyncHelper* Helper = physicsSyncHelper;
		UPropMovementComponent* Src = propMovement;
		UPropMovementComponent* Dst = Helper->PropMovement;
		Dst->bShouldUpdate = Src->bShouldUpdate;
		Helper->SetActorLocationAndRotation(PhysicsSyncRepData.position, PhysicsSyncRepData.rotation);
		Dst->Velocity = PhysicsSyncRepData.velocity;
		Dst->AngularVelocity = PhysicsSyncRepData.angVelocity;
		Dst->GravityScale = Src->GravityScale;
		Dst->Restitution = Src->Restitution;
		Dst->Friction = Src->Friction;
		Dst->bBounceAngleAffectsFriction = Src->bBounceAngleAffectsFriction;
		Dst->bFrictionAffectsBounceDirection = Src->bFrictionAffectsBounceDirection;
		Dst->RestitutionFactorSpeedCurve = Src->RestitutionFactorSpeedCurve;
		Dst->RollingBounceSpeedThreshold = Src->RollingBounceSpeedThreshold;
		Dst->PreviousRollingNormal = Src->PreviousRollingNormal;
		Dst->PreviousHitNormal = Src->PreviousHitNormal;
		Dst->PreviousHitTime = Src->PreviousHitTime;
		Dst->bUseSlidingFriction = Src->bUseSlidingFriction;
		Dst->gravityComponent = Src->gravityComponent;
		Dst->MaxSpeed = Src->MaxSpeed;
		Dst->MaxAngularSpeed = Src->MaxAngularSpeed;
		Dst->EffectiveDrag = Src->EffectiveDrag;
		Dst->MaxDragAcceleration = Src->MaxDragAcceleration;
		Dst->AngularDamping = Src->AngularDamping;
		Dst->AngularDampingWhenStopped = Src->AngularDampingWhenStopped;
		Dst->CrossSpinAngularDecayFactor = Src->CrossSpinAngularDecayFactor;
		Dst->bApplyMagnusEffect = Src->bApplyMagnusEffect;
		Dst->MagnusEffectFactor = Src->MagnusEffectFactor;
		Dst->BounceMode = Src->BounceMode;
		Dst->MassDistribution = Src->MassDistribution;
		Dst->MomentOfInertia = Src->MomentOfInertia;
		Dst->EffectiveMass = Src->EffectiveMass;
		Dst->EffectiveRadius = Src->EffectiveRadius;
		Dst->RollingFriction = Src->RollingFriction;
		Dst->KineticFriction = Src->KineticFriction;
		Dst->StaticFriction = Src->StaticFriction;
		Dst->FrictionBounceScale = Src->FrictionBounceScale;
		Dst->SpinBounceFrictionScale = Src->SpinBounceFrictionScale;
		Dst->CrossSpinCurveStrength = Src->CrossSpinCurveStrength;
		// Extrapolate the helper forward by the server time difference.
		Dst->TickComponent(ExtrapolationTime, LEVELTICK_ViewportsOnly, nullptr);
		SimulatedLocation = Helper->GetActorLocation();
	}

	AActor* Owner = GetOwner();
	const float Distance = (SimulatedLocation - Owner->GetActorLocation()).Size();
	bool bNeedsCorrection = Distance > LerpCorrectionMinDistanceThreshold;
	if (Distance > LerpCorrectionMaxDistanceThreshold)
	{
		bNeedsCorrection = true;
	}
	const bool bWithinLerpRange = Distance <= LerpCorrectionMaxDistanceThreshold;
	if (currentHand)
	{
		currentHand = nullptr;
		bNeedsCorrection = true;
	}

	if (LastHitsCount < PhysicsSyncRepData.hitsCount)
	{
		// TODO(ADiscEntity non-reflected float at +0x314): raised to the current world time when the owner is an ADiscEntity.
		bNeedsCorrection = true;
		LastHitsCount = PhysicsSyncRepData.hitsCount;
	}

	const bool bForceUpdate = bNeedsCorrection || bOwnerChanged;
	const bool bWasStopped = propMovement->Velocity.IsNearlyZero(0.0001f);
	const bool bIsStopped = PhysicsSyncRepData.velocity.IsNearlyZero(0.0001f);
	const bool bChanged = bForceUpdate || (bIsStopped != bWasStopped);

	if ((SyncMode != 0 || bChanged) && !currentHand)
	{
		if (!bWithinLerpRange || !physicsSyncHelper)
		{
			Owner->SetActorLocationAndRotation(PhysicsSyncRepData.position, PhysicsSyncRepData.rotation);
		}
		if (propMovement)
		{
			propMovement->Velocity = PhysicsSyncRepData.velocity;
			propMovement->AngularVelocity = PhysicsSyncRepData.angVelocity;
		}
		if (bWithinLerpRange && physicsSyncHelper)
		{
			bLerpToHelper = true;
			SyncMode = 0;
			return;
		}
		if (propMovement)
		{
			propMovement->TickComponent(ExtrapolationTime, LEVELTICK_ViewportsOnly, nullptr);
		}
	}
	SyncMode = 0;
}

// native thunk 0x1452f0060, impl 0x14543e2b0
void UA2PhysicsSync::SendLatestData()
{
	if (!propMovement->bSimulationEnabled && !PhysicsSyncRepData.simulationEnabled)
	{
		const FVector Location = propMovement->UpdatedComponent->GetComponentLocation();
		if (FMath::Abs(Location.X - PhysicsSyncRepData.position.X) <= 0.01099999994039536
			&& FMath::Abs(Location.Y - PhysicsSyncRepData.position.Y) <= 0.01099999994039536
			&& FMath::Abs(Location.Z - PhysicsSyncRepData.position.Z) <= 0.01099999994039536)
		{
			return;
		}
	}

	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client)
	{
		if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
		{
			LocalPawn->Server_SendPhysicsPropData(GetOwner(), BuildLatestData());
		}
	}
	else
	{
		ApplyServerData(BuildLatestData());
	}
}

// native thunk 0x1452f0080
void UA2PhysicsSync::ServerReclaimOwnership()
{
	SetOwnershipData(nullptr, false, false, PhysicsSyncRepData.timestamp);
}
