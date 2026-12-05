// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2StoreSubsystem.generated.h"

class UWorld;

// shipping size 0x1D8
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2StoreSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FA2IAPRefreshCompleteForBlueprintDelegate, bool, WasSuccess, bool, ManualInventoryRefreshRequired, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FA2ClientPurchaseCompleteForBlueprintDelegate, bool, WasSuccess, bool, ManualInventoryRefreshRequired, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2PlayerInventoryLoadCompleteForBlueprintDelegate, bool, WasSuccess, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2StoreLoadCompleteForBlueprintDelegate, bool, WasSuccess, const FString&, Error);
	UPROPERTY(BlueprintAssignable)
	FA2StoreLoadCompleteForBlueprintDelegate A2StoreLoadCompleteForBlueprint; // 0x0030
	UPROPERTY(BlueprintAssignable)
	FA2PlayerInventoryLoadCompleteForBlueprintDelegate A2PlayerInventoryLoadCompleteForBlueprint; // 0x0058
	UPROPERTY(BlueprintAssignable)
	FA2ClientPurchaseCompleteForBlueprintDelegate A2ClientPurchaseCompleteForBlueprint; // 0x0080
	UPROPERTY(BlueprintAssignable)
	FA2IAPRefreshCompleteForBlueprintDelegate A2IAPRefreshCompleteForBlueprint; // 0x00A8

	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetOfferByDisplayName(const FString& DisplayName, TArray<FA2OnlineStoreMothershipOffer>& OutOffers) const; // thunk 0x1453037b0
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetOfferDisplayNames(TArray<FString>& OutOfferDisplayNames) const; // thunk 0x145303950
	UFUNCTION(BlueprintCallable, Category="A2")
	static UA2StoreSubsystem* GetSubsystem(const UWorld* Context); // thunk 0x145303a90
	UFUNCTION(BlueprintCallable, Category="A2")
	void RefreshIAP(); // thunk 0x145304560
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartClientPurchase(const FString& OfferDisplayName, const FString& OfferId); // thunk 0x145304a00
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartLoadingPlayerInventory(); // thunk 0x145304b00
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartLoadingStore(); // thunk 0x145304b20

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x14542f800
};
