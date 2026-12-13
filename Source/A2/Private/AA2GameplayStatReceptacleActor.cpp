// @reconstructed
// NOTE: done: ctor, BeginPlay, Tick (all of it). mc helper #2, offline capstone.
// NOTE: InternalConstructor 0x1452e1a20 -> ctor 0x145452fc0 (FObjectInitializer forwarded). Primary vtable 0x14847cd20 (227 slots)
// NOTE: vs AActor 0x147c11bd8 differs only in slot 0 (compiler dtor 0x1452e2110), 114 BeginPlay = 0x143033410 and 158 Tick = 0x14303e6e0
// NOTE: (shared ICF bodies that only tail-jump to AActor::BeginPlay / AActor::Tick, i.e. Super-only). No interfaces, no UFUNCTIONs.
// NOTE: Ctor callees: FObjectInitializer::SetDefaultSubobjectClass = AssertIfSubobjectSetupIsNotAllowed 0x141372750 +
// NOTE: SubobjectOverrides.Add 0x141371020; FName(WIDE) 0x14113a300; UA2GlyphMeshComponent::StaticClass 0x144680460;
// NOTE: CreateDefaultSubobject 0x1412cb380; vslot 181 SetMobility; SetupAttachment 0x1437f3690;
// NOTE: UPrimitiveComponent::SetGenerateOverlapEvents 0x1437a72b0 (bit 0x8 at +0x25A, then vslot 306); LDMaxDrawDistance (+0x24C) = 2000.f.
// NOTE: Not placed in any cooked map or BP found (grep of Extracted), so there are no CDO deltas to compare.
#include "AA2GameplayStatReceptacleActor.h"
#include "UA2GlyphMeshComponent.h"

// 0x145452fc0
AA2GameplayStatReceptacleActor::AA2GameplayStatReceptacleActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UA2GlyphMeshComponent>(TEXT("StaticMesh")))
{
	StaticMeshComponent = CreateDefaultSubobject<UA2GlyphMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetMobility(EComponentMobility::Static); // vslot 181, edx = 0
	StaticMeshComponent->SetupAttachment(RootComponent);           // 0x1437f3690
	StaticMeshComponent->SetGenerateOverlapEvents(false);          // 0x1437a72b0
	StaticMeshComponent->LDMaxDrawDistance = 2000.f;               // +0x24C = 0x44FA0000
}

// slot 114, 0x143033410
void AA2GameplayStatReceptacleActor::BeginPlay()
{
	Super::BeginPlay();
}

// slot 158, 0x14303e6e0
void AA2GameplayStatReceptacleActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AA2GameplayStatReceptacleActor, StaticMeshComponent) == 0x298, "AA2GameplayStatReceptacleActor::StaticMeshComponent +0x298");
static_assert(sizeof(AA2GameplayStatReceptacleActor) == 0x2A0, "AA2GameplayStatReceptacleActor size 0x2A0");
#endif
