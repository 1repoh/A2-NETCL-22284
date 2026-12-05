// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OculusXRHMDTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOculusXRTelemetryPrivacySettings.generated.h"


// shipping size 0x38
UCLASS(Blueprintable, BlueprintType, Config=EditorSettings)
class OCULUSXRHMD_API UOculusXRTelemetryPrivacySettings : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bIsEnabled = false; // 0x0030
	UPROPERTY(Config)
	bool bHasNotified = false; // 0x0031

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
