// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Engine/LatentActionManager.h"
#include "UAkAudioType.h"
#include "UObject/NoExportTypes.h"
#include "WwiseResourceLoaderTypes.h"
#include "UAkAudioEvent.generated.h"

class AActor;
class UAkAudioBank;
class UAkComponent;
class UAkGameObject;
class UObject;

// shipping size 0xD0
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkAudioEvent : public UAkAudioType
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category="A2")
	float MaxAttenuationRadius = 0.f; // 0x0050
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category="A2")
	bool IsInfinite = false; // 0x0054
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category="A2")
	float MinimumDuration = 0.f; // 0x0058
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category="A2")
	float MaximumDuration = 0.f; // 0x005C
	UPROPERTY(VisibleAnywhere, Transient, Category="A2")
	FWwiseLocalizedEventCookedData EventCookedData; // 0x0060
	UPROPERTY()
	TObjectPtr<UAkAudioBank> RequiredBank; // 0x00C0

	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	int32 ExecuteAction(const AkActionOnEventType ActionType, const AActor* Actor, const int32 PlayingID, const int32 TransitionDuration, const EAkCurveInterpolation FadeCurve); // thunk 0x145240660
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	int32 PostAtLocation(const FVector& Location, const FRotator& Orientation, const FOnAkPostEventCallback& Callback, const int32 CallbackMask, const UObject* WorldContextObject); // thunk 0x145240d40
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	int32 PostOnActor(const AActor* Actor, const FOnAkPostEventCallback& Delegate, const int32 CallbackMask, const bool bStopWhenAttachedObjectDestroyed); // thunk 0x145240f30
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 PostOnActorAndWait(const AActor* Actor, const bool bStopWhenAttachedObjectDestroyed, const FLatentActionInfo& LatentActionInfo); // thunk 0x1452410d0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	int32 PostOnComponent(UAkComponent* Component, const FOnAkPostEventCallback& Delegate, const int32 CallbackMask, const bool bStopWhenAttachedObjectDestroyed); // thunk 0x145241220
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 PostOnComponentAndWait(UAkComponent* Component, const bool bStopWhenAttachedObjectDestroyed, const FLatentActionInfo& LatentActionInfo); // thunk 0x1452413c0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	int32 PostOnGameObject(UAkGameObject* GameObject, const FOnAkPostEventCallback& Delegate, const int32 CallbackMask); // thunk 0x145241510
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 PostOnGameObjectAndWait(UAkGameObject* GameObject, const FLatentActionInfo& LatentActionInfo); // thunk 0x145241660

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
