#include "UAkAudioInputComponent.h"

// native thunk 0x145240d10
int32 UAkAudioInputComponent::PostAssociatedAudioInputEvent()
{
	// TODO: reconstruct from IDA
	return int32();
}


#include "UObject/LinkerLoad.h"
void UAkAudioInputComponent::Serialize(FArchive& Ar)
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
