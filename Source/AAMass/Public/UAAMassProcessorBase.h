// @reconstructed
// NOTE: mc helper #22: ctor + the +0xC0 FMassEntityQuery member; the generator's ConfigureQueries/Execute stubs are removed
// NOTE:   (shipping vtable 0x1482ab1e8 slots 95/96 = UMassProcessor's own 0x14474f1d0/0x1447528c0, i.e. not overridden).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAMassTypes.h"
#include "MassProcessor.h"
#include "MassEntityQuery.h"
#include "UAAMassProcessorBase.generated.h"


// shipping size 0x360
UCLASS(Blueprintable, BlueprintType, Abstract, Config=Mass, DefaultConfig, EditInlineNew)
class AAMASS_API UAAMassProcessorBase : public UMassProcessor
{
	GENERATED_BODY()

public:
	UAAMassProcessorBase(); // ictor 0x144e5d6e0 (default ctor: UMassProcessor() 0x144741d90 takes only this)

	// ConfigureQueries / Execute: not overridden here (shipping slots 95/96 are UMassProcessor's PURE_VIRTUAL bodies).

protected:
	// Non-reflected (name inferred). Constructed with *this (registers in OwnedQueries); the A2 subclasses declare
	// their own query at +0x360 and configure/execute only that one.
	FMassEntityQuery EntityQuery; // shipping +0xC0 (size 0x2A0)
};
