#include "UAkSurfaceReflectorSetComponent.h"

// native thunk 0x14524c770
void UAkSurfaceReflectorSetComponent::RemoveSurfaceReflectorSet()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145254a10
void UAkSurfaceReflectorSetComponent::SendSurfaceReflectorSet()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145256070
void UAkSurfaceReflectorSetComponent::UpdateAcousticProperties(const TArray<FAkSurfacePoly>& in_AcousticPolys)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145256160
void UAkSurfaceReflectorSetComponent::UpdateSurfaceReflectorSet()
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkSurfaceReflectorSetComponent::Serialize(FArchive& Ar)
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
