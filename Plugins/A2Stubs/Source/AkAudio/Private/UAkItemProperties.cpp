#include "UAkItemProperties.h"

// native thunk 0x145250810
FString UAkItemProperties::GetSearchText() const
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x145250910
FString UAkItemProperties::GetSelectedProperty() const
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x145250dd0
void UAkItemProperties::SetSearchText(const FString& newText)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkItemProperties::Serialize(FArchive& Ar)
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
