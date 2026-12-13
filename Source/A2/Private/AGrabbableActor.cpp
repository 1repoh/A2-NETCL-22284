// @reconstructed (no own code: verified ctor 0x145495f20, vtable 0x14799a4c0)
// NOTE: done: ctor. Verified (mc helper #2, offline capstone): InternalConstructor 0x145325960 -> ctor 0x145495f20 (rdx not
// NOTE: forwarded = default ctor). Primary vtable 0x14799a4c0 (227 slots) equals AActor's 0x147c11bd8 except slot 0, the
// NOTE: compiler dtor 0x142f67c10 (vtable store + AActor::~AActor 0x1434f0d70 only). No interfaces, no UFUNCTIONs, no statics.
// NOTE: The ctor references only engine code: FName(ANSI) 0x14113a1b0, UGrabbableComponent::StaticClass 0x145325880,
// NOTE: CreateDefaultSubobject 0x1412cb380, AActor::SetRootComponent 0x14351e670.
// NOTE: Cooked data: no cooked asset references AGrabbableActor (only spawned at runtime by UGrabbableComponentCache), so no CDO deltas to check.
// NOTE: FINDING: reflection marks grabbableComp as a raw pointer (no CPF_TObjectPtr); the ctor stores it without a GC barrier. The
// NOTE: generated header declares TObjectPtr (UPROPERTY left untouched per rule 2; Theo/generator decision).
#include "AGrabbableActor.h"
#include "UGrabbableComponent.h"

// 0x145495f20
AGrabbableActor::AGrabbableActor()
{
	PrimaryActorTick.bCanEverTick = false; // and byte [this+0x3A], 0xFD

	grabbableComp = CreateDefaultSubobject<UGrabbableComponent>("Grabbable Component"); // ANSI literal: FName ctor 0x14113a1b0
	SetRootComponent(grabbableComp); // 0x14351e670
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AGrabbableActor, grabbableComp) == 0x298, "AGrabbableActor::grabbableComp +0x298");
static_assert(STRUCT_OFFSET(AGrabbableActor, bUnknown2A0) == 0x2A0, "AGrabbableActor::bUnknown2A0 +0x2A0");
static_assert(sizeof(AGrabbableActor) == 0x2A8, "AGrabbableActor size 0x2A8");
#endif
