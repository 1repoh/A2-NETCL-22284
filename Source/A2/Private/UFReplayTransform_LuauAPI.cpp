// @reconstructed
// NOTE: done: ToJson (thunk 0x14531fb00, impl 0x14548b690). The shipping impl calls FJsonObjectConverter::UStructToJsonObjectString(
// NOTE: FReplayTransform::StaticStruct(), &Value, Out, 0, 0, 0, nullptr, true) (sub_141FAC1B0).
// NOTE: Log category LogA2ReplaySystem (global 0x149c5cd78), source Replays/ReplayFormat/FReplayTransform.cpp:48.
#include "UFReplayTransform_LuauAPI.h"
#include "JsonObjectConverter.h"
#include "A2ReplaySystemLog.h"


// native thunk 0x14531fb00
FString UFReplayTransform_LuauAPI::ToJson(FReplayTransform& Transform)
{
	FString JsonString;
	const bool bOk = FJsonObjectConverter::UStructToJsonObjectString(FReplayTransform::StaticStruct(), &Transform, JsonString, 0, 0, 0, nullptr, true);
	if (bOk)
	{
		return JsonString;
	}

	UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to serialize replay transform to JSON"));
	return FString(TEXT(""));
}
