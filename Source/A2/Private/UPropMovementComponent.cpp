// @reconstructed
// NOTE: UPropMovementComponent is a game fork of UProjectileMovementComponent (same virtual order, with throttling removed and
// NOTE: rolling/sliding/Magnus/drag physics added). Shipping vtable: 181 SetVelocityInLocalSpace, 182 SetVelocityInWorldSpace,
// NOTE: 183 CheckStillInWorld, 184 ComputeRollingFrictionVelocity, 185 ComputeVelocity, 186 ShouldUseSubStepping,
// NOTE: 187 SetInterpolatedComponent, 188 MoveInterpolationTarget, 189 ResetInterpolation, 190 HandleBlockingHit,
// NOTE: 191 HandleDeflection, 192 HandleSliding, 193 ComputeBounceResult, 194 ComputeMoveDelta, 195 ComputeAcceleration,
// NOTE: 196 ComputeHomingAcceleration, 197 TickInterpolation.
// NOTE: done: ctor, all 9 UFUNCTIONs, PostLoad, Activate, Deactivate, InitializeComponent, OnComponentDestroyed, GetGravityZ,
// NOTE: GetMaxSpeed, UpdateTickRegistration, HandleImpact, slots 181-189, 190, 194-196.
// NOTE: done since: BeginPlay 0x1453df6a0 (config overrides + the 19 config.ballSettings NetVars subscriptions), TickComponent 0x1453fd770, EndPlay,
// NOTE: HandleDeflection 0x1453ebc80, HandleSliding 0x1453ec680, ComputeBounceResult 0x1453e3cb0 (all four BounceModes),
// NOTE: TickInterpolation 0x145401800, GetGravityAcceleration 0x1453ea680, the rolling retrace 0x1454ad510. Earlier passes ran
// NOTE: without IDA; engine callees are now checked against the binary.
// NOTE: Log category global 0x149c5c860 = LogProjectileMovement (shipping source: GeneralComponents/PropMovementComponent.cpp).
#include "UPropMovementComponent.h"
#include "A2NetVarUtils.h"
#include "UA2LODComponent.h"
#include "AAxGameState.h"
#include "ADiscEntity.h"
#include "UA2GravityComponent.h"
#include "UBallSpawnerComponent.h"
#include "UPropMovementManagerComponent.h"
#include "UOfflineBallSimSubsystem.h"
#include "UA2Config.h"
#include "A2ConfigSchema.h"
#include "Engine/GameInstance.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Curves/CurveFloat.h"
#include "GameFramework/DamageType.h"
#include "GameFramework/WorldSettings.h"

DEFINE_LOG_CATEGORY_STATIC(LogProjectileMovement, Log, All);

/** byte_149C5C888: when set, the first two sub-steps' move deltas and hits are kept in DebugMoveDelta / DebugHit (writer not identified). */
static bool GPropMovementDebugCapture = false;
/** UProjectileMovementComponent::MIN_TICK_TIME (1e-6, the 0.000001 compares of 0x1453fd770). */
static constexpr float MIN_TICK_TIME = 1e-6f;
/** dword_1495DF4EC (100): units per metre; the restitution curve of ComputeBounceResult is sampled at the impact speed in m/s. */
static constexpr double PropUnitsPerMeter = 100.0;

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
	bSlerpRotationOnHit = true;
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
	// 0x1437a2230 = UMovementComponent::PostLoad (plane-constraint fix-up + UpdatedPrimitive cast), reached through the tail call.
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

// Config overrides of BeginPlay 0x1453df6a0: a member takes its config value only when the key's override flag is set
// (block + Offset + 0x560; the value is at block + Offset + 1).
template<typename T>
static void ApplyPropConfigOverride(const UObject* Context, T& Member, const FA2ConfigKey& Key)
{
	const FA2ConfigValueBlock* Block = reinterpret_cast<const FA2ConfigValueBlock*>(UA2Config::GetConfigValues(Context));
	if (Block->OverrideFlags[Key.Offset] != 0)
	{
		Member = *reinterpret_cast<const T*>(Block->Values + Key.Offset);
	}
}
// Byte-enum members stored as float config values: rounded half up ((int)(v + v + 0.5) >> 1).
static void ApplyPropConfigOverrideRounded(const UObject* Context, uint8& Member, const FA2ConfigKey& Key)
{
	const FA2ConfigValueBlock* Block = reinterpret_cast<const FA2ConfigValueBlock*>(UA2Config::GetConfigValues(Context));
	if (Block->OverrideFlags[Key.Offset] != 0)
	{
		const float Value = *reinterpret_cast<const float*>(Block->Values + Key.Offset);
		Member = (uint8)((int32)(Value + Value + 0.5f) >> 1);
	}
}

// Config bindings of BeginPlay 0x1453df6a0 (config.ballSettings.<Key>, FNames 0x149C545F0 / 0x149C54A38 / the key global): a value
// subscription whose callback writes the member directly. 0x1453d3420 = float member (functor 0x14855e3b8, invoker 0x1453e8b00),
// 0x1453d3850 = bool member (0x14855e488 / 0x1453e8b40), 0x1453d3200 = byte enum member with a count (0x14855e420 / 0x1453e8ad0: the value
// rounded half up is stored only when 0 <= v < Count). The callbacks do not run at bind time.
static FNetVarSubscriptionHandle BindBallSettingFloat(UObject* Listener, float* Member, const TCHAR* Key)
{
	return A2SubscribeConfigValue<FNetworkedNumber, float>(Listener, FName(TEXT("ballSettings")), FName(Key), GNetVarTypeId_Number,
		[Member](const float& Value) { *Member = Value; });
}
static FNetVarSubscriptionHandle BindBallSettingBool(UObject* Listener, bool* Member, const TCHAR* Key)
{
	return A2SubscribeConfigValue<FNetworkedBool, bool>(Listener, FName(TEXT("ballSettings")), FName(Key), GNetVarTypeId_Bool,
		[Member](const bool& bValue) { *Member = bValue; });
}
static FNetVarSubscriptionHandle BindBallSettingEnum(UObject* Listener, uint8* Member, int32 Count, const TCHAR* Key)
{
	return A2SubscribeConfigValue<FNetworkedNumber, float>(Listener, FName(TEXT("ballSettings")), FName(Key), GNetVarTypeId_Number,
		[Member, Count](const float& Value)
		{
			const int32 Rounded = (int32)(Value + Value + 0.5f) >> 1;
			if (Rounded >= 0 && Rounded < Count)
			{
				*Member = (uint8)Rounded;
			}
		});
}

