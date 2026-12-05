// @reconstructed
// NOTE: Done: ctor, GLRP, BeginPlay, EndPlay, Tick, IsNetRelevantFor, all UFUNCTIONs and RPC/BNE implementations
// NOTE: (virtual slots 227 OnRep_PlayerWhoSpawnedThisBall_Implementation, 228 Server_SetVelocity_Implementation (same folded body as SetVelocity),
// NOTE: 229 Multicast_UnreliablePlayerHit_Implementation, 230 Client_SetVisibilityOfDiscComponents_Implementation).
// NOTE: ADiscEntity has no virtuals dump of its own: its ctor/overrides were taken from decomp/virtuals/A2__AGolfBall.c (AGolfBall adds nothing).
// NOTE: Original source: A2/Private/DiscEntity.cpp. Left (TODO): NetVars registration in BeginPlay/EndPlay (0x145358c30 / 0x14467c280),
// NOTE: LOD child register/unregister (0x1454bebe0 / 0x1454d1c80),
// NOTE: physicsSync +0x178 native delegate binding (lambda 0x148553a18), Wwise game-object name registration in the ctor,
// NOTE: grabbable freeze helper (0x1454abf30), AVRPawn grab-tuning setters (no names yet), GetCosmeticLoadout's interface override body.
// NOTE: Findings: 0x14536b1f0 = DisableSimulation (non-UFUNCTION, used by UBallSpawnerComponent); 0x14137d210 = UObject::IsValidLowLevel;
// NOTE: 0x14351d440 = AActor::SetHidden; 0x14351a6b0 = AActor::SetActorEnableCollision; 0x1412cb070 = UObject::ConditionalBeginDestroy;
// NOTE: bIsPooled is registered with non-default FDoRepLifetimeParams (byte 1 at +8; read as bIsPushBased).
// NOTE: Replay (bin1 #9): RegisterBall 0x14547b2b0 / UnregisterBall 0x14548d4e0 wired in BeginPlay/EndPlay; record filter 0x145373ae0
// NOTE: (ShouldRecordInReplay) and fill 0x145371030 (FillReplayBall) reconstructed and called from UA2ReplaySystem::TickRecording.
#include "ADiscEntity.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "AVRPawn.h"
#include "AModuleSlot.h"
#include "UBallSpawnerComponent.h"
#include "UA2PhysicsSync.h"
#include "UA2GravityComponent.h"
#include "UA2LODComponent.h"
#include "UA2SoundComponent.h"
#include "UA2CosmeticLoadout.h"
#include "UA2VisualEffectsSubsystem.h"
#include "UA2ReplaySystem.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"
#include "UPropMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialParameterCollection.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "UObject/ConstructorHelpers.h"
#include "UAkAudioEvent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "AOneillGravityActor.h"
#include "Kismet/GameplayStatics.h"
#include "UAkAudioEvent.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2VisualEffects, Log, All);

// shipping dword_149C5C188: running BallIndex counter (reset by every ctor run, incremented in BeginPlay)
static int32 GDiscEntityBallIndexCounter = 0;
// shipping dword_149C5C390: next free "BallLocation<N>" slot in MPC_GlobalBallData
static int32 GDiscEntityBallLocationCounter = 0;

