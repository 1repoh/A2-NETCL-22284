// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// NOTE: partial (mc helper #28): the type map at +0x78 and the 3 entry points UUnrealLuaBridge calls are declared; the rest
//       of the non-reflected layout is still raw padding (see UTypeContainer.cpp).
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "UObject/NoExportTypes.h"
#include "UTypeContainer.generated.h"

class USacrificialUClass;
class LuaType;
struct FLuauBridgeTypeData;

// shipping size 0x200 (vftable 0x148013180)
UCLASS(Blueprintable, BlueprintType)
class LUAU_API UTypeContainer : public UObject
{
	GENERATED_BODY()

public:
	// 0x1446124b0 (3 callers; name INFERRED): registers the built-in Lua types (World, Callable, float, ..., Array, Promise).
	void RegisterBuiltinTypes();

	// 0x144612f00 (name INFERRED): creates and registers the enum/struct/class types of the cooked bridge type data.
	void LoadTypeData(const FLuauBridgeTypeData& TypeData);

	// 0x144621bb0 (name INFERRED): called on the PREVIOUS container with the freshly built one (UUnrealLuaBridge::ReloadTypes).
	void MigrateTo(UTypeContainer* NewContainer);

	// +0x28 a TSet/TMap (0x50 B): the ctor 0x1445d7bb0 zeroes it, the dtor 0x1445f75d0 frees it with the trivially-destructible set dtor
	// 0x14101e4b0. NOTE: its users were not identified (AddType, AddAlias and LoadTypeData do not touch it), so the element type is unknown.
	uint8 Unknown28[0x50];

	// +0x78: every registered type by name. Key FName (AddType 0x1445ffa80: FName(*Name, FNAME_Add) + GetTypeHash(FName)),
	// value LuaType* (24 B set elements; value at element +8).
	TMap<FName, LuaType*> Types;

	// +0xC8 TSet (0x50; dtor 0x14101e4b0, trivially destructible elements), +0x118 WorldsByState, +0x168 TArray of owned polymorphic
	// pointers (deleted through vtable slot 0 by the dtor), +0x178 OwnedTypes, +0x188 int32. NOTE: no writer of +0xC8 / +0x168
	// was identified among the known UTypeContainer functions, so they stay opaque bytes (empty, as the ctor leaves them).
	uint8 UnknownC8[0x50];
	// +0x118: the world each Luau state belongs to (ULuauVM::Initialize 0x14123cad0 Emplace(L, GetWorld())).
	TMap<lua_State*, UWorld*> WorldsByState;
	uint8 Unknown168[0x10];
	// +0x178: every type this container created (LoadTypeData / RegisterBuiltinTypes); FinishDestroy 0x144609c60 deletes them.
	TArray<LuaType*> OwnedTypes;
	// +0x188: delegate binder calls (0x144618fe0 increments it; at 50 it runs the purge 0x14460a420 and resets it).
	int32 DelegateBindCount = 0;
	uint8 Pad18C[4];

	// slot 24, 0x144609c60
	virtual void FinishDestroy() override;
	// 0x1445ffa80 (name INFERRED): Types.Add(Name, Type), owner = this, appended to OwnedTypes.
	void AddType(const FName& Name, LuaType* Type);
	// 0x144607ce0 (name INFERRED): registers Alias as another name of an existing type.
	void AddAlias(const FName& Alias, const FName& Existing);

public:
	UPROPERTY()
	TArray<TObjectPtr<USacrificialUClass>> SacrificialUClasses; // 0x0190

	// +0x1A0 a TMap (0x50; element stride 24: qword key, owned value pointer; element dtor 0x144608920; FinishDestroy 0x144609c60 empties
	// it): the live Lua values per key, each value holding a TArray of entries whose +0x10 is a LuaType*. MigrateTo 0x144621bb0 re-points
	// those entries to the new container's types and moves the map (0x144634dd0). +0x1F0 a 0x10 B container (dtor 0x1445eb3b0).
	// NOTE: kept as bytes: the reconstruction keys its live values in the native binding layer (LuauBinding, see MigrateTo), so nothing
	// here fills this map and the value class (only seen through these offsets) is not modelled.
	uint8 Unknown1A0[0x60];
};
