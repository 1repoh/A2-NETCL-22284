// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "URosterUI.generated.h"

class UInvalidationBox;
class UTextBlock;

// shipping size 0x300
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API URosterUI : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> NameList; // 0x02E0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> LocationList; // 0x02E8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> PlayerCount; // 0x02F0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> RosterInvalidation; // 0x02F8

	UFUNCTION()
	void SetLocations(const FString& Locations); // thunk 0x14533a390
	UFUNCTION()
	void SetNames(const FString& Names); // thunk 0x14533a510
	UFUNCTION()
	void SetPlayerCount(uint32 Count); // thunk 0x14533a750


protected:
	virtual void NativeConstruct() override;
};