ADiscEntity::ADiscEntity()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	bReplicates = true;
	NetCullDistanceSquared = 10000000000.f;
	NetUpdateFrequency = 10.f;
	RollbackRecentPlayerHit = -1;
	RollbackPreviousPlayerHit = -1;
	BallIndex = -1;
	networkedLastPlayerToHoldThis = -1;

	sphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("Mesh"));
	SetRootComponent(sphereComponent);
	sphereComponent->SetSimulatePhysics(true);
	sphereComponent->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	// TODO(ida 0x14535dcf0): ctor also clears UActorComponent bitfield +0x92 bit 5 on the sphere before SetCanEverAffectNavigation
	sphereComponent->SetCanEverAffectNavigation(false);

	NewGrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>(TEXT("NewGrabbableComponent"));
	NewGrabbableComponent->SetupAttachment(RootComponent);

	MovementComponent = CreateDefaultSubobject<UPropMovementComponent>(TEXT("Movement Component"));
	MovementComponent->SetUpdatedComponent(RootComponent);
	MovementComponent->bTickWithSubsystem = true;
	MovementComponent->bApplyMagnusEffect = false;
	MovementComponent->MagnusEffectFactor = 25.f;
	MovementComponent->GravityScale = 0.f;
	MovementComponent->MaxSimulationTimeStep = 0.025f;
	MovementComponent->SetComponentTickEnabled(false);

	physicsSync = CreateDefaultSubobject<UA2PhysicsSync>(TEXT("PhysicsSync"));

	gravityComponent = CreateDefaultSubobject<UA2GravityComponent>(TEXT("GravityComponent"));
	gravityComponent->SetIsReplicated(true);

	LODComponent = CreateDefaultSubobject<UA2LODComponent>(TEXT("A2LODComponent"));
	if (!LODComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("LODComponent Was null in constructor!"));
	}

	CosmeticLoadout = CreateDefaultSubobject<UA2CosmeticLoadout>(TEXT("CosmeticLoadout"));

	ballSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("BallSoundComponent"));
	ballSoundComponent->SetupAttachment(sphereComponent);
	ballSoundComponent->isStationary = false;
	// TODO(ida 0x1451f7410): Wwise sound-engine vfunc +0x210 (RegisterGameObject-like) called with the component's AkGameObjectID
	// and the ANSI name "DiscEntity_ballSoundComponent".

	static ConstructorHelpers::FObjectFinder<UAkAudioEvent> HandHitEvent(
		TEXT("/Script/AkAudio.AkAudioEvent'/Game/WwiseAudio/Events/Ball_Events/Play_Ball_Player_Hand_Hit.Play_Ball_Player_Hand_Hit'"));
	playerHandHitAkAudioEvent = HandHitEvent.Object;

	static ConstructorHelpers::FObjectFinder<UMaterialParameterCollection> GlobalBallData(
		TEXT("/Script/Engine.MaterialParameterCollection'/Game/A2/MaterialLibrary/MaterialParameters/MPC_GlobalBallData.MPC_GlobalBallData'"));
	paramCollection = GlobalBallData.Object;

	GDiscEntityBallIndexCounter = 0;
}

void ADiscEntity::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams PooledParams;
	PooledParams.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(ADiscEntity, bIsPooled, PooledParams);
	DOREPLIFETIME(ADiscEntity, networkedLastPlayerToHoldThis);
	DOREPLIFETIME(ADiscEntity, networkedReleasePosition);
	DOREPLIFETIME(ADiscEntity, bIsFrozen);
	DOREPLIFETIME(ADiscEntity, ModuleSlot);
	DOREPLIFETIME(ADiscEntity, networkedPassCount);
	DOREPLIFETIME(ADiscEntity, gravityComponent);
	DOREPLIFETIME(ADiscEntity, PawnsToIgnore);
	DOREPLIFETIME(ADiscEntity, bIsPersonalBall);
	DOREPLIFETIME(ADiscEntity, PlayerWhoSpawnedThisBall);
	DOREPLIFETIME(ADiscEntity, bIsHeartBall);
}

