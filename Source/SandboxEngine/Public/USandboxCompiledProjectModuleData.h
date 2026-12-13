// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "USandboxCompiledProjectData.h"
#include "NetworkedVariable.h"
#include "USandboxCompiledProjectModuleData.generated.h"


// shipping size 0x1D8
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxCompiledProjectModuleData : public USandboxCompiledProjectData
{
	GENERATED_BODY()

public:
	virtual void BeginDestroy() override;                      // slot 22, 0x1446cb220
	virtual void SerializeCompiledData(FArchive& Ar) override; // slot 87, 0x1446d2000

	// Non-reflected members (shipping +0x160 / +0x168; +0x1B8..+0x1D7 is not touched by these functions). Names as USandboxProjectModuleData.
	FNetVarNodePtr LevelNode;     // +0x160
	TMap<FName, FString> Scripts; // +0x168
};
