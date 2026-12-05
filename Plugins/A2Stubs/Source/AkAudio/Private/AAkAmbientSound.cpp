#include "AAkAmbientSound.h"

// native thunk 0x145242280
void AAkAmbientSound::StartAmbientSound()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452422a0
void AAkAmbientSound::StopAmbientSound()
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void AAkAmbientSound::Serialize(FArchive& Ar)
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
