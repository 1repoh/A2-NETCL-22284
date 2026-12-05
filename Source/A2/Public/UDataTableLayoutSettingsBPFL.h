// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UDataTableLayoutSettingsBPFL.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UDataTableLayoutSettingsBPFL : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static FLayoutSettings GenerateRandomLayout(); // thunk 0x145317ae0
	UFUNCTION(BlueprintPure, Category="A2")
	static FLayoutSettings SetColumnFill(const FLayoutSettings& Settings, int32 ColumnNumber, float FillValue); // thunk 0x145318c50
	UFUNCTION(BlueprintPure, Category="A2")
	static FLayoutSettings SetColumnWidthOverride(const FLayoutSettings& Settings, int32 ColumnNumber, float OverrideSize); // thunk 0x145319120
	UFUNCTION(BlueprintPure, Category="A2")
	static FLayoutSettings SetRowFill(const FLayoutSettings& Settings, int32 ColumnNumber, float FillValue); // thunk 0x145318c50
	UFUNCTION(BlueprintPure, Category="A2")
	static FLayoutSettings SetRowHeightOverride(const FLayoutSettings& Settings, int32 RowNumber, float OverrideSize); // thunk 0x145319e80
};
