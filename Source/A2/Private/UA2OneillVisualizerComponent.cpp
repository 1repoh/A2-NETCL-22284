// @reconstructed
// NOTE: complete. ctor 0x145360950 (default ctor: FObjectInitializer::Get), BeginPlay slot 118 = 0x1446cc040 (jmp to UActorComponent::BeginPlay).
// NOTE: no other overrides in shipping (debug drawing presumably compiled out of the shipping build).
#include "UA2OneillVisualizerComponent.h"

// 0x145360950
UA2OneillVisualizerComponent::UA2OneillVisualizerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bDrawSegments = true;
	bDrawGravityDirection = true;
	bDrawTransitionSlices = true;
	LineSpacing = 5000.f;
	DrawDepthPriorityGroup = SDPG_World;
	SidesColor = FLinearColor(1.f, 1.f, 0.f, 1.f);      // 0x14735cbc0
	GravityColor = FLinearColor(0.f, 1.f, 0.f, 1.f);    // 0x14735cba0
	TransitionColor = FLinearColor(1.f, 0.f, 0.f, 1.f); // 0x14735cb90
}

// slot 118, 0x1446cc040: shared jump thunk to the parent implementation
void UA2OneillVisualizerComponent::BeginPlay()
{
	Super::BeginPlay();
}