// slot 118 0x1453df6a0
void UPropMovementComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x143709DD0
	// registration: with bRegisterWithManager, subsystem-ticked props join the game state's PropMovementManagerComponent; otherwise they
	// join the offline ball simulation (UOfflineBallSimSubsystem, World +0x1D8). Either way the component stops ticking itself.
	if (bRegisterWithManager) // +0x121
	{
		if (bTickWithSubsystem) // +0x120
		{
			AAxGameState* GameState = (GetOwner() != nullptr && GetOwner()->GetWorld() != nullptr) ? Cast<AAxGameState>(GetOwner()->GetWorld()->GetGameState()) : nullptr;
			if (GameState != nullptr && GameState->PropMovementManagerComponent != nullptr) // +0x350
			{
				GameState->PropMovementManagerComponent->PropMovementComponents.Add(this); // +0xA8
			}
			SetComponentTickEnabled(false); // vtable +0x3D8
		}
	}
	else
	{
		UGameInstance* GameInstance = GetWorld() != nullptr ? GetWorld()->GetGameInstance() : nullptr;
		UOfflineBallSimSubsystem* OfflineSim = GameInstance != nullptr ? GameInstance->GetSubsystem<UOfflineBallSimSubsystem>() : nullptr; // 0x1453D01F0
		if (bTickWithSubsystem && OfflineSim != nullptr)
		{
			OfflineSim->Props.Add(this); // 0x14547B700 (Props +0x48)
			OfflineSim->RefreshOfflineSimulation(); // 0x14547ad70
			SetComponentTickEnabled(false);
		}
	}

	// shipping stores acos(clamp(degrees * pi / 180, -1, 1)) here (not a cosine of the angle)
	RollingNormalAlignmentDotThreshold = FMath::Acos(FMath::Clamp(RollingNormalAlignmentThresholdDegrees * 0.017453292f, -1.0f, 1.0f)); // +0x594

	// 19 config-bound members: the initial override (if flagged) is applied, then a config.ballSettings value subscription keeps the member in
	// sync with later config changes (handles at +0x270, stride 0x20; see BindBallSetting* above).
	ApplyPropConfigOverride(this, RollingBounceSpeedThreshold, A2ConfigKeys::rollingBounceSpeedThreshold);
	BallSettingsSubscriptions[0] = BindBallSettingFloat(this, &RollingBounceSpeedThreshold, TEXT("rollingBounceSpeedThreshold"));
	ApplyPropConfigOverride(this, Restitution, A2ConfigKeys::restitution);
	BallSettingsSubscriptions[1] = BindBallSettingFloat(this, &Restitution, TEXT("restitution"));
	uint8 BounceModeValue = BounceMode;
	ApplyPropConfigOverrideRounded(this, BounceModeValue, A2ConfigKeys::bounceMode);
	BounceMode = (EPropBouncePhysicsMode)BounceModeValue;
	BallSettingsSubscriptions[2] = BindBallSettingEnum(this, reinterpret_cast<uint8*>(&BounceMode), 4, TEXT("bounceMode")); // +0x13C
	uint8 MassModeValue = MassDistribution;
	ApplyPropConfigOverrideRounded(this, MassModeValue, A2ConfigKeys::massDistribution);
	MassDistribution = (EPropMassMode)MassModeValue;
	BallSettingsSubscriptions[3] = BindBallSettingEnum(this, reinterpret_cast<uint8*>(&MassDistribution), 2, TEXT("massDistribution")); // +0x13D
	ApplyPropConfigOverride(this, bFrictionAffectsBounceDirection, A2ConfigKeys::frictionAffectsBounceDirection);
	BallSettingsSubscriptions[4] = BindBallSettingBool(this, &bFrictionAffectsBounceDirection, TEXT("frictionAffectsBounceDirection"));
	ApplyPropConfigOverride(this, FrictionBounceScale, A2ConfigKeys::frictionBounceScale);
	BallSettingsSubscriptions[5] = BindBallSettingFloat(this, &FrictionBounceScale, TEXT("frictionBounceScale"));
	ApplyPropConfigOverride(this, SpinBounceFrictionScale, A2ConfigKeys::spinBounceFrictionScale);
	BallSettingsSubscriptions[6] = BindBallSettingFloat(this, &SpinBounceFrictionScale, TEXT("spinBounceFrictionScale"));
	ApplyPropConfigOverride(this, CrossSpinCurveStrength, A2ConfigKeys::crossSpinCurveStrength);
	BallSettingsSubscriptions[7] = BindBallSettingFloat(this, &CrossSpinCurveStrength, TEXT("crossSpinCurveStrength"));
	ApplyPropConfigOverride(this, CrossSpinAngularDecayFactor, A2ConfigKeys::crossSpinAngularDecayFactor);
	BallSettingsSubscriptions[8] = BindBallSettingFloat(this, &CrossSpinAngularDecayFactor, TEXT("crossSpinAngularDecayFactor"));
	ApplyPropConfigOverride(this, bUseSurfacePhysicsMaterials, A2ConfigKeys::useSurfacePhysicsMaterials);
	BallSettingsSubscriptions[9] = BindBallSettingBool(this, &bUseSurfacePhysicsMaterials, TEXT("useSurfacePhysicsMaterials"));
	ApplyPropConfigOverride(this, RollingFriction, A2ConfigKeys::rollingFriction);
	BallSettingsSubscriptions[10] = BindBallSettingFloat(this, &RollingFriction, TEXT("rollingFriction"));
	ApplyPropConfigOverride(this, KineticFriction, A2ConfigKeys::kineticFriction);
	BallSettingsSubscriptions[11] = BindBallSettingFloat(this, &KineticFriction, TEXT("kineticFriction"));
	ApplyPropConfigOverride(this, StaticFriction, A2ConfigKeys::staticFriction);
	BallSettingsSubscriptions[12] = BindBallSettingFloat(this, &StaticFriction, TEXT("staticFriction"));
	ApplyPropConfigOverride(this, AngularDamping, A2ConfigKeys::angularDamping);
	BallSettingsSubscriptions[13] = BindBallSettingFloat(this, &AngularDamping, TEXT("angularDamping"));
	ApplyPropConfigOverride(this, AngularDampingWhenStopped, A2ConfigKeys::angularDampingWhenStopped);
	BallSettingsSubscriptions[14] = BindBallSettingFloat(this, &AngularDampingWhenStopped, TEXT("angularDampingWhenStopped"));
	ApplyPropConfigOverride(this, RollingGravityMultiplier, A2ConfigKeys::rollingGravityMultiplier);
	BallSettingsSubscriptions[15] = BindBallSettingFloat(this, &RollingGravityMultiplier, TEXT("rollingGravityMultiplier"));
	ApplyPropConfigOverride(this, EffectiveMass, A2ConfigKeys::effectiveMass);
	BallSettingsSubscriptions[16] = BindBallSettingFloat(this, &EffectiveMass, TEXT("effectiveMass"));
	ApplyPropConfigOverride(this, bApplyMagnusEffect, A2ConfigKeys::applyMagnusEffect);
	BallSettingsSubscriptions[17] = BindBallSettingBool(this, &bApplyMagnusEffect, TEXT("applyMagnusEffect"));
	ApplyPropConfigOverride(this, MagnusEffectFactor, A2ConfigKeys::magnusEffectFactor);
	BallSettingsSubscriptions[18] = BindBallSettingFloat(this, &MagnusEffectFactor, TEXT("magnusEffectFactor"));

	MomentOfInertia = EffectiveMass * (MassDistribution == 1 ? 0.66666669f : 0.40000001f) * (EffectiveRadius * EffectiveRadius); // +0x148

	LODComponent = Cast<UA2LODComponent>(GetOwner()->FindComponentByClass(UA2LODComponent::StaticClass())); // vtable +0x6F0
	if (LODComponent != nullptr)
	{
		LODComponent->RegisterChild(this); // 0x1454BEBE0 (IA2LODChild at +0x110)
	}
	GetGravityComponent(); // gravityComponent (+0x4D8) cached when still null (inline 0x1453ea790)
}

