#include "UPostEventAtLocationAsync.h"

// native thunk 0x1452689e0
void UPostEventAtLocationAsync::PollPostEventFuture()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145268bf0
UPostEventAtLocationAsync* UPostEventAtLocationAsync::PostEventAtLocationAsync(const UObject* WorldContextObject, UAkAudioEvent* AkEvent, const FVector& Location, const FRotator& Orientation)
{
	// TODO: reconstruct from IDA
	return nullptr;
}


#include "UObject/LinkerLoad.h"
void UPostEventAtLocationAsync::Serialize(FArchive& Ar)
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
