// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "NetVarRef.h"
#include "Subsystems/EngineSubsystem.h"
#include "UA2FeatureFlagSubsystem.generated.h"


// shipping size 0x120
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API UA2FeatureFlagSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(Config)
	TArray<FA2FeatureFlag> FeatureFlagDefinitions; // 0x0030
	UPROPERTY(Config)
	TArray<FA2FeatureFlagValue> FeatureFlagValues; // 0x0090

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddFeatureFlag(const FA2FeatureFlag& NewFlag); // thunk 0x1452e2f60
	UFUNCTION(BlueprintCallable, Category="A2")
	void AddFeatureFlagWithValue(const FA2FeatureFlag& NewFlag, const FA2FeatureFlagValue& NewValue); // thunk 0x1452e3080
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetFeatureFlag(FName FlagName, FA2FeatureFlag& OutFlag); // thunk 0x1452e34d0


protected:
	// Non-reflected native layout (reflection.json: 2 reflected props, FeatureFlagDefinitions +0x30 and FeatureFlagValues +0x90, size 0x120).
	// The ctor 0x1452e1b30 (inlined implicit ctor) inits both maps, writes byte +0xF0 = 0 and builds +0x108 as FString(ANSI "" 0x14733bb60);
	// +0xF8 / +0x100 / +0x118 are not written. Offsets asserted in UA2FeatureFlagSubsystem.cpp (BindToWorld).
	TMap<FName, FA2FeatureFlag> FeatureFlagsByName; // shipping +0x040 (non-reflected)
	TMap<FName, FA2FeatureFlagValue> FeatureFlagValuesByName; // shipping +0x0A0 (non-reflected)
	bool bBoundToWorld = false;                     // shipping +0x0F0 (BindToWorld sets 1; no reader found; name inferred)
	uint8 Pad0F1[0x07];                             // shipping +0x0F1 (not written by the ctor)
	// shipping +0x0F8: the "config"/"featureFlags" subscription (BindToWorld 0x145379f90 copies the qword/int32 and move-assigns the FString).
	// Its FString default (FString("")) is the +0x108 store of the ctor.
	FNetVarSubscriptionHandle FeatureFlagsSubscription;

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 0x145373730
	// slot 49, 0x140fe1300 (COMDAT-shared body `return *(this + 0x118)`): the bound world.
	virtual UWorld* GetWorld() const override;

	// 0x145379f90 (name inferred). Callers: AAxGameState::HandleBeginPlay 0x1453eb700 and AAxGameState::Tick.
	// Stores the world, subscribes to the "config"/"featureFlags" net var and re-applies every flag (0x145374750).
	void BindToWorld(class UWorld* InWorld);

protected:
	class UWorld* BoundWorld; // shipping +0x118 (raw pointer store, written by BindToWorld; not written by the ctor)

	// 0x145374750 (name inferred): the subscription callback. For every definition (by-value copy), ApplyFeatureFlagValue(FeatureFlagsByName[Name]).
	void OnFeatureFlagsNetVarChanged();
	// 0x145372990 (name inferred): applies the FeatureFlagValuesByName entry, or logs a warning (A2FeatureFlagSubsystem.cpp:108).
	void ApplyFeatureFlagDefaultValue(FA2FeatureFlag& Flag);
	// 0x145372700 (name inferred): command-line override "<Name>=" (FParse by type).
	void ApplyFeatureFlagCommandLineValue(FA2FeatureFlag& Flag);

	void ApplyFeatureFlagValue(FA2FeatureFlag& Flag); // shipping 0x145372580
};
