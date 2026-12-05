// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UObject/NoExportTypes.h"
#include "WwiseResourceLoaderTypes.h"
#include "UWwiseGroupValueInfoLibrary.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class WWISERESOURCELOADER_API UWwiseGroupValueInfoLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static void BreakStruct(const FWwiseGroupValueInfo& Ref, FGuid& OutAssetGuid, int32& OutGroupShortId, int32& OutWwiseShortId, FString& OutWwiseName); // thunk 0x14523af80
	UFUNCTION(BlueprintPure, Category="A2")
	static FGuid GetAssetGuid(const FWwiseGroupValueInfo& Ref); // thunk 0x14523b450
	UFUNCTION(BlueprintPure, Category="A2")
	static int32 GetGroupShortId(const FWwiseGroupValueInfo& Ref); // thunk 0x14523b590
	UFUNCTION(BlueprintPure, Category="A2")
	static FString GetWwiseName(const FWwiseGroupValueInfo& Ref); // thunk 0x14523ba50
	UFUNCTION(BlueprintPure, Category="A2")
	static int32 GetWwiseShortId(const FWwiseGroupValueInfo& Ref); // thunk 0x14523bcf0
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseGroupValueInfo MakeStruct(const FGuid& AssetGuid, int32 GroupShortId, int32 WwiseShortId, const FString& WwiseName); // thunk 0x14523c060
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseGroupValueInfo SetAssetGuid(const FWwiseGroupValueInfo& Ref, const FGuid& AssetGuid); // thunk 0x14523c390
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseGroupValueInfo SetGroupShortId(const FWwiseGroupValueInfo& Ref, int32 GroupShortId); // thunk 0x14523c5f0
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseGroupValueInfo SetWwiseName(const FWwiseGroupValueInfo& Ref, const FString& WwiseName); // thunk 0x14523ce30
	UFUNCTION(BlueprintPure, Category="A2")
	static FWwiseGroupValueInfo SetWwiseShortId(const FWwiseGroupValueInfo& Ref, int32 WwiseShortId); // thunk 0x14523d1e0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
