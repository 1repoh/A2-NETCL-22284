// @reconstructed
// NOTE: done: ctor (0x14535d3c0). BeginPlay/Tick slots are AActor defaults (no override).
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
