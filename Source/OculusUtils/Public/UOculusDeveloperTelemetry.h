// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OculusUtilsTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOculusDeveloperTelemetry.generated.h"


// shipping size 0x48
UCLASS(Blueprintable, BlueprintType, Config=EditorPerProjectUserSettings)
class OCULUSUTILS_API UOculusDeveloperTelemetry : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool bIsEnabled = false; // 0x0040
	UPROPERTY(Config)
	bool bHasPrompted = false; // 0x0041
};
