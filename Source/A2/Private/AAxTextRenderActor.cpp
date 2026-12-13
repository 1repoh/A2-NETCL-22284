// @reconstructed (no own code: verified ctor 0x1453d66b0, vtable 0x14791cb10)
// NOTE: done: ctor. Verified (mc helper #2, offline capstone): InternalConstructor 0x145301fd0 -> ctor 0x1453d66b0 with the
// NOTE: initializer forwarded (rdx) = FObjectInitializer ctor; AActor's two ctors are folded at 0x1434ee930. Primary vtable
// NOTE: 0x14791cb10 (227 slots) equals AActor's 0x147c11bd8 except slot 0, the compiler dtor 0x142da9ca0 (vtable store +
// NOTE: AActor::~AActor 0x1434f0d70 only). No interfaces, no UFUNCTIONs, no statics, no tick settings.
// NOTE: The ctor references only engine code: FName(WIDE) 0x14113a300, UAxTextRenderComponent::StaticClass 0x145301330,
// NOTE: CreateDefaultSubobject 0x1412cb380, TObjectPtr GC barrier 0x14125e340 (x2: TextRender, RootComponent).
// NOTE: RootComponent is written directly (store to +0x1A8), not through SetRootComponent.
// NOTE: Cooked data: instances in LD_PKR_Onboarding, PKR_Scraprun, PKR_FTUE_EntranceArea_Unbugged and Prime_SuperStructure use the
// NOTE: archetype Default__AxTextRenderActor with the subobject name "NewTextRenderComponent" (matches the ctor). No cooked BP subclass.
#include "AAxTextRenderActor.h"
#include "UAxTextRenderComponent.h"

// 0x1453d66b0
AAxTextRenderActor::AAxTextRenderActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	TextRender = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("NewTextRenderComponent"));
	RootComponent = TextRender;
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AAxTextRenderActor, TextRender) == 0x298, "AAxTextRenderActor::TextRender +0x298");
static_assert(sizeof(AAxTextRenderActor) == 0x2A0, "AAxTextRenderActor size 0x2A0");
#endif
