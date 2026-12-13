// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxProjectData.generated.h"

class USandboxEngine;

// shipping size 0x150
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProjectData : public UObject
{
	GENERATED_BODY()

public:
	USandboxProjectData(); // ctor 0x1446aa300
	UPROPERTY()
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0028
	UPROPERTY()
	EProjectType ProjectType; // 0x004C
	UPROPERTY()
	FProjectDataInstance Settings; // 0x0050
	UPROPERTY()
	FProjectSource DataSource; // 0x00A8

	uint16 SerializedVersion = 0;  // shipping +0x30 (written as 2 before serializing)
	uint32 FormatVersion = 0;      // shipping +0x34
	uint32 FormatSubVersion = 0;   // shipping +0x38 (only serialized when FormatVersion >= 9)
	FGuid ProjectGuid;             // shipping +0x3C

	// NEW game virtuals (vtable slots 87/88), names from behavior
	virtual void SerializeProjectData(FArchive& Ar); // slot 87, 0x1446d2120
	// slot 88, 0x1447023c0: the base registers (DataSource -> Settings) with the project manager and ignores FolderPath (it returns
	// false); the subclasses call it first, then write their files under FolderPath. Name INFERRED (was RegisterWithProjectManager).
	virtual bool SaveToFolder(const FString& FolderPath);
};
