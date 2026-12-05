// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "USandboxProjectManager.generated.h"

class UObject;
class USandboxProject;
class USandboxProjectFile;

// shipping size 0x4E0
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProjectManager : public UWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TMap<FGuid, TObjectPtr<USandboxProject>> Cache_Projects; // 0x0378
	UPROPERTY()
	TMap<FProjectSource, TObjectPtr<USandboxProjectFile>> ProjectFiles; // 0x03C8
	UPROPERTY()
	TMap<FString, FGuid> CloudLinksToIDs; // 0x0478
	UPROPERTY()
	TArray<TObjectPtr<UObject>> AsyncCreatedObjects; // 0x04D0
};
