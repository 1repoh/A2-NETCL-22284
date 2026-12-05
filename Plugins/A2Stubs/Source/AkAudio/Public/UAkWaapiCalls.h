// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UAkWaapiCalls.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType, DefaultConfig)
class AKAUDIO_API UAkWaapiCalls : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static FAKWaapiJsonObject CallWaapi(const FAkWaapiUri& WaapiUri, const FAKWaapiJsonObject& WaapiArgs, const FAKWaapiJsonObject& WaapiOptions); // thunk 0x145253790
	UFUNCTION(BlueprintPure, Category="A2")
	static FString Conv_FAkWaapiSubscriptionIdToString(const FAkWaapiSubscriptionId& INAkWaapiSubscriptionId); // thunk 0x145253bf0
	UFUNCTION(BlueprintPure, Category="A2")
	static FText Conv_FAkWaapiSubscriptionIdToText(const FAkWaapiSubscriptionId& INAkWaapiSubscriptionId); // thunk 0x145253cd0
	UFUNCTION(BlueprintCallable, Category="A2")
	static int32 GetSubscriptionID(const FAkWaapiSubscriptionId& Subscription); // thunk 0x1452547e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool RegisterWaapiConnectionLostCallback(const FOnWaapiConnectionLost& Callback); // thunk 0x1452548b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool RegisterWaapiProjectLoadedCallback(const FOnWaapiProjectLoaded& Callback); // thunk 0x145254960
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetSubscriptionID(const FAkWaapiSubscriptionId& Subscription, int32 id); // thunk 0x145255b20
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static FAKWaapiJsonObject SubscribeToWaapi(const FAkWaapiUri& WaapiUri, const FAKWaapiJsonObject& WaapiOptions, const FOnEventCallback& CallBack, FAkWaapiSubscriptionId& SubscriptionId, bool& SubscriptionDone); // thunk 0x145255c80
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static FAKWaapiJsonObject Unsubscribe(const FAkWaapiSubscriptionId& SubscriptionId, bool& UnsubscriptionDone); // thunk 0x145255f30

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