void ADiscEntity::BeginPlay()
{
	Super::BeginPlay();

	if (MovementComponent && sphereComponent)
	{
		const float Radius = sphereComponent->GetScaledSphereRadius();
		if (Radius != MovementComponent->EffectiveRadius)
		{
			MovementComponent->EffectiveRadius = Radius;
		}
	}

	UWorld* World = GetWorld();
	SetActorTickEnabled(!(World && World->GetNetMode() == NM_Client));

	if (NewGrabbableComponent)
	{
		NewGrabbableComponent->OnGrabbed.AddDynamic(this, &ADiscEntity::OnGrabbedCallback);
		NewGrabbableComponent->OnReleased.AddDynamic(this, &ADiscEntity::OnReleasedCallback);
	}

	// TODO(ida 0x148553a18): PhysicsSyncDelegateHandle = physicsSync-><native multicast at +0x178>.Add(lambda capturing this)

	MovementComponent->EffectiveRadius = sphereComponent->GetScaledSphereRadius();

	UMaterialParameterCollectionInstance* GlobalBallData = GetWorld()->GetParameterCollectionInstance(paramCollection);
	float BallCount = 0.f;
	float MaxBallCount = 0.f;
	GlobalBallData->GetScalarParameterValue(FName(TEXT("BallCount")), BallCount);
	GlobalBallData->GetScalarParameterValue(FName(TEXT("MaxBallCount")), MaxBallCount);
	BallCount = FMath::Min(BallCount + 1.0f, MaxBallCount);
	GlobalBallData->SetScalarParameterValue(FName(TEXT("BallCount")), BallCount);

	BallLocationIndex = GDiscEntityBallLocationCounter++;
	if ((float)GDiscEntityBallLocationCounter >= BallCount)
	{
		GDiscEntityBallLocationCounter = 0;
	}
	BallLocationParamName = FName(*(FString(TEXT("BallLocation")) + FString::FromInt(BallLocationIndex)));

	TArray<UActorComponent*> OutlineComponents = GetComponentsByTag(UStaticMeshComponent::StaticClass(), FName(TEXT("Outline")));
	outlineComponent = OutlineComponents.Num() > 0 ? Cast<UStaticMeshComponent>(OutlineComponents[0]) : nullptr;

	// TODO(ida 0x145358c30): register with the NetVars manager (GameInstance subsystem 0x144664960, +0x58) using callback 0x145375a80;
	// the returned handle {int64,int32,FString} is stored at +0x388. Shipping calls the callback 0x145375a80 once right after.

	UA2LODComponent* FoundLOD = FindComponentByClass<UA2LODComponent>();
	if (LODComponent != FoundLOD)
	{
		UE_LOG(LogTemp, Error, TEXT("Somehow referencing the wrong component! Find a pernement fix for this besides reparenting the blueprint!"));
		LODComponent = FindComponentByClass<UA2LODComponent>();
	}
	LODComponent->RegisterChild(this); // 0x1454bebe0 (0x145363739, IA2LODChild subobject this+0x2B8; mc helper #23)

	if (UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>()) // 0x145358580
	{
		ReplaySystem->RegisterBall(this); // 0x14547b2b0
	}

	if (GetWorld())
	{
		if (UA2VisualEffectsSubsystem* VisualEffects = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
		{
			VisualEffects->AddTrailingComponent(sphereComponent, VisualEffectsTrailProperties);
		}
		else
		{
			UE_LOG(LogA2VisualEffects, Error, TEXT("ADiscEntity::SetTrailVisibility: Failed to get visual effects subsystem."));
		}
	}

	BallIndex = GDiscEntityBallIndexCounter++;
}

void ADiscEntity::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	LODComponent->UnregisterChild(this); // 0x1454d1c80 (0x14536ed96, LODComponent unchecked; mc helper #23)
	if (ballSoundComponent)
	{
		ballSoundComponent->Stop();
	}
	if (PhysicsSyncDelegateHandle.IsValid())
	{
		// TODO(ida 0x140fed760): physicsSync-><native multicast at +0x178>.Remove(PhysicsSyncDelegateHandle)
	}

	Super::EndPlay(EndPlayReason);

	if (EndPlayReason != EEndPlayReason::Quit)
	{
		// TODO(ida 0x14467c280): unregister the NetVars handle stored at +0x388 from the NetVars manager
	}

	if (UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>()) // 0x145358580
	{
		ReplaySystem->UnregisterBall(this); // 0x14548d4e0
	}
}

