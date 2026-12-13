// @reconstructed
// NOTE: done: ctor 0x145495540, BeginPlay 0x1454a0400, EndPlay 0x1454a9ba0, Tick 0x1454cc3a0, the tool virtuals 229..235, the three Server
// NOTE:   RPC bodies (slots 237 / 238 / 239: SetAdjustedMaxDistance 0x1454c1d90, ServerDestroy = the shared AActor-destroy thunk 0x14350cb30,
// NOTE:   SetTetherAttached 0x1454c1da0), OnRep_AdjustedMaxDistance 0x1454ba0d0, OnRep_WallHit 0x1454ba320 and the helpers ApplyWallHit
// NOTE:   0x1454c9040, AttachTether 0x1454a6c10, ReleaseTether 0x1454c13c0, ApplyTetherForce 0x1454ce130, SetAdjustedMaxDistance 0x1454c7460,
// NOTE:   UpdateTracePreview 0x1454a7cd0. Log category byte_1496D89F8 = LogTemp (Warning).
#include "AA2TetherTool.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"
#include "UA2ToolSpawnerKioskComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/SphereComponent.h"
#include "PhysicsEngine/PhysicsConstraintComponent.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

static const TCHAR* TetherNetRoleName(const AActor* Actor)
{
	return Actor->GetLocalRole() == ROLE_Authority ? TEXT("Server") : TEXT("Client"); // actor +0x158 == 3
}

// 0x145495540
AA2TetherTool::AA2TetherTool(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer) // 0x145495740
{
	HeldTetherMaxDistance = 500.f;    // +0x308
	SpoolRate = 400.f;                // +0x30C
	DeployMethod = (ETetherDeployMethod)1; // +0x310
	FiredTetherMaxDistance = 10000.f; // +0x314
	bTetherAttached = false;          // +0x430
	AdjustedMaxDistance = 0.f;        // +0x440

	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
	ArrowComponent->SetupAttachment(RootComponent);
	ArrowComponent->SetHiddenInGame(false); // byte +0x191 &= ~8 (bHiddenInGame)

	TetherAttachPoint = CreateDefaultSubobject<USphereComponent>(TEXT("TetherAttachPoint"));
	TetherAttachPoint->SetCollisionProfileName(TEXT("NoCollision"), true); // vtable +0x738
	TetherAttachPoint->SetMobility(EComponentMobility::Movable);           // vtable +0x5A8 (2)
	TetherAttachPoint->SetupAttachment(SphereComponent);                   // tool base +0x2B0

	TetherTracePreviewComponent = CreateDefaultSubobject<USceneComponent>(TEXT("TetherTracePreviewComponent"));
	TetherTracePreviewComponent->SetupAttachment(RootComponent);
	TetherTracePreviewComponent->SetHiddenInGame(true);
}

// vtable slot 62, shipping 0x1454aec50
void AA2TetherTool::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2TetherTool, WallHit);
	DOREPLIFETIME(AA2TetherTool, AdjustedMaxDistance);
}

// slot 114, 0x1454a0400: the base BeginPlay inlined (owner pawn becomes the holder), then the constraint lookup
void AA2TetherTool::BeginPlay()
{
	Super::BeginPlay();
	PhysicsConstraint = FindComponentByClass<UPhysicsConstraintComponent>(); // +0x438 (vtable +0x6F0, checked cast)
}

// slot 115, 0x1454a9ba0: the holder's tether pull is cleared, then the base EndPlay (inlined in shipping)
void AA2TetherTool::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (HoldingPawn != nullptr)
	{
		HoldingPawn->ConstantAcceleration = FVector::ZeroVector; // +0x1C38
	}
	Super::EndPlay(EndPlayReason);
}

// slot 158, 0x1454cc3a0
void AA2TetherTool::Tick(float DeltaSeconds)
{
	AActor::Tick(DeltaSeconds); // 0x14351f760 (AActor::Tick directly)
	if (bTetherAttached)
	{
		ApplyTetherForce();
		if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled())
		{
			if (const AVRPlayerController* Controller = Cast<AVRPlayerController>(HoldingPawn->GetController())) // pawn +0x2D0
			{
				// spool in on brake / big booster, out on either thruster (controller state +0xBC8 left / +0xBD8 right)
				const FVRControllerState& State = Controller->ControllerState;
				const bool bSpoolIn = State.bRightBigBooster || State.bLeftBrake;
				const bool bSpoolOut = State.bRightThruster || State.bLeftThruster;
				if (bSpoolIn || bSpoolOut)
				{
					const float Step = DeltaSeconds * SpoolRate; // +0x30C
					const float NewMaxDistance = bSpoolIn ? AdjustedMaxDistance - Step : AdjustedMaxDistance + Step;
					UE_LOG(LogTemp, Warning, TEXT("%s: Reducing distance to %f"), TetherNetRoleName(this), NewMaxDistance);
					SetAdjustedMaxDistance(NewMaxDistance);
				}
			}
		}
	}
	else if (HoldingPawn != nullptr && GrabbableComponent->bIsGrabbed && HoldingPawn->IsLocallyControlled()) // grabbable +0x262
	{
		// fired tethers preview their full range; held tethers preview the arrow length (arrow +0x520)
		UpdateTracePreview(DeployMethod == (ETetherDeployMethod)1 ? FiredTetherMaxDistance : ArrowComponent->ArrowLength);
	}
}

