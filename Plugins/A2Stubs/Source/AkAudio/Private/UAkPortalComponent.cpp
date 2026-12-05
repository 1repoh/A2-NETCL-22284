#include "UAkPortalComponent.h"

// native thunk 0x145240600
void UAkPortalComponent::DisablePortal()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145240640
void UAkPortalComponent::EnablePortal()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145240930
AkAcousticPortalState UAkPortalComponent::GetCurrentState() const
{
	// TODO: reconstruct from IDA
	return AkAcousticPortalState();
}

// native thunk 0x145240990
float UAkPortalComponent::GetPortalOcclusion() const
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x1452409c0
UPrimitiveComponent* UAkPortalComponent::GetPrimitiveParent() const
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x145240ae0
bool UAkPortalComponent::PortalPlacementValid() const
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145241af0
void UAkPortalComponent::SetDynamic(bool bInDynamic)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145241fc0
void UAkPortalComponent::SetPortalOcclusion(float InPortalOcclusion)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkPortalComponent::Serialize(FArchive& Ar)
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