// shipping 0x145373ae0. The first test is the inlined IsValid (null + RF_MirroredGarbage bit of +0x08); (int8)+0x60 >= 0 is bHidden
// (bit 7 of AActor+0x60, read via the inline IsHidden()); +0x36D is bIsPooled.
bool ADiscEntity::ShouldRecordInReplay() const
{
	return IsValid(this) && MovementComponent != nullptr && !IsHidden() && !bIsPooled;
}

// shipping 0x145371030. Builds an FReplicatedTransformData (layout {FVector, FRotator}, as the 0x145455300 argument) from the inlined
// GetActorLocation()/GetActorRotation() (root component ComponentToWorld + rotation cache 0x1420cfa20 / FQuat::Rotator 0x14109d8d0),
// stores a fresh FReplayBall into ReplayBall, then patches Size/Index/colours in ReplayBall and copies the whole struct out.
// The fresh ball's Color1/Color2 come from the uninitialized stack (shipping), so without a spawning pawn they are undefined in
// shipping too; FColor's default ctor leaves them uninitialized here as well.
void ADiscEntity::FillReplayBall(FReplayBall& OutBall)
{
	FReplicatedTransformData TransformData;
	TransformData.position = GetActorLocation();
	TransformData.rotation = GetActorRotation();

	FReplayBall NewBall; // Size 1.0f, Index -1 come from the default ctor
	NewBall.Transform = FReplayTransform(TransformData); // 0x145455300
	NewBall.Velocity = MovementComponent->Velocity;      // +0x4C8 -> +0xC0
	NewBall.Arena = 0;
	NewBall.Type = BallType;                             // +0x334
	ReplayBall = NewBall;                                // +0x450

	ReplayBall.Size = GetActorScale3D().X; // RootComponent ? ComponentToWorld scale : (1,1,1) (0x147367330)
	ReplayBall.Index = BallIndex;          // +0x338
	if (PlayerWhoSpawnedThisBall)          // +0x408
	{
		ReplayBall.Color1 = PlayerWhoSpawnedThisBall->CosmeticData.MaterialMetadata.MaskColor1.ToFColorSRGB(); // AVRPawn +0x1DB0, 0x1410a1da0
		ReplayBall.Color2 = PlayerWhoSpawnedThisBall->CosmeticData.MaterialMetadata.MaskColor2.ToFColorSRGB(); // AVRPawn +0x1DC0
	}
	OutBall = ReplayBall;
}

void ADiscEntity::Tick(float DeltaSeconds)
{
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client)
	{
		SetActorTickEnabled(false);
	}

	Super::Tick(DeltaSeconds);

	const float Radius = sphereComponent->GetScaledSphereRadius();
	if (Radius != MovementComponent->EffectiveRadius)
	{
		MovementComponent->EffectiveRadius = Radius;
	}

	if (physicsSync && SleepTimeBeforeReset < physicsSync->SleepTimer)
	{
		if ((bIsHeartBall || bIsPersonalBall) && !bIsFrozen)
		{
			bool bShouldReset = PlayerWhoSpawnedThisBall == nullptr;
			if (!bShouldReset && !bIsHeartBall)
			{
				bShouldReset = FVector::DistSquared(PlayerWhoSpawnedThisBall->GetActorLocation(), GetActorLocation()) > 36000000.0;
			}
			if (bShouldReset)
			{
				if (Spawner)
				{
					if (bIsHeartBall)
					{
						Spawner->ResetHeartBall_Server();
					}
					else if (bIsPersonalBall)
					{
						Spawner->KillPersonalBallUsingDisc(this);
					}
					else
					{
						Spawner->DestroyBall(this);
					}
				}
				else
				{
					ConditionalBeginDestroy();
				}
				physicsSync->SleepTimer = 0.f;
			}
		}
	}
}

