// @reconstructed
// NOTE: done: ctor (0x14535d900), BeginPlay, SetActorHiddenInGame, TickingBoxOverlapped (0x14537c700), TickingBoxEndOverlapped (0x14537c660).
// NOTE: Subobject names and the "OverlapOnlyPawn" profile come from pooled (garbled) literals; the names match the properties.
// NOTE: Tick 0x14537a160: spawn branch + distance culling (bin0 #3) and the visible path (bin1 #12) are done: the local pawn entity's
// NOTE: FA2PlayerReplicatedDataFragment::FrequentData copy + FA2PlayerCosmeticsFragment (UA2Entity::GetEntityView 0x145425a80,
// NOTE: FMassEntityView::GetFragmentPtrChecked 0x144754ea0), root = proxy location +
// NOTE: rotation (bFacePlayer: look-at rotation on PlayerRendererParent, then its RelativeRotation; else GetActorRotation), hand
// NOTE: positions unrotated by AVRPawn::GetCurrentHMDRotation 0x1454ea1b0 yaw, hand rotations zeroed, then
// NOTE: APlayerRenderer::PushReplicatedState 0x1454152f0 (call site 0x14537a848).
// NOTE: entity #1: file-local AA2PlayerProxyCalls copy removed (rule 3a); calls go to UA2Entity::GetEntityView.
// NOTE: finding: the proxy renders the LOCAL pawn's own replicated data at the proxy's location (a stand-in/mirror of the viewer).
#include "AA2PlayerProxy.h"
#include "AVRPawn.h"
#include "APlayerRenderer.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "MassEntitySubsystem.h"
#include "MassEntityView.h"
#include "UA2EntityRenderer.h"
#include "UA2PlayerEntity.h"

AA2PlayerProxy::AA2PlayerProxy(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bFacePlayer = true;
	PlayerRendererClass = nullptr;
	RenderDistanceSquared = 250000.f;
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	PlayerRenderer = nullptr;
	StartTickingBox = CreateDefaultSubobject<UBoxComponent>(TEXT("StartTickingBox"));
	StartTickingBox->SetupAttachment(RootComponent);
	StartTickingBox->SetCollisionProfileName(TEXT("OverlapOnlyPawn"), false);
	PlayerRendererParent = CreateDefaultSubobject<USceneComponent>(TEXT("RendererParent")); // shipping subobject name (ctor 0x14535d900)
	PlayerRendererParent->SetupAttachment(RootComponent);
}

void AA2PlayerProxy::BeginPlay()
{
	Super::BeginPlay();
	StartTickingBox->OnComponentBeginOverlap.AddDynamic(this, &AA2PlayerProxy::TickingBoxOverlapped);
	StartTickingBox->OnComponentEndOverlap.AddDynamic(this, &AA2PlayerProxy::TickingBoxEndOverlapped);
}

