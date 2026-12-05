// @reconstructed
// NOTE: UPropMovementComponent is a game fork of UProjectileMovementComponent (same virtual order, with throttling removed and
// NOTE: rolling/sliding/Magnus/drag physics added). Shipping vtable: 181 SetVelocityInLocalSpace, 182 SetVelocityInWorldSpace,
// NOTE: 183 CheckStillInWorld, 184 ComputeRollingFrictionVelocity, 185 ComputeVelocity, 186 ShouldUseSubStepping,
// NOTE: 187 SetInterpolatedComponent, 188 MoveInterpolationTarget, 189 ResetInterpolation, 190 HandleBlockingHit,
// NOTE: 191 HandleDeflection, 192 HandleSliding, 193 ComputeBounceResult, 194 ComputeMoveDelta, 195 ComputeAcceleration,
// NOTE: 196 ComputeHomingAcceleration, 197 TickInterpolation.
// NOTE: done: ctor, all 9 UFUNCTIONs, PostLoad, Activate, Deactivate, InitializeComponent, OnComponentDestroyed, GetGravityZ,
// NOTE: GetMaxSpeed, UpdateTickRegistration, HandleImpact, slots 181-189, 190, 194-196.
// NOTE: left (TODO): BeginPlay (0x1453df6a0, 0x129e bytes), TickComponent (0x1453fd770, 0x2e08), EndPlay (partial),
// NOTE: HandleDeflection (191, 0x1453ebc80), HandleSliding (192, 0x1453ec680), ComputeBounceResult (193, 0x1453e3cb0, huge),
// NOTE: TickInterpolation (197, 0x145401800), GetGravityAcceleration (0x1453ea680). IDA was offline during this pass, so
// NOTE: several engine callees are identified from engine source and context only (marked TODO(ida ...)).
// NOTE: Log category global 0x149c5c860 = LogProjectileMovement (shipping source: GeneralComponents/PropMovementComponent.cpp).
#include "UPropMovementComponent.h"
#include "UA2LODComponent.h"
#include "AAxGameState.h"
#include "ADiscEntity.h"
#include "UA2GravityComponent.h"
#include "UBallSpawnerComponent.h"
#include "UPropMovementManagerComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "GameFramework/DamageType.h"
#include "GameFramework/WorldSettings.h"

DEFINE_LOG_CATEGORY_STATIC(LogProjectileMovement, Log, All);

// ctor 0x1453d8500 (parent built with FObjectInitializer::Get() -> default ctor)
UPropMovementComponent::UPropMovementComponent()
{
	bShouldUpdate = true;
	isSphere = true;
	bounces = 0;
	hits = 0;
	BallSimManager = nullptr;
	bInterpolationComplete = true;
	bSuspendTickRegistration = false;
	Velocity = FVector::ZeroVector;

	bUpdateOnlyIfRendered = false;
	bComponentShouldUpdatePhysicsVolume = false;
	bWantsInitializeComponent = true;

	bInitialVelocityInLocalSpace = true;
	bForceSubStepping = false;
	bSimulationEnabled = true;
	bSweepCollision = true;

	bIsSliding = false;
	bInterpMovement = false;
	bInterpRotation = false;
	InterpLocationTime = 0.100f;
	InterpRotationTime = 0.050f;
	InterpLocationMaxLagDistance = 300.0f;
	InterpLocationSnapToTargetDistance = 500.0f;

	bGravityEnabled = true;
	GravityScale = 1.f;
	GlobalGravityScale = 1.f;
	RollingGravityMultiplier = 1.f;

	BounceMode = EPropBouncePhysicsMode::NoSlipFrictionalBounces;
	MassDistribution = EPropMassMode::Shell;
	KineticFriction = 0.5f;
	StaticFriction = 0.8f;
	CrossSpinCurveStrength = 0.001f;
	CrossSpinAngularDecayFactor = 5.f;

	bUseSlidingFriction = false;
	bUseSurfacePhysicsMaterials = true;
	bUnknown259 = true;
	UnknownFloat25C = 0.011f;

	EffectiveDrag = 0.f;
	Restitution = 0.6f;
	Friction = 0.5f;
	RollingFriction = 0.05f;
	MinFrictionFraction = 0.f;
	RollingBounceSpeedThreshold = 50.f;
	RollingBufferSpeed = 1.f;
	RollingBufferDistance = 5.f;

	bApplyMagnusEffect = false;
	MagnusEffectFactor = 1.f;
	AngularDamping = 0.01f;
	AngularDampingWhenStopped = 10.f;
	AirDensity = 1.204e-06f;
	EffectiveRadius = 50.f;
	EffectiveMass = 0.6f;

	HomingAccelerationMagnitude = 0.f;
	MaxSimulationTimeStep = 0.05f;
	MaxSimulationIterations = 4;
	BounceAdditionalIterations = 1;

	bBounceAngleAffectsFriction = false;
	bIsRolling = false;
	PreviousHitTime = 1.f;
	PreviousHitNormal = FVector::UpVector;
	PreviousRollingNormal = FVector::UpVector;

	bTickWithSubsystem = false;
	MaxAngularSpeed = 0.f;
	FrictionBounceScale = 1.f;
	SpinBounceFrictionScale = 1.f;
	RollingNormalAlignmentThresholdDegrees = 10.f;
	RollingNormalAlignmentDotThreshold = 0.9848f;
}

