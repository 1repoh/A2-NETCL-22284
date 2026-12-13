// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "NetworkedVariable.h"
#include "UObject/NoExportTypes.h"
#include "UNetVarTestingEngine.generated.h"

class UNetVarSystem;

// shipping size 0x500
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UNetVarTestingEngine : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UNetVarSystem> serverSystem; // 0x0028
	UPROPERTY()
	TArray<TObjectPtr<UNetVarSystem>> clientSystems; // 0x0030

	// slot 22, 0x1446561e0
	virtual void BeginDestroy() override;

	// +0x40: the memory-stats baseline the closing report diffs NetVarMemoryStatsRoot() against (ictor 0x144641ea0 constructs it
	// with the node ctor 0x14464a730; the dtor 0x144651140 destroys it with 0x14464d4a0). Not reflected.
	// NOTE: shipping holds four 0x130-byte entries at +0x40 / +0x170 / +0x2A0 / +0x3D0 (each a stats node followed by three zeroed
	//       qwords); only the first is read (by the report) and no writer of any of them was found, so only that one is modelled.
	FNetVarMemoryStatNode MemoryBaseline;

	// 0x144664870 (name INFERRED): logs the "Net Var Memory Difference Report" when the tree differs from Baseline.
	static bool LogMemoryDifferenceReport(const FNetVarMemoryStatNode& Baseline);
};
