// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "UEffectVolume.generated.h"

class AActor;
class FNetVarStore;
class FNetworkedObject;

// shipping size 0x470
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UEffectVolume : public ULuauBehavior
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	void CheckOverlappingComponents(); // thunk 0x14531df30
	UFUNCTION()
	void OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x14531efd0
	UFUNCTION()
	void OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x14531f0a0


	UEffectVolume(); // 0x14538b3a0 (ComponentName "effectVolume")
	virtual void BeginPlay() override;                                    // slot 118, 0x145395500
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x14539ee30
	virtual void LuauSlot193_BindPrefab() override;                        // slot 193, 0x1453a3340
	virtual void LuauSlot195_OnGameDataChanged() override;                 // slot 195, 0x1453aa6e0
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 202, 0x1453a4210
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override; // slot 203, 0x1453a6f90
	virtual void LuauSlot206_DrawImGuiDebug() override; // slot 206, 0x1453b7d40

protected:
	FNetVarStore* EffectStore = nullptr; // shipping +0x450: the effect config layer (priority from serverData, 10 until set)
	bool bEffectApplied = false;  // shipping +0x460 (non-reflected)
	int32 TeamIndexFilter = -1;   // shipping +0x464 (non-reflected; -1 = any team)

	void ApplyEffect();   // shipping 0x145390910
	void RemoveEffect();  // shipping 0x1453ca5a0
};