// slot 20, thunk to 0x1437a2230
void UPropMovementComponent::PostLoad()
{
	// TODO(ida 0x1437a2230): shipping tail-calls this; presumably the parent PostLoad.
	Super::PostLoad();
}

// slot 88 0x1453dbad0
void UPropMovementComponent::Activate(bool bReset)
{
	if (bReset || ShouldActivate())
	{
		// 0x143727420 = SetActiveFlag. Unlike the engine, SetComponentTickEnabled is not called.
		SetActiveFlag(true);
		OnComponentActivated.Broadcast(this, bReset);
	}
}

// slot 89 0x1453e7890
void UPropMovementComponent::Deactivate()
{
	if (!ShouldActivate())
	{
		SetActiveFlag(false);
		OnComponentDeactivated.Broadcast(this);
	}
	if (!IsActive())
	{
		StopMovementImmediately();
	}
}

// slot 116 0x1453ee5c0 (same as UProjectileMovementComponent::InitializeComponent, plus safe-move setup)
void UPropMovementComponent::InitializeComponent()
{
	Super::InitializeComponent();

	if (Velocity.SizeSquared() > 0.f)
	{
		// InitialSpeed > 0 overrides initial velocity magnitude.
		if (InitialSpeed > 0.f)
		{
			Velocity = Velocity.GetSafeNormal() * InitialSpeed;
		}

		if (bInitialVelocityInLocalSpace)
		{
			SetVelocityInLocalSpace(Velocity);
		}

		if (bRotationFollowsVelocity && UpdatedComponent)
		{
			FRotator DesiredRotation = Velocity.Rotation();
			if (bRotationRemainsVertical)
			{
				DesiredRotation.Pitch = 0.f;
				DesiredRotation.Yaw = FRotator::NormalizeAxis(DesiredRotation.Yaw);
				DesiredRotation.Roll = 0.f;
			}
			UpdatedComponent->SetWorldRotation(DesiredRotation);
		}

		UpdateComponentVelocity();

		if (UpdatedPrimitive && UpdatedPrimitive->IsSimulatingPhysics())
		{
			UpdatedPrimitive->SetPhysicsLinearVelocity(Velocity);
		}
	}

	// 0x1454c9350: FSafeMoveUtil init(int at +0x08 = 0, UpdatedPrimitive at +0x10 = UpdatedPrimitive)
	safeMoveUtil.UpdatedPrimitive = UpdatedPrimitive;
}

