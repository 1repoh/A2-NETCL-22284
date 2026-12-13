// @reconstructed
// NOTE: mc helper #33 (K group). Done: ctor, BeginPlay, Tick; layout asserted. No UFUNCTIONs.
// NOTE:   ictor 0x1452e19e0 -> ctor 0x1454954b0, which calls AActor() 0x1434ee930 (default ctor, no initializer), so the
// NOTE:   source declared the default ctor. vtable 0x148478ea0 (227 slots) differs from AActor 0x147c11bd8 only in slot 0
// NOTE:   (dtor 0x1452e1ea0), 114 BeginPlay 0x1454a03d0 and 158 Tick 0x14303e6e0 (a 5-byte `jmp AActor::Tick 0x14351f760`,
// NOTE:   i.e. an override whose body is only Super::Tick). overrides.json lists wrong EAs for this class (0x14548b2d0,
// NOTE:   0x1430675e0: mid-function addresses); verified against the binary vtable instead.
// NOTE:   +0x298 (4 bytes, zeroed in the ctor) is read by no code in this class; its type is not observable (int32 here).
// NOTE:   0x1437ee370 = USceneComponent::SetHiddenInGame(bool, EVisibilityPropagation); r8b = 2 = Propagate, i.e. the
// NOTE:   inline SetHiddenInGame(true, /*bPropagateToChildren*/ true).
#include "AA2DisplayFrequencyWarning.h"

#include "UAxTextRenderComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(AActor) == 0x298, "AActor shipping size 0x298");
static_assert(STRUCT_OFFSET(AA2DisplayFrequencyWarning, Unknown298) == 0x298, "shipping +0x298");
static_assert(STRUCT_OFFSET(AA2DisplayFrequencyWarning, WarningText) == 0x2A0, "shipping +0x2A0");
static_assert(sizeof(AA2DisplayFrequencyWarning) == 0x2A8, "AA2DisplayFrequencyWarning shipping size 0x2A8");
#endif

// 0x1454954b0
AA2DisplayFrequencyWarning::AA2DisplayFrequencyWarning()
{
	PrimaryActorTick.bCanEverTick = true;

	WarningText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("WarningText"));
	SetRootComponent(WarningText);
}

// 0x1454a03d0
void AA2DisplayFrequencyWarning::BeginPlay()
{
	Super::BeginPlay();
	WarningText->SetHiddenInGame(true, true);
}

// 0x14303e6e0
void AA2DisplayFrequencyWarning::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
