#include "UAkRoomComponent.h"

// native thunk 0x1452507e0
UPrimitiveComponent* UAkRoomComponent::GetPrimitiveParent() const
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x145250990
void UAkRoomComponent::RemoveReverbZone()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145250a40
void UAkRoomComponent::SetAuxSendLevel(float InAuxSendLevel)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145250ac0
void UAkRoomComponent::SetDynamic(bool bInDynamic)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145250b50
void UAkRoomComponent::SetEnable(bool bInEnable)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145250be0
void UAkRoomComponent::SetEnableReverbZone(bool bInEnableReverbZone)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145250c70
void UAkRoomComponent::SetGeometryComponent(UAkAcousticTextureSetComponent* textureSetComponent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145250d00
void UAkRoomComponent::SetReverbZone(const UAkRoomComponent* InParentRoom, float InTransitionRegionWidth)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145250e70
void UAkRoomComponent::SetTransmissionLoss(float InTransmissionLoss)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145250ef0
void UAkRoomComponent::UpdateParentRoomActor(AActor* InParentRoomActor)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145250f80
void UAkRoomComponent::UpdateTransitionRegionWidth(float InTransitionRegionWidth)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkRoomComponent::Serialize(FArchive& Ar)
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
