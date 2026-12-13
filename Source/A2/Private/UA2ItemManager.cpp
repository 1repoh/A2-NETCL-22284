// @reconstructed
// NOTE: done: AddItemToInventoryByItemId (0x145413250), GetAllCatalogItemsOfType (0x145424550), GetAllCatalogItemsOfTypeThatMatchGameplayTag
// NOTE: (0x145424800), GetCatalogItemDisplayNameByCatalogItemId (0x145424970), GetCatalogItemDisplayNameByCatalogItemIdString (0x1454249f0),
// NOTE: GetItemSupportedSlotsByItemId (0x145424d00), GetSupportedSlotsForItem (0x145424d90, a jump table over ItemType), GetItemCatalogTable (0x1453ea8e0 = UA2GameInstance::ItemCatalogMetadataTable).
// NOTE: The catalog rows are FA2CatalogItemMetadata. Each one points to its item metadata through ItemMetadataHandle, resolved with
// NOTE: FDataTableRowHandle::GetRow<FA2ItemMetadataBase> (0x145407e50); UDataTable::FindRow is 0x145406940.
// NOTE: The virtuals file is wrong for this BPFL (its derived ctor was inlined), so there are no overrides.
#include "UA2ItemManager.h"
#include "AVRPawn.h"
#include "UA2GameInstance.h"
#include "Engine/DataTable.h"
#include "Engine/World.h"

UDataTable* UA2ItemManager::GetItemCatalogTable(const UObject* Context)
{
	if (UWorld* World = Context->GetWorld())
	{
		if (UA2GameInstance* GameInstance = Cast<UA2GameInstance>(World->GetGameInstance()))
		{
			return GameInstance->ItemCatalogMetadataTable;
		}
	}
	return nullptr;
}

int32 UA2ItemManager::GetSupportedSlotsForItem(const FA2ItemMetadataBase& Item, TArray<EA2ItemSlot>& OutSupportedSlots)
{
	OutSupportedSlots.Empty(1);
	switch (Item.ItemType)
	{
	case EA2ItemType::Color:
		OutSupportedSlots.Add(EA2ItemSlot::ChassisColorPrimary);
		OutSupportedSlots.Add(EA2ItemSlot::ChassisColorSecondary);
		OutSupportedSlots.Add(EA2ItemSlot::HeartballColor);
		break;
	case EA2ItemType::ColorPalette:
		OutSupportedSlots.Add(EA2ItemSlot::ColorPalette);
		break;
	case EA2ItemType::ColorPreset:
		OutSupportedSlots.Add(EA2ItemSlot::ColorPreset);
		break;
	case EA2ItemType::ChassisType:
		OutSupportedSlots.Add(EA2ItemSlot::Chassis);
		break;
	case EA2ItemType::ChassisPattern:
		OutSupportedSlots.Add(EA2ItemSlot::ChassisPattern);
		break;
	case EA2ItemType::ChassisEyes:
		OutSupportedSlots.Add(EA2ItemSlot::ChassisEyes);
		break;
	case EA2ItemType::HeartballPattern:
		OutSupportedSlots.Add(EA2ItemSlot::HeartballPattern);
		break;
	case EA2ItemType::Wearable:
	{
		const FA2ItemWearableMetadata& Wearable = static_cast<const FA2ItemWearableMetadata&>(Item);
		for (const FA2ItemMetadataTableRowReference& SlotReference : Wearable.ItemSlotMetadata)
		{
			// Row type for GetRow (0x145407ee0) assumed from the layout: ItemSlot at +0x48.
			if (const FA2ItemWearableSlotToSocket* SlotRow = SlotReference.TableRowHandle.GetRow<FA2ItemWearableSlotToSocket>(TEXT("")))
			{
				OutSupportedSlots.Add(SlotRow->ItemSlot);
			}
		}
		break;
	}
	case EA2ItemType::Badge:
		OutSupportedSlots.Add(EA2ItemSlot::Badge);
		break;
	case EA2ItemType::Team:
		OutSupportedSlots.Add(EA2ItemSlot::PreferredTeam);
		OutSupportedSlots.Add(EA2ItemSlot::CurrentTeam);
		break;
	default:
		break;
	}
	return OutSupportedSlots.Num();
}

// native thunk 0x1452e80e0
bool UA2ItemManager::AddItemToInventoryByItemId(AVRPawn* VRPawn, FName InItemId)
{
	VRPawn->AddItemToInventoryById(InItemId);
	return true;
}

// native thunk 0x1452e8230
int32 UA2ItemManager::GetAllCatalogItemsOfType(const UObject* Context, EA2ItemType InItemType, TArray<FName>& OutCatalogItemIds)
{
	OutCatalogItemIds.Reset();
	if (UDataTable* Catalog = GetItemCatalogTable(Context))
	{
		for (const TPair<FName, uint8*>& Row : Catalog->GetRowMap())
		{
			const FA2CatalogItemMetadata* CatalogItem = reinterpret_cast<const FA2CatalogItemMetadata*>(Row.Value);
			const FA2ItemMetadataBase* Item = CatalogItem->ItemMetadataHandle.TableRowHandle.GetRow<FA2ItemMetadataBase>(TEXT(""));
			if (Item && Item->ItemType == InItemType)
			{
				OutCatalogItemIds.Add(Row.Key);
			}
		}
	}
	return OutCatalogItemIds.Num();
}

