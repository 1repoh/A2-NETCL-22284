// @reconstructed
// NOTE: Complete. Ctor 0x1453d7d00 (default ctor via FObjectInitializer::Get) only disables ticking; BeginPlay (slot 118) only
// NOTE:   calls the parent. No UFUNCTIONs. The visualizer logic itself is presumably in Blueprint.
#include "UA2RecoveryPathVisualizerComponent.h"

// ctor 0x1453d7d00
UA2RecoveryPathVisualizerComponent::UA2RecoveryPathVisualizerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

// slot 118 UActorComponent::BeginPlay, 0x1446cc040 (thunk to the parent implementation)
void UA2RecoveryPathVisualizerComponent::BeginPlay()
{
	Super::BeginPlay();
}
