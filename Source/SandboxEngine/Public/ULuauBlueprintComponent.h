// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "ULuauBlueprintComponent.generated.h"

class UNetVar;

// shipping size 0x4D0. The behavior of blueprint-scripted prefabs: the owning actor blueprint's "NetVar*" object properties become NetVar
// handles on the prefab's data. "…Persistant…" ones bind serverData.Blueprint.<property> (slot 193), "…Temporary…" ones
// gameData.Blueprint.<property> (slot 199); the value class comes from "Number" / "Bool" / "String" / "Vector" in the name (0x1446eaa30).
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ULuauBlueprintComponent : public ULuauBehavior, public ILuauPlugin
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSetupDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBeginGamemodeDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLoadInGameDataFromPersistentsDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLoadInitialDefaultsDelegate);
	UPROPERTY(EditAnywhere, Category="A2")
	FString CustomComponentName; // 0x0458
	UPROPERTY(BlueprintAssignable)
	FLoadInitialDefaultsDelegate FLoadInInitialPersistents; // 0x0468
	UPROPERTY(BlueprintAssignable)
	FLoadInGameDataFromPersistentsDelegate FLoadInGameDataFromPersistents; // 0x0478
	UPROPERTY(BlueprintAssignable)
	FBeginGamemodeDelegate FBeginGamemode; // 0x0488
	UPROPERTY(BlueprintAssignable)
	FSetupDelegate FSetup; // 0x04B8

	// slot 190 0x1446f21a0: ComponentName = CustomComponentName
	virtual void LuauSlot190_InitComponentName() override;
	// slot 193 0x1446e0250: Super, then every "NetVar*Persistant*" property of the owner = a NetVar bound to serverData.Blueprint.<property>
	virtual void LuauSlot193_BindPrefab() override;
	// slot 197 0x1446fa530: the server-data subscription (as the base), then FSetup
	virtual void LuauSlot197_BindServerData() override;
	// slot 199 0x1446cb800: the game-data binding (as the base), every "NetVar*Temporary*" property = a NetVar bound to
	// gameData.Blueprint.<property>, then FBeginGamemode
	virtual void LuauSlot199_BindGameData() override;
	// slot 202 0x1446e4de0 (on the blueprint's component template): builds gameData.Blueprint from the blueprint's defaults
	// (FLoadInGameDataFromPersistents run on the class default object with detached NetVars)
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override;

	// The owner's "NetVar*" object properties whose name contains Kind ("Persistant" / "Temporary").
	static TArray<FObjectProperty*> FindNetVarProperties(const UClass* OwnerClass, const TCHAR* Kind);
	// 0x1446eaa30: the NetVar object for one property (class from the property name), outer = the transient package.
	static UNetVar* MakeNetVarForProperty(const FProperty* Property);

	// Not a UPROPERTY: cooked instances serialize unversioned properties by index, so the reflected set must stay as shipped. The objects
	// are kept alive by the owner's NetVar properties.
	TArray<UNetVar*> BoundNetVars; // shipping +0x498 (the bound temporaries, slot 199)
};