// slot 118 0x1453df6a0
void UPropMovementComponent::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x1453df6a0): 0x129e bytes. Uses UA2Config world subsystem, AAxGameState (prop manager registration),
	// finds the owner's UA2GravityComponent / UA2LODComponent, computes RollingNormalAlignmentDotThreshold with acosf/cos,
	// and fills the 19 non-reflected {key, FString} debug/stat entries at +0x270..+0x4D0.
}

// slot 119 0x1453e86b0
void UPropMovementComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// TODO(ida 0x1453d01f0 / 0x14548d5c0): looks up an object from World+0x1D8 and unregisters this component from it.
	if (LODComponent)
	{
		LODComponent->UnregisterChild(this); // 0x1454d1c80 (0x1453e8710, IA2LODChild this+0x110; mc helper #23)
	}
	Super::EndPlay(EndPlayReason);
	if (EndPlayReason != EEndPlayReason::Quit)
	{
		// TODO(ida 0x145404b90): called once per entry for the 19 {key, FString} entries at +0x270 (stride 0x20).
	}
}

// slot 121 0x1453fd770
void UPropMovementComponent::TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// TODO(ida 0x1453fd770): 0x2e08-byte sub-stepping simulation loop (UProjectileMovementComponent::TickComponent fork with
	// rolling, sliding and angular velocity integration).
}

// slot 141 0x1453f0310
void UPropMovementComponent::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	Super::OnComponentDestroyed(bDestroyingHierarchy);

	if (bTickWithSubsystem)
	{
		if (AActor* Owner = GetOwner())
		{
			if (UWorld* World = Owner->GetWorld())
			{
				AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState());
				if (GameState && GameState->PropMovementManagerComponent)
				{
					// TODO(ida 0x1454043a0): GameState->PropMovementManagerComponent-><Unregister>(this)
				}
			}
		}
	}
}

// slot 149 0x1453ea890
float UPropMovementComponent::GetGravityZ() const
{
	if (bGravityEnabled && GravityScale != 0.f && GlobalGravityScale != 0.f)
	{
		return Super::GetGravityZ() * GravityScale * GlobalGravityScale;
	}
	return 0.f;
}

// slot 158 0x145405790
void UPropMovementComponent::UpdateTickRegistration()
{
	if (!bTickWithSubsystem && bAutoUpdateTickRegistration && !bSuspendTickRegistration)
	{
		if (bInterpolationComplete)
		{
			Super::UpdateTickRegistration();
		}
		else
		{
			SetComponentTickEnabled(true);
		}
	}
}

// slot 159 0x1453ec160
void UPropMovementComponent::HandleImpact(const FHitResult& Hit, float TimeSlice, const FVector& MoveDelta)
{
	++bounces;
	const FVector OldVelocity = Velocity;
	Velocity = ComputeBounceResult(Hit, TimeSlice, MoveDelta);
	if (!bIsRolling)
	{
		OnBounce.Broadcast(Hit, OldVelocity);
	}
	else
	{
		LastRollingHit = Hit;
	}
	Velocity = LimitVelocity(Velocity);
}

// thunk 0x145405820
bool UPropMovementComponent::IsGravityEnabled() const
{
	return bGravityEnabled;
}

// thunk 0x145405850
bool UPropMovementComponent::IsInterpolationComplete() const
{
	return bInterpolationComplete || !bInterpMovement;
}

// thunk 0x1437b3fb0, impl 0x14379e0f0
FVector UPropMovementComponent::LimitVelocity(const FVector& NewVelocity) const
{
	FVector Result = NewVelocity;
	const float CurrentMaxSpeed = GetMaxSpeed();
	if (CurrentMaxSpeed > 0.f)
	{
		Result = Result.GetClampedToMaxSize(CurrentMaxSpeed);
	}
	return ConstrainDirectionToPlane(Result);
}

