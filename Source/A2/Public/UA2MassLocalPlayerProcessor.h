// NOTE: mc helper #22: ctor, ConfigureQueries/Execute overrides and the +0x360 query (vtable 0x14849d838). Not marked: see .cpp.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAAMassProcessorBase.h"
#include "MassEntityQuery.h"
#include "UA2MassLocalPlayerProcessor.generated.h"


// shipping size 0x600
UCLASS(Blueprintable, BlueprintType, Config=Mass, DefaultConfig, EditInlineNew)
class A2_API UA2MassLocalPlayerProcessor : public UAAMassProcessorBase
{
	GENERATED_BODY()

public:
	UA2MassLocalPlayerProcessor(); // ictor 0x1452f3af0 -> ctor 0x1453d7a30

protected:
	virtual void ConfigureQueries() override; // slot 95, 0x1453e63c0
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override; // slot 96, 0x1453e90a0

	// Non-reflected (name inferred; hides UAAMassProcessorBase::EntityQuery at +0xC0, as in shipping).
	FMassEntityQuery EntityQuery; // shipping +0x360
};
