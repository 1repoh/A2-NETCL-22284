// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UBasicBoostComponent.generated.h"

class USceneComponent;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UBasicBoostComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UBasicBoostComponent(); // shipping 0x145498710
	virtual void BeginPlay() override; // slot 118, 0x1454a21e0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1454cde70

	// Non-reflected members (shipping offsets); initial values from the ctor 0x145498710.
	float Energy = 0.f;               // shipping +0xA8 (economy energy)
	float ImpulseCancelTimer = 0.f;   // shipping +0xAC (-1 after an impulse, ImpulseCancelDelay at full charge)
	float ImpulseCharge = 0.f;        // shipping +0xB0 (also the energy value when the economy is off)
	float ImpulseCooldown = 0.f;      // shipping +0xB4
	float RechargeDelayTimer = 0.f;   // shipping +0xB8
	bool bChargingImpulse = false;    // shipping +0xBC
	uint8 Pad_00BD[0x3] = {};
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ImpulseChargeFull = 0.f; // 0x00C0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ImpulseChargeMax = 0.f; // 0x00C4
	bool bBoostEconomyEnabled = false; // shipping +0xC8
	// shipping +0xD0..+0x100: pointers to the non-zone tuning values (set by the ctor from the A2 config block).
	uint8 Pad_00C9[0x7] = {};
	const float* ThrusterCostRatePtr = nullptr; // shipping +0xD0
	const float* ImpulseCooldownPtr = nullptr;  // shipping +0xD8
	const float* ImpulseCostPtr = nullptr;      // shipping +0xE0
	const float* ForceScalarPtr = nullptr;      // shipping +0xE8
	const float* RechargeRatePtr = nullptr;     // shipping +0xF0
	const float* RechargeDelayPtr = nullptr;    // shipping +0xF8
	const float* SlidingGainRatePtr = nullptr;  // shipping +0x100
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ImpulseCancelDelay = 0.f; // 0x0108
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ImpulseChargeMaxBonus = 0.f; // 0x010C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ImpulseChargeMin = 0.f; // 0x0110
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ImpulseChargeMinPowerFactor = 0.f; // 0x0114
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ImpulseChargeRate = 0.f; // 0x0118
	uint8 Pad_011C[0x4] = {};
	FCriticalSection ThrusterDisablingComponentsLock; // shipping +0x120
	UPROPERTY(Transient)
	TSet<TObjectPtr<USceneComponent>> ThrusterDisablingComponents; // 0x0148
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TMap<EA2PlayerZoneType, FBoostEconomyConfig> ZoneBoostEconomyConfigs; // 0x0198
	UPROPERTY(Transient)
	TOptional<FBoostEconomyConfig> ActiveZoneBoostEconomyConfig; // 0x01E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bForceZoneBoostEconomy = false; // 0x0298
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bUseZoneBoostEconomy = false; // 0x0299

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddEnergy(const float Amount, const bool bOvercharge); // thunk 0x14530e760
	UFUNCTION(BlueprintCallable, Category="A2")
	void AddThrusterDisablingComponent(USceneComponent* Component); // thunk 0x14530e8d0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ApplyChargedImpulse(FVector& Result, const FVector& Direction, const float Factor); // thunk 0x14530e960
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ApplyForce(FVector& Result, const FVector& Direction, const float Factor, const float DeltaTime); // thunk 0x14530eaa0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ApplyImpulse(FVector& Result, const FVector& Direction, float Factor); // thunk 0x14530ec40
	UFUNCTION(BlueprintPure, Category="A2")
	bool CanThrust() const; // thunk 0x14530ee20
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ChargeImpulse(const float DeltaTime); // thunk 0x14530ee50
	UFUNCTION(BlueprintPure, Category="A2")
	float GetCurrentEnergy() const; // thunk 0x14530f130
	UFUNCTION(BlueprintPure, Category="A2")
	float GetEnergyToForceScalar() const; // thunk 0x14530f160
	UFUNCTION(BlueprintPure, Category="A2")
	float GetImpulseCost() const; // thunk 0x14530f1d0
	UFUNCTION(BlueprintPure, Category="A2")
	float GetRechargeDelay() const; // thunk 0x14530f230
	UFUNCTION(BlueprintPure, Category="A2")
	float GetRechargeLimit() const; // thunk 0x14530f260
	UFUNCTION(BlueprintPure, Category="A2")
	float GetRechargeRate() const; // thunk 0x14530f290
	UFUNCTION(BlueprintPure, Category="A2")
	float GetSlidingGainRate() const; // thunk 0x14530f2c0
	UFUNCTION(BlueprintPure, Category="A2")
	float GetThrusterCostRate() const; // thunk 0x14530f320
	UFUNCTION()
	void HandleBoostZoneChanged(const EA2PlayerZoneType NewZone); // thunk 0x14530f3f0
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsBoostEconomyEnabled() const; // thunk 0x14530f470
	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveThrusterDisablingComponent(const USceneComponent* Component); // thunk 0x14530f890
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetBoostEconomyEnabled(const bool bEnable); // thunk 0x14530f9f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnergy(const float Amount, const bool bOvercharge); // thunk 0x14530fb70
	UFUNCTION()
	void SetUseZoneBasedEconomy(bool bEnabled); // thunk 0x14530fe00
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartChargingImpulse(); // thunk 0x143cff7c0

	uint8 Pad_029A[0x6] = {};

private:
	// Inlined predicate repeated in every getter: the active per-zone config overrides the defaults.
	bool IsZoneEconomyActive() const;
};
