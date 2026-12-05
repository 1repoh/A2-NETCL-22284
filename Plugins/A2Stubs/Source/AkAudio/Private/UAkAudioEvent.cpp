#include "UAkAudioEvent.h"

// native thunk 0x145240660
int32 UAkAudioEvent::ExecuteAction(const AkActionOnEventType ActionType, const AActor* Actor, const int32 PlayingID, const int32 TransitionDuration, const EAkCurveInterpolation FadeCurve)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145240d40
int32 UAkAudioEvent::PostAtLocation(const FVector& Location, const FRotator& Orientation, const FOnAkPostEventCallback& Callback, const int32 CallbackMask, const UObject* WorldContextObject)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145240f30
int32 UAkAudioEvent::PostOnActor(const AActor* Actor, const FOnAkPostEventCallback& Delegate, const int32 CallbackMask, const bool bStopWhenAttachedObjectDestroyed)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x1452410d0
int32 UAkAudioEvent::PostOnActorAndWait(const AActor* Actor, const bool bStopWhenAttachedObjectDestroyed, const FLatentActionInfo& LatentActionInfo)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145241220
int32 UAkAudioEvent::PostOnComponent(UAkComponent* Component, const FOnAkPostEventCallback& Delegate, const int32 CallbackMask, const bool bStopWhenAttachedObjectDestroyed)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x1452413c0
int32 UAkAudioEvent::PostOnComponentAndWait(UAkComponent* Component, const bool bStopWhenAttachedObjectDestroyed, const FLatentActionInfo& LatentActionInfo)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145241510
int32 UAkAudioEvent::PostOnGameObject(UAkGameObject* GameObject, const FOnAkPostEventCallback& Delegate, const int32 CallbackMask)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145241660
int32 UAkAudioEvent::PostOnGameObjectAndWait(UAkGameObject* GameObject, const FLatentActionInfo& LatentActionInfo)
{
	// TODO: reconstruct from IDA
	return int32();
}


#include "UObject/LinkerLoad.h"
void UAkAudioEvent::Serialize(FArchive& Ar)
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