// thunk 0x145405890 -> slot 188, impl 0x1453efda0
void UPropMovementComponent::MoveInterpolationTarget(const FVector& NewLocation, const FRotator& NewRotation)
{
	if (!UpdatedComponent)
	{
		return;
	}

	if (bInterpMovement)
	{
		if (USceneComponent* InterpComponent = GetInterpolatedComponent())
		{
			// Avoid moving the child, it will interpolate later
			const FRotator InterpRelativeRotation = InterpComponent->GetRelativeRotation();
			FScopedPreventAttachedComponentMove ScopedChildNoMove(InterpComponent);

			// Update interp offset
			const FVector OldLocation = UpdatedComponent->GetComponentLocation();
			const FVector NewToOldVector = (OldLocation - NewLocation);
			InterpLocationOffset += NewToOldVector;

			// Enforce distance limits
			if (NewToOldVector.SizeSquared() > FMath::Square(InterpLocationSnapToTargetDistance))
			{
				InterpLocationOffset = FVector::ZeroVector;
			}
			else if (InterpLocationOffset.SizeSquared() > FMath::Square(InterpLocationMaxLagDistance))
			{
				InterpLocationOffset = InterpLocationMaxLagDistance * InterpLocationOffset.GetSafeNormal();
			}

			if (bInterpRotation)
			{
				const FQuat OldRotation = UpdatedComponent->GetComponentQuat();
				InterpRotationOffset = (NewRotation.Quaternion().Inverse() * OldRotation) * InterpRotationOffset;
			}
			else
			{
				InterpComponent->SetUsingAbsoluteRotation(false);
				InterpComponent->SetRelativeRotation_Direct(InterpRelativeRotation);
				InterpRotationOffset = FQuat::Identity;
			}

			UpdatedComponent->SetRelativeLocationAndRotation(NewLocation, NewRotation);
			bInterpolationComplete = false;
			return;
		}

		ResetInterpolation();
		bInterpolationComplete = true;
	}

	UpdatedComponent->SetRelativeLocationAndRotation(NewLocation, NewRotation);
}

// thunk 0x145405980 -> slot 189, impl 0x1453f43a0
void UPropMovementComponent::ResetInterpolation()
{
	if (USceneComponent* InterpComponent = GetInterpolatedComponent())
	{
		InterpComponent->SetRelativeLocationAndRotation(InterpInitialLocationOffset, InterpInitialRotationOffset);
	}

	InterpLocationOffset = FVector::ZeroVector;
	InterpRotationOffset = FQuat::Identity;
	bInterpolationComplete = true;
}

// thunk 0x1454059a0
void UPropMovementComponent::SetGravityEnabled(uint8 enable)
{
	bGravityEnabled = enable & 1;
}

// thunk 0x145405a30 -> slot 187, impl 0x1453f5200
void UPropMovementComponent::SetInterpolatedComponent(USceneComponent* Component)
{
	if (Component == GetInterpolatedComponent())
	{
		return;
	}

	ResetInterpolation();
	if (Component)
	{
		InterpolatedComponentPtr = Component;
		InterpInitialLocationOffset = Component->GetRelativeLocation();
		InterpInitialRotationOffset = Component->GetRelativeRotation().Quaternion();
		bInterpolationComplete = false;
	}
	else
	{
		InterpolatedComponentPtr = nullptr;
		InterpInitialLocationOffset = FVector::ZeroVector;
		InterpInitialRotationOffset = FQuat::Identity;
		bInterpolationComplete = true;
	}
}

// thunk 0x1437b98e0 -> slot 181, impl 0x1437a9cb0
void UPropMovementComponent::SetVelocityInLocalSpace(const FVector& NewVelocity)
{
	if (UpdatedComponent)
	{
		Velocity = UpdatedComponent->GetComponentToWorld().TransformVectorNoScale(NewVelocity);
	}
}

// thunk 0x145405ac0 -> slot 182, impl 0x1453f5960
void UPropMovementComponent::SetVelocityInWorldSpace(const FVector& NewVelocity)
{
	if (UpdatedComponent)
	{
		Velocity = NewVelocity;
	}
}

