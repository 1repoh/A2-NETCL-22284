// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OculusXRHMDTypes.h"
#include "UOculusXREventComponent.generated.h"


// shipping size 0xC8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class OCULUSXRHMD_API UOculusXREventComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOculusEyeTrackingStateChangedEventDelegate, bool, bEyeTrackingOn);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOculusDisplayRefreshRateChangedEventDelegate, float, fromRefreshRate, float, toRefreshRate);
	UPROPERTY(BlueprintAssignable)
	FOculusDisplayRefreshRateChangedEventDelegate OculusDisplayRefreshRateChanged; // 0x00A8
	UPROPERTY(BlueprintAssignable)
	FOculusEyeTrackingStateChangedEventDelegate OculusEyeTrackingStateChanged; // 0x00B8

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
