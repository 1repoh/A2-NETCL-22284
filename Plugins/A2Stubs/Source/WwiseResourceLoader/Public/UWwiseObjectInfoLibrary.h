// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UObject/NoExportTypes.h"
#include "WwiseResourceLoaderTypes.h"
#include "UWwiseObjectInfoLibrary.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class WWISERESOURCELOADER_API UWwiseObjectInfoLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static void BreakStruct(const FWwiseObjectInfo& Ref, FGuid& OutWwiseGuid, int32& OutWwiseShortId, FString& OutWwiseName, int32& OutHardCodedSoundBankShortId); // thunk 0x14523b1f0
	UFUNCTION(BlueprintPure, Category="A2")
	static int32 GetHardCodedSoundBankShortId(const FWwiseObjectInfo& Ref); // thunk 0x14523b6d0
	UFUNCTION(BlueprintPure, Category="A2")
	static FGuid GetWwiseGuid(const FWwiseObjectInfo& Ref); // thunk 0x14523b8b0
	UFUNCTION(BlueprintPure, Category="A2")
	static FString GetWwiseName(const FWwiseObjectInfo& Ref); // thunk 0x14523bb50
	UFUNCTION(BlueprintPure, Category="A2")
	static int32 GetWwiseShortId(const FWwiseObjectInfo& Ref); // thunk 0x14523bd90
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseObjectInfo MakeStruct(const FGuid& WwiseGuid, int32 WwiseShortId, const FString& WwiseName, int32 HardCodedSoundBankShortId); // thunk 0x14523c1f0
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseObjectInfo SetHardCodedSoundBankShortId(const FWwiseObjectInfo& Ref, int32 HardCodedSoundBankShortId); // thunk 0x14523c830
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseObjectInfo SetWwiseGuid(const FWwiseObjectInfo& Ref, const FGuid& WwiseGuid); // thunk 0x14523cbb0
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseObjectInfo SetWwiseName(const FWwiseObjectInfo& Ref, const FString& WwiseName); // thunk 0x14523cf80
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseObjectInfo SetWwiseShortId(const FWwiseObjectInfo& Ref, int32 WwiseShortId); // thunk 0x14523d300

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
