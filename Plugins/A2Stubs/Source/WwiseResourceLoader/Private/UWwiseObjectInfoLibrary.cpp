#include "UWwiseObjectInfoLibrary.h"

// native thunk 0x14523b1f0
void UWwiseObjectInfoLibrary::BreakStruct(const FWwiseObjectInfo& Ref, FGuid& OutWwiseGuid, int32& OutWwiseShortId, FString& OutWwiseName, int32& OutHardCodedSoundBankShortId)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14523b6d0
int32 UWwiseObjectInfoLibrary::GetHardCodedSoundBankShortId(const FWwiseObjectInfo& Ref)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x14523b8b0
FGuid UWwiseObjectInfoLibrary::GetWwiseGuid(const FWwiseObjectInfo& Ref)
{
	// TODO: reconstruct from IDA
	return FGuid();
}

// native thunk 0x14523bb50
FString UWwiseObjectInfoLibrary::GetWwiseName(const FWwiseObjectInfo& Ref)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14523bd90
int32 UWwiseObjectInfoLibrary::GetWwiseShortId(const FWwiseObjectInfo& Ref)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x14523c1f0
FWwiseObjectInfo UWwiseObjectInfoLibrary::MakeStruct(const FGuid& WwiseGuid, int32 WwiseShortId, const FString& WwiseName, int32 HardCodedSoundBankShortId)
{
	// TODO: reconstruct from IDA
	return FWwiseObjectInfo();
}

// native thunk 0x14523c830
FWwiseObjectInfo UWwiseObjectInfoLibrary::SetHardCodedSoundBankShortId(const FWwiseObjectInfo& Ref, int32 HardCodedSoundBankShortId)
{
	// TODO: reconstruct from IDA
	return FWwiseObjectInfo();
}

// native thunk 0x14523cbb0
FWwiseObjectInfo UWwiseObjectInfoLibrary::SetWwiseGuid(const FWwiseObjectInfo& Ref, const FGuid& WwiseGuid)
{
	// TODO: reconstruct from IDA
	return FWwiseObjectInfo();
}

// native thunk 0x14523cf80
FWwiseObjectInfo UWwiseObjectInfoLibrary::SetWwiseName(const FWwiseObjectInfo& Ref, const FString& WwiseName)
{
	// TODO: reconstruct from IDA
	return FWwiseObjectInfo();
}

// native thunk 0x14523d300
FWwiseObjectInfo UWwiseObjectInfoLibrary::SetWwiseShortId(const FWwiseObjectInfo& Ref, int32 WwiseShortId)
{
	// TODO: reconstruct from IDA
	return FWwiseObjectInfo();
}


#include "UObject/LinkerLoad.h"
void UWwiseObjectInfoLibrary::Serialize(FArchive& Ar)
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