// slot 183 0x1453e3460
bool UPropMovementComponent::CheckStillInWorld()
{
	if (!UpdatedComponent)
	{
		return false;
	}

	const UWorld* MyWorld = GetWorld();
	if (!MyWorld)
	{
		return false;
	}

	// check the variations of KillZ
	AWorldSettings* WorldSettings = MyWorld->GetWorldSettings(true);
	if (!WorldSettings->AreWorldBoundsChecksEnabled())
	{
		return true;
	}
	AActor* ActorOwner = UpdatedComponent->GetOwner();
	if (!IsValid(ActorOwner))
	{
		return false;
	}
	if (ActorOwner->GetActorLocation().Z < WorldSettings->KillZ)
	{
		// Heart balls are respawned by their spawner instead of being killed.
		ADiscEntity* Disc = Cast<ADiscEntity>(ActorOwner);
		if (Disc && Disc->bIsHeartBall && Disc->Spawner)
		{
			Disc->Spawner->ResetHeartBall_Server();
		}
		else
		{
			const UDamageType* DmgType = WorldSettings->KillZDamageType ? WorldSettings->KillZDamageType->GetDefaultObject<UDamageType>() : GetDefault<UDamageType>();
			ActorOwner->FellOutOfWorld(*DmgType);
		}
		return false;
	}
	// Check if box has poked outside the world
	else if (UpdatedComponent && UpdatedComponent->IsRegistered())
	{
		const FBox& Box = UpdatedComponent->Bounds.GetBox();
		if (Box.Min.X < -HALF_WORLD_MAX || Box.Max.X > HALF_WORLD_MAX ||
			Box.Min.Y < -HALF_WORLD_MAX || Box.Max.Y > HALF_WORLD_MAX ||
			Box.Min.Z < -HALF_WORLD_MAX || Box.Max.Z > HALF_WORLD_MAX)
		{
			UE_LOG(LogProjectileMovement, Warning, TEXT("%s is outside the world bounds!"), *ActorOwner->GetName());
			ActorOwner->OutsideWorldBounds();
			// not safe to use physics or collision at this point
			ActorOwner->SetActorEnableCollision(false);
			bSimulationEnabled = false;
			return false;
		}
	}
	return true;
}

// slot 184 0x1453dc030 (name from behavior: removes tangential velocity by a Coulomb-style friction amount while rolling)
FVector UPropMovementComponent::ComputeRollingFrictionVelocity(const FVector& InVelocity, const FVector& Normal, float FrictionCoefficient, float DeltaTime) const
{
	if (!bIsRolling)
	{
		return InVelocity;
	}

	FVector Result = InVelocity;
	const FVector Gravity = GetGravityAcceleration();
	const float GravityIntoSurface = Normal | Gravity;
	if (GravityIntoSurface < 0.f)
	{
		const float NormalAcceleration = (GravityIntoSurface * Normal).Size() * FrictionCoefficient;
		FVector Tangential = InVelocity - Normal * (InVelocity | Normal);
		const double TangentialSpeed = Tangential.Size();
		if (TangentialSpeed > 0.0)
		{
			if (TangentialSpeed >= NormalAcceleration * DeltaTime)
			{
				Tangential = Tangential.GetUnsafeNormal() * (NormalAcceleration * DeltaTime);
			}
			Result = InVelocity - Tangential;
		}
	}
	return Result;
}

// slot 185 0x1453e6270
FVector UPropMovementComponent::ComputeVelocity(FVector InitialVelocity, float DeltaTime) const
{
	// v = v0 + a*t
	const FVector Acceleration = ComputeAcceleration(InitialVelocity, DeltaTime);
	const FVector NewVelocity = InitialVelocity + (Acceleration * DeltaTime);
	return LimitVelocity(NewVelocity);
}

// slot 186 0x1453f65f0
bool UPropMovementComponent::ShouldUseSubStepping() const
{
	if (bForceSubStepping)
	{
		return true;
	}

	float GravityZ;
	if (IsValid(gravityComponent))
	{
		// 0x143507c80 = UA2GravityComponent::GetGravityScale (impl of the GetGravityScale/LuauGetStrength thunks).
		GravityZ = gravityComponent->GetGravityScale() * GravityScale * GlobalGravityScale;
	}
	else
	{
		GravityZ = GetGravityZ();
	}
	return GravityZ != 0.f || (bIsHomingProjectile && HomingTargetComponent.IsValid());
}

