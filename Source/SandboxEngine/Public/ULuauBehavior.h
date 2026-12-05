// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// (mc helper #12) Non-reflected members +0x230..+0x42F and the 19 game virtuals (vtable slots 190..208) added; layout asserted in the .cpp.
#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "NetVarRef.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.generated.h"

class AModuleSlot;
class FNetworkedObject;
class FProperty;
class ULoadedGameMode;
class ULuauScriptComponent;
class UPrefabComponent;

// Return value of game virtual slot 191 (hidden return pointer, shipping sizeof 0x58). Read from every ULuauBehavior CDO by the
// "SandboxMigrations.json" pass 0x14472c6f0, keyed by the CDO's ComponentName (+0x360). Type name INFERRED.
struct FLuauBehaviorMigrations
{
	int32 Version = 1; // +0x00 base default 1 (0x1446dd8b0); URockWallQuestComponent returns 2 with one entry
	// +0x08 TODO(ida 0x14472c6f0 / 0x145467bb0): real element type unknown (TSet element stride 96 incl. the hash links, key hashed from the
	// uint16 at element +0, value holds a TFunction-like callable). The placeholder element keeps the shipping TSet layout (0x50 bytes,
	// MaxBits 128 / FirstFree -1 as 0x1446dd8b0 writes them). Overrides that fill it need the real type.
	TSet<uint64> Migrations;
};

// Return value of game virtual slot 204 (hidden return pointer, shipping sizeof 0x90; the base 0x14469dfa0 zeroes 18 qwords).
// UGamemodeLoaderComponent 0x14531d8c0 / UTicketManagerSpawnerComponent 0x1453a0e80 return four empty FStrings, then a Luau type
// declaration string (e.g. "local LoadGamemode: (path: string) -> ()"), then 0x40 zero bytes. Type and field names INFERRED.
struct FLuauBehaviorTypeDefinitions
{
	FString Unknown00;          // +0x00
	FString Unknown10;          // +0x10
	FString Unknown20;          // +0x20
	FString Unknown30;          // +0x30
	FString Declarations;       // +0x40 Luau declarations of the component's script API
	uint64 Unknown50[8] = {};   // +0x50..+0x8F zeroed by every implementation seen; use unknown
};

