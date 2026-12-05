// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UAkWaapiJsonManager.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkWaapiJsonManager : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static FString Conv_FAKWaapiJsonObjectToString(const FAKWaapiJsonObject& INAKWaapiJsonObject); // thunk 0x1452539d0
	UFUNCTION(BlueprintPure, Category="A2")
	static FText Conv_FAKWaapiJsonObjectToText(const FAKWaapiJsonObject& INAKWaapiJsonObject); // thunk 0x145253af0
	UFUNCTION(BlueprintCallable, Category="A2")
	static TArray<FAKWaapiJsonObject> GetArrayField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target); // thunk 0x145253e20
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool GetBoolField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target); // thunk 0x145254070
	UFUNCTION(BlueprintCallable, Category="A2")
	static int32 GetIntegerField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target); // thunk 0x1452541d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static float GetNumberField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target); // thunk 0x145254330
	UFUNCTION(BlueprintCallable, Category="A2")
	static FAKWaapiJsonObject GetObjectField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target); // thunk 0x145254490
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString GetStringField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& target); // thunk 0x145254640
	UFUNCTION(BlueprintCallable, Category="A2")
	static FAKWaapiJsonObject SetArrayObjectFields(const FAkWaapiFieldNames& FieldName, const TArray<FAKWaapiJsonObject>& FieldObjectValues, const FAKWaapiJsonObject& target); // thunk 0x145254b70
	UFUNCTION(BlueprintCallable, Category="A2")
	static FAKWaapiJsonObject SetArrayStringFields(const FAkWaapiFieldNames& FieldName, const TArray<FString>& FieldStringValues, const FAKWaapiJsonObject& target); // thunk 0x145254de0
	UFUNCTION(BlueprintCallable, Category="A2")
	static FAKWaapiJsonObject SetBoolField(const FAkWaapiFieldNames& FieldName, bool FieldValue, const FAKWaapiJsonObject& target); // thunk 0x145255010
	UFUNCTION(BlueprintCallable, Category="A2")
	static FAKWaapiJsonObject SetNumberField(const FAkWaapiFieldNames& FieldName, float FieldValue, const FAKWaapiJsonObject& target); // thunk 0x145255330
	UFUNCTION(BlueprintCallable, Category="A2")
	static FAKWaapiJsonObject SetObjectField(const FAkWaapiFieldNames& FieldName, const FAKWaapiJsonObject& FieldValue, const FAKWaapiJsonObject& target); // thunk 0x145255520
	UFUNCTION(BlueprintCallable, Category="A2")
	static FAKWaapiJsonObject SetStringField(const FAkWaapiFieldNames& FieldName, const FString& FieldValue, const FAKWaapiJsonObject& target); // thunk 0x145255910

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
