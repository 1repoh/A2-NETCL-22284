// @reconstructed
// NOTE: mc helper #22: ctor, ConfigureQueries/Execute overrides and the +0x360 query (vtable 0x148494980).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAAMassProcessorBase.h"
#include "MassEntityQuery.h"
#include "UA2PhysicsSyncProcessor.generated.h"


// shipping size 0x600
UCLASS(Blueprintable, BlueprintType, Config=Mass, DefaultConfig, EditInlineNew)
class A2_API UA2PhysicsSyncProcessor : public UAAMassProcessorBase
{
	GENERATED_BODY()

public:
	UA2PhysicsSyncProcessor(); // ictor 0x1452ec680 -> ctor 0x14540df20

protected:
	virtual void ConfigureQueries() override; // slot 95, 0x14541bc80
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override; // slot 96, 0x145422d10

	// Non-reflected (name inferred; hides UAAMassProcessorBase::EntityQuery at +0xC0, as in shipping).
	FMassEntityQuery EntityQuery; // shipping +0x360
};