// slot 119 0x1453e86b0
void UPropMovementComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UGameInstance* GameInstance = GetWorld() != nullptr ? GetWorld()->GetGameInstance() : nullptr;
	if (UOfflineBallSimSubsystem* OfflineSim = GameInstance != nullptr ? GameInstance->GetSubsystem<UOfflineBallSimSubsystem>() : nullptr) // 0x1453D01F0
	{
		OfflineSim->Props.Remove(this); // 0x14548D5C0 (every matching weak pointer)
	}
	if (LODComponent)
	{
		LODComponent->UnregisterChild(this); // 0x1454d1c80 (0x1453e8710, IA2LODChild this+0x110; mc helper #23)
	}
	Super::EndPlay(EndPlayReason);
	if (EndPlayReason != EEndPlayReason::Quit)
	{
		for (const FNetVarSubscriptionHandle& Subscription : BallSettingsSubscriptions) // +0x270, stride 0x20
		{
			A2UnsubscribeNetVar(this, Subscription); // 0x145404b90 (copy)
		}
	}
}

// slot 121 0x1453fd770. UProjectileMovementComponent::TickComponent fork. Before the simulation: CCD follows the LOD distance (on beyond
// 500 units while simulating), the updated component's location is remembered (+0x530), a pending world velocity (+0x548) is applied
// through SetVelocityInWorldSpace, interpolation ticks, and the force accumulated since the last tick (+0x6B0) becomes PendingForce.
// Each sub-step: time step, spin-integrated rotation (or velocity-facing), swept move, surface-material friction, the BounceMode
// rolling / sliding model, rolling friction, then blocking-hit handling with the bounce iteration budget, or the rolling ground probe.
// The verbosity-gated LogProjectileMovement traces of shipping are not reproduced.
void UPropMovementComponent::TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	// CCD by LOD distance (+0x6E0 LODComponent, distance at +0xAC; flag +0x6E8)
	if (UpdatedPrimitive != nullptr && LODComponent != nullptr)
	{
		if (LODComponent->GetLODDistance() <= 500.0f || !bSimulationEnabled)
		{
			if (bCCDEnabled)
			{
				UpdatedPrimitive->BodyInstance.SetUseCCD(false); // 0x143CACDF0 (+ the +0x192 bit 3 copy)
				bCCDEnabled = false;
			}
		}
		else if (!bCCDEnabled)
		{
			UpdatedPrimitive->BodyInstance.SetUseCCD(true);
			bCCDEnabled = true;
		}
	}
	if (UpdatedComponent != nullptr)
	{
		PreviousUpdatedLocation = UpdatedComponent->GetComponentLocation(); // +0x530
	}
	if (!bShouldUpdate) // +0x122
	{
		return;
	}
	int32 DebugStep = 0;
	if (GPropMovementDebugCapture) // byte_149C5C888
	{
		DebugMoveDelta[0] = FVector::ZeroVector;
		DebugHit[0] = FHitResult(1.0f);
		DebugMoveDelta[1] = FVector::ZeroVector;
		DebugHit[1] = FHitResult(1.0f);
	}

	FScopedMovementUpdate ScopedUpdate(UpdatedComponent, EScopedUpdate::DeferredUpdates); // 0x14388D6E0
	if (PendingWorldVelocity.Size() > 0.0) // +0x548
	{
		VelocitySetTime = 0.f; // +0x26C
		SetVelocityInWorldSpace(PendingWorldVelocity); // vtable slot 182
		PendingWorldVelocity = FVector::ZeroVector;
	}
	if (bInterpMovement && !bInterpolationComplete)
	{
		TickInterpolation(DeltaTime); // slot 197
	}
	if (!bSimulationEnabled)
	{
		bounces = 0;
	}
	PendingForce = PendingForceThisTick; // +0x620 <- +0x6B0
	PendingForceThisTick = FVector::ZeroVector;

	if (UpdatedComponent == nullptr || !IsActive() || ShouldSkipUpdate(DeltaTime)) // vtable +0x4C8
	{
		return;
	}
	UMovementComponent::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x1437AD140
	if (!IsValid(UpdatedComponent) || !bSimulationEnabled)
	{
		return;
	}
	AActor* ActorOwner = UpdatedComponent->GetOwner();
	if (ActorOwner == nullptr || !CheckStillInWorld()) // slot 183
	{
		return;
	}
	if (UpdatedComponent->IsSimulatingPhysics()) // vtable +0x4A8
	{
		return;
	}

	bSimpleRolling = !bUseSurfacePhysicsMaterials && BounceMode != 2; // +0x258
	int32 NumImpacts = 0;          // v358
	int32 NumBounces = 0;          // v362
	int32 Iterations = 0;          // v53
	float RemainingTime = DeltaTime;
	FHitResult Hit(1.f);           // v413 (0x1436E1F70)
	while (bSimulationEnabled)
	{
		if (!bShouldUpdate || RemainingTime < MIN_TICK_TIME || Iterations >= MaxSimulationIterations || !IsValid(ActorOwner)
			|| UpdatedComponent == nullptr || !IsActive())
		{
			break;
		}
		++DebugStep;
		++Iterations;

		float TimeTick = RemainingTime;
		if (ShouldUseSubStepping()) // slot 186
		{
			if (RemainingTime > MaxSimulationTimeStep && Iterations < MaxSimulationIterations)
			{
				TimeTick = FMath::Min(RemainingTime * 0.5f, MaxSimulationTimeStep);
			}
			TimeTick = FMath::Max(TimeTick, MIN_TICK_TIME);
		}
		RemainingTime -= TimeTick;

		Hit.Time = 1.f;
		const FVector OldVelocity = Velocity; // v366
		FVector MoveDelta;
		if (bSimpleRolling)
		{
			if (Iterations == 1)
			{
				Velocity = ComputeVelocity(Velocity, TimeTick); // slot 185
				Velocity = ComputeRollingFrictionVelocity(Velocity, PreviousRollingNormal, RollingFriction, TimeTick); // slot 184
			}
			MoveDelta = Velocity * TimeTick;
		}
		else
		{
			MoveDelta = ComputeMoveDelta(OldVelocity, TimeTick); // slot 194
		}
		if (GPropMovementDebugCapture && DebugStep <= 2)
		{
			DebugMoveDelta[DebugStep - 1] = MoveDelta;
		}

		// angular damping (not for BounceMode 1 / 3, nor after the first simple-rolling step)
		const bool bSkipDamping = (BounceMode == 1 || BounceMode == 3) || (bSimpleRolling && Iterations > 1);
		float Damping = AngularDamping;
		if ((Damping > 0.f || AngularDampingWhenStopped > 0.f) && !bSkipDamping)
		{
			if (Velocity.SizeSquared() < 100.0 || AngularVelocity.Size() * EffectiveRadius < 10.0)
			{
				Damping = AngularDampingWhenStopped;
			}
			const double SpinRate = AngularVelocity.Size();
			if (SpinRate > Damping * TimeTick)
			{
				AngularVelocity -= AngularVelocity * (1.0 / SpinRate) * (double)(Damping * TimeTick);
			}
			else
			{
				AngularVelocity = FVector::ZeroVector;
			}
		}

		// rotation: velocity-facing (optionally kept vertical), otherwise integrated from the angular velocity
		const FQuat StartRotation = UpdatedComponent->GetComponentQuat();
		FQuat NewRotation = (bRotationFollowsVelocity && !OldVelocity.IsNearlyZero(0.01)) ? OldVelocity.ToOrientationQuat() : StartRotation;
		if (bRotationFollowsVelocity && bRotationRemainsVertical)
		{
			FRotator Vertical = NewRotation.Rotator();
			Vertical.Pitch = 0.0;
			Vertical.Yaw = FRotator::NormalizeAxis(Vertical.Yaw); // 0x14109F700 (+-360 wrap)
			Vertical.Roll = 0.0;
			NewRotation = Vertical.Quaternion();
		}
		else if (!bSimpleRolling || Iterations == 1 || bSlerpRotationOnHit)
		{
			const FVector HalfSpin = AngularVelocity * (double)TimeTick * 0.5; // xmmword 0x1493C7310 = (0.5, 0.5)
			NewRotation = FQuat(HalfSpin.X, HalfSpin.Y, HalfSpin.Z, 0.0).Exp() * NewRotation;
		}
		NewRotation = NewRotation.GetNormalized();

		safeMoveUtil.SafeMoveUpdatedComponent(MoveDelta, NewRotation, bSweepCollision, Hit); // 0x1454C1800
		if (GPropMovementDebugCapture && DebugStep <= 2)
		{
			DebugHit[DebugStep - 1] = Hit;
		}
		if (!IsValid(ActorOwner) || UpdatedComponent == nullptr || !IsActive())
		{
			return;
		}

		// friction coefficients, optionally combined with the surface's physical material
		float Kinetic = KineticFriction;   // v139
		float Static = StaticFriction;     // v138
		float Rolling = RollingFriction;   // v140
		if (bUseSurfacePhysicsMaterials && Hit.PhysMaterial.IsValid())
		{
			const UPhysicalMaterial* Material = Hit.PhysMaterial.Get();
			const float SurfaceRolling = SurfaceRollingFriction(Material->SurfaceType); // 0x1453EB530
			switch (Material->FrictionCombineMode)
			{
			case EFrictionCombineMode::Average:
				Kinetic = (Material->Friction + KineticFriction) * 0.5f;
				Static = (Material->StaticFriction + StaticFriction) * 0.5f;
				Rolling = (SurfaceRolling + RollingFriction) * 0.5f;
				break;
			case EFrictionCombineMode::Min:
				Kinetic = FMath::Min(Material->Friction, KineticFriction);
				Static = FMath::Min(Material->StaticFriction, StaticFriction);
				Rolling = FMath::Min(SurfaceRolling, RollingFriction);
				break;
			case EFrictionCombineMode::Multiply:
				Kinetic = Material->Friction * KineticFriction;
				Static = Material->StaticFriction * StaticFriction;
				Rolling = SurfaceRolling * RollingFriction;
				break;
			case EFrictionCombineMode::Max:
				Kinetic = FMath::Max(Material->Friction, KineticFriction);
				Static = FMath::Max(Material->StaticFriction, StaticFriction);
				Rolling = FMath::Max(SurfaceRolling, RollingFriction);
				break;
			default:
				break;
			}
		}

		if ((bIsSliding || bIsRolling) && (!bSimpleRolling || Iterations == 1))
		{
			UpdateSurfaceSpin(TimeTick, Kinetic, Static);
		}
		if (bIsRolling && !bSimpleRolling)
		{
			Velocity = ComputeRollingFrictionVelocity(Velocity, PreviousRollingNormal, Rolling, TimeTick); // slot 184
		}

		if (Hit.bBlockingHit)
		{
			if (bSlerpRotationOnHit) // +0x259
			{
				// UKismetMathLibrary::Quat_Slerp(start, target, Hit.Time), normalised twice, then SetWorldRotation (0x1437F32E0)
				const FQuat HitRotation = FQuat::Slerp(StartRotation, NewRotation, Hit.Time).GetNormalized().GetNormalized();
				UpdatedComponent->SetWorldRotation(HitRotation);
			}
			if (Velocity == OldVelocity && !bSimpleRolling)
			{
				Velocity = Hit.Time > UE_KINDA_SMALL_NUMBER ? ComputeVelocity(OldVelocity, TimeTick * Hit.Time) : OldVelocity;
			}
			++NumImpacts;
			float SubTickTimeRemaining = TimeTick * (1.f - Hit.Time);
			const EHandleBlockingHitResult HandleResult = HandleBlockingHit(Hit, TimeTick, MoveDelta, SubTickTimeRemaining); // slot 190
			if (HandleResult == EHandleBlockingHitResult::Abort || UpdatedComponent == nullptr || !IsActive())
			{
				break;
			}
			if (HandleResult == EHandleBlockingHitResult::AdvanceNextSubstep)
			{
				PreviousHitTime = 1.f;
			}
			else
			{
				++NumBounces;
				const FHitResult HitBeforeDeflection = Hit; // 0x1434EFDA0
				HandleDeflection(Hit, OldVelocity, NumBounces, SubTickTimeRemaining); // slot 191
				if (Hit.Time >= 1.f && bIsSliding)
				{
					PreviousHitTime = HitBeforeDeflection.Time;
					PreviousHitNormal = HitBeforeDeflection.Normal;
				}
				else
				{
					PreviousHitTime = Hit.Time;
					PreviousHitNormal = Hit.Normal;
				}
			}
			if (SubTickTimeRemaining >= MIN_TICK_TIME)
			{
				RemainingTime += SubTickTimeRemaining;
				if (NumImpacts <= BounceAdditionalIterations)
				{
					--Iterations;
				}
			}
		}
		else
		{
			// no hit: not sliding; a rolling prop keeps rolling only while a static surface is found below it
			PreviousHitTime = 1.f;
			bIsSliding = false;
			if (bIsRolling && !Velocity.IsNearlyZero(1e-4))
			{
				if ((Velocity | PreviousRollingNormal) <= RollingBufferSpeed) // +0x5B8
				{
					FHitResult GroundHit(1.f);
					const FVector Start = UpdatedComponent->GetComponentLocation();
					const FVector End = Start - PreviousRollingNormal * (double)(RollingBufferDistance + EffectiveRadius); // +0x5BC, +0x5A8
					TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
					ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));
					TArray<AActor*> ActorsToIgnore;
					ActorsToIgnore.Add(GetOwner());
					bIsRolling = UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(), Start, End, ObjectTypes, true, ActorsToIgnore,
						EDrawDebugTrace::None, GroundHit, true, FLinearColor::Red, FLinearColor::Green, 5.0f); // 0x143A24CF0
				}
				else
				{
					bIsRolling = false;
				}
				if (!bIsRolling)
				{
					OnRollingEnd.Broadcast(Hit, OldVelocity); // 0x1453E1940 (+0x5E0)
				}
			}
			if (Velocity == OldVelocity && !bSimpleRolling)
			{
				Velocity = ComputeVelocity(Velocity, TimeTick); // slot 185
			}
		}
	}
	UpdateComponentVelocity(); // vtable +0x500
}

