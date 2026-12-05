#include "UWwiseEventInfoLibrary.h"

// native thunk 0x14523ac60
void UWwiseEventInfoLibrary::BreakStruct(const FWwiseEventInfo& Ref, FGuid& OutWwiseGuid, int32& OutWwiseShortId, FString& OutWwiseName, EWwiseEventSwitchContainerLoading& OutSwitchContainerLoading, EWwiseEventDestroyOptions& OutDestroyOptions, int32& OutHardCodedSoundBankShortId)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14523b4f0
EWwiseEventDestroyOptions UWwiseEventInfoLibrary::GetDestroyOptions(const FWwiseEventInfo& Ref)
{
	// TODO: reconstruct from IDA
	return EWwiseEventDestroyOptions();
}

// native thunk 0x14523b630
int32 UWwiseEventInfoLibrary::GetHardCodedSoundBankShortId(const FWwiseEventInfo& Ref)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x14523b770
EWwiseEventSwitchContainerLoading UWwiseEventInfoLibrary::GetSwitchContainerLoading(const FWwiseEventInfo& Ref)
{
	// TODO: reconstruct from IDA
	return EWwiseEventSwitchContainerLoading();
}

// native thunk 0x14523b810
FGuid UWwiseEventInfoLibrary::GetWwiseGuid(const FWwiseEventInfo& Ref)
{
	// TODO: reconstruct from IDA
	return FGuid();
}

// native thunk 0x14523b950
FString UWwiseEventInfoLibrary::GetWwiseName(const FWwiseEventInfo& Ref)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14523bc50
int32 UWwiseEventInfoLibrary::GetWwiseShortId(const FWwiseEventInfo& Ref)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x14523be30
FWwiseEventInfo UWwiseEventInfoLibrary::MakeStruct(const FGuid& WwiseGuid, int32 WwiseShortId, const FString& WwiseName, EWwiseEventSwitchContainerLoading SwitchContainerLoading, EWwiseEventDestroyOptions DestroyOptions, int32 HardCodedSoundBankShortId)
{
	// TODO: reconstruct from IDA
	return FWwiseEventInfo();
}

// native thunk 0x14523c4c0
FWwiseEventInfo UWwiseEventInfoLibrary::SetDestroyOptions(const FWwiseEventInfo& Ref, const EWwiseEventDestroyOptions& DestroyOptions)
{
	// TODO: reconstruct from IDA
	return FWwiseEventInfo();
}

// native thunk 0x14523c710
FWwiseEventInfo UWwiseEventInfoLibrary::SetHardCodedSoundBankShortId(const FWwiseEventInfo& Ref, int32 HardCodedSoundBankShortId)
{
	// TODO: reconstruct from IDA
	return FWwiseEventInfo();
}

// native thunk 0x14523c940
FWwiseEventInfo UWwiseEventInfoLibrary::SetSwitchContainerLoading(const FWwiseEventInfo& Ref, const EWwiseEventSwitchContainerLoading& SwitchContainerLoading)
{
	// TODO: reconstruct from IDA
	return FWwiseEventInfo();
}

// native thunk 0x14523ca70
FWwiseEventInfo UWwiseEventInfoLibrary::SetWwiseGuid(const FWwiseEventInfo& Ref, const FGuid& WwiseGuid)
{
	// TODO: reconstruct from IDA
	return FWwiseEventInfo();
}

// native thunk 0x14523ccd0
FWwiseEventInfo UWwiseEventInfoLibrary::SetWwiseName(const FWwiseEventInfo& Ref, const FString& WwiseName)
{
	// TODO: reconstruct from IDA
	return FWwiseEventInfo();
}

// native thunk 0x14523d0c0
FWwiseEventInfo UWwiseEventInfoLibrary::SetWwiseShortId(const FWwiseEventInfo& Ref, int32 WwiseShortId)
{
	// TODO: reconstruct from IDA
	return FWwiseEventInfo();
}


#include "UObject/LinkerLoad.h"
void UWwiseEventInfoLibrary::Serialize(FArchive& Ar)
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
