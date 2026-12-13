// @wip ctor done; BeginPlay 0x14545ad20 not reconstructed yet
// NOTE: ctor 0x145453710 done 1:1 (mc #47): "QuestProgress" (UA2QuestProgressComponent) then "GlyphMesh" (UA2GlyphMeshComponent)
// NOTE:   attached to RootComponent, wired to the quest component, no cast shadow, no overlap events, LDMaxDrawDistance 10000.
// NOTE: Left: BeginPlay 0x14545ad20 (overrides.json).
#include "AA2ProgressionButtonGlyphActor.h"
#include "UA2GlyphMeshComponent.h"
#include "UA2QuestProgressComponent.h"

// shipping 0x145453710 (ictor 0x1452f3a50). Default ctor: calls AA2ProgressionButtonActor() 0x1454534f0 with `this` only.
AA2ProgressionButtonGlyphActor::AA2ProgressionButtonGlyphActor()
{
	QuestProgressComponent = CreateDefaultSubobject<UA2QuestProgressComponent>(TEXT("QuestProgress")); // FName(WIDE) 0x14113a300, CDSO 0x1412cb380

	GlyphMeshComponent = CreateDefaultSubobject<UA2GlyphMeshComponent>(TEXT("GlyphMesh"));
	GlyphMeshComponent->SetupAttachment(RootComponent);                       // 0x1437f3690, NAME_None
	GlyphMeshComponent->QuestProgressComponent = QuestProgressComponent;      // +0x638
	GlyphMeshComponent->SetCastShadow(false);                                 // 0x1437a65b0 (+0x25C bit 7)
	GlyphMeshComponent->SetGenerateOverlapEvents(false);                      // 0x1437a72b0
	GlyphMeshComponent->LDMaxDrawDistance = 10000.0f;                         // +0x24C = 0x461C4000
}