void AA2PlayerProxy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()); // impl 0x1454eac60
	if (!LocalPawn)
	{
		return;
	}

	if (!IsValid(PlayerRenderer))
	{
		if (!PlayerRendererClass)
		{
			return;
		}
		// Inlined UWorld::SpawnActorDeferred<T>: Owner/Instigator null, collision Undefined, scale MultiplyWithRoot, bDeferConstruction.
		const FTransform SpawnTransform;
		PlayerRenderer = GetWorld()->SpawnActorDeferred<APlayerRenderer>(PlayerRendererClass, SpawnTransform); // 0x143abb120
		PlayerRenderer->SetActorTickEnabled(false); // unchecked in shipping
		PlayerRenderer->entityRenderer->SetEntity(LocalPawn->entity); // 0x14342a6c0, both pointers unchecked in shipping
		// 0x149a072b4 is runtime-initialised, read as KeepRelativeTransform (same global as UHUDIndicatorComponent).
		PlayerRenderer->AttachToComponent(PlayerRendererParent, FAttachmentTransformRules::KeepRelativeTransform); // 0x1434f60f0
		PlayerRenderer->FinishSpawning(SpawnTransform); // 0x1435009a0
		if (PlayerRenderer)
		{
			const bool bUseComplexMesh = false;
			PlayerRenderer->ShowHandRollers(bUseComplexMesh); // 0x145441c90
			PlayerRenderer->ShowHUD(false);                   // 0x145441aa0
			PlayerRenderer->ShowHUDMesh(false);               // 0x145441ad0
			PlayerRenderer->ShowHUDWidget(false);             // 0x145441bb0
			PlayerRenderer->DisableAllSoundComponents();      // 0x1454216d0
			PlayerRenderer->DestroyBPComponentsOnRemotePlayers(); // event caller 0x1453341a0
		}
		PlayerRenderer->isLocalPlayer = false; // +0x4D4
		SetActorHiddenInGame(true);
		return;
	}

	const float DistanceSquared = FVector::DistSquared(GetActorLocation(), LocalPawn->GetActorLocation());
	if (DistanceSquared > RenderDistanceSquared)
	{
		PlayerRenderer->SetActorHiddenInGame(true);
		return;
	}
	PlayerRenderer->SetActorHiddenInGame(false);

	// Visible path 0x14537a2d9..0x14537a848.
	const FVector ProxyLocation = GetActorLocation(); // 0x14537a2d9 (kept in xmm12 / rbp+0x160)

	// 0x14537a340..0x14537a3bd: 0x110-byte copy (FrequentData only; LastTimeGotRepData +0x110 is not copied).
	FReplicatedFrequentData Data = LocalPawn->entity->GetEntityView() // call 0x145425a80 at 0x14537a340
		.GetFragmentData<FA2PlayerReplicatedDataFragment>().FrequentData; // StaticStruct 0x1452ea500, 0x144754ea0
	const FA2PlayerCosmeticsFragment& Cosmetics = LocalPawn->entity->GetEntityView() // call 0x145425a80 at 0x14537a3c7
		.GetFragmentData<FA2PlayerCosmeticsFragment>(); // StaticStruct 0x1452ea4c0, 0x144754ea0 (second view, as in shipping)

	FRotator RootRotation;
	if (bFacePlayer) // +0x298
	{
		// Evaluation order as in shipping: up vector (0x1437e1420, else FVector::UpVector 0x1494bc310), pawn location, proxy location.
		const FVector Up = GetActorUpVector();
		const FVector ToViewer = LocalPawn->GetActorLocation() - GetActorLocation();
		// FRotationMatrix::MakeFromXZ 0x1430c8410 (verified: row 1 = normalized Z^X, UpVector fallback) -> FMatrix::Rotator 0x14109d430
		// -> FRotator::Quaternion 0x141099650 -> FQuat::Rotator 0x14109d8d0 -> USceneComponent::SetWorldRotation(FRotator, false, nullptr,
		// ETeleportType::None) 0x1437f0660.
		PlayerRendererParent->SetWorldRotation(FRotationMatrix::MakeFromXZ(ToViewer, Up).Rotator().Quaternion().Rotator());
		RootRotation = PlayerRendererParent->GetRelativeRotation(); // direct read +0x148 at 0x14537a5a2

		// AVRPawn::GetCurrentHMDRotation 0x1454ea1b0, called once per hand (0x14537a5c0 left, 0x14537a64d right). pedis-verified (entity #1):
		// .Yaw (+8) * PI/360 (0x148553af8 = 0x3f81df46aaaaaaab), scalar sincos 0x1471bb370, then v + w*t + cross(q,t) with t = 2*cross(q,v)
		// and q = (0, 0, -sin, cos) on X/Y (Z written back unchanged) = FQuat(UpVector, DegToRad(Yaw)).UnrotateVector.
		Data.leftHand.position = FQuat(FVector::UpVector, FMath::DegreesToRadians(LocalPawn->GetCurrentHMDRotation().Yaw)).UnrotateVector(Data.leftHand.position);
		Data.rightHand.position = FQuat(FVector::UpVector, FMath::DegreesToRadians(LocalPawn->GetCurrentHMDRotation().Yaw)).UnrotateVector(Data.rightHand.position);
		Data.leftHand.rotation = FRotator::ZeroRotator;  // 0x14537a717/0x14537a72f (0x1494bc3f8)
		Data.rightHand.rotation = FRotator::ZeroRotator; // 0x14537a737/0x14537a73e
	}
	else
	{
		RootRotation = GetActorRotation(); // inlined: RootComponent ? GetComponentRotation() (cache 0x1420cfa20) : ZeroRotator
	}
	Data.root.position = ProxyLocation; // 0x14537a843 (+0x10..+0x20)
	Data.root.rotation = RootRotation;  // 0x14537a83b/0x14537a83f (+0x28..+0x40)

	PlayerRenderer->PushReplicatedState(Data, Cosmetics); // 0x1454152f0, call site 0x14537a848
}

void AA2PlayerProxy::SetActorHiddenInGame(bool bNewHidden)
{
	Super::SetActorHiddenInGame(bNewHidden);
}

bool AA2PlayerProxy::IsValidLocalPlayerBody(AActor* OtherActor, UPrimitiveComponent* OtherComp) const
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	return Pawn && Pawn->IsLocallyControlled() && OtherComp == Pawn->rootCollision;
}

// native thunk 0x1452f7260, impl 0x14537c660
void AA2PlayerProxy::TickingBoxEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (IsValidLocalPlayerBody(OtherActor, OtherComp))
	{
		SetActorTickEnabled(false);
		if (PlayerRenderer)
		{
			PlayerRenderer->SetActorHiddenInGame(true);
		}
	}
}

// native thunk 0x1452f73c0, impl 0x14537c700
void AA2PlayerProxy::TickingBoxOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (IsValidLocalPlayerBody(OtherActor, OtherComp))
	{
		SetActorTickEnabled(true);
		if (PlayerRenderer)
		{
			PlayerRenderer->SetActorHiddenInGame(false);
		}
	}
}
