// @reconstructed
// NOTE: Done: all 24 UFUNCTIONs. No ctor/virtuals dump for this class (initial values of the non-reflected members and the
// NOTE: +0xD0..+0x100 tuning pointers are unknown: TODO(ida) find where they are assigned).
// NOTE: Findings: 0x1454acbc0 = GetCurrentEnergy body (11 callers); 0x143866db0 = FRuntimeFloatCurve::GetRichCurveConst;
// NOTE: 0x143863710 = FRichCurve::Eval.
#include "UBasicBoostComponent.h"
#include "Components/SceneComponent.h"
#include "Misc/ScopeLock.h"

bool UBasicBoostComponent::IsZoneEconomyActive() const
{
	return bUseZoneBoostEconomy && ActiveZoneBoostEconomyConfig.IsSet() && ActiveZoneBoostEconomyConfig->bEnabled
		&& (bBoostEconomyEnabled || bForceZoneBoostEconomy);
}

// native thunk 0x14530e760
// impl 0x14549d240
void UBasicBoostComponent::AddEnergy(const float Amount, const bool bOvercharge)
{
	if (bBoostEconomyEnabled || bForceZoneBoostEconomy)
	{
		float NewEnergy = Amount + Energy;
		if (!bOvercharge && NewEnergy > 1.0f)
		{
			NewEnergy = 1.0f;
		}
		Energy = NewEnergy;
	}
	else
	{
		const float NewCharge = Amount + ImpulseCharge;
		ImpulseCharge = (bOvercharge || NewCharge <= 1.0f) ? NewCharge : 1.0f;
	}
}

// native thunk 0x14530e8d0
// impl 0x14549de00
void UBasicBoostComponent::AddThrusterDisablingComponent(USceneComponent* Component)
{
	FScopeLock Lock(&ThrusterDisablingComponentsLock);
	ThrusterDisablingComponents.Add(Component);
}

// native thunk 0x14530e960
// impl 0x14549e3a0
bool UBasicBoostComponent::ApplyChargedImpulse(FVector& Result, const FVector& Direction, const float Factor)
{
	if (!bChargingImpulse)
	{
		return false;
	}
	bool bApplied = false;
	const float Charge = ImpulseCharge;
	if (Charge >= ImpulseChargeMin)
	{
		bApplied = true;
		float Power;
		if (Charge < ImpulseChargeFull)
		{
			Power = (Charge / ImpulseChargeFull) * (1.0f - ImpulseChargeMinPowerFactor) + ImpulseChargeMinPowerFactor;
		}
		else
		{
			Power = 1.0f;
			if (Charge >= ImpulseChargeMax)
			{
				Power = ImpulseChargeMaxBonus + 1.0f;
			}
		}
		Result += Direction * (double)Factor * (double)(*ForceScalarPtr * Power);
	}
	ImpulseCharge = 0.f;
	ImpulseCancelTimer = -1.f;
	bChargingImpulse = false;
	return bApplied;
}

// native thunk 0x14530eaa0
// impl 0x14549e520
bool UBasicBoostComponent::ApplyForce(FVector& Result, const FVector& Direction, const float Factor, const float DeltaTime)
{
	if (bBoostEconomyEnabled || bForceZoneBoostEconomy)
	{
		RechargeDelayTimer = *RechargeDelayPtr;
		const bool bZoneActive = IsZoneEconomyActive();
		const float Cost = DeltaTime * (bZoneActive ? ActiveZoneBoostEconomyConfig->ThrusterCostRate : *ThrusterCostRatePtr);
		const bool bAllowThrustWhenEmpty = bZoneActive && ActiveZoneBoostEconomyConfig->bAllowThrustWhenEmpty;
		if (Energy < Cost && !bAllowThrustWhenEmpty)
		{
			Energy = 0.f;
			return false;
		}
		Energy = FMath::Max(Energy - Cost, 0.f);
	}
	const float ForceScale = GetEnergyToForceScalar() * *ForceScalarPtr * DeltaTime;
	Result += (Direction * (double)Factor) * (double)ForceScale;
	return true;
}

// native thunk 0x14530ec40
// impl 0x14549fea0
bool UBasicBoostComponent::ApplyImpulse(FVector& Result, const FVector& Direction, float Factor)
{
	if (ImpulseCooldown > 0.f)
	{
		return false;
	}
	if (bBoostEconomyEnabled || bForceZoneBoostEconomy)
	{
		const float Cost = IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->ImpulseCost : *ImpulseCostPtr;
		if (Energy < Cost)
		{
			return false;
		}
		Energy -= Cost;
		RechargeDelayTimer = *RechargeDelayPtr;
	}
	Result += Direction * (double)Factor * (double)*ForceScalarPtr;
	ImpulseCooldown = *ImpulseCooldownPtr;
	return true;
}

// native thunk 0x14530ee20
// impl 0x1454a29b0
bool UBasicBoostComponent::CanThrust() const
{
	if (GetCurrentEnergy() > 0.f)
	{
		return true;
	}
	if (IsZoneEconomyActive())
	{
		return ActiveZoneBoostEconomyConfig->bAllowThrustWhenEmpty;
	}
	return false;
}

