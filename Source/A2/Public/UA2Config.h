// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "A2ConfigSchema.h"
#include "UA2Config.generated.h"

class UObject;

// shipping size 0xB40
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2Config : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FBoolUpdateEvent, bool, Value);
	DECLARE_DYNAMIC_DELEGATE_OneParam(FFloatUpdateEvent, float, Value);
	DECLARE_DYNAMIC_DELEGATE_OneParam(FStringUpdateEvent, const FString&, Value);

	UFUNCTION(BlueprintPure, Category="A2")
	static bool BlueprintGetConfigBool(const UObject* Context, FName VariableName); // thunk 0x1452de1f0
	UFUNCTION(BlueprintPure, Category="A2")
	static float BlueprintGetConfigFloat(const UObject* Context, FName VariableName); // thunk 0x1452de350
	UFUNCTION(BlueprintPure, Category="A2")
	static FString BlueprintGetConfigString(const UObject* Context, FName VariableName); // thunk 0x1452de4b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void BlueprintSubscribeConfigBool(const UObject* Context, FName VariableName, FBoolUpdateEvent Event); // thunk 0x1452de6a0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void BlueprintSubscribeConfigFloat(const UObject* Context, FName VariableName, FFloatUpdateEvent Event); // thunk 0x1452de7c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void BlueprintSubscribeConfigString(const UObject* Context, FName VariableName, FStringUpdateEvent Event); // thunk 0x1452de8e0
	UFUNCTION()
	static TArray<FString> GetBoolValueParameterNames(); // thunk 0x1452deae0
	UFUNCTION()
	static TArray<FString> GetFloatValueParameterNames(); // thunk 0x1452decb0
	UFUNCTION()
	static TArray<FString> GetStringValueParameterNames(); // thunk 0x1452df010

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	// Non-reflected (shipping layout): the config value block, built by the ictor 0x1452db490 through 0x1452db510 from the
	// schema root (A2ConfigSchema.h). A value lives at (uint8*)&ConfigBlock + A2ConfigKeys::<key>.Offset + 1.
	FA2ConfigValueBlock ConfigBlock{ GA2ConfigSchema }; // shipping +0x30 (subscriber map at +0xAF0 = ConfigBlock.Subscribers)

	// shipping 0x1452dda20 (192 callers): &World->GetSubsystem<UA2Config>()->ConfigBlock, or the static default block.
	static uint8* GetConfigValues(const UObject* Context);

	/** Copies Content/NetVars/config.json values into ConfigBlock (stand-in for the NetVars subscription path of 0x145437C10 / 0x145428FE0). */
	void ApplyConfigJsonValues();
	/** shipping 0x145437BC0 (queued on UNetVarsManager::OnNetVarSystemCreated): binds BindLiveConfig to the system's ready event (+0x48). */
	void OnNetVarSystemCreated();
	/** shipping 0x145437C10: finds the live "config" node and runs BindLiveConfigNode (0x145428FE0) per top-level schema group. */
	void BindLiveConfig();
	/** shipping 0x145428FE0: copies the live values into ConfigBlock and subscribes each leaf so later changes update the block and fire
	 *  the Blueprint subscribers (ConfigBlock.Subscribers). */
	void BindLiveConfigNode(const class FA2ConfigSchemaNode* Node, const struct FNetVarRef& Parent);

	// shipping 0x1453703d0 (mc helper #46; name INFERRED): address of Key's value (the block's Values + Key.Offset) for Context's world,
	// or in the static default block.
	static uint8* GetConfigValuePtr(const UObject* Context, const FA2ConfigKey& Key);

	// shipping 0x1454301d0 (named GetBoolValueParameterNames in the DB): one-time build of the name tables.
	static void InitParameterTables();

	static TArray<FString> FloatValueNames;   // qword_149C55B90
	static TArray<FString> BoolValueNames;    // qword_149C55BA0
	static TArray<FString> StringValueNames;  // qword_149C55BB0
	static TMap<FName, int32> FloatValueOffsets;  // qword_1495C8680
	static TMap<FName, int32> BoolValueOffsets;   // qword_1495C86D0
	static TMap<FName, int32> StringValueOffsets; // qword_1495C8720
};
