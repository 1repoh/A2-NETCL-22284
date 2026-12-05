#include "AAkAcousticPortal.h"

// native thunk 0x1452405e0
void AAkAcousticPortal::DisablePortal()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145240620
void AAkAcousticPortal::EnablePortal()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145240900
AkAcousticPortalState AAkAcousticPortal::GetCurrentState() const
{
	// TODO: reconstruct from IDA
	return AkAcousticPortalState();
}


#include "UObject/LinkerLoad.h"
void AAkAcousticPortal::Serialize(FArchive& Ar)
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
