// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "UObject/NoExportTypes.h"
#include "UPostEventAtLocationAsync.generated.h"

class UAkAudioEvent;
class UObject;

// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UPostEventAtLocationAsync : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FPostEventAtLocationAsyncOutputPin Completed; // 0x0030

	UFUNCTION()
	void PollPostEventFuture(); // thunk 0x1452689e0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static UPostEventAtLocationAsync* PostEventAtLocationAsync(const UObject* WorldContextObject, UAkAudioEvent* AkEvent, const FVector& Location, const FRotator& Orientation); // thunk 0x145268bf0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
