// @reconstructed
// NOTE: First pass. MutePawnForMe: logging/validation and search flow reconstructed with the real log strings
// NOTE:   (A2VOIPSubsystem.cpp:750/754/788, category LogA2VOIPSubsystem). The voice-SDK calls cannot be reconstructed: the objects
// NOTE:   behind the non-reflected pointers at +0x110 (Vivox channel session) and +0x158 (voice user) come from the Vivox SDK, which is
// NOTE:   not part of the engine or this project (no headers, no binaries), so there is nothing to call. Behaviour without them = no-op.
// NOTE: MuteInput: (+0x158)->vfunc[5]()->vfunc[11](bMute) (input mute on the local voice user/session).
// NOTE: The rest of this subsystem (login, channels, positional audio, devices) is the Vivox client wrapper; same blocker.
#include "UA2VOIPSubsystem.h"
#include "AVRPawn.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2VOIPSubsystem, Log, All);

// native thunk 0x14530a560, impl 0x145433990
void UA2VOIPSubsystem::MuteInput(const bool bMute)
{
	// NOTE (0x145433990, Vivox SDK not available): shipping does if (VoiceObject at +0x158) VoiceObject->vfunc(+0x28)()->vfunc(+0x58)(bMute);
	// the voice object only exists with the Vivox SDK, so the pointer would always be null here: no-op.
}

// native thunk 0x14530a5f0, impl 0x145433a10
void UA2VOIPSubsystem::MutePawnForMe(AVRPawn* Pawn, bool bMute)
{
	if (Pawn->VivoxParticipantID.Len() == 0)
	{
		UE_LOG(LogA2VOIPSubsystem, Error, TEXT("Wanted to mute pawn but their VivoxParticipantID is empty, call this after it's loaded!"));
		return;
	}

	// NOTE: the arguments of this log were not verified in IDA (pawn name / participant id assumed).
	UE_LOG(LogA2VOIPSubsystem, Error, TEXT("Starting mute for pawn: %s ID: %s"), *Pawn->GetName(), *Pawn->VivoxParticipantID);

	// NOTE (0x145433a10, Vivox SDK not available): shipping builds a completion delegate capturing (this, bMute, Pawn) (vtable off_1485687C8), copies the
	// participant map returned by (+0x110)->vfunc(+0x28)() and, for the first participant whose id (vfunc +0x90) equals
	// Pawn->VivoxParticipantID (case-insensitive), calls participant->vfunc(+0x58)(bMute, delegate) and returns.
	const bool bFound = false;
	if (!bFound)
	{
		UE_LOG(LogA2VOIPSubsystem, Error, TEXT("Failed to find pawn to mute: %s"), *Pawn->VivoxParticipantID);
	}
}

// ctor 0x145307bb0 (shipping; UGameInstanceSubsystem() first)
UA2VOIPSubsystem::UA2VOIPSubsystem()
{
	LocalUserAudioPeakInDecibels = -100.0; // +0x50
	AudibleDistance = 16000;               // +0xB8
	AudioFadeIntensityByDistance = 0.1;    // +0xC0
	ConversationalDistance = 50;           // +0xC8
	// NOTE: shipping also stores qword +0x148 = 1 (past SigningKey +0x138); no member models it.
}
