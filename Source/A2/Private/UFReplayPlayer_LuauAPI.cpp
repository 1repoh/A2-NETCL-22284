// @reconstructed
// NOTE: Complete: ToJson (thunk 0x14531f8d0, impl 0x14548b4f0 = FReplayPlayer's own ToJson, original source
// NOTE:   Replays/ReplayFormat/FReplayPlayer.cpp:422): FJsonObjectConverter::UStructToJsonObjectString(FReplayPlayer::StaticStruct(),
// NOTE:   &Player, Out, 0, 0, 0, nullptr, true) (0x141fac1b0); logs on LogA2ReplaySystem (0x149c5cd78, pedis-verified) and returns "".
// NOTE:   No virtual overrides (ctor inlined into the ictor 0x1411b2cf0).
#include "UFReplayPlayer_LuauAPI.h"
#include "JsonObjectConverter.h"
#include "A2ReplaySystemLog.h"

// native thunk 0x14531f8d0, impl 0x14548b4f0
FString UFReplayPlayer_LuauAPI::ToJson(FReplayPlayer& Player)
{
	FString JsonString;
	const bool bOk = FJsonObjectConverter::UStructToJsonObjectString(FReplayPlayer::StaticStruct(), &Player, JsonString, 0, 0, 0, nullptr, true);
	if (bOk)
	{
		return JsonString;
	}

	UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to serialize replay player to JSON"));
	return FString(TEXT(""));
}
