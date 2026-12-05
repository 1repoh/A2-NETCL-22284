// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Engine/EngineTypes.h"
#include "Engine/LatentActionManager.h"
#include "UAkGameObject.h"
#include "UAkComponent.generated.h"

class UAkAudioEvent;
class UAkAuxBus;
class UAkSwitchValue;
class UAkTrigger;

// shipping size 0x440
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API UAkComponent : public UAkGameObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	bool bUseSpatialAudio = false; // 0x0240
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EAkCollisionChannel> OcclusionCollisionChannel; // 0x0248
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OcclusionRefreshInterval = 0.f; // 0x024C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool EnableSpotReflectors = false; // 0x0250
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float outerRadius = 0.f; // 0x0254
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float innerRadius = 0.f; // 0x0258
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UAkAuxBus> EarlyReflectionAuxBus; // 0x0260
	UPROPERTY(EditAnywhere, Category="A2")
	FString EarlyReflectionAuxBusName; // 0x0268
	UPROPERTY(EditAnywhere, Category="A2")
	float EarlyReflectionBusSendGain = 0.f; // 0x0278
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool DrawFirstOrderReflections = false; // 0x027C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool DrawSecondOrderReflections = false; // 0x027D
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool DrawHigherOrderReflections = false; // 0x027E
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool DrawDiffraction = false; // 0x027F
	UPROPERTY()
	bool StopWhenOwnerDestroyed = false; // 0x0280
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float AttenuationScalingFactor = 0.f; // 0x0284
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseReverbVolumes = false; // 0x0288

	UFUNCTION(BlueprintPure, BlueprintCosmetic, Category="A2")
	float GetAttenuationRadius() const; // thunk 0x1452408a0
	UFUNCTION(BlueprintCallable, Category="A2")
	TEnumAsByte<ECollisionChannel> GetOcclusionCollisionChannel(); // thunk 0x145240960
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 PostAkEventAndWaitForEnd(UAkAudioEvent* AkEvent, const FLatentActionInfo& LatentInfo); // thunk 0x145240b10
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 PostAssociatedAkEventAndWaitForEnd(const FLatentActionInfo& LatentInfo); // thunk 0x145240c30
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void PostTrigger(UAkTrigger* TriggerValue, const FString& Trigger); // thunk 0x145241780
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetAttenuationScalingFactor(float Value); // thunk 0x1452419f0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetEarlyReflectionsAuxBus(const FString& AuxBusName); // thunk 0x145241b80
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetEarlyReflectionsVolume(float SendVolume); // thunk 0x145241c20
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnableSpotReflectors(bool in_enable); // thunk 0x145241ca0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGameObjectRadius(float in_outerRadius, float in_innerRadius); // thunk 0x145241d30
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetListeners(const TArray<UAkComponent*>& Listeners); // thunk 0x145241e90
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetOutputBusVolume(float BusVolume); // thunk 0x145241f40
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetStopWhenOwnerDestroyed(bool bStopWhenOwnerDestroyed); // thunk 0x145242040
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetSwitch(UAkSwitchValue* SwitchValue, const FString& SwitchGroup, const FString& SwitchState); // thunk 0x1452420d0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