// 0x1453EA830 (inlined helper): the gravity strength the frictional model uses as the normal acceleration.
float UPropMovementComponent::GetGravityStrength() const
{
	if (IsValid(gravityComponent))
	{
		return gravityComponent->GetGravityScale(); // 0x143507C80
	}
	return GetGravityZ(); // vtable +0x4A8
}

// 0x1453EB530: rolling friction per physical surface type (default 0.025).
float UPropMovementComponent::SurfaceRollingFriction(uint8 SurfaceType)
{
	switch (SurfaceType)
	{
	case 2: return 0.032000002f;
	case 3: return 0.014f;
	case 4: return 0.045000002f;
	case 5: return 2.2f;
	case 6: return 0.035f;
	case 7: return 0.44999999f;
	case 8: return 0.89999998f;
	default: return 0.025f;
	}
}

// The inline BounceMode block of 0x1453fd770 run while sliding or rolling: rebuilds the angular velocity from the surface contact.
//  0: rolling -> spin = normalize(N x V) * |V| / R; sliding only -> spin keeps its axis with rate |V| / R.
//  1: rolling -> spin = normalize(N x V) * |V - (V.N)(1,1,1)| / R (shipping subtracts the scalar from every component).
//  2: frictional contact with MomentOfInertia = R^2 * m * (2/3 hollow | 2/5 solid): kinetic / static friction (static below 10 units/s
//     slip) decelerate the contact slip and spin it up; cross-spin about the normal curves the path (CrossSpinCurveStrength) and decays
//     (CrossSpinAngularDecayFactor); in the rolling regime the spin is set to roll. The velocity is then limited.
//  Then the spin rate is clamped to MaxAngularSpeed.
void UPropMovementComponent::UpdateSurfaceSpin(float TimeTick, float Kinetic, float Static)
{
	const double InvRadius = 1.0 / EffectiveRadius;
	if (BounceMode == 0)
	{
		if (bIsRolling)
		{
			AngularVelocity = (PreviousRollingNormal ^ Velocity).GetSafeNormal(1e-8) * (Velocity.Size() * InvRadius);
		}
		else
		{
			AngularVelocity = AngularVelocity.GetSafeNormal(1e-8) * (Velocity.Size() * InvRadius);
		}
	}
	else if (BounceMode == 1)
	{
		if (bIsRolling)
		{
			const double Dot = Velocity | PreviousRollingNormal;
			const FVector Tangent(Velocity.X - Dot, Velocity.Y - Dot, Velocity.Z - Dot);
			AngularVelocity = (PreviousRollingNormal ^ Velocity).GetSafeNormal(1e-8) * (Tangent.Size() * InvRadius);
		}
	}
	else if (BounceMode == 2)
	{
		const float Radius = EffectiveRadius;
		MomentOfInertia = Radius * Radius * (EffectiveMass * (MassDistribution == 1 ? 0.66666669f : 0.40000001f));
		const FVector N = PreviousRollingNormal;
		const FVector Tangent = Velocity - N * (Velocity | N);
		const FVector RollAxisRaw = N ^ Tangent;
		const FVector RollAxis = RollAxisRaw.GetSafeNormal(1e-8);
		const FVector SpinTangent = AngularVelocity - N * (AngularVelocity | N);
		FVector Slip = Tangent - (SpinTangent ^ N) * (double)Radius;
		FVector SpinSlip = SpinTangent - RollAxisRaw * (1.0 / Radius);
		const float GravityStrength = GetGravityStrength();     // 0x1453EA830
		const float NormalForce = GravityStrength * EffectiveMass;
		const double SlipSpeed = Slip.Size();
		float Mu = SlipSpeed < 10.0 ? Static : Kinetic;
		const float FrictionForce = Mu * NormalForce;
		if (EffectiveMass * SlipSpeed >= FrictionForce)
		{
			Slip = Slip.GetSafeNormal(1e-8);
			const float Deceleration = Mu * GravityStrength;
			const FVector Gravity = GetGravityAcceleration(); // 0x1453EA680
			Velocity -= Slip * (double)Deceleration * TimeTick - Gravity * TimeTick;
			SpinSlip = SpinSlip.GetSafeNormal(1e-8);
			const float Torque = FrictionForce * Radius;
			AngularVelocity -= SpinSlip * (double)(Torque / MomentOfInertia) * TimeTick;
			const FVector Spin = N * (AngularVelocity | N);
			if (Spin.Size() <= 0.01)
			{
				AngularVelocity -= Spin;
			}
			else
			{
				const FVector CurveDir = (Spin ^ Velocity).GetSafeNormal(1e-8);
				const float CurveAcceleration = Mu * CrossSpinCurveStrength * GravityStrength * Radius;
				Velocity -= CurveDir * (double)CurveAcceleration * TimeTick;
				const float SpinDecay = (Torque / MomentOfInertia) * (CrossSpinAngularDecayFactor * CrossSpinCurveStrength);
				AngularVelocity -= Spin.GetSafeNormal(1e-8) * (double)SpinDecay * TimeTick;
			}
		}
		else
		{
			AngularVelocity = RollAxis * (Velocity.Size() * InvRadius);
		}
		Velocity = LimitVelocity(Velocity);
	}
	if (MaxAngularSpeed > 1e-8f)
	{
		const double Rate = AngularVelocity.Size();
		const FVector Axis = Rate <= 1e-8 ? FVector::ZeroVector : AngularVelocity * (1.0 / Rate);
		AngularVelocity = Axis * FMath::Max(FMath::Min(Rate, (double)MaxAngularSpeed), 0.0);
	}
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
					GameState->PropMovementManagerComponent->PropMovementComponents.Remove(this); // 0x1454043A0 (every match, +0xA8)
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

// 0x1454ad510: copy of Hit; when it is a real hit (Time < 1) a WorldStatic line trace from Location toward the impact point, Distance
// long, ignoring Owner, replaces the copy's Normal and ImpactNormal (bTraceComplex, bIgnoreSelf, no debug draw).
static FHitResult RetraceRollingSurface(UWorld* World, AActor* Owner, const FHitResult& Hit, const FVector& Location, float Distance)
{
	FHitResult Result = Hit;
	if (Hit.Time < 1.f)
	{
		TArray<AActor*> ActorsToIgnore;
		ActorsToIgnore.Add(Owner);
		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
		ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));
		FHitResult Trace(1.f);
		const FVector Direction = (Hit.ImpactPoint - Location).GetSafeNormal(1e-8);
		if (UKismetSystemLibrary::LineTraceSingleForObjects(World, Location, Location + Direction * (double)Distance, ObjectTypes, true, ActorsToIgnore,
			EDrawDebugTrace::None, Trace, true, FLinearColor::Red, FLinearColor::Green, 5.0f)) // 0x143A24CF0
		{
			Result.Normal = Trace.Normal;
			Result.ImpactNormal = Trace.ImpactNormal;
		}
	}
	return Result;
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
		const FHitResult Retraced = RetraceRollingSurface(GetWorld(), GetOwner(), Hit, Location, 100.f); // 0x1454ad510
		if (Retraced.Normal.Size() > 0.0)
		{
			Hit.Normal = Retraced.Normal;
			Hit.ImpactNormal = Retraced.Normal;
		}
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
	// UProjectileMovementComponent::HandleDeflection fork: bIsSliding is decided by ComputeBounceResult, not recomputed here, and there is
	// no minimum-velocity stop. Multi-hit corner (PreviousHitTime < 1, Hit.Time <= 1e-4, normals facing apart): velocity projected onto the
	// crease (Normal x PreviousHitNormal), never reversed, then ConstrainDirectionToPlane; otherwise ComputeSlideVector along the normal.
	// The verbosity-gated LogProjectileMovement traces are not reproduced.
	if (!bIsSliding)
	{
		return true;
	}
	const FVector Normal = Hit.Normal;
	if (PreviousHitTime >= 1.f || Hit.Time > 1e-4f || (PreviousHitNormal | Normal) > 0.0)
	{
		Velocity = ComputeSlideVector(Velocity, 1.f, Normal, Hit); // vtable +0x530
	}
	else
	{
		const FVector CornerDir = (Normal ^ PreviousHitNormal).GetSafeNormal(1e-8);
		Velocity = CornerDir * (CornerDir | Velocity);
		if ((Velocity | OldVelocity) < 0.0)
		{
			Velocity = -Velocity;
		}
		Velocity = ConstrainDirectionToPlane(Velocity); // vtable +0x580
	}
	return SubTickTimeRemaining <= 1e-4f || HandleSliding(Hit, SubTickTimeRemaining); // slot 192
}

