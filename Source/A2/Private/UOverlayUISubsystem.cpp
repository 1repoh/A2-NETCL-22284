// @reconstructed
// NOTE: done: HandleOnConsoleMessage (impl 0x145468df0), Initialize (slot 88, 0x14546a630), Deinitialize (slot 89, Super only), GetStatId.
// NOTE: left: Tick (FTickableGameObject sub-vtable, 0x1454885d0): checks Browser (+0x48) via 0x1432ac080, a bool at +0x40, then
// NOTE:   GetWorld() -> 0x145358580 -> 0x145465700(.., this+0x50) and builds a request with 0x14531b6c0. Needs IDA.
// NOTE: ctor 0x14532f3e0 constructs a non-reflected member at +0x50 (0x145454e10); not declared yet.
// NOTE: log category LogSpectatorOverlay (global 0x149c5cd88), source Spectator\Overlays\OverlayUISubsystem.cpp:67.
#include "UOverlayUISubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogSpectatorOverlay, Log, All);

// slot 88, 0x14546a630
void UOverlayUISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// TODO(ida 0x14546a630): shipping then clears a bool at +0x40 (not a reflected member; owner unknown).
}

// slot 89, 0x1454619e0 (tail-jumps to the parent)
void UOverlayUISubsystem::Deinitialize()
{
	Super::Deinitialize();
}

// FTickableGameObject sub-vtable, 0x1454885d0
void UOverlayUISubsystem::Tick(float DeltaTime)
{
	// TODO(ida 0x1454885d0): see NOTE above.
}

TStatId UOverlayUISubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UOverlayUISubsystem, STATGROUP_Tickables);
}

// native thunk 0x145330710, impl 0x145468df0
void UOverlayUISubsystem::HandleOnConsoleMessage(const FString& Message, const FString& Source, int32 Line)
{
	UE_LOG(LogSpectatorOverlay, Log, TEXT("%s"), *Message);
}
