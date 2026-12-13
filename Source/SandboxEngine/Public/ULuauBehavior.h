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

// Element of ULuauBehavior::Unknown3D8 (see there): layout-exact stand-in (string at +0, 24 trivially destructible bytes).
struct FLuauUnknownStringKeyedSetElement
{
	FString Key;          // +0x00 (the only member the dtor frees)
	uint64 Value[3] = {}; // +0x10

	bool operator==(const FLuauUnknownStringKeyedSetElement& Other) const { return Key == Other.Key; }
	friend uint32 GetTypeHash(const FLuauUnknownStringKeyedSetElement& Element) { return GetTypeHash(Element.Key); }
};
static_assert(sizeof(FLuauUnknownStringKeyedSetElement) == 40, "40-byte value (48-byte sparse element)");


// Return value of game virtual slot 191 (hidden return pointer, shipping sizeof 0x58). Read from every ULuauBehavior CDO by the
// "SandboxMigrations.json" pass 0x14472c6f0, keyed by the CDO's ComponentName (+0x360). Type name INFERRED.
struct FLuauBehaviorMigrations
{
	int32 Version = 1; // +0x00 base default 1 (0x1446dd8b0); URockWallQuestComponent returns 2 with one entry
	// +0x08 version -> upgrade step applied to a component's object data. Element layout from URockWallQuestComponent slot 191
	// (0x145467bb0, builds the element in place): uint16 key at +0, TFunction at +0x10 (Callable +0x10, heap allocation +0x20, 32-byte
	// 16-aligned inline storage +0x30; UE 5.4 TFunction with NUM_TFUNCTION_INLINE_BYTES 32), hash links at +0x50 -> 96-byte set elements,
	// key hashed from the uint16. The callable is invoked as (storage, &ObjectData) (RockWall's thunk 0x14545e090 -> 0x145458c10).
	// 0x14472c6f0 copies the map into its migration state (0x1446fc140) after reading Version.
	TMap<uint16, TFunction<void(FNetworkedObject*)>> Migrations;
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
	// (*(+0x230) + 0x308 = ServerDataRef.Holder). NOTE: the writers only use it as the owner back pointer; no further type is visible.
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
	// +0x3D8: a default-constructed TSet whose 48-byte sparse elements (40-byte value + hash links) start with a heap string; the dtor
	// 0x14469bab0 empties it with the shared 0x1417d2200 (frees only value +0). Same element as ATeamDisplay +0x320 / AWhitelistDisplay
	// +0x310 (A2 FA2UnknownStringKeyedSetElement). Only the ctor and dtor touch it, so key/value types beyond that are not recoverable.
	TSet<FLuauUnknownStringKeyedSetElement> Unknown3D8;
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

	// Game-data field writes as the components inline them (GameDataRef +0x288 -> FindLeaf 0x14463fe20 -> bool 0x1446443b0 / number
	// 0x144643f30 / string 0x144644120). Shipping passes the optional straight to the setter; these skip an unbound ref or a missing
	// field instead (clone safety: level-placed components may never get their prefab refs bound).
	void SetGameDataBool(FName Field, bool Value);
	void SetGameDataNumber(FName Field, float Value);
	void SetGameDataString(FName Field, const FString& Value);
};
