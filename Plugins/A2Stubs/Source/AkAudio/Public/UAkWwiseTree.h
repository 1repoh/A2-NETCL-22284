// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Components/Widget.h"
#include "UAkWwiseTree.generated.h"


// shipping size 0x1B8
UCLASS(Blueprintable, BlueprintType, DefaultConfig)
class AKAUDIO_API UAkWwiseTree : public UWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnItemSelectionChanged OnSelectionChanged; // 0x0178
	UPROPERTY(BlueprintAssignable)
	FOnItemDragDetected OnItemDragged; // 0x0188

	UFUNCTION(BlueprintPure, BlueprintCosmetic, Category="A2")
	FString GetSearchText() const; // thunk 0x145268820
	UFUNCTION(BlueprintPure, BlueprintCosmetic, Category="A2")
	FAkWwiseObjectDetails GetSelectedItem() const; // thunk 0x1452688a0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetSearchText(const FString& newText); // thunk 0x145268d90

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