bool ADiscEntity::IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const
{
	// Shipping evaluates personal-ball / game-mode-slot / spectator checks against the viewer's AVRPawn
	// (AVRPlayerController -> Pawn; bIsPersonalBall && same GameModeSlot as PlayerWhoSpawnedThisBall; Spawner->ModuleSlot;
	// IsA ASpectatorCameraManagerPawn) but every path returns true, so the result is unconditionally relevant.
	return true;
}

void ADiscEntity::DisableSimulation()
{
	MovementComponent->bSimulationEnabled = false;
	MovementComponent->bShouldUpdate = false;
	if (bIsHeartBall)
	{
		SetHidden(true);
		SetVisibilityOfDiscComponents(false);
		SetActorEnableCollision(false);
	}
}

bool ADiscEntity::IsBeingHeld() const
{
	return physicsSync && physicsSync->PhysicsSyncRepData.owningActor && physicsSync->PhysicsSyncRepData.isHolding;
}

int32 ADiscEntity::GetLastHitPlayerID() const
{
	if (RollbackRecentPlayerHit >= 0)
	{
		return RollbackRecentPlayerHit;
	}
	if (AActor* OwningActor = physicsSync->PhysicsSyncRepData.owningActor)
	{
		// Shipping reads PlayerIndex through an unchecked cast result (null deref if the owner is not an AVRPawn).
		return Cast<AVRPawn>(OwningActor)->PlayerIndex;
	}
	return -1;
}

void ADiscEntity::SetIsPooled(bool bNewIsPooled)
{
	bIsPooled = bNewIsPooled;
	MARK_PROPERTY_DIRTY_FROM_NAME(ADiscEntity, bIsPooled, this);
	OnRep_IsPooled();
}

void ADiscEntity::StopBallSound()
{
	if (ballSoundComponent)
	{
		ballSoundComponent->Stop();
	}
}

void ADiscEntity::EnterAllOneillGravityVolumes()
{
	TArray<AActor*> GravityActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AOneillGravityActor::StaticClass(), GravityActors);
	for (AActor* Actor : GravityActors)
	{
		if (AOneillGravityActor* GravityActor = Cast<AOneillGravityActor>(Actor))
		{
			GravityActor->OnEnterGravityVolume(this);
		}
	}
}

// native thunk 0x1453177c0 (virtual slot 230, 0x145368fb0)
void ADiscEntity::Client_SetVisibilityOfDiscComponents_Implementation(bool newVisibility, AVRPawn* Pawn)
{
	if (Pawn)
	{
		if (Pawn == GetWorld()->GetFirstPlayerController()->GetPawn())
		{
			SetVisibilityOfDiscComponents(newVisibility);
		}
	}
}

// native thunk 0x145317a30
// impl 0x14536ebd0
void ADiscEntity::ForceUpdate()
{
	MovementComponent->bSimulationEnabled = true;
	MovementComponent->bShouldUpdate = true;
	if (bIsHeartBall)
	{
		SetHidden(false);
		SetActorEnableCollision(true);
	}
}

// native thunk 0x145317a50
// impl 0x14536f310
void ADiscEntity::Freeze(bool hideOutline)
{
	if (!IsValidLowLevel())
	{
		return;
	}
	LastFrozenTime = (int32)GetWorld()->TimeSeconds;
	if (physicsSync)
	{
		physicsSync->SetOwnershipData(nullptr, false, false, physicsSync->PhysicsSyncRepData.timestamp);
		// TODO: UA2PhysicsSync::SendLatestData() is protected in the reconstructed header; shipping calls it here.
	}
	MovementComponent->bSimulationEnabled = false;
	MovementComponent->bShouldUpdate = false;
	if (bIsHeartBall)
	{
		SetHidden(true);
		SetVisibilityOfDiscComponents(false);
		SetActorEnableCollision(false);
	}
	MovementComponent->Velocity = FVector::ZeroVector;
	// TODO(ida 0x1454abf30): NewGrabbableComponent freeze helper (releases its Grabber, then marks the grabbable frozen)
	bIsFrozen = hideOutline;
	if (hideOutline)
	{
		if (ballSoundComponent)
		{
			ballSoundComponent->Stop();
		}
		LastFrozenTime = (int32)GetWorld()->TimeSeconds;
	}
	SetTrailVisibility(!bIsFrozen);
}

