#include "UAkWwiseTree.h"

// native thunk 0x145268820
FString UAkWwiseTree::GetSearchText() const
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x1452688a0
FAkWwiseObjectDetails UAkWwiseTree::GetSelectedItem() const
{
	// TODO: reconstruct from IDA
	return FAkWwiseObjectDetails();
}

// native thunk 0x145268d90
void UAkWwiseTree::SetSearchText(const FString& newText)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkWwiseTree::Serialize(FArchive& Ar)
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
