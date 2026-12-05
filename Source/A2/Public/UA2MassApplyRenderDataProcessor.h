// @reconstructed
// NOTE: bin1b: added ctor, ConfigureQueries/Execute overrides and the non-reflected members.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAAMassProcessorBase.h"
#include "MassEntityQuery.h"
#include "UA2MassApplyRenderDataProcessor.generated.h"


// shipping size 0x610
UCLASS(Blueprintable, BlueprintType, Config=Mass, DefaultConfig, EditInlineNew)
class A2_API UA2MassApplyRenderDataProcessor : public UAAMassProcessorBase
{
	GENERATED_BODY()

public:
	UA2MassApplyRenderDataProcessor(); // ictor 0x1452f3ad0

protected:
	virtual void ConfigureQueries() override; // 0x1453e6310
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override; // 0x1453e8d50

	// Non-reflected (shipping offsets; names are guesses)
	FMassEntityQuery EntityQuery; // +0x360
	int32 EntitiesPerFrame = 3; // +0x600 (added to the subsystem's round-robin cursor each Execute)
	float UnknownFloat604 = 12480.0f; // +0x604 (ctor default; use is inside the per-chunk lambda 0x1453e2860)
};