// slot 190 0x1453eb7f0
UPropMovementComponent::EHandleBlockingHitResult UPropMovementComponent::HandleBlockingHit(const FHitResult& InHit, float TimeTick, const FVector& MoveDelta, float& SubTickTimeRemaining)
{
	// Shipping edits the hit result in place.
	FHitResult& Hit = const_cast<FHitResult&>(InHit);

	AActor* ActorOwner = UpdatedComponent ? UpdatedComponent->GetOwner() : nullptr;
	if (!CheckStillInWorld() || !IsValid(ActorOwner))
	{
		return EHandleBlockingHitResult::Abort;
	}

	if (bIsRolling && Hit.bBlockingHit)
	{
		// Hit a wall-like surface while rolling: nudge off it and keep the rolling normal.
		if (FMath::Abs(Hit.Normal | Hit.ImpactNormal) < 0.6f)
		{
			UpdatedPrimitive->SetWorldLocation(UpdatedPrimitive->GetComponentLocation() + Hit.Normal * 0.025f);
			Hit.Normal = PreviousRollingNormal;
		}
	}

	if (bIsRolling && Hit.bBlockingHit)
	{
		UpdatedPrimitive->SetWorldLocation(UpdatedPrimitive->GetComponentLocation() + PreviousRollingNormal * 0.025f);
		const FVector Location = UpdatedComponent->GetComponentLocation();
		// TODO(ida 0x1454ad510): helper(GetWorld(), GetOwner(), Hit, Location, 100.f) returns a surface normal; when its
		// size is > 0 shipping sets Hit.Normal = Hit.ImpactNormal = that normal before HandleImpact.
		(void)Location;
	}

	HandleImpact(Hit, TimeTick, MoveDelta);

	if (!IsValid(ActorOwner) || !UpdatedComponent || !IsActive())
	{
		return EHandleBlockingHitResult::Abort;
	}

	if (Hit.bStartPenetrating)
	{
		UE_LOG(LogProjectileMovement, Verbose, TEXT("Projectile %s is stuck inside %s.%s with velocity %s!"), *GetNameSafe(ActorOwner), *Hit.HitObjectHandle.GetName(), *GetNameSafe(Hit.GetComponent()), *Velocity.ToString());
		return EHandleBlockingHitResult::Abort;
	}

	SubTickTimeRemaining = TimeTick * (1.f - Hit.Time);
	return EHandleBlockingHitResult::Deflect;
}

// slot 191 0x1453ebc80
bool UPropMovementComponent::HandleDeflection(FHitResult& Hit, const FVector& OldVelocity, const uint32 NumBounces, float& SubTickTimeRemaining)
{
	// TODO(ida 0x1453ebc80): multi-bounce / slide handling with logging (UProjectileMovementComponent::HandleDeflection fork).
	return true;
}

// slot 192 0x1453ec680
bool UPropMovementComponent::HandleSliding(FHitResult& Hit, float& SubTickTimeRemaining)
{
	// TODO(ida 0x1453ec680): sliding/rolling surface handling (fork of UProjectileMovementComponent::HandleSliding).
	return true;
}

// slot 193 0x1453e3cb0
FVector UPropMovementComponent::ComputeBounceResult(const FHitResult& Hit, float TimeSlice, const FVector& MoveDelta)
{
	// TODO(ida 0x1453e3cb0): very large bounce model (BounceMode: reflected / no-slip / frictional / Daish), restitution
	// curve, spin transfer into AngularVelocity, OnRollingBegin/End, and K2_AddActorWorldRotation on the owner.
	return Velocity;
}

