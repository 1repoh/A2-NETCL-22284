// @reconstructed
// NOTE: done: HasViewport (thunk 0x145317df0, impl 0x1454b0e10). Inlines A2::GetWorldFromContextObject (same text as in
// NOTE:   UA2NetworkUtilityBPFL.cpp; messages via FFrame::KismetExecutionMessage 0x141356c60). 0x14403b620 = UWorld::GetGameViewport.
// NOTE: no virtual overrides (vtables.json listed the shared UBlueprintFunctionLibrary vtable).
#include "UA2DeviceUtilityBPFL.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"

namespace A2
{
	static UWorld* GetWorldFromContextObject_Device(const UObject* Context)
	{
		if (!Context)
		{
			FFrame::KismetExecutionMessage(TEXT("A2::GetWorldFromContextObject(): A null object was passed in."), ELogVerbosity::Error);
			return nullptr;
		}

		UWorld* World = Context->GetWorld();
		if (!World)
		{
			FFrame::KismetExecutionMessage(*FString::Printf(TEXT("A2::GetWorldFromContextObject(): No world was found for context object (%s)."), *GetFullNameSafe(Context)), ELogVerbosity::Warning);
		}
		return World;
	}
}

// native thunk 0x145317df0, impl 0x1454b0e10
bool UA2DeviceUtilityBPFL::HasViewport(const UObject* Context)
{
	if (UWorld* World = A2::GetWorldFromContextObject_Device(Context))
	{
		return World->GetGameViewport() != nullptr;
	}
	return false;
}
