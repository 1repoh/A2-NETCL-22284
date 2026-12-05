#include "UAkLateReverbComponent.h"

// native thunk 0x145250590
void UAkLateReverbComponent::AssociateAkTextureSetComponent(UAkAcousticTextureSetComponent* textureSetComponent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452509b0
void UAkLateReverbComponent::SetAutoAssignAuxBus(bool bInEnable)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkLateReverbComponent::Serialize(FArchive& Ar)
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
