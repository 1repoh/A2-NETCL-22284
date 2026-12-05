#include "UWwiseExternalSourceStatics.h"

// native thunk 0x145212180
void UWwiseExternalSourceStatics::SetExternalSourceMediaById(const FString& ExternalSourceName, const int32 MediaId)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452122b0
void UWwiseExternalSourceStatics::SetExternalSourceMediaByName(const FString& ExternalSourceName, const FString& MediaName)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145212420
void UWwiseExternalSourceStatics::SetExternalSourceMediaWithIds(const FAkUniqueID& ExternalSourceCookie, const int32 MediaId)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UWwiseExternalSourceStatics::Serialize(FArchive& Ar)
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
