// @wip ctor done; BeginPlay 0x1454a14a0, EndPlay 0x144d25600, Tick 0x1454cd300 not reconstructed yet
// NOTE: ctor 0x145496b70 done 1:1 (mc #47): ticks, not replicated; "EntityRenderer" (UA2EntityRenderer) and "RootComponent"
// NOTE:   (USceneComponent) are created (ANSI names), RootComponent assigned directly (no SetRootComponent call), no mobility set.
// NOTE: Left: BeginPlay 0x1454a14a0, EndPlay 0x144d25600, Tick 0x1454cd300 (overrides.json).
#include "ASpectatorRenderer.h"
#include "UA2EntityRenderer.h"
#include "Components/SceneComponent.h"

// shipping 0x145496b70 (ictor 0x145341780). Default ctor: AActor::AActor() 0x1434ee930 is called with `this` only.
ASpectatorRenderer::ASpectatorRenderer()
{
	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 0x02
	bReplicates = false;                  // +0x63 &= ~0x08
	// bIsLocalPlayer (+0x2C0 = 0) and CurrentName (+0x2C8/+0x2D0 = 0) are the member defaults.

	EntityRenderer = CreateDefaultSubobject<UA2EntityRenderer>("EntityRenderer"); // FName(ANSI) 0x14113a1b0, CDSO 0x1412cb380
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	RootComponent = RootSceneComponent; // direct store to +0x1A8
}