// native thunk 0x145317b80 (dispatches through the IA2CosmeticInterface vtable)
UA2CosmeticLoadout* ADiscEntity::GetCosmeticLoadout()
{
	// TODO(ida AGolfBall::vftable_5a0 slot 2): body of the interface override not decompiled; returning the owned loadout
	return CosmeticLoadout;
}

// native thunk 0x145317bc0
// impl 0x145370250
int32 ADiscEntity::GetDiscBounces()
{
	return physicsSync->PhysicsSyncRepData.bounces;
}

// native thunk 0x145317bf0
int32 ADiscEntity::GetDiscPasses()
{
	return networkedPassCount;
}

// native thunk 0x143526b80
FVector ADiscEntity::GetDiscPosition() const
{
	return GetActorLocation();
}

// native thunk 0x145317c10
// impl 0x145370260
FVector ADiscEntity::GetDiscVelocity()
{
	return physicsSync->PhysicsSyncRepData.velocity;
}

// native thunk 0x1435228c0
FVector ADiscEntity::GetForwardVectorLuau()
{
	return GetActorForwardVector();
}

// native thunk 0x145317c50
FVector ADiscEntity::GetGravityDirection()
{
	return gravityComponent->GetGravityDir();
}

// native thunk 0x145317da0
AVRPawn* ADiscEntity::GetPlayerWhoSpawnedThisBall() const
{
	return PlayerWhoSpawnedThisBall;
}

// native thunk 0x145317dc0
// impl 0x1453716c0
bool ADiscEntity::GetTrailVisibility() const
{
	if (!GetWorld())
	{
		return false;
	}
	UA2VisualEffectsSubsystem* VisualEffects = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>();
	if (!VisualEffects)
	{
		UE_LOG(LogA2VisualEffects, Error, TEXT("ADiscEntity::GetTrailVisibility: Failed to get visual effects subsystem."));
		return false;
	}
	return VisualEffects->GetComponentIsTrailing(sphereComponent);
}

// native thunk 0x145317f80 (virtual slot 229, 0x145373c30)
void ADiscEntity::Multicast_UnreliablePlayerHit_Implementation(const float AccelerationMagnitude)
{
	ClientUnreliablePlayerHit(AccelerationMagnitude);
}

// native thunk 0x145318010
// impl 0x145374550
void ADiscEntity::OnGrabbedCallback(UGrabComponent* grabComponent)
{
	AVRPawn* GrabbingPawn = grabComponent->Pawn;
	// TODO(names): AVRPawn tuning setters (value < 0 restores the pawn default):
	//   0x145504150(GrabbingPawn, GrabOverride500) -> +0xD78; 0x145503760(GrabOverride4FC) -> +0x9EC; 0x145504210(GrabOverride508) -> +0x9B0;
	//   0x1455041b0(GrabOverride504) -> +0xAC0; 0x1455041e0(GrabOverride4F8) -> +0xBF8
	lastPlayerToHoldThis = grabComponent->Pawn;
}

// native thunk 0x145318190
// impl 0x145374b00
void ADiscEntity::OnReleasedCallback(UGrabComponent* grabComponent)
{
	if (grabComponent)
	{
		if (AVRPawn* GrabbingPawn = grabComponent->Pawn)
		{
			// TODO(names): same five AVRPawn tuning setters as OnGrabbedCallback; the release path passes the values left in
			// xmm1 by the caller (decomp shows no explicit argument; likely -1 = restore defaults).
		}
	}
}