// shipping size 0x450
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ULuauBehavior : public USceneComponent
{
	GENERATED_BODY()

public:
	// ---- Non-reflected members (mc helper #12, from ctor 0x1446c0250 and the slot bodies). They precede the UPROPERTYs (+0x430). ----
	// +0x230 = this (ctor). 'this' of the property writers 0x1447244c0 / 0x1447236f0, which read the owner back through it
	// (*(+0x230) + 0x308 = ServerDataRef.Holder). TODO(ida 0x1447244c0): the native helper type that starts here is not known.
	ULuauBehavior* PropertyOwner = this;
	uint8 Unknown238[0x08] = {};                 // +0x238 not written by the ctor; use unknown
	FNetVarRef RootRef;                          // +0x240 the prefab's net var ref (UPrefabComponent +0x3A0, copied by slot 193). Holder +0x278 = IsNetworkReady
	FNetVarRef GameDataRef;                      // +0x288 RootRef child "gameData" (slot 199); released by slots 194 / 200
	FNetVarRef ServerDataRef;                    // +0x2D0 RootRef child "serverData" (slot 193)
	FNetVarSubscriptionHandle GameDataSubscription;   // +0x318 GameDataRef -> slot 195 (slot 199)
	FNetVarSubscriptionHandle ServerDataSubscription; // +0x338 ServerDataRef -> slot 196 (slot 197)
	bool bServerDataBound = false;               // +0x358 set by slot 197, cleared by slot 200 (ctor zeroes +0x358 as a word)
	uint8 Unknown359 = 0;                        // +0x359 zeroed by the ctor; use unknown
	// +0x360 the Luau component type name (subclass ctors: "gameStateManager", "basicButton", ...). Read from the CDOs by 0x14472c6f0 and
	// from every component of a spawned prefab by 0x14472a980 (UPrefabComponent CComponentsIDTable / CComponentsNameTable keys).
	FString ComponentName;
	TSet<FName> DefaultNetVarNames;              // +0x370 subclass ctors fill it with their "default__*" net var names (e.g. UBasicButtonComponent)
	// +0x3C0 (Name, Property) pairs exposed as net vars under "Properties" (slots 192 / 196 / 203 iterate it; 16-byte elements, the value is
	// read as an FProperty by 0x1447244c0).
	TArray<TPair<FName, FProperty*>> NetworkedProperties;
	// 0x14472a150 (out-of-line, called from subclass ctors as (&PropertyOwner, Class, PropertyName, NetVarName)): Owner = *PropertyOwnerRef;
	// Key = FName(NetVarName) (built first); Property = Class->FindPropertyByName(FName(PropertyName)) (0x1412f4600);
	// Owner->NetworkedProperties gets {Key, Property} appended. ANSI FName ctor 0x14113a1b0 (FNAME_Add) for both. Name inferred.
	static void AddNetworkedProperty(ULuauBehavior* const& PropertyOwnerRef, UClass* Class, const char* PropertyName, const char* NetVarName);
	uint64 Unknown3D0 = 0;                       // +0x3D0 zeroed by the ctor; use unknown
	TSet<uint64> Unknown3D8;                     // +0x3D8 TSet layout (ctor: MaxBits 128 at +0x404, FirstFree -1 at +0x408). TODO(ida 0x1446c0250): element type unknown
	bool Unknown428 = false;                     // +0x428 zeroed by the ctor; use unknown

public:
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> LuauComp; // 0x0430
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UPrefabComponent> ObjectPrefabComponent; // 0x0438
	UPROPERTY()
	TObjectPtr<ULoadedGameMode> LoadedGameMode; // 0x0440
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AModuleSlot> ModuleSlot; // 0x0448

	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsNetworkReady(); // thunk 0x14469ef10

	ULuauBehavior();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// ---- Game virtuals introduced by ULuauBehavior: primary vtable slots 190..208 (after USceneComponent's 190). ----
	// Real names are not recoverable (no strings, no RTTI); LuauSlotNNN_<inferred role>. Bodies and evidence: ULuauBehavior.cpp.
	virtual void LuauSlot190_InitComponentName();                                     // slot 190, empty 0x140f9a450
	virtual FLuauBehaviorMigrations LuauSlot191_GetMigrations();                      // slot 191, 0x1446dd8b0
	virtual bool LuauSlot192_UpgradeObjectData(int32 NewVersion, FNetworkedObject* ObjectData); // slot 192, 0x1446eb170
	virtual void LuauSlot193_BindPrefab();                                            // slot 193, 0x1446dff80
	virtual void LuauSlot194_ReleaseGameData();                                       // slot 194, 0x1446d1160
	virtual void LuauSlot195_OnGameDataChanged();                                     // slot 195, empty 0x140f9a450
	virtual void LuauSlot196_OnServerDataChanged();                                   // slot 196, 0x1446f05e0
	virtual void LuauSlot197_BindServerData();                                        // slot 197, 0x1446fa440
	virtual void LuauSlot198_OnPrefabEvent();                                         // slot 198, empty 0x140f9a450
	virtual void LuauSlot199_BindGameData();                                          // slot 199, 0x1446cb640
	virtual void LuauSlot200_UnbindNetVars();                                         // slot 200, 0x1446cd5e0
	virtual void LuauSlot201_OnGamemodeObjectsBound();                                // slot 201, empty 0x140f9a450
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties); // slot 202, 0x1446e4b00
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults);               // slot 203, 0x1446e56d0
	virtual FLuauBehaviorTypeDefinitions LuauSlot204_GetLuauTypeDefinitions();        // slot 204, 0x14469dfa0
	virtual const TCHAR* LuauSlot205_GetUnknownText();                                // slot 205, 0x14469df90
	virtual void LuauSlot206_DrawImGuiDebug();                                        // slot 206, empty 0x140f9a450
	virtual void LuauSlot207_ShowQuestObjects();                                      // slot 207, empty 0x140f9a450
	virtual void LuauSlot208_HideQuestObjects();                                      // slot 208, empty 0x140f9a450
};