// slot 229, 0x1454a01f0
void AA2TetherTool::AttachToPawn()
{
	ReleaseTether(); // 0x1454c13c0
	Super::AttachToPawn(); // base body inlined in shipping
}

// slot 230, 0x1454b3cd0
bool AA2TetherTool::HasActiveGrabComponent(bool bSuperRelevant) const
{
	if (bTetherAttached && bSuperRelevant)
	{
		return true;
	}
	return IsValid(ActiveGrabComponent);
}

// slot 231, 0x1454a29a0
bool AA2TetherTool::Unknown231() const
{
	return bTetherAttached;
}

// slot 232, 0x1454ba800: a fired tether deploys at the previewed hit
void AA2TetherTool::OnTriggerPressed()
{
	if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled() && !bTetherAttached && DeployMethod == (ETetherDeployMethod)1 && WallHit.bBlockingHit)
	{
		ApplyWallHit(WallHit);
	}
}

// slot 233, 0x1454ba860: releasing the trigger retracts a fired tether
void AA2TetherTool::OnTriggerReleased()
{
	if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled() && bTetherAttached && DeployMethod == (ETetherDeployMethod)1)
	{
		ApplyWallHit(FHitResult()); // 0x143348260 (empty hit -> release)
	}
}

// slot 234, 0x1454b7d40: the base OnGrabbed (inlined in shipping), then an attached tether is released, ticking starts for the local holder,
// and the held distance becomes the adjusted maximum
void AA2TetherTool::OnGrabbed(UGrabComponent* GrabComponent)
{
	Super::OnGrabbed(GrabComponent);
	if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled())
	{
		if (bTetherAttached)
		{
			ApplyWallHit(FHitResult());
		}
		SetActorTickEnabled(true); // vtable +0x480
	}
	SetAdjustedMaxDistance(HeldTetherMaxDistance); // 0x1454c7460 inlined (+0x308)
}

// slot 235, 0x1454b9a40
void AA2TetherTool::OnReleased(UGrabComponent* GrabComponent)
{
	Super::OnReleased(GrabComponent); // 0x1454b9ad0
	if (DeployMethod == (ETetherDeployMethod)0 && HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled())
	{
		// a held tether deploys where it was aimed when let go; an attached one keeps ticking off
		if (bTetherAttached)
		{
			SetActorTickEnabled(false);
			return;
		}
		if (WallHit.bBlockingHit)
		{
			ApplyWallHit(WallHit);
		}
	}
	SetActorTickEnabled(false);
}

// native thunk 0x1453040f0, impl 0x1454ba0d0
void AA2TetherTool::OnRep_AdjustedMaxDistance()
{
	SetAdjustedMaxDistance(AdjustedMaxDistance);
}

// native thunk 0x145304130 -> 0x1454c9040(this, &WallHit)
void AA2TetherTool::OnRep_WallHit()
{
	const FHitResult NewWallHit = WallHit;
	ApplyWallHit(NewWallHit);
}

// native thunk 0x143ae4020 (vtable +0x770, slot 238 = the shared 0x14350cb30 body: K2_DestroyActor)
void AA2TetherTool::ServerDestroy_Implementation()
{
	Destroy();
}

// native thunk 0x1453045d0, slot 237 0x1454c1d90
void AA2TetherTool::ServerSetAdjustedMaxDistance_Implementation(float NewMaxDistance)
{
	AdjustedMaxDistance = NewMaxDistance; // +0x440
}

// native thunk 0x145304660, slot 239 0x1454c1da0 (thunk to 0x1454c9040)
void AA2TetherTool::ServerSetTetherAttached_Implementation(const FHitResult& HitResult)
{
	ApplyWallHit(HitResult);
}

// 0x1454c9040
void AA2TetherTool::ApplyWallHit(const FHitResult& Hit)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		ServerSetTetherAttached(Hit); // 0x145303100
	}
	WallHit = Hit; // +0x338
	if (WallHit.bBlockingHit) // +0x3E5 bit0
	{
		AttachTether();
	}
	else
	{
		ReleaseTether();
	}
}

