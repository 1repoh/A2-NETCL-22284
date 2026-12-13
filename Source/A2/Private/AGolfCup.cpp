// @reconstructed
// NOTE: Done (mc helper #18): ctor 0x1453d68e0 (default ctor: ictor 0x145321780 passes only GetObj(), AActor::AActor() 0x1434ee930),
// NOTE:   BeginPlay (slot 114, 0x143033410), Tick (slot 158, 0x14303e6e0), PostInitializeComponents (slot 164, 0x1451de7b0): all three are
// NOTE:   one-instruction jmps to the AActor implementations (AActor vtable slots 114/158/164 = 0x1434f65a0/0x14351f760/0x14350ef00), i.e. Super only.
// NOTE:   UFUNCTIONs: BallInCup 0x1453dc320, OnGoalBeginOverlap 0x1453f03b0, SetCupVisibility 0x1453f4d00, SetOutlineVisibility 0x1453f5650.
// NOTE:   SetEnableHUDIndicator is a BlueprintImplementableEvent (no native body). Dtor 0x1453219e0 is compiler-generated (OnBallInCup
// NOTE:   invocation-list free + AActor dtor). Every own function is real; nothing left.
// NOTE: Findings: 0x1453220d0 = FGolfCupDelegate wrapper (OnBallInCup.Broadcast), 0x145312150 = ADiscEntity::StaticClass (the IDA name
// NOTE:   "____3::StaticClass" is garbled), 0x1437ee370 = USceneComponent::SetHiddenInGame(bool, EVisibilityPropagation) (r8b = 2 = Propagate).
// NOTE:   The ctor names its subobjects with narrow literals ("Normal Visual" etc. go through the ANSI FName ctor 0x14113a1b0) except
// NOTE:   TEXT("Root") (wide FName ctor 0x14113a300); kept that way. GoalTriggerVolume is created as a USphereComponent.
// NOTE:   SetCupVisibility does nothing when Show is false (test dl,dl / je ret at 0x1453f4d00): shipping behavior, kept.
// NOTE:   OnGoalBeginOverlap is not bound in native code (ctor/BeginPlay/PostInitializeComponents don't bind it); Blueprint binds it.
#include "AGolfCup.h"
#include "ADiscEntity.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AGolfCup, OnBallInCup) == 0x298, "AGolfCup::OnBallInCup +0x298");
static_assert(STRUCT_OFFSET(AGolfCup, NormalVisual) == 0x2A8, "AGolfCup::NormalVisual +0x2A8");
static_assert(STRUCT_OFFSET(AGolfCup, HiddenVisual) == 0x2B0, "AGolfCup::HiddenVisual +0x2B0");
static_assert(STRUCT_OFFSET(AGolfCup, GoalTriggerVolume) == 0x2B8, "AGolfCup::GoalTriggerVolume +0x2B8");
static_assert(STRUCT_OFFSET(AGolfCup, OutlineMesh) == 0x2C0, "AGolfCup::OutlineMesh +0x2C0");
static_assert(sizeof(AGolfCup) == 0x2C8, "AGolfCup shipping size 0x2C8");
#endif

// ctor 0x1453d68e0
AGolfCup::AGolfCup()
{
	PrimaryActorTick.bCanEverTick = true; // or byte [this+0x3A], 2

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	NormalVisual = CreateDefaultSubobject<USceneComponent>("Normal Visual");
	NormalVisual->SetupAttachment(Root);

	HiddenVisual = CreateDefaultSubobject<USceneComponent>("Hidden Visual");
	HiddenVisual->SetupAttachment(Root);

	GoalTriggerVolume = CreateDefaultSubobject<USphereComponent>("Goal Trigger Volume");
	GoalTriggerVolume->SetupAttachment(Root);

	OutlineMesh = CreateDefaultSubobject<UStaticMeshComponent>("Outline Mesh");
	OutlineMesh->SetupAttachment(GoalTriggerVolume);
}

// vslot 114, 0x143033410: jmp AActor::BeginPlay
void AGolfCup::BeginPlay()
{
	Super::BeginPlay();
}

// vslot 158, 0x14303e6e0: jmp AActor::Tick
void AGolfCup::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

// vslot 164, 0x1451de7b0: jmp AActor::PostInitializeComponents
void AGolfCup::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

// native thunk 0x145322680, impl 0x1453dc320
void AGolfCup::BallInCup(int32 Score)
{
	OnBallInCup.Broadcast(this, Score);
}

// native thunk 0x145322c70, impl 0x1453f03b0
void AGolfCup::OnGoalBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (Cast<ADiscEntity>(OtherActor))
	{
		OnBallInCup.Broadcast(this, 3);
	}
}

// native thunk 0x1453238b0, impl 0x1453f4d00
void AGolfCup::SetCupVisibility(bool Show)
{
	if (Show)
	{
		NormalVisual->SetHiddenInGame(!Show, true);
		HiddenVisual->SetHiddenInGame(Show, true);
	}
}

// native thunk 0x145323b30, impl 0x1453f5650
void AGolfCup::SetOutlineVisibility(bool Show)
{
	OutlineMesh->SetHiddenInGame(!Show, true);
}
