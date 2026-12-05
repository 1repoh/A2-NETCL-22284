#include "UAkComponent.h"

// native thunk 0x1452408a0
float UAkComponent::GetAttenuationRadius() const
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x145240960
TEnumAsByte<ECollisionChannel> UAkComponent::GetOcclusionCollisionChannel()
{
	// TODO: reconstruct from IDA
	return TEnumAsByte<ECollisionChannel>();
}

// native thunk 0x145240b10
int32 UAkComponent::PostAkEventAndWaitForEnd(UAkAudioEvent* AkEvent, const FLatentActionInfo& LatentInfo)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145240c30
int32 UAkComponent::PostAssociatedAkEventAndWaitForEnd(const FLatentActionInfo& LatentInfo)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145241780
void UAkComponent::PostTrigger(UAkTrigger* TriggerValue, const FString& Trigger)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452419f0
void UAkComponent::SetAttenuationScalingFactor(float Value)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145241b80
void UAkComponent::SetEarlyReflectionsAuxBus(const FString& AuxBusName)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145241c20
void UAkComponent::SetEarlyReflectionsVolume(float SendVolume)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145241ca0
void UAkComponent::SetEnableSpotReflectors(bool in_enable)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145241d30
void UAkComponent::SetGameObjectRadius(float in_outerRadius, float in_innerRadius)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145241e90
void UAkComponent::SetListeners(const TArray<UAkComponent*>& Listeners)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145241f40
void UAkComponent::SetOutputBusVolume(float BusVolume)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145242040
void UAkComponent::SetStopWhenOwnerDestroyed(bool bStopWhenOwnerDestroyed)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452420d0
void UAkComponent::SetSwitch(UAkSwitchValue* SwitchValue, const FString& SwitchGroup, const FString& SwitchState)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkComponent::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}
