// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Components/Widget.h"
#include "UAkItemBoolProperties.generated.h"


// shipping size 0x1B8
UCLASS(Blueprintable, BlueprintType, DefaultConfig)
class AKAUDIO_API UAkItemBoolProperties : public UWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnItemBoolPropertySelectionChanged OnSelectionChanged; // 0x0178
	UPROPERTY(BlueprintAssignable)
	FOnItemBoolPropertyDragDetected OnPropertyDragged; // 0x0188

	UFUNCTION(BlueprintPure, BlueprintCosmetic, Category="A2")
	FString GetSearchText() const; // thunk 0x145250810
	UFUNCTION(BlueprintPure, BlueprintCosmetic, Category="A2")
	FString GetSelectedProperty() const; // thunk 0x145250890
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetSearchText(const FString& newText); // thunk 0x145250dd0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
