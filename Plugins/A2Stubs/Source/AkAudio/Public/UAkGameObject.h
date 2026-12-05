// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Components/SceneComponent.h"
#include "Engine/LatentActionManager.h"
#include "UAkGameObject.generated.h"

class UAkAudioEvent;
class UAkRtpc;
class UObject;

// shipping size 0x240
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API UAkGameObject : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UAkAudioEvent> AkAudioEvent; // 0x0230

	UFUNCTION(BlueprintPure, BlueprintCosmetic, Category="A2")
	void GetRTPCValue(UAkRtpc* RTPCValue, ERTPCValueType InputValueType, float& Value, ERTPCValueType& OutputValueType, const FString& RTPC, int32 PlayingID) const; // thunk 0x1452451b0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	int32 PostAkEvent(UAkAudioEvent* AkEvent, int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback); // thunk 0x145245880
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void PostAkEventAsync(const UObject* WorldContextObject, UAkAudioEvent* AkEvent, int32& PlayingID, int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback, const FLatentActionInfo& LatentInfo); // thunk 0x1452459c0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	int32 PostAssociatedAkEvent(int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback); // thunk 0x145245da0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void PostAssociatedAkEventAsync(const UObject* WorldContextObject, int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback, const FLatentActionInfo& LatentInfo, int32& PlayingID); // thunk 0x145245eb0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetRTPCValue(UAkRtpc* RTPCValue, float Value, int32 InterpolationTimeMs, const FString& RTPC) const; // thunk 0x145247d40
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void Stop(); // thunk 0x143732a40

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