// slot 192 0x1453ec680
bool UPropMovementComponent::HandleSliding(FHitResult& Hit, float& SubTickTimeRemaining)
{
	// UProjectileMovementComponent::HandleSliding fork. Slides for the remaining sub-tick (rotation integrated over the swept fraction
	// when bSlerpRotationOnHit). A new blocking hit records the initial hit as the previous one and goes through HandleBlockingHit again;
	// otherwise, unless bSimpleRolling, the velocity is accelerated and, if that pushes into the slide normal, friction is applied:
	// kinetic friction on the tangential part with bUseSlidingFriction, else rolling friction on the whole velocity (both combined with
	// the surface physical material like the tick). Logging (LogProjectileMovement) is not reproduced.
	const FVector SlideNormal = ConstrainDirectionToPlane(Hit.Normal); // vtable +0x580
	const FHitResult InitialHit = Hit;
	const FQuat Rotation = UpdatedComponent->GetComponentQuat();
	safeMoveUtil.SafeMoveUpdatedComponent(Velocity * SubTickTimeRemaining, Rotation, bSweepCollision, Hit);
	if (UpdatedComponent == nullptr || !IsActive() || !bShouldUpdate)
	{
		return false;
	}
	if (bSlerpRotationOnHit)
	{
		const FVector HalfSpin = AngularVelocity * ((double)SubTickTimeRemaining * (double)Hit.Time * 0.5);
		UpdatedComponent->SetWorldRotation(FQuat(HalfSpin.X, HalfSpin.Y, HalfSpin.Z, 0.0).Exp() * UpdatedComponent->GetComponentQuat());
	}
	if (Hit.bBlockingHit)
	{
		SubTickTimeRemaining = (1.f - Hit.Time) * SubTickTimeRemaining;
		PreviousHitTime = InitialHit.Time;
		PreviousHitNormal = InitialHit.Normal;
		if (HandleBlockingHit(Hit, SubTickTimeRemaining, Velocity * SubTickTimeRemaining, SubTickTimeRemaining) == EHandleBlockingHitResult::Abort
			|| UpdatedComponent == nullptr || !IsActive())
		{
			return false;
		}
		return true;
	}
	if (!Velocity.IsNearlyZero(1e-4) && !bSimpleRolling)
	{
		float SlideFriction = Friction;   // +0x588
		float Rolling = RollingFriction;  // +0x58C
		if (bUseSurfacePhysicsMaterials && Hit.PhysMaterial.IsValid())
		{
			const UPhysicalMaterial* Material = Hit.PhysMaterial.Get();
			const float SurfaceRolling = SurfaceRollingFriction(Material->SurfaceType);
			switch (Material->FrictionCombineMode)
			{
			case EFrictionCombineMode::Average:
				SlideFriction = (Material->Friction + Friction) * 0.5f;
				Rolling = (SurfaceRolling + RollingFriction) * 0.5f;
				break;
			case EFrictionCombineMode::Min:
				SlideFriction = FMath::Min(Material->Friction, Friction);
				Rolling = FMath::Min(SurfaceRolling, RollingFriction);
				break;
			case EFrictionCombineMode::Multiply:
				SlideFriction = Material->Friction * Friction;
				Rolling = SurfaceRolling * RollingFriction;
				break;
			case EFrictionCombineMode::Max:
				SlideFriction = FMath::Max(Material->Friction, Friction);
				Rolling = FMath::Max(SurfaceRolling, RollingFriction);
				break;
			default:
				break;
			}
		}
		const FVector NewVelocity = ComputeVelocity(Velocity, SubTickTimeRemaining); // slot 185
		const float IntoSurface = (float)((NewVelocity - Velocity) | SlideNormal);
		if (IntoSurface >= 0.f)
		{
			Velocity = NewVelocity;
		}
		else if (bUseSlidingFriction) // +0x256
		{
			const FVector Tangential = NewVelocity - SlideNormal * (double)IntoSurface;
			const double Loss = FMath::Min(Tangential.Size(), (double)(-(IntoSurface * SlideFriction)));
			Velocity = ConstrainDirectionToPlane(Tangential - Tangential.GetSafeNormal(1e-8) * Loss);
		}
		else
		{
			const double Loss = FMath::Min(NewVelocity.Size(), (double)(-(IntoSurface * Rolling)));
			Velocity = ConstrainDirectionToPlane(NewVelocity - NewVelocity.GetSafeNormal(1e-8) * Loss);
		}
	}
	SubTickTimeRemaining = 0.f;
	return true;
}