// slot 194 0x1453e60e0
FVector UPropMovementComponent::ComputeMoveDelta(const FVector& InVelocity, float DeltaTime) const
{
	// Velocity Verlet integration (http://en.wikipedia.org/wiki/Verlet_integration#Velocity_Verlet)
	// The addition of p0 is done outside this method, we are just computing the delta.
	// p = p0 + v0*t + 1/2*a*t^2
	const FVector NewVelocity = ComputeVelocity(InVelocity, DeltaTime);
	const FVector Delta = (InVelocity * DeltaTime) + (NewVelocity - InVelocity) * (0.5f * DeltaTime);
	return Delta;
}

// slot 195 0x1453e3800
FVector UPropMovementComponent::ComputeAcceleration(const FVector& InVelocity, float DeltaTime) const
{
	FVector Acceleration = GetGravityAcceleration();

	if (bIsRolling)
	{
		// Scale gravity while rolling down the surface.
		const float GravityIntoSurface = GetGravityAcceleration() | PreviousRollingNormal;
		if (GravityIntoSurface < 0.f)
		{
			Acceleration *= RollingGravityMultiplier;
		}
	}

	Acceleration += PendingForce;

	if (bIsHomingProjectile && HomingTargetComponent.IsValid())
	{
		Acceleration += ComputeHomingAcceleration(InVelocity, DeltaTime);
	}

	if (!bIsSliding && bApplyMagnusEffect)
	{
		// Magnus lift along Velocity x AngularVelocity
		const FVector LiftDir = (Velocity ^ AngularVelocity).GetSafeNormal();
		const double Lift = Velocity.Size() * (AirDensity * MagnusEffectFactor) * EffectiveRadius
			* (AngularVelocity.Size() * (EffectiveRadius * 6.28318548f)) / EffectiveMass;
		Acceleration += LiftDir * Lift;
	}

	if (EffectiveDrag > 0.f)
	{
		if (InVelocity.SizeSquared() > 0.1f)
		{
			const float DragAcceleration = FMath::Min(InVelocity.Size() * EffectiveDrag, MaxDragAcceleration);
			Acceleration -= Velocity.GetSafeNormal() * DragAcceleration;
		}
	}

	return Acceleration;
}

// slot 196 0x1453e5fa0
FVector UPropMovementComponent::ComputeHomingAcceleration(const FVector& InVelocity, float DeltaTime) const
{
	FVector HomingAcceleration = ((HomingTargetComponent->GetComponentLocation() - UpdatedComponent->GetComponentLocation()).GetSafeNormal() * HomingAccelerationMagnitude);
	return HomingAcceleration;
}

// slot 197 0x145401800
void UPropMovementComponent::TickInterpolation(float DeltaTime)
{
	// TODO(ida 0x145401800): interpolation of InterpLocationOffset/InterpRotationOffset toward zero/identity
	// (UProjectileMovementComponent::TickInterpolation fork without throttling).
}

// 0x1453ea680
FVector UPropMovementComponent::GetGravityAcceleration() const
{
	if (IsValid(gravityComponent))
	{
		const FVector Dir = gravityComponent->GetGravityDir(); // sub_145370480
		const float Strength = IsValid(gravityComponent)
			? gravityComponent->GetGravityScale() * GravityScale * GlobalGravityScale // sub_143507c80 = GetGravityScale
			: GetGravityZ();
		return Dir * Strength;
	}
	return FVector(0.f, 0.f, GetGravityZ());
}

// 0x1453ea790 (mc helper #30, approved by Theo). Lazy cache of gravityComponent (+0x4D8): looked up on the owner only while it is null,
// stored only when found (a miss returns nullptr without writing).
UA2GravityComponent* UPropMovementComponent::GetGravityComponent()
{
	if (gravityComponent == nullptr)
	{
		if (UA2GravityComponent* Found = Cast<UA2GravityComponent>(GetOwner()->FindComponentByClass(UA2GravityComponent::StaticClass()))) // 0x143505790
		{
			gravityComponent = Found;
			return Found;
		}
		return nullptr;
	}
	return gravityComponent;
}
