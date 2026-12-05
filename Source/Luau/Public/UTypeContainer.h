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

	// TODO(ida 0x1445d7bb0): non-reflected members +0x28 (TSet/TMap, 0x50 B; ctor zeroes it, dtor 0x1445f75d0 frees it).
	uint8 Unknown28[0x50];

	// +0x78: every registered type by name. Key FName (AddType 0x1445ffa80: FName(*Name, FNAME_Add) + GetTypeHash(FName)),
	// value LuaType* (24 B set elements; value at element +8).
	TMap<FName, LuaType*> Types;

	// TODO(ida 0x1445d7bb0): +0xC8 TSet (0x50), +0x118 TSet (0x50), +0x168 TArray of owned polymorphic pointers (deleted by the dtor),
	// +0x178 TArray<LuaType*> (AddType appends; FinishDestroy 0x144609c60 deletes them), +0x188 int32.
	uint8 UnknownC8[0xC8];

public:
	UPROPERTY()
	TArray<TObjectPtr<USacrificialUClass>> SacrificialUClasses; // 0x0190

	// TODO(ida 0x1445d7bb0): +0x1A0 TSet (0x50; FinishDestroy empties it), +0x1F0 0x10 B container (dtor 0x1445eb3b0).
	uint8 Unknown1A0[0x60];
};
