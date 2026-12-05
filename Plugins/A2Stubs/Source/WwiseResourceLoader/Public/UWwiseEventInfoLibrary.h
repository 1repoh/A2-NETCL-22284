// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UObject/NoExportTypes.h"
#include "WwiseResourceLoaderTypes.h"
#include "UWwiseEventInfoLibrary.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class WWISERESOURCELOADER_API UWwiseEventInfoLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static void BreakStruct(const FWwiseEventInfo& Ref, FGuid& OutWwiseGuid, int32& OutWwiseShortId, FString& OutWwiseName, EWwiseEventSwitchContainerLoading& OutSwitchContainerLoading, EWwiseEventDestroyOptions& OutDestroyOptions, int32& OutHardCodedSoundBankShortId); // thunk 0x14523ac60
	UFUNCTION(BlueprintPure, Category="A2")
	static EWwiseEventDestroyOptions GetDestroyOptions(const FWwiseEventInfo& Ref); // thunk 0x14523b4f0
	UFUNCTION(BlueprintPure, Category="A2")
	static int32 GetHardCodedSoundBankShortId(const FWwiseEventInfo& Ref); // thunk 0x14523b630
	UFUNCTION(BlueprintPure, Category="A2")
	static EWwiseEventSwitchContainerLoading GetSwitchContainerLoading(const FWwiseEventInfo& Ref); // thunk 0x14523b770
	UFUNCTION(BlueprintPure, Category="A2")
	static FGuid GetWwiseGuid(const FWwiseEventInfo& Ref); // thunk 0x14523b810
	UFUNCTION(BlueprintPure, Category="A2")
	static FString GetWwiseName(const FWwiseEventInfo& Ref); // thunk 0x14523b950
	UFUNCTION(BlueprintPure, Category="A2")
	static int32 GetWwiseShortId(const FWwiseEventInfo& Ref); // thunk 0x14523bc50
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseEventInfo MakeStruct(const FGuid& WwiseGuid, int32 WwiseShortId, const FString& WwiseName, EWwiseEventSwitchContainerLoading SwitchContainerLoading, EWwiseEventDestroyOptions DestroyOptions, int32 HardCodedSoundBankShortId); // thunk 0x14523be30
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseEventInfo SetDestroyOptions(const FWwiseEventInfo& Ref, const EWwiseEventDestroyOptions& DestroyOptions); // thunk 0x14523c4c0
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseEventInfo SetHardCodedSoundBankShortId(const FWwiseEventInfo& Ref, int32 HardCodedSoundBankShortId); // thunk 0x14523c710
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseEventInfo SetSwitchContainerLoading(const FWwiseEventInfo& Ref, const EWwiseEventSwitchContainerLoading& SwitchContainerLoading); // thunk 0x14523c940
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseEventInfo SetWwiseGuid(const FWwiseEventInfo& Ref, const FGuid& WwiseGuid); // thunk 0x14523ca70
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseEventInfo SetWwiseName(const FWwiseEventInfo& Ref, const FString& WwiseName); // thunk 0x14523ccd0
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseEventInfo SetWwiseShortId(const FWwiseEventInfo& Ref, int32 WwiseShortId); // thunk 0x14523d0c0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