// native thunk 0x14530ee50
// impl 0x1454a2a20
bool UBasicBoostComponent::ChargeImpulse(const float DeltaTime)
{
	if (!bChargingImpulse)
	{
		return false;
	}
	float Charge = ImpulseCharge;
	const float ChargeMax = ImpulseChargeMax;
	if (Charge < ChargeMax)
	{
		Charge += DeltaTime * ImpulseChargeRate;
		ImpulseCharge = Charge;
		if (Charge >= ChargeMax)
		{
			Charge = ChargeMax;
			ImpulseCancelTimer = ImpulseCancelDelay;
			ImpulseCharge = ChargeMax;
		}
	}
	if (Charge < 0.f)
	{
		ImpulseCharge = 0.f;
	}
	return true;
}

// native thunk 0x14530f130
// impl 0x1454acbc0
float UBasicBoostComponent::GetCurrentEnergy() const
{
	return (bBoostEconomyEnabled || bForceZoneBoostEconomy) ? Energy : ImpulseCharge;
}

// native thunk 0x14530f160
// impl 0x1454ad4a0
float UBasicBoostComponent::GetEnergyToForceScalar() const
{
	if (IsZoneEconomyActive())
	{
		return ActiveZoneBoostEconomyConfig->EnergyForceCurve.GetRichCurveConst()->Eval(Energy, 0.f);
	}
	return 1.0f;
}

// native thunk 0x14530f1d0
// impl 0x1454ae700
float UBasicBoostComponent::GetImpulseCost() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->ImpulseCost : *ImpulseCostPtr;
}

// native thunk 0x14530f230
// impl 0x1454afc10
float UBasicBoostComponent::GetRechargeDelay() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->RechargeDelay : *RechargeDelayPtr;
}

// native thunk 0x14530f260
// impl 0x1454afc60
float UBasicBoostComponent::GetRechargeLimit() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->RechargeLimit : 1.0f;
}

// native thunk 0x14530f290
// impl 0x1454afca0
float UBasicBoostComponent::GetRechargeRate() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->RechargeRate : *RechargeRatePtr;
}

// native thunk 0x14530f2c0
// impl 0x1454b0230
float UBasicBoostComponent::GetSlidingGainRate() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->SlidingGainRate : *SlidingGainRatePtr;
}

// native thunk 0x14530f320
// impl 0x1454b0490
float UBasicBoostComponent::GetThrusterCostRate() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->ThrusterCostRate : *ThrusterCostRatePtr;
}

// native thunk 0x14530f3f0
// impl 0x1454b0b10
void UBasicBoostComponent::HandleBoostZoneChanged(const EA2PlayerZoneType NewZone)
{
	if (!bUseZoneBoostEconomy)
	{
		return;
	}
	if (const FBoostEconomyConfig* ZoneConfig = ZoneBoostEconomyConfigs.Find(NewZone))
	{
		if (!ActiveZoneBoostEconomyConfig.IsSet() || &ActiveZoneBoostEconomyConfig.GetValue() != ZoneConfig)
		{
			ActiveZoneBoostEconomyConfig.Reset();
			ActiveZoneBoostEconomyConfig.Emplace(*ZoneConfig);
		}
	}
	else
	{
		ActiveZoneBoostEconomyConfig.Reset();
	}
}

// native thunk 0x14530f470
bool UBasicBoostComponent::IsBoostEconomyEnabled() const
{
	return bBoostEconomyEnabled || bForceZoneBoostEconomy;
}

// native thunk 0x14530f890
// impl 0x1454c04a0
void UBasicBoostComponent::RemoveThrusterDisablingComponent(const USceneComponent* Component)
{
	FScopeLock Lock(&ThrusterDisablingComponentsLock);
	ThrusterDisablingComponents.Remove(const_cast<USceneComponent*>(Component));
}

// native thunk 0x14530f9f0
void UBasicBoostComponent::SetBoostEconomyEnabled(const bool bEnable)
{
	bBoostEconomyEnabled = bEnable;
}

// native thunk 0x14530fb70
// impl 0x1454c48d0
void UBasicBoostComponent::SetEnergy(const float Amount, const bool bOvercharge)
{
	if (bBoostEconomyEnabled || bForceZoneBoostEconomy)
	{
		Energy = (!bOvercharge && Amount > 1.0f) ? 1.0f : Amount;
	}
	else
	{
		ImpulseCharge = (bOvercharge || Amount <= 1.0f) ? Amount : 1.0f;
	}
}

// native thunk 0x14530fe00
// impl 0x1454c9340
void UBasicBoostComponent::SetUseZoneBasedEconomy(bool bEnabled)
{
	bUseZoneBoostEconomy = bEnabled;
}

// native thunk 0x143cff7c0
void UBasicBoostComponent::StartChargingImpulse()
{
	bChargingImpulse = true;
}
