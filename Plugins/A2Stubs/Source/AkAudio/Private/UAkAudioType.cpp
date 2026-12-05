#include "UAkAudioType.h"

// native thunk 0x1434c6760
int32 UAkAudioType::GetWwiseShortID() const
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x143404ca0
void UAkAudioType::LoadData()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1432dab40
void UAkAudioType::UnloadData(bool bAsync)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkAudioType::Serialize(FArchive& Ar)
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
