// @reconstructed
// NOTE: Done: ctor 0x1453d7f50, GetRenderCullDistance (impl inlined in thunk 0x145303a60).
// NOTE: The class has no other overrides; UA2TextRendererSubsystem drives culling (bCulledByTextRenderer).
#include "UAxTextRenderComponent.h"
#include "Engine/CollisionProfile.h"
#include "UA2TextRendererSubsystem.h"
#include "Engine/World.h"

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

// slot 118, 0x1453de8c0: the base BeginPlay; a squared cull distance other than the default 2250000 (1500 m) with the default 15 m
// distance rewrites RenderCullDistanceInMeters = sqrt(RenderCullDistanceSquared) / 100; registering components join the world's
// UA2TextRendererSubsystem (0x1453d0170; its GetWorld() is evaluated and discarded).
void UAxTextRenderComponent::BeginPlay()
{
	Super::BeginPlay();
	if (RenderCullDistanceSquared != 2250000.0f && RenderCullDistanceInMeters == 15.0f) // +0x564, +0x560
	{
		RenderCullDistanceInMeters = FMath::Sqrt(RenderCullDistanceSquared) * 0.0099999998f;
	}
	if (bShouldRegisterWithTextRendererSubsystem) // +0x568
	{
		if (UWorld* World = GetWorld())
		{
			if (UA2TextRendererSubsystem* Subsystem = World->GetSubsystem<UA2TextRendererSubsystem>())
			{
				Subsystem->GetWorld();
				Subsystem->TextRenderComponents.Add(this); // +0x40
			}
		}
	}
}

// slot 119, 0x1453e8470: the base EndPlay (0x1437d4200), then a registering component leaves the subsystem (every occurrence).
void UAxTextRenderComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (bShouldRegisterWithTextRendererSubsystem)
	{
		if (UWorld* World = GetWorld())
		{
			if (UA2TextRendererSubsystem* Subsystem = World->GetSubsystem<UA2TextRendererSubsystem>())
			{
				Subsystem->GetWorld();
				Subsystem->TextRenderComponents.Remove(this);
			}
		}
	}
}
