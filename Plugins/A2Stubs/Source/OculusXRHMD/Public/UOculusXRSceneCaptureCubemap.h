// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OculusXRHMDTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOculusXRSceneCaptureCubemap.generated.h"

class USceneCaptureComponent2D;

// shipping size 0xC0
UCLASS(Blueprintable, BlueprintType)
class OCULUSXRHMD_API UOculusXRSceneCaptureCubemap : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<USceneCaptureComponent2D>> CaptureComponents; // 0x0038

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
