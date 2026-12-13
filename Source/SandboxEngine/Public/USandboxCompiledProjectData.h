// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxCompiledProjectData.generated.h"

class USandboxEngine;
class USandboxProjectFile;

// shipping size 0x160
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxCompiledProjectData : public UObject
{
	GENERATED_BODY()

public:
	USandboxCompiledProjectData(); // ctor 0x1446a2ed0
	UPROPERTY()
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0028
	UPROPERTY()
	EProjectType ProjectType; // 0x0044
	UPROPERTY()
	FProjectDataInstance Settings; // 0x0048
	UPROPERTY()
	FProjectSource DataSource; // 0x00A0
	UPROPERTY()
	FString URL; // 0x0110
	UPROPERTY()
	TObjectPtr<USandboxProjectFile> File; // 0x0140

	// Non-reflected header fields (shipping +0x30 / +0x34), read by SerializeCompiledData. Names INFERRED (as USandboxProjectData).
	int32 FormatVersion = 0; // +0x30
	FGuid ProjectGuid;       // +0x34

	// NEW game virtual, slot 87 (0x1446d1da0): uint16 version (2), ProjectType, FormatVersion, ProjectGuid, then (version > 1) DataSource
	// as its string form, then Settings as tagged properties. Name INFERRED.
	virtual void SerializeCompiledData(FArchive& Ar);

	// 0x1446fda30 / 0x1446d5690: FProjectSource <-> "1;<f|l|c>;<g|q|p>;<guid>;<save time | version>[;<release range>]". Names INFERRED.
	static FString ProjectSourceToString(const FProjectSource& Source);
	static FProjectSource ParseProjectSource(const FString& String);
};
