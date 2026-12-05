// @reconstructed
// NOTE: Done: ctor 0x1453d7f50, GetRenderCullDistance (impl inlined in thunk 0x145303a60).
// NOTE: The class has no other overrides; UA2TextRendererSubsystem drives culling (bCulledByTextRenderer).
#include "UAxTextRenderComponent.h"
#include "Engine/CollisionProfile.h"

UAxTextRenderComponent::UAxTextRenderComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	RenderCullDistanceInMeters = 15.f;
	RenderCullDistanceSquared = 2250000.f; // (15 m * 100)^2
	bShouldRegisterWithTextRendererSubsystem = true;
	bCulledByTextRenderer = false;
	SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	SetGenerateOverlapEvents(false);
}

// native thunk 0x145303a60
float UAxTextRenderComponent::GetRenderCullDistance() const
{
	return RenderCullDistanceInMeters * 100.f;
}