// slot 193 0x1453e3cb0
FVector UPropMovementComponent::ComputeBounceResult(const FHitResult& Hit, float TimeSlice, const FVector& MoveDelta)
{
	// 0x1453e3cb0. Splits the velocity at the hit into the reflected normal part (restitution, optionally scaled by
	// RestitutionFactorSpeedCurve at the impact speed in m/s) and the tangential part, decides rolling / sliding, then (spheres only)
	// applies the BounceMode spin model to the tangential part and AngularVelocity:
	//  0: spin = roll axis * |Vt| / r; the bounce friction scales Vt (FrictionBounceScale, optionally by the impact angle).
	//  1: like 0, plus spin feeding back into Vt (SpinBounceFrictionScale); skipped while rolling.
	//  2: frictional impulse with MomentOfInertia (static / kinetic friction on the contact slip).
	//  3: Daish bounce: spin about the normal decays by UnknownFloat25C per unit of impact speed; the contact either grips (2/7 - 5/7 split
	//     and rolling spin) or slides (friction along the slip, spin gained 2.5 / r).
	// The non-sphere face-alignment branch of mode 0 (K2_AddActorWorldRotation toward the nearest of six axes) sits inside the isSphere
	// test in shipping and can never run, so it is not reproduced. OnRollingBegin / OnRollingEnd fire when the rolling flag changes.
	const FVector OriginalVelocity = Velocity;
	const FVector N = Hit.Normal;
	const double Dot = N | Velocity;
	if (Dot > 0.0)
	{
		return Velocity;
	}
	float BounceRestitution = Restitution;  // +0x578
	float BounceFriction = Friction;        // +0x588
	float Kinetic = KineticFriction;        // +0x140
	float Static = StaticFriction;          // +0x144
	FVector Vt = Velocity - N * Dot;
	const double TangentialSpeed = Vt.Size(); // v229
	if (bUseSurfacePhysicsMaterials && Hit.PhysMaterial.IsValid())
	{
		const UPhysicalMaterial* Material = Hit.PhysMaterial.Get();
		switch (Material->RestitutionCombineMode)
		{
		case EFrictionCombineMode::Average: BounceRestitution = (Material->Restitution + Restitution) * 0.5f; break;
		case EFrictionCombineMode::Min: BounceRestitution = FMath::Min(Material->Restitution, Restitution); break;
		case EFrictionCombineMode::Multiply: BounceRestitution = Material->Restitution * Restitution; break;
		case EFrictionCombineMode::Max: BounceRestitution = FMath::Max(Material->Restitution, Restitution); break;
		default: break;
		}
		switch (Material->FrictionCombineMode)
		{
		case EFrictionCombineMode::Average:
			BounceFriction = (Material->Friction + Friction) * 0.5f;
			Kinetic = (Material->Friction + KineticFriction) * 0.5f;
			Static = (Material->StaticFriction + StaticFriction) * 0.5f;
			break;
		case EFrictionCombineMode::Min:
			Kinetic = FMath::Min(KineticFriction, Material->Friction);
			BounceFriction = FMath::Min(Material->Friction, Friction);
			Static = FMath::Min(Material->StaticFriction, StaticFriction);
			break;
		case EFrictionCombineMode::Multiply:
			Kinetic = Material->Friction * KineticFriction;
			BounceFriction = Material->Friction * Friction;
			Static = Material->StaticFriction * StaticFriction;
			break;
		case EFrictionCombineMode::Max:
			BounceFriction = FMath::Max(Material->Friction, Friction);
			Kinetic = FMath::Max(KineticFriction, Material->Friction);
			Static = FMath::Max(Material->StaticFriction, StaticFriction);
			break;
		default:
			break;
		}
	}
	const double SpeedFactor = RestitutionFactorSpeedCurve != nullptr
		? RestitutionFactorSpeedCurve->GetFloatValue((float)(-(Dot / PropUnitsPerMeter))) : 1.0; // 0x1438C54B0
	FVector NormalOut = (N * -Dot) * ((double)FMath::Max(BounceRestitution, 0.f) * SpeedFactor);
	const double ContactRadiusSquared = (Hit.ImpactPoint - Hit.Location).SizeSquared(); // v228
	const double ContactRadius = FMath::Sqrt(ContactRadiusSquared);                       // v45

	// rolling: kept while the previous hit was recent and on a surface aligned with the rolling normal, or started by a slow sphere bounce
	const bool bWasRolling = bIsRolling;
	const bool bAlignedWithRolling = PreviousHitTime < 1.f && (N | PreviousRollingNormal) > RollingNormalAlignmentDotThreshold; // +0x594
	const bool bKeepRolling = PreviousHitTime < 1.f && bWasRolling && bAlignedWithRolling;
	const bool bSlowBounce = isSphere && NormalOut.Size() < RollingBounceSpeedThreshold; // +0x5B4
	if (!Velocity.IsNearlyZero(1e-4))
	{
		bIsRolling = bKeepRolling || bSlowBounce;
	}
	// sliding: a quick second hit on (nearly) the same normal, or a velocity that does not leave the surface
	bool bSlide;
	if (PreviousHitTime < 1.f && Hit.Time <= 1e-4f && (N | PreviousHitNormal) >= 0.999845027923584)
	{
		bSlide = true;
	}
	else
	{
		bSlide = (Velocity.GetSafeNormal(1e-8) | N) <= 0.01;
	}
	bIsSliding = bSlide;
	if (bIsRolling)
	{
		bIsSliding = true;
		PreviousRollingNormal = N;
		NormalOut = FVector::ZeroVector;
	}

	if (isSphere)
	{
		auto ApplyBounceFriction = [&](float FrictionValue)
		{
			if (!bFrictionAffectsBounceDirection) // +0x255
			{
				return;
			}
			double Effective = FrictionValue;
			if (bBounceAngleAffectsFriction || bIsSliding) // +0x253
			{
				Effective = FMath::Max(FMath::Min(-(Dot / TangentialSpeed), 1.0), (double)MinFrictionFraction) * FrictionValue; // +0x5B0
			}
			Vt *= FMath::Max(FMath::Min(1.0 - FrictionBounceScale * Effective, 1.0), 0.0); // +0x5F0
		};
		switch (BounceMode)
		{
		case 0:
		{
			const FVector RollAxis = (N ^ Vt).GetSafeNormal(1e-8);
			if (!RollAxis.IsZero())
			{
				AngularVelocity = RollAxis * (TangentialSpeed / ContactRadius);
			}
			ApplyBounceFriction(BounceFriction);
			break;
		}
		case 1:
		{
			if (!bIsRolling)
			{
				ApplyBounceFriction(BounceFriction);
				Vt += ((AngularVelocity ^ N) * ContactRadius - Vt) * (double)BounceFriction * SpinBounceFrictionScale; // +0x5F4
			}
			const FVector RollAxis = (N ^ Vt).GetSafeNormal(1e-8);
			if (!RollAxis.IsZero())
			{
				AngularVelocity = RollAxis * (TangentialSpeed / ContactRadius);
			}
			break;
		}
		case 2:
		{
			MomentOfInertia = (float)((EffectiveMass * (MassDistribution == 1 ? 0.6666666666666666 : 0.4)) * ContactRadiusSquared);
			const FVector RollAxisRaw = N ^ Vt;
			const FVector RollAxis = RollAxisRaw.GetSafeNormal(1e-8);
			const FVector SpinTangent = AngularVelocity - N * (AngularVelocity | N);
			const FVector Slip = Vt - (SpinTangent ^ N) * ContactRadius;
			const FVector SpinSlip = SpinTangent - RollAxisRaw * (1.0 / ContactRadius);
			if (!Slip.IsZero())
			{
				const double Impulse = (NormalOut.Size() + FMath::Abs(Dot)) * EffectiveMass;
				const double SlipMomentum = Slip.Size() * EffectiveMass;
				double Mu = Kinetic;
				if (SlipMomentum < Impulse * Static)
				{
					Mu = Static;
				}
				if (SlipMomentum >= Mu * Impulse)
				{
					const FVector SlipDir = Slip.GetSafeNormal(1e-8);
					const double MuR = Mu * ContactRadius;
					const double DeltaV = ContactRadius * MuR / (EffectiveMass * ContactRadiusSquared + MomentOfInertia); // as in shipping
					Vt -= SlipDir * DeltaV;
					AngularVelocity -= SpinSlip.GetSafeNormal(1e-8) * (MuR / MomentOfInertia);
				}
				else
				{
					Vt -= Slip * (Mu * SpinBounceFrictionScale);
					AngularVelocity = RollAxis * (TangentialSpeed / ContactRadius);
				}
			}
			break;
		}
		case 3:
		{
			const FVector NormalSpin = N * (AngularVelocity | N);
			const FVector SpinTangent = AngularVelocity - NormalSpin;
			const double ImpactSpeed = NormalOut.Size() + FMath::Abs(Dot); // v225
			const double SpinDecay = UnknownFloat25C * ImpactSpeed;          // +0x25C
			FVector RemainingNormalSpin = FVector::ZeroVector;
			if (SpinDecay <= NormalSpin.Size())
			{
				RemainingNormalSpin = NormalSpin - NormalSpin.GetSafeNormal(1e-8) * SpinDecay;
			}
			const FVector SpinVelocity = SpinTangent ^ N;
			const FVector Relative = Vt - SpinVelocity * ContactRadius;
			const float BounceFrictionValue = Friction; // +0x588 (not the material-combined value)
			if (BounceFrictionValue >= Relative.Size() * 2.0 * (0.1428571428571428 / ImpactSpeed))
			{
				Vt = SpinVelocity * 0.2857142857142857 * ContactRadius + Vt * 0.7142857142857143;
				AngularVelocity = (N ^ Vt).GetSafeNormal(1e-8) * (Vt.Size() * (1.0 / ContactRadius));
			}
			else
			{
				const FVector RelativeDir = Relative.GetSafeNormal(1e-8);
				Vt -= RelativeDir * ((double)BounceFrictionValue * ImpactSpeed);
				AngularVelocity = SpinTangent + (N ^ RelativeDir).GetSafeNormal(1e-8) * (2.5 / ContactRadius * BounceFrictionValue * ImpactSpeed);
			}
			AngularVelocity += RemainingNormalSpin;
			break;
		}
		default:
			break;
		}
	}

	FVector Result = LimitVelocity(NormalOut + Vt);
	if (MaxAngularSpeed > 1e-8f)
	{
		const double Rate = AngularVelocity.Size();
		const FVector Axis = Rate <= 1e-8 ? FVector::ZeroVector : AngularVelocity * (1.0 / Rate);
		AngularVelocity = Axis * FMath::Max(FMath::Min(Rate, (double)MaxAngularSpeed), 0.0);
	}
	if (bWasRolling != bIsRolling)
	{
		if (bIsRolling)
		{
			OnRollingBegin.Broadcast(Hit, OriginalVelocity); // +0x5D0 (0x1453E1940)
		}
		else
		{
			OnRollingEnd.Broadcast(Hit, OriginalVelocity);   // +0x5E0
		}
	}
	return Result;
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
	// 0x145401800 = UProjectileMovementComponent::TickInterpolation (same control flow and tolerances in shipping).
	if (!bInterpolationComplete)
	{
		if (USceneComponent* InterpComponent = GetInterpolatedComponent()) // +0x668
		{
			const float ActualInterpLocationTime = Velocity.IsZero() ? 0.5f * InterpLocationTime : InterpLocationTime;
			if (DeltaTime < ActualInterpLocationTime)
			{
				InterpLocationOffset = InterpLocationOffset * (1.f - DeltaTime / ActualInterpLocationTime);
			}
			else
			{
				InterpLocationOffset = FVector::ZeroVector;
			}
			if (DeltaTime < InterpRotationTime && bInterpRotation)
			{
				InterpRotationOffset = FQuat::FastLerp(InterpRotationOffset, FQuat::Identity, DeltaTime / InterpRotationTime).GetNormalized();
			}
			else
			{
				InterpRotationOffset = FQuat::Identity;
			}
			if (InterpLocationOffset.IsNearlyZero(1e-2f) && InterpRotationOffset.Equals(FQuat::Identity, 1e-5f))
			{
				InterpLocationOffset = FVector::ZeroVector;
				InterpRotationOffset = FQuat::Identity;
				bInterpolationComplete = true;
			}
			if (UpdatedComponent)
			{
				const FVector NewRelTranslation = UpdatedComponent->GetComponentToWorld().InverseTransformVectorNoScale(InterpLocationOffset) + InterpInitialLocationOffset;
				if (bInterpRotation)
				{
					InterpComponent->SetRelativeLocationAndRotation(NewRelTranslation, InterpRotationOffset * InterpInitialRotationOffset);
				}
				else
				{
					InterpComponent->SetRelativeLocation(NewRelTranslation); // shipping passes the cached relative rotation (0x1437EF950)
				}
			}
		}
		else
		{
			ResetInterpolation(); // slot 189
			bInterpolationComplete = true;
		}
	}
	if (bInterpolationComplete && bAutoUpdateTickRegistration && !UpdatedComponent)
	{
		UpdateTickRegistration(); // slot 158
	}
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

// shipping 0x1453f57e0
void UPropMovementComponent::AddQueuedVelocity(const FVector& DeltaVelocity)
{
	if (UpdatedComponent == nullptr) // +0xA8
	{
		return;
	}
	const double PushSpeed = DeltaVelocity.Size();
	if (PushSpeed > VelocitySetTime) // +0x26C
	{
		VelocitySetTime = (float)PushSpeed;
	}
	PendingWorldVelocity += DeltaVelocity; // +0x548
	const float MaxSpeed = VelocitySetTime;
	if (PendingWorldVelocity.Size() > MaxSpeed)
	{
		PendingWorldVelocity = PendingWorldVelocity.GetSafeNormal() * MaxSpeed;
	}
}

namespace
{
	// shipping 0x1453f2850: rounds each component to Decimals decimal places (round half up).
	void A2QuantizeDecimals(FVector& Vector, int32 Decimals)
	{
		const double Scale = (double)(int32)FMath::Pow(10.0, (double)Decimals);
		for (int32 Axis = 0; Axis < 3; ++Axis)
		{
			Vector[Axis] = (double)((int32)(Scale * Vector[Axis] + Scale * Vector[Axis] + 0.5) >> 1) * (1.0 / Scale);
		}
	}

	float A2QuantizeHundredths(float Value)
	{
		return (float)((int32)(Value * 100.0f + Value * 100.0f + 0.5f) >> 1) * 0.0099999998f;
	}
}

// shipping 0x145403fc0
void UPropMovementComponent::BallSimSafeMove(FHitResult& OutHit, const FVector& Delta, bool bSweep)
{
	safeMoveUtil.SafeMoveUpdatedComponent(Delta, UpdatedComponent->GetComponentQuat(), bSweep, OutHit); // +0x6C8, 0x1454c1800
	OutHit.Time = A2QuantizeHundredths(OutHit.Time);
	OutHit.Distance = A2QuantizeHundredths(OutHit.Distance);
	A2QuantizeDecimals(OutHit.Location, 2);
	A2QuantizeDecimals(OutHit.ImpactPoint, 2);
	A2QuantizeDecimals(OutHit.ImpactNormal, 2);
	A2QuantizeDecimals(OutHit.Normal, 2);
}
