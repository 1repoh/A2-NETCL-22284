// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UA2ItemManager.generated.h"

class AVRPawn;
class UObject;
class UDataTable;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2ItemManager : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static bool AddItemToInventoryByItemId(AVRPawn* VRPawn, FName InItemId); // thunk 0x1452e80e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static int32 GetAllCatalogItemsOfType(const UObject* Context, EA2ItemType InItemType, TArray<FName>& OutCatalogItemIds); // thunk 0x1452e8230
	UFUNCTION(BlueprintCallable, Category="A2")
	static int32 GetAllCatalogItemsOfTypeThatMatchGameplayTag(const UObject* Context, EA2ItemType InItemType, const FGameplayTag& InGameplayTag, TArray<FName>& OutCatalogItemIds); // thunk 0x1452e8360
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool GetCatalogItemDisplayNameByCatalogItemId(const UObject* Context, FName InItemId, FString& OutItemDisplayName); // thunk 0x1452e84d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool GetCatalogItemDisplayNameByCatalogItemIdString(const UObject* Context, const FString& InItemIdString, FString& OutItemDisplayName); // thunk 0x1452e8600
	UFUNCTION(BlueprintCallable, Category="A2")
	static int32 GetItemSupportedSlotsByItemId(const UObject* Context, FName InItemId, TArray<EA2ItemSlot>& OutSupportedSlots); // thunk 0x1452e8980

	// ---- non-reflected metadata helpers (callers AVRPawn inventory / cosmetics queries) ----
	/** shipping 0x145424ca0: Context->GetWorld() -> item catalog -> FindRow<FA2CatalogItemMetadata>(ItemId, "", false) -> GetRow<FA2ItemMetadataBase>(""). */
	static const FA2ItemMetadataBase* FindItemMetadata(const UObject* Context, FName ItemId);
	/** shipping 0x145424c30: FindItemMetadata(State.InitContext, State.ItemId); null without an InitContext. */
	static const FA2ItemMetadataBase* FindItemMetadataForState(const FA2ItemState& State);
	/** shipping 0x14542ce30: fills State from ItemId's catalog metadata (Count 1, not equipped, type, flags, supported slots,
	 *  InitContext = Context). False (State untouched) when the item has no metadata. */
	static bool InitItemState(FA2ItemState& State, UObject* Context, FName ItemId);


private:
	static UDataTable* GetItemCatalogTable(const UObject* Context); // shipping 0x1453ea8e0 (takes the world)
	static int32 GetSupportedSlotsForItem(const FA2ItemMetadataBase& Item, TArray<EA2ItemSlot>& OutSupportedSlots); // shipping 0x145424d90
};