// native thunk 0x145318220
// impl 0x145374b70
void ADiscEntity::OnRep_IsFrozen()
{
	if (bIsFrozen)
	{
		if (ballSoundComponent)
		{
			ballSoundComponent->Stop();
		}
		LastFrozenTime = (int32)GetWorld()->TimeSeconds;
	}
	SetTrailVisibility(!bIsFrozen);
}

// native thunk 0x145318240
// impl 0x145374bd0
void ADiscEntity::OnRep_IsPooled()
{
	if (bIsPooled)
	{
		MovementComponent->bSimulationEnabled = false;
		MovementComponent->bShouldUpdate = false;
		if (bIsHeartBall)
		{
			SetHidden(true);
			SetVisibilityOfDiscComponents(false);
			SetActorEnableCollision(false);
		}
	}
	else
	{
		MovementComponent->bSimulationEnabled = true;
		MovementComponent->bShouldUpdate = true;
		if (bIsHeartBall)
		{
			SetHidden(false);
			SetActorEnableCollision(true);
		}
	}
}

// native thunk 0x145318260
// impl 0x145374c70
void ADiscEntity::OnRep_ModuleSlot()
{
	if (ModuleSlot)
	{
		ModuleSlot->DiscEntities.AddUnique(this);
	}
}

// native thunk 0x14345ff20 (virtual slot 227, 0x145374d00)
void ADiscEntity::OnRep_PlayerWhoSpawnedThisBall_Implementation()
{
	if (bIsHeartBall)
	{
		if (IsValid(PlayerWhoSpawnedThisBall))
		{
			PlayerWhoSpawnedThisBall->HeartBall = this;
		}
	}
}

// native thunk 0x145318280
// impl 0x145375b50
void ADiscEntity::PlayerHitOnServerLuau(ADiscEntity* Disc, const FReplicatedPhysicsObjectData& Data, bool bIsLeftHand)
{
	PlayerHit.Broadcast(Disc, Data);
	Disc->NewHitEvent(Data, bIsLeftHand);
	if (Spawner)
	{
		AVRPawn* RecentPawn = nullptr;
		AVRPawn* PreviousPawn = nullptr;
		if (RollbackRecentPlayerHit != -1)
		{
			RecentPawn = AVRPawn::GetPlayerByID(GetWorld(), RollbackRecentPlayerHit);
		}
		if (RollbackPreviousPlayerHit != -1)
		{
			PreviousPawn = AVRPawn::GetPlayerByID(GetWorld(), RollbackPreviousPlayerHit);
		}

		FLuauPhysicsObjectData LuauData;
		LuauData.timestamp = Data.timestamp;
		LuauData.TeamRecentHit = RecentPawn ? (int32)RecentPawn->GetPawnTeamIndex() : -1;
		LuauData.TeamLastHit = PreviousPawn ? (int32)PreviousPawn->GetPawnTeamIndex() : -1;
		LuauData.isHolding = Data.isHolding;
		LuauData.isLeftHandHeld = Data.isLeftHandHeld;
		LuauData.position = Data.position;
		LuauData.velocity = Data.velocity;
		LuauData.angVelocity = Data.angVelocity;
		LuauData.bounces = Data.bounces;
		LuauData.hitsCount = Data.hitsCount;
		LuauData.simulationEnabled = Data.simulationEnabled;
		LuauData.bShouldUpdate = Data.bShouldUpdate;
		Spawner->PlayerHitLuau.Broadcast(Disc, LuauData);
	}
}

// native thunk 0x1453184a0 (virtual slot 228, 0x145378b30; same folded body as SetVelocity)
void ADiscEntity::Server_SetVelocity_Implementation(const FVector& vel)
{
	MovementComponent->Velocity = vel;
	MovementComponent->AngularVelocity = FVector::ZeroVector;
}

// native thunk 0x1453185c0
// impl 0x145378d60
void ADiscEntity::SetAngularVelocity(const FVector& vel)
{
	MovementComponent->AngularVelocity = vel;
}

