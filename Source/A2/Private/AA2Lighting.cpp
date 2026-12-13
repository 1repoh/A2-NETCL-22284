// @reconstructed
// NOTE: done: ctor (0x145453430). BeginPlay/EndPlay/Tick/GetLifetimeReplicatedProps slots are AActor defaults (no override).
#include "AA2Lighting.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/PostProcessComponent.h"

AA2Lighting::AA2Lighting()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bAllowTickOnDedicatedServer = false;

	ExponentialHeightFogComponent = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("Exponential Height Fog"));
	WholeWorldPostProcessComponent = CreateDefaultSubobject<UPostProcessComponent>(TEXT("Whole World Post Process Component"));
}
