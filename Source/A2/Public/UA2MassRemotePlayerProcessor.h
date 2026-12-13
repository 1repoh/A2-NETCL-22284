// @reconstructed
// NOTE: mc helper #22: ctor, ConfigureQueries/Execute overrides and the +0x360 query (vtable 0x14849d530). Per-entity calls wired by mc helper #34.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAAMassProcessorBase.h"
#include "MassEntityQuery.h"
#include "UA2MassRemotePlayerProcessor.generated.h"


// shipping size 0x600
UCLASS(Blueprintable, BlueprintType, Config=Mass, DefaultConfig, EditInlineNew)
class A2_API UA2MassRemotePlayerProcessor : public UAAMassProcessorBase
{
	GENERATED_BODY()

public:
	UA2MassRemotePlayerProcessor(); // ictor 0x1452f3b00 -> ctor 0x1453d7ae0

protected:
	virtual void ConfigureQueries() override; // slot 95, 0x1453e6350 (ICF-shared with UA2MassFrequentDataProcessor)
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override; // slot 96, 0x1453e9120

	// Non-reflected (name inferred; hides UAAMassProcessorBase::EntityQuery at +0xC0, as in shipping).
	FMassEntityQuery EntityQuery; // shipping +0x360
};
