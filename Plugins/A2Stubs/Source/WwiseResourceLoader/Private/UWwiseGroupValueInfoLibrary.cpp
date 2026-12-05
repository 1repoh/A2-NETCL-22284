#include "UWwiseGroupValueInfoLibrary.h"

// native thunk 0x14523af80
void UWwiseGroupValueInfoLibrary::BreakStruct(const FWwiseGroupValueInfo& Ref, FGuid& OutAssetGuid, int32& OutGroupShortId, int32& OutWwiseShortId, FString& OutWwiseName)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14523b450
FGuid UWwiseGroupValueInfoLibrary::GetAssetGuid(const FWwiseGroupValueInfo& Ref)
{
	// TODO: reconstruct from IDA
	return FGuid();
}

// native thunk 0x14523b590
int32 UWwiseGroupValueInfoLibrary::GetGroupShortId(const FWwiseGroupValueInfo& Ref)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x14523ba50
FString UWwiseGroupValueInfoLibrary::GetWwiseName(const FWwiseGroupValueInfo& Ref)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14523bcf0
int32 UWwiseGroupValueInfoLibrary::GetWwiseShortId(const FWwiseGroupValueInfo& Ref)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x14523c060
FWwiseGroupValueInfo UWwiseGroupValueInfoLibrary::MakeStruct(const FGuid& AssetGuid, int32 GroupShortId, int32 WwiseShortId, const FString& WwiseName)
{
	// TODO: reconstruct from IDA
	return FWwiseGroupValueInfo();
}

// native thunk 0x14523c390
FWwiseGroupValueInfo UWwiseGroupValueInfoLibrary::SetAssetGuid(const FWwiseGroupValueInfo& Ref, const FGuid& AssetGuid)
{
	// TODO: reconstruct from IDA
	return FWwiseGroupValueInfo();
}

// native thunk 0x14523c5f0
FWwiseGroupValueInfo UWwiseGroupValueInfoLibrary::SetGroupShortId(const FWwiseGroupValueInfo& Ref, int32 GroupShortId)
{
	// TODO: reconstruct from IDA
	return FWwiseGroupValueInfo();
}

// native thunk 0x14523ce30
FWwiseGroupValueInfo UWwiseGroupValueInfoLibrary::SetWwiseName(const FWwiseGroupValueInfo& Ref, const FString& WwiseName)
{
	// TODO: reconstruct from IDA
	return FWwiseGroupValueInfo();
}

// native thunk 0x14523d1e0
FWwiseGroupValueInfo UWwiseGroupValueInfoLibrary::SetWwiseShortId(const FWwiseGroupValueInfo& Ref, int32 WwiseShortId)
{
	// TODO: reconstruct from IDA
	return FWwiseGroupValueInfo();
}


#include "UObject/LinkerLoad.h"
void UWwiseGroupValueInfoLibrary::Serialize(FArchive& Ar)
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
