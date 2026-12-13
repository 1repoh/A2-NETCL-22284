// @reconstructed
// NOTE: done: ctor, BeginPlay (all of it). mc helper #2, offline capstone.
// NOTE: InternalConstructor 0x1452f3a70 -> ctor 0x1453d4860 (default ctor). Primary vtable 0x1484a0e20 (227 slots) vs AActor
// NOTE: 0x147c11bd8 differs only in slot 0 (compiler dtor 0x1452f4db0) and 114 BeginPlay = 0x143033410 (shared ICF body: tail-jump
// NOTE: to AActor::BeginPlay 0x1434f65a0, i.e. Super-only). No interfaces, no UFUNCTIONs, no statics.
// NOTE: Subobject names are ANSI literals (FName ctor 0x14113a1b0). RootComponent is written directly (+0x1A8, with GC barrier).
// NOTE: Cooked: PKR_BoundsRecovery places A2RecoveryNavNode with a BillboardComponent subobject (matches).
// NOTE: FINDING: BillboardComponent is a raw pointer in shipping (no CPF_TObjectPtr, the ctor store has no GC barrier); UPROPERTY left as generated.
#include "AA2RecoveryNavNode.h"
#include "Components/BillboardComponent.h"
#include "Components/SceneComponent.h"

// 0x1453d4860
AA2RecoveryNavNode::AA2RecoveryNavNode()
{
	PrimaryActorTick.bCanEverTick = false; // and byte [this+0x3A], 0xFD

	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	BillboardComponent = CreateDefaultSubobject<UBillboardComponent>("BillboardComponent");
	BillboardComponent->SetupAttachment(RootComponent); // 0x1437f3690, socket NAME_None
}

// slot 114, 0x143033410
void AA2RecoveryNavNode::BeginPlay()
{
	Super::BeginPlay();
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AA2RecoveryNavNode, BillboardComponent) == 0x298, "AA2RecoveryNavNode::BillboardComponent +0x298");
static_assert(sizeof(AA2RecoveryNavNode) == 0x2A0, "AA2RecoveryNavNode size 0x2A0");
#endif
