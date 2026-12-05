#include "UAkGameObject.h"

// native thunk 0x1452451b0
void UAkGameObject::GetRTPCValue(UAkRtpc* RTPCValue, ERTPCValueType InputValueType, float& Value, ERTPCValueType& OutputValueType, const FString& RTPC, int32 PlayingID) const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145245880
int32 UAkGameObject::PostAkEvent(UAkAudioEvent* AkEvent, int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x1452459c0
void UAkGameObject::PostAkEventAsync(const UObject* WorldContextObject, UAkAudioEvent* AkEvent, int32& PlayingID, int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback, const FLatentActionInfo& LatentInfo)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145245da0
int32 UAkGameObject::PostAssociatedAkEvent(int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145245eb0
void UAkGameObject::PostAssociatedAkEventAsync(const UObject* WorldContextObject, int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback, const FLatentActionInfo& LatentInfo, int32& PlayingID)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247d40
void UAkGameObject::SetRTPCValue(UAkRtpc* RTPCValue, float Value, int32 InterpolationTimeMs, const FString& RTPC) const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x143732a40
void UAkGameObject::Stop()
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkGameObject::Serialize(FArchive& Ar)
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
