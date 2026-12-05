// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "UPostEventAsync.generated.h"

class AActor;
class UAkAudioEvent;
class UObject;

// shipping size 0x88
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UPostEventAsync : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FPostEventAsyncOutputPin Completed; // 0x0030

	UFUNCTION()
	void PollPostEventFuture(); // thunk 0x1452689c0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static UPostEventAsync* PostEventAsync(const UObject* WorldContextObject, UAkAudioEvent* AkEvent, AActor* Actor, int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback, bool bStopWhenAttachedToDestroyed); // thunk 0x145268a00

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
