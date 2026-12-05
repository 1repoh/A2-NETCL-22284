#include "UAkWaapiCalls.h"

// native thunk 0x145253790
FAKWaapiJsonObject UAkWaapiCalls::CallWaapi(const FAkWaapiUri& WaapiUri, const FAKWaapiJsonObject& WaapiArgs, const FAKWaapiJsonObject& WaapiOptions)
{
	// TODO: reconstruct from IDA
	return FAKWaapiJsonObject();
}

// native thunk 0x145253bf0
FString UAkWaapiCalls::Conv_FAkWaapiSubscriptionIdToString(const FAkWaapiSubscriptionId& INAkWaapiSubscriptionId)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x145253cd0
FText UAkWaapiCalls::Conv_FAkWaapiSubscriptionIdToText(const FAkWaapiSubscriptionId& INAkWaapiSubscriptionId)
{
	// TODO: reconstruct from IDA
	return FText();
}

// native thunk 0x1452547e0
int32 UAkWaapiCalls::GetSubscriptionID(const FAkWaapiSubscriptionId& Subscription)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x1452548b0
bool UAkWaapiCalls::RegisterWaapiConnectionLostCallback(const FOnWaapiConnectionLost& Callback)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145254960
bool UAkWaapiCalls::RegisterWaapiProjectLoadedCallback(const FOnWaapiProjectLoaded& Callback)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145255b20
void UAkWaapiCalls::SetSubscriptionID(const FAkWaapiSubscriptionId& Subscription, int32 id)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145255c80
FAKWaapiJsonObject UAkWaapiCalls::SubscribeToWaapi(const FAkWaapiUri& WaapiUri, const FAKWaapiJsonObject& WaapiOptions, const FOnEventCallback& CallBack, FAkWaapiSubscriptionId& SubscriptionId, bool& SubscriptionDone)
{
	// TODO: reconstruct from IDA
	return FAKWaapiJsonObject();
}

// native thunk 0x145255f30
FAKWaapiJsonObject UAkWaapiCalls::Unsubscribe(const FAkWaapiSubscriptionId& SubscriptionId, bool& UnsubscriptionDone)
{
	// TODO: reconstruct from IDA
	return FAKWaapiJsonObject();
}


#include "UObject/LinkerLoad.h"
void UAkWaapiCalls::Serialize(FArchive& Ar)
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