// native thunk 0x1452e8360
int32 UA2ItemManager::GetAllCatalogItemsOfTypeThatMatchGameplayTag(const UObject* Context, EA2ItemType InItemType, const FGameplayTag& InGameplayTag, TArray<FName>& OutCatalogItemIds)
{
	TArray<FName> CatalogItemIds;
	GetAllCatalogItemsOfType(Context, InItemType, CatalogItemIds);
	for (const FName& ItemId : CatalogItemIds)
	{
		if (UDataTable* Catalog = GetItemCatalogTable(Context))
		{
			if (const FA2CatalogItemMetadata* CatalogItem = Catalog->FindRow<FA2CatalogItemMetadata>(ItemId, TEXT(""), false))
			{
				const FA2ItemMetadataBase* Item = CatalogItem->ItemMetadataHandle.TableRowHandle.GetRow<FA2ItemMetadataBase>(TEXT(""));
				if (Item && InGameplayTag.IsValid() && Item->GameplayTagContainer.HasTagExact(InGameplayTag))
				{
					OutCatalogItemIds.Add(ItemId);
				}
			}
		}
	}
	return OutCatalogItemIds.Num();
}

// native thunk 0x1452e84d0
bool UA2ItemManager::GetCatalogItemDisplayNameByCatalogItemId(const UObject* Context, FName InItemId, FString& OutItemDisplayName)
{
	if (UDataTable* Catalog = GetItemCatalogTable(Context))
	{
		if (const FA2CatalogItemMetadata* CatalogItem = Catalog->FindRow<FA2CatalogItemMetadata>(InItemId, TEXT(""), false))
		{
			if (const FA2ItemMetadataBase* Item = CatalogItem->ItemMetadataHandle.TableRowHandle.GetRow<FA2ItemMetadataBase>(TEXT("")))
			{
				OutItemDisplayName = Item->DisplayName;
				return true;
			}
		}
	}
	return false;
}

// native thunk 0x1452e8600
bool UA2ItemManager::GetCatalogItemDisplayNameByCatalogItemIdString(const UObject* Context, const FString& InItemIdString, FString& OutItemDisplayName)
{
	const FName ItemId(*InItemIdString);
	if (UDataTable* Catalog = GetItemCatalogTable(Context))
	{
		if (const FA2CatalogItemMetadata* CatalogItem = Catalog->FindRow<FA2CatalogItemMetadata>(ItemId, TEXT(""), false))
		{
			if (const FA2ItemMetadataBase* Item = CatalogItem->ItemMetadataHandle.TableRowHandle.GetRow<FA2ItemMetadataBase>(TEXT("")))
			{
				OutItemDisplayName = Item->DisplayName;
				return true;
			}
		}
	}
	return false;
}

// native thunk 0x1452e8980
int32 UA2ItemManager::GetItemSupportedSlotsByItemId(const UObject* Context, FName InItemId, TArray<EA2ItemSlot>& OutSupportedSlots)
{
	if (UDataTable* Catalog = GetItemCatalogTable(Context))
	{
		if (const FA2CatalogItemMetadata* CatalogItem = Catalog->FindRow<FA2CatalogItemMetadata>(InItemId, TEXT(""), false))
		{
			if (const FA2ItemMetadataBase* Item = CatalogItem->ItemMetadataHandle.TableRowHandle.GetRow<FA2ItemMetadataBase>(TEXT("")))
			{
				return GetSupportedSlotsForItem(*Item, OutSupportedSlots);
			}
		}
	}
	return 0;
}

// 0x145424ca0
const FA2ItemMetadataBase* UA2ItemManager::FindItemMetadata(const UObject* Context, FName ItemId)
{
	if (UDataTable* Catalog = GetItemCatalogTable(Context)) // vtable +0x188 GetWorld -> 0x1453ea8e0
	{
		if (const FA2CatalogItemMetadata* CatalogItem = Catalog->FindRow<FA2CatalogItemMetadata>(ItemId, TEXT(""), false)) // 0x145406940
		{
			return CatalogItem->ItemMetadataHandle.TableRowHandle.GetRow<FA2ItemMetadataBase>(TEXT("")); // 0x145407e50 (row +0x68)
		}
	}
	return nullptr;
}

// 0x145424c30
const FA2ItemMetadataBase* UA2ItemManager::FindItemMetadataForState(const FA2ItemState& State)
{
	if (State.InitContext == nullptr) // +0x38
	{
		return nullptr;
	}
	return FindItemMetadata(State.InitContext, State.ItemId);
}

// 0x14542ce30
bool UA2ItemManager::InitItemState(FA2ItemState& State, UObject* Context, FName ItemId)
{
	const FA2ItemMetadataBase* Item = FindItemMetadata(Context, ItemId);
	if (Item == nullptr)
	{
		return false;
	}
	State.ItemId = ItemId;
	State.DisplayName = Item->DisplayName; // +0x10
	State.Count = 1;
	State.bIsEquipped = false;
	State.ItemType = Item->ItemType;       // +0x20
	State.ItemFlags = Item->Flags;         // +0x24
	GetSupportedSlotsForItem(*Item, State.SupportedSlots); // 0x145424d90
	State.InitContext = Context;
	return true;
}
