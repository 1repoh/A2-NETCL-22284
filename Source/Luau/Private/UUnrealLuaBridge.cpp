// @reconstructed
// NOTE: done (mc helper #28): ctor (UHT default: ictor 0x1445d7d50 = UEngineSubsystem() + FCriticalSection + Unknown60 = 0),
//       PostLoad 0x144616850, Initialize 0x144611860 (+ lambda 0x144609850), Deinitialize 0x144608330,
//       ReloadTypes 0x144603a90, GetBridgeDataAsset 0x14460f640. Dtor 0x1445f7780 is implicit (DeleteCriticalSection + Super).
// NOTE: vftable 0x148014AD0 vs UEngineSubsystem: slots 0, 20, 88, 89 only (all four verified by content).
// NOTE: the UTypeContainer entry points it calls (RegisterBuiltinTypes 0x1446124b0, LoadTypeData 0x144612f00,
//       MigrateTo 0x144621bb0) and LuaType vslot 5 live in UTypeContainer / LuauBridgeTypeData.h (still partial there).
// NOTE: finding: Initialize's lambda builds a container + built-ins and then ReloadTypes immediately builds a SECOND one,
//       handing the first over to it (shipping behaviour, kept).
#include "UUnrealLuaBridge.h"
#include "LuauBinding.h"
#include "Engine/AssetManager.h"
#include "UObject/Package.h"
#include "UTypeContainer.h"
#include "UUnrealLuaBridgeDataAsset.h"
#include "UnrealLuaBridge/LuauBridgeTypeData.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FCriticalSection) == 0x28, "FWindowsCriticalSection 0x28");
static_assert(STRUCT_OFFSET(UUnrealLuaBridge, bReloadingTypes) == 0x30, "UUnrealLuaBridge +0x30");
static_assert(STRUCT_OFFSET(UUnrealLuaBridge, ReloadLock) == 0x38, "UUnrealLuaBridge critical section +0x38");
static_assert(STRUCT_OFFSET(UUnrealLuaBridge, Unknown60) == 0x60, "UUnrealLuaBridge +0x60");
static_assert(STRUCT_OFFSET(UUnrealLuaBridge, TypeContainer) == 0x68, "UUnrealLuaBridge::TypeContainer +0x68");
static_assert(STRUCT_OFFSET(UUnrealLuaBridge, Unknown70) == 0x70, "UUnrealLuaBridge +0x70");
static_assert(sizeof(UUnrealLuaBridge) == 0x78, "UUnrealLuaBridge shipping size 0x78");
#endif

// slot 20, 0x144616850: Super (UObject::PostLoad 0x1412d3050), then the asset lookup with its result discarded.
void UUnrealLuaBridge::PostLoad()
{
	Super::PostLoad();
	GetBridgeDataAsset();
}

// slot 88, 0x144611860
void UUnrealLuaBridge::Initialize(FSubsystemCollectionBase& Collection)
{
	// 0x14361ab00; delegate instance vftable 0x14801BDD0 captures this at +0x18; body 0x144609850
	UAssetManager::CallOrRegister_OnCompletedInitialScan(FSimpleMulticastDelegate::FDelegate::CreateLambda([this]()
	{
		TypeContainer = NewObject<UTypeContainer>(GetTransientPackage()); // 0x1412cf6a0, 0x1445d8190
		TypeContainer->RegisterBuiltinTypes(); // 0x1446124b0
		ReloadTypes(); // 0x144603a90
	}));
}

// slot 89, 0x144608330
void UUnrealLuaBridge::Deinitialize()
{
	TypeContainer->ConditionalBeginDestroy(); // 0x1412cb070 (no null check in shipping)
	TypeContainer = nullptr;
}

// 0x144603a90
void UUnrealLuaBridge::ReloadTypes()
{
	{
		FScopeLock Lock(&ReloadLock);
		if (bReloadingTypes)
		{
			return;
		}
		bReloadingTypes = true;
	}

	UTypeContainer* OldContainer = TypeContainer;
	TypeContainer = NewObject<UTypeContainer>(GetTransientPackage()); // 0x1412cf6a0, 0x1445d8190
	TypeContainer->RegisterBuiltinTypes(); // 0x1446124b0

	UUnrealLuaBridgeDataAsset* DataAsset = GetBridgeDataAsset(); // 0x14460f640 (result not null-checked in shipping)
	if (DataAsset->BridgeTypeData.IsSet()) // +0x180
	{
		TypeContainer->LoadTypeData(DataAsset->BridgeTypeData.GetValue()); // 0x144612f00(container, asset + 0x40)
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Lua Types could not be loaded, This is really bad")); // UUnrealLuaBridge.cpp:158
	}

	for (TPair<FName, LuaType*>& Pair : TypeContainer->Types) // TMap at container +0x78
	{
		Pair.Value->PostTypesLoaded(); // LuaType vslot 5 (+0x28)
	}

	if (OldContainer != nullptr)
	{
		OldContainer->MigrateTo(TypeContainer); // 0x144621bb0(Old, New)
	}

	FScopeLock Lock(&ReloadLock);
	bReloadingTypes = false;
}

// 0x14460f640
UUnrealLuaBridgeDataAsset* UUnrealLuaBridge::GetBridgeDataAsset()
{
	UUnrealLuaBridgeDataAsset* Result = nullptr;
	if (UAssetManager* AssetManager = UAssetManager::GetIfInitialized()) // 0x143628c90
	{
		TArray<FAssetData> AssetDataList;
		if (AssetManager->GetPrimaryAssetDataList(FPrimaryAssetType(TEXT("UnrealLuaBridge")), AssetDataList)) // vslot +0x318
		{
			// no bounds check in shipping; GetAsset() = FastGetAsset(true, {}) 0x142021150
			Result = Cast<UUnrealLuaBridgeDataAsset>(AssetDataList[0].GetAsset());
		}
	}
	return Result;
}

// 0x144611960
void UUnrealLuaBridge::RegisterTypesWithState(lua_State* State)
{
	LastRegisteredState = State;
	LuauBinding::RegisterTypes(State, TypeContainer);
}
