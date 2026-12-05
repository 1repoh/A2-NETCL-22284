// @reconstructed
// NOTE: First pass. MutePawnForMe: logging/validation and search flow reconstructed with the real log strings
// NOTE:   (A2VOIPSubsystem.cpp:750/754/788, category LogA2VOIPSubsystem); the voice-SDK calls are TODO(ida) because the
// NOTE:   objects behind the non-reflected pointers at +0x110 and +0x158 are Vivox-style interfaces without symbols.
// NOTE: MuteInput: (+0x158)->vfunc[5]()->vfunc[11](bMute) (input mute on the local voice user/session).
// NOTE: Left: Initialize/Deinitialize/Tick and everything else of this subsystem (the virtuals decomp for this class is a
// NOTE:   folded generic subsystem, so real overrides must be found from the vtable once IDA is back).
#include "UA2VOIPSubsystem.h"
#include "AVRPawn.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2VOIPSubsystem, Log, All);

// native thunk 0x14530a560, impl 0x145433990
void UA2VOIPSubsystem::MuteInput(const bool bMute)
{
	// TODO(ida 0x145433990): if (VoiceObject at +0x158) { VoiceObject->vfunc(+0x28)()->vfunc(+0x58)(bMute); }
}

// native thunk 0x14530a5f0, impl 0x145433a10
void UA2VOIPSubsystem::MutePawnForMe(AVRPawn* Pawn, bool bMute)
{
	if (Pawn->VivoxParticipantID.Len() == 0)
	{
		UE_LOG(LogA2VOIPSubsystem, Error, TEXT("Wanted to mute pawn but their VivoxParticipantID is empty, call this after it's loaded!"));
		return;
	}

	// TODO(ida): exact %s arguments of the next two logs not verified (pawn name / participant id assumed)
	UE_LOG(LogA2VOIPSubsystem, Error, TEXT("Starting mute for pawn: %s ID: %s"), *Pawn->GetName(), *Pawn->VivoxParticipantID);

	// TODO(ida 0x145433a10): builds a completion delegate capturing (this, bMute, Pawn) (vtable off_1485687C8), copies the
	// participant map returned by (+0x110)->vfunc(+0x28)() and, for the first participant whose id (vfunc +0x90) equals
	// Pawn->VivoxParticipantID (case-insensitive), calls participant->vfunc(+0x58)(bMute, delegate) and returns.
	const bool bFound = false;
	if (!bFound)
	{
		UE_LOG(LogA2VOIPSubsystem, Error, TEXT("Failed to find pawn to mute: %s"), *Pawn->VivoxParticipantID);
	}
}