// native thunk 0x1453195e0
// impl 0x145378de0
void ADiscEntity::SetEnableHUDIndicator2(bool Enable)
{
	SetEnableHUDIndicator(Enable);
}

// native thunk 0x145319670
// impl 0x145378f60
void ADiscEntity::SetIgnorePawn(AVRPawn* Actor, bool bShouldIgnore)
{
	if (bShouldIgnore)
	{
		PawnsToIgnore.AddUnique(Actor);
	}
	else if (PawnsToIgnore.Contains(Actor))
	{
		PawnsToIgnore.RemoveSingle(Actor);
	}
}

// native thunk 0x145319ce0
// impl 0x1453791d0
void ADiscEntity::SetOwnerServer()
{
	if (physicsSync)
	{
		physicsSync->SetOwnershipData(nullptr, false, false, GetWorld()->TimeSeconds);
	}
}

// native thunk 0x145319d00
// impl 0x145379210
void ADiscEntity::SetPlayerWhoSpawnedThisBall(AVRPawn* InPlayerWhoSpawnedThisBall)
{
	if (IsValid(InPlayerWhoSpawnedThisBall) && PlayerWhoSpawnedThisBall != InPlayerWhoSpawnedThisBall)
	{
		PlayerWhoSpawnedThisBall = InPlayerWhoSpawnedThisBall;
		if (bIsHeartBall)
		{
			InPlayerWhoSpawnedThisBall->HeartBall = this;
		}
		MARK_PROPERTY_DIRTY_FROM_NAME(ADiscEntity, PlayerWhoSpawnedThisBall, this);
		if (GetNetMode() == NM_Standalone)
		{
			OnRep_PlayerWhoSpawnedThisBall();
		}
		else
		{
			MARK_PROPERTY_DIRTY_FROM_NAME(ADiscEntity, PlayerWhoSpawnedThisBall, this);
			if (GetNetMode() == NM_ListenServer)
			{
				OnRep_PlayerWhoSpawnedThisBall();
			}
		}
	}
}

// native thunk 0x14531a4d0
// impl 0x145379540
void ADiscEntity::SetTrailVisibility(const bool bVisible) const
{
	if (GetWorld())
	{
		if (UA2VisualEffectsSubsystem* VisualEffects = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
		{
			if (bVisible)
			{
				VisualEffects->AddTrailingComponent(sphereComponent, VisualEffectsTrailProperties);
			}
			else
			{
				VisualEffects->RemoveTrailingComponent(sphereComponent);
			}
		}
		else
		{
			UE_LOG(LogA2VisualEffects, Error, TEXT("ADiscEntity::SetTrailVisibility: Failed to get visual effects subsystem."));
		}
	}
}

// native thunk 0x14531a560
// impl 0x145378b30
void ADiscEntity::SetVelocity(const FVector& vel)
{
	MovementComponent->Velocity = vel;
	MovementComponent->AngularVelocity = FVector::ZeroVector;
}

// native thunk 0x14531a6d0
// impl 0x14537c910
void ADiscEntity::UnFreeze(bool reenableSimulation)
{
	if (!IsValidLowLevel())
	{
		return;
	}
	NewGrabbableComponent->bIsFrozen = false; // shipping 0x1454d1980 (also marks the push-model property dirty)
	bIsFrozen = false;
	if (reenableSimulation)
	{
		MovementComponent->bSimulationEnabled = true;
		MovementComponent->bShouldUpdate = true;
		if (bIsHeartBall)
		{
			SetHidden(false);
			SetActorEnableCollision(true);
		}
	}
	if (bIsFrozen)
	{
		if (ballSoundComponent)
		{
			ballSoundComponent->Stop();
		}
		LastFrozenTime = (int32)GetWorld()->TimeSeconds;
	}
	SetTrailVisibility(!bIsFrozen);
}
