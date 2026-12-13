// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "USandboxProjectData.h"
#include "NetworkedVariable.h"
#include "USandboxProjectModuleData.generated.h"


// shipping size 0x1C8
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProjectModuleData : public USandboxProjectData
{
	GENERATED_BODY()

public:
	USandboxProjectModuleData(); // ctor 0x1446a9ce0
	virtual void BeginDestroy() override;                         // slot 22, 0x1446cb270
	virtual void SerializeProjectData(FArchive& Ar) override;      // slot 87, 0x1446d22c0
	virtual bool SaveToFolder(const FString& FolderPath) override; // slot 88, 0x1447024a0

	// Non-reflected members (shipping +0x150..+0x1C8). Names INFERRED from the files SaveToFolder writes.
	FNetVarNodePtr LevelNode;                       // +0x150 level NetVars tree ("_a2level/level.json"), released by BeginDestroy
	TMap<FName, FString> Scripts;                   // +0x158 script name -> Luau source ("_a2level/Scripts/<name>")
	FGamemodeSubProjectSettings SubProjectSettings; // +0x1A8 ("_a2level/subprojects.json"; serialized when SerializedVersion > 1)
};