// 0x1454a6c10
void AA2TetherTool::AttachTether()
{
	if (bTetherAttached)
	{
		return;
	}
	SphereComponent->SetSimulatePhysics(false); // vtable +0x6A0
	if (DeployMethod == (ETetherDeployMethod)1)
	{
		// fired: the attach point sticks to the hit component, facing along the impact normal
		TetherAttachPoint->AttachToComponent(WallHit.Component.Get(), FAttachmentTransformRules::KeepWorldTransform); // rules 0x14B5A3BB0 {1,1,1,0}
		TetherAttachPoint->SetWorldRotation(WallHit.ImpactNormal.Rotation()); // 0x1410623a0, 0x143853360
		TetherAttachPoint->SetWorldLocation(WallHit.ImpactPoint);              // 0x1438529c0
	}
	else
	{
		// held: the whole tool sticks to the hit actor
		AttachToActor(WallHit.HitObjectHandle.FetchActor(), FAttachmentTransformRules::KeepWorldTransform); // 0x14393b9a0, 0x1434f6070
		SetActorRotation(WallHit.ImpactNormal.Rotation());
		SetActorLocation(WallHit.ImpactPoint);
	}
	bTetherAttached = true;
	if (DeployMethod == (ETetherDeployMethod)1)
	{
		SetAdjustedMaxDistance(WallHit.Distance); // +0x340
	}
	UE_LOG(LogTemp, Warning, TEXT("%s: Deploying tether"), TetherNetRoleName(this));
	if (TetherTracePreviewComponent->bHiddenInGame) // byte +0x191 bit 3 (as in shipping: the call only runs while already hidden)
	{
		TetherTracePreviewComponent->SetHiddenInGame(true);
	}
}

// 0x1454c13c0
void AA2TetherTool::ReleaseTether()
{
	if (!bTetherAttached)
	{
		return;
	}
	if (HoldingPawn != nullptr)
	{
		HoldingPawn->ConstantAcceleration = FVector::ZeroVector; // +0x1C38
	}
	bTetherAttached = false;
	WallHit = FHitResult();
	TetherAttachPoint->AttachToComponent(SphereComponent, FAttachmentTransformRules::SnapToTargetNotIncludingScale); // rules 0x14B5A3BB4 {2,2,1,0}
	UE_LOG(LogTemp, Warning, TEXT("%s: Retracting tether"), TetherNetRoleName(this));
}

// 0x1454ce130
void AA2TetherTool::ApplyTetherForce()
{
	const FVector AttachLocation = TetherAttachPoint->GetComponentLocation(); // ComponentToWorld translation +0x1F0
	const USceneComponent* PawnRoot = HoldingPawn->GetRootComponent();       // holder +0x1A8, unchecked holder
	const FVector PawnLocation = PawnRoot != nullptr ? PawnRoot->GetComponentLocation() : FVector::ZeroVector;
	const float Excess = (float)(PawnLocation - AttachLocation).Size() - AdjustedMaxDistance; // +0x440
	if (Excess <= 0.f)
	{
		return;
	}
	const FVector Pull = (AttachLocation - PawnLocation).GetSafeNormal() * (double)(Excess * 10.f);
	if (HoldingPawn != nullptr)
	{
		HoldingPawn->ConstantAcceleration = Pull;
	}
	if (AVRPawn* AnchorPawn = Cast<AVRPawn>(TetherAttachPoint->GetAttachmentRootActor())) // 0x143836ba0
	{
		AnchorPawn->ConstantAcceleration = -Pull;
	}
}

// 0x1454c7460
void AA2TetherTool::SetAdjustedMaxDistance(float NewMaxDistance)
{
	if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled() && GetLocalRole() != ROLE_Authority)
	{
		ServerSetAdjustedMaxDistance(NewMaxDistance); // 0x1453030b0
	}
	AdjustedMaxDistance = NewMaxDistance;
	OnTetherMaxDistanceChanged.Broadcast(AdjustedMaxDistance); // +0x318
}

// 0x1454a7cd0
bool AA2TetherTool::UpdateTracePreview(float Distance)
{
	FHitResult Hit;
	const FVector Start = ArrowComponent->GetComponentLocation();
	const FVector End = Start + ArrowComponent->GetForwardVector() * (double)Distance; // 0x1437f1400
	FCollisionQueryParams Params; // stat id 0x149A006B8 response defaults
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(HoldingPawn);
	GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params); // 0x14371e2d0
	FColor ArrowColor;
	if (Hit.bBlockingHit)
	{
		WallHit = Hit;
		TetherTracePreviewComponent->SetWorldLocation(Hit.Location);
		if (TetherTracePreviewComponent->bHiddenInGame)
		{
			TetherTracePreviewComponent->SetHiddenInGame(false);
		}
		ArrowColor = FColor(255, 255, 0, 255); // 0xFFFFFF00 (BGRA bytes 00 FF FF FF)
	}
	else
	{
		WallHit = FHitResult();
		TetherTracePreviewComponent->SetWorldLocation(FVector::ZeroVector);
		if (!TetherTracePreviewComponent->bHiddenInGame)
		{
			TetherTracePreviewComponent->SetHiddenInGame(true);
		}
		ArrowColor = FColor(255, 0, 0, 255);   // 0xFFFF0000
	}
	ArrowComponent->SetArrowColor(FLinearColor(ArrowColor)); // FLinearColor(FColor) through the sRGB table, then SetArrowColor (vtable +0xA08)
	return Hit.bBlockingHit;
}
