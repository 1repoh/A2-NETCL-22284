// @reconstructed
// NOTE: (mc helper #31) done: ctor 0x14538a9a0, OnRegister 0x1453b0b20, BeginPlay 0x145395310; layout asserted. Nothing left.
// NOTE: Slots verified against the USceneComponent vtable: only 0 (implicit dtor 0x14530da70), 102 (OnRegister) and 118 (BeginPlay)
// NOTE:   differ (190 slots each). No UFUNCTIONs. Original source: A2\Source\A2\Private\GameModeComponents\BallComponent.cpp.
// NOTE: Native readers: UPasserSpawnerComponent (FindComponentByClass<UBallComponent>).
#include "UBallComponent.h"
#include "Components/SphereComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(USceneComponent) == 0x230, "USceneComponent shipping size 0x230");
static_assert(STRUCT_OFFSET(UBallComponent, inGoal) == 0x230, "shipping +0x230");
static_assert(STRUCT_OFFSET(UBallComponent, collider) == 0x238, "shipping +0x238");
static_assert(sizeof(UBallComponent) == 0x240, "UBallComponent shipping size 0x240");
#endif

// 0x14538a9a0: default ctor (FObjectInitializer::Get() 0x1413785e0 -> USceneComponent 0x1437c1b50).
// +0x42 |= 2 = PrimaryComponentTick.bCanEverTick. collider = CreateDefaultSubobject (0x1412cb380, USphereComponent::StaticClass
// 0x143824fa0 twice, bRequired 1, bTransient 0) named from the ANSI literal "Collider" (0x1484e2578); then the virtual
// SetCollisionProfileName (vtable +0x738, slot 231) with FName(TEXT("Trigger")) (wide 0x147f35600, 0x14113a300) and bUpdateOverlaps true.
// inGoal (+0x230) = false is stored last, after the subobject calls.
UBallComponent::UBallComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	collider = CreateDefaultSubobject<USphereComponent>("Collider");
	collider->SetCollisionProfileName(TEXT("Trigger"));
	inGoal = false;
}

// slot 102, 0x1453b0b20: if (collider) collider->SetupAttachment(this, NAME_None) (0x1437f3690), then tail jump to
// USceneComponent::OnRegister (0x1437e6b70).
void UBallComponent::OnRegister()
{
	if (collider)
	{
		collider->SetupAttachment(this);
	}
	Super::OnRegister();
}

// slot 118, 0x145395310: Super (0x143709dd0), then UE_LOG LogTemp Error "test" (record 0x148553cf0, BallComponent.cpp:30).
void UBallComponent::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Error, TEXT("test"));
}
