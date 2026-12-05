// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "UDataTableEntry.generated.h"

class UGridSlot;
class UImage;
class UOverlaySlot;
class UTextBlock;

// shipping size 0x300
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UDataTableEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGridSlot> GridSlot; // 0x02E0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> textBlock; // 0x02E8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UOverlaySlot> textBlockSlot; // 0x02F0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> backgroundImage; // 0x02F8

	UFUNCTION()
	void SetText(const FString& Text); // thunk 0x14531a430
};
