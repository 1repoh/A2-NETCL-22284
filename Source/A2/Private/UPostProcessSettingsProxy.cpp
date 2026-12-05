// @reconstructed
// NOTE: complete except Reset's restore call. All accessors go through the non-reflected FPostProcessSettings* at +0x28
// NOTE: (they never touch the reflected float UPROPERTYs at 0x30..0x50, nor the bOverride_ flags).
// NOTE: Reset 0x14547ec00 = GetWorld()->GetSubsystem<USpectatorManager>() (0x145450cc0) -> 0x1454c0dc0, an undeclared USpectatorManager
// NOTE: member that copies 9 values from OriginalPostProcessSettings back into the local player's camera (TODO, owner: USpectatorManager).
#include "UPostProcessSettingsProxy.h"
#include "Engine/Scene.h"
#include "Engine/World.h"
#include "USpectatorManager.h"

// native thunk 0x145334b70 (inlined)
float UPostProcessSettingsProxy::GetAutoExposureBias()
{
	return Settings->AutoExposureBias;
}

// native thunk 0x1453358b0 (inlined)
void UPostProcessSettingsProxy::SetAutoExposureBias(float Value)
{
	Settings->AutoExposureBias = Value;
}

// native thunk 0x145334ba0 (inlined)
float UPostProcessSettingsProxy::GetBloomIntensity()
{
	return Settings->BloomIntensity;
}

// native thunk 0x145335940 (inlined)
void UPostProcessSettingsProxy::SetBloomIntensity(float Value)
{
	Settings->BloomIntensity = Value;
}

// native thunk 0x145334bd0 (inlined)
float UPostProcessSettingsProxy::GetBloomThreshold()
{
	return Settings->BloomThreshold;
}

// native thunk 0x1453359d0 (inlined)
void UPostProcessSettingsProxy::SetBloomThreshold(float Value)
{
	Settings->BloomThreshold = Value;
}

// native thunk 0x145334c00 (inlined)
float UPostProcessSettingsProxy::GetChromaticAberrationIntensity()
{
	return Settings->SceneFringeIntensity;
}

// native thunk 0x145335a60 (inlined)
void UPostProcessSettingsProxy::SetChromaticAberrationIntensity(float Value)
{
	Settings->SceneFringeIntensity = Value;
}

// native thunk 0x145334c30 (inlined)
float UPostProcessSettingsProxy::GetDepthOfFieldFocalDistance()
{
	return Settings->DepthOfFieldFocalDistance;
}

// native thunk 0x145335af0 (inlined)
void UPostProcessSettingsProxy::SetDepthOfFieldFocalDistance(float Value)
{
	Settings->DepthOfFieldFocalDistance = Value;
}

// native thunk 0x145334c60 (inlined)
float UPostProcessSettingsProxy::GetDepthOfFieldFstop()
{
	return Settings->DepthOfFieldFstop;
}

// native thunk 0x145335b80 (inlined)
void UPostProcessSettingsProxy::SetDepthOfFieldFstop(float Value)
{
	Settings->DepthOfFieldFstop = Value;
}

// native thunk 0x145334c90 (inlined)
float UPostProcessSettingsProxy::GetDepthOfFieldSensorWidth()
{
	return Settings->DepthOfFieldSensorWidth;
}

// native thunk 0x145335c10 (inlined)
void UPostProcessSettingsProxy::SetDepthOfFieldSensorWidth(float Value)
{
	Settings->DepthOfFieldSensorWidth = Value;
}

// native thunk 0x145334cc0 (inlined)
float UPostProcessSettingsProxy::GetMotionBlurAmount()
{
	return Settings->MotionBlurAmount;
}

// native thunk 0x145335d30 (inlined)
void UPostProcessSettingsProxy::SetMotionBlurAmount(float Value)
{
	Settings->MotionBlurAmount = Value;
}

// native thunk 0x145334cf0 (inlined)
float UPostProcessSettingsProxy::GetVignetteIntensity()
{
	return Settings->VignetteIntensity;
}

// native thunk 0x145335f90 (inlined)
void UPostProcessSettingsProxy::SetVignetteIntensity(float Value)
{
	Settings->VignetteIntensity = Value;
}

// native thunk 0x1453353b0 -> impl 0x14547ec00
void UPostProcessSettingsProxy::Reset()
{
	if (USpectatorManager* SpectatorManager = GetWorld()->GetSubsystem<USpectatorManager>())
	{
		// TODO(ida 0x1454c0dc0): SpectatorManager->RestoreOriginalPostProcessSettings(): if the local player's camera
		// (0x145510d70) exists, copy Bloom/SceneFringe/DoF/Motion blur/Vignette/AutoExposure values back from OriginalPostProcessSettings.
		(void)SpectatorManager;
	}
}
