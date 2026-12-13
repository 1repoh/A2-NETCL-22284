// @reconstructed
// NOTE: done: ctor (0x14535d3c0), BeginPlay (slot 114, 0x143033410) and Tick (slot 158, 0x14303e6e0): both are jmp thunks to the
// NOTE:   AActor versions. The vtable 0x148478788 is ICF-folded with AForcefield's (IDA names it AAxTransitHandle_VFT).
#include "AA2DiscInteractionDebug.h"
#include "Components/SceneComponent.h"
#include "Components/TextRenderComponent.h"

AA2DiscInteractionDebug::AA2DiscInteractionDebug()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp"));
	SetRootComponent(RootComp);

	text = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Text"));
	text->SetupAttachment(RootComponent);
}

// slot 114, 0x143033410 (jmp AActor::BeginPlay 0x1434f65a0)
void AA2DiscInteractionDebug::BeginPlay()
{
	Super::BeginPlay();
}

// slot 158, 0x14303e6e0 (jmp AActor::Tick 0x14351f760)
void AA2DiscInteractionDebug::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
