// @reconstructed
// NOTE: done: ctor, BeginPlay, Tick (all of it). mc helper #2, offline capstone.
// NOTE: InternalConstructor 0x14531cee0 -> ctor 0x145495ef0 (default ctor). Primary vtable 0x148478788 (227 slots) vs AActor
// NOTE: 0x147c11bd8 differs only in slot 0 (compiler dtor 0x1452e1e40), 114 BeginPlay = 0x143033410 and 158 Tick = 0x14303e6e0.
// NOTE: Both are shared ICF bodies that only tail-jump to AActor::BeginPlay 0x1434f65a0 / AActor::Tick 0x14351f760 (Super-only).
// NOTE: No interfaces, no UFUNCTIONs. Cooked: BP_ArenaWall derives from Forcefield (no native subobjects to match).
// NOTE: FINDING: GameStateManager is a raw pointer in shipping (no CPF_TObjectPtr, never zeroed by the ctor); the UPROPERTY is left as generated.
#include "AForcefield.h"

// 0x145495ef0
AForcefield::AForcefield()
{
	PrimaryActorTick.bCanEverTick = true; // or byte [this+0x3A], 2
	// testEnable = false (+0x2A0) comes from the member initializer.
}

// slot 114, 0x143033410
void AForcefield::BeginPlay()
{
	Super::BeginPlay();
}

// slot 158, 0x14303e6e0
void AForcefield::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AForcefield, GameStateManager) == 0x298, "AForcefield::GameStateManager +0x298");
static_assert(STRUCT_OFFSET(AForcefield, testEnable) == 0x2A0, "AForcefield::testEnable +0x2A0");
static_assert(sizeof(AForcefield) == 0x2A8, "AForcefield size 0x2A8");
#endif
