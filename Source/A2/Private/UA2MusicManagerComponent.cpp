// @reconstructed
// NOTE: Done: PlayDistrictMusic_Implementation (slot 190), BeginPlay control flow, ctor scalar defaults.
// NOTE: Left: ctor fills four TSet/TMap members at +0x258..+0x390 (district -> track list / speaker bookkeeping, not reflected);
// NOTE:   BeginPlay client-side timer (delegate off_1485536C8, rate not recovered); RegisterDistrictSpeakerLocation (0x145376820)
// NOTE:   and StartDistrictMusicSchedule (0x1453779D0) bodies; dtor 0x1452ed880.
// NOTE: Finding: PlayDistrictMusic also triggers the matching "delayed" Driftball track on DelayedMusicSource when the played
// NOTE:   event is DriftballDistrictTracks[0..2] (indices are not bounds-checked in shipping).
#include "UA2MusicManagerComponent.h"
#include "UA2SoundComponent.h"
#include "UAkGameObject.h"
#include "Engine/World.h"
#include "TimerManager.h"

// ctor 0x14535fe50 (default ctor via FObjectInitializer::Get)
UA2MusicManagerComponent::UA2MusicManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	MinSecondsBetweenMusicStarts = 600.0;
	MaxSecondsBetweenMusicStarts = 900.0;
	// TODO(ida 0x14535fe50): four non-reflected TSet/TMap members (+0x258, +0x2A8, +0x2F8, +0x348) are each seeded with one
	// element referring to the track arrays at +0x3A8.. (inlined TSet::Emplace); layout not reconstructed yet.
}

// slot 118, 0x145363d80
void UA2MusicManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		for (uint8 District = 0; District != 4; ++District)
		{
			if (District != 0)
			{
				StartDistrictMusicSchedule(static_cast<EDistrictAudioZone>(District));
			}
		}
		return;
	}

	if (UWorld* World = GetWorld())
	{
		// TODO(ida 0x145363d80): client sets a timer on World->GetTimerManager() with a UObject delegate bound to this
		// (vtable off_1485536C8; bound method + rate not recovered), bLoop=false, FirstDelay=-1.0.
	}
}

// slot 190 (PlayDistrictMusic_Implementation), 0x1453758c0
void UA2MusicManagerComponent::PlayDistrictMusic_Implementation(UAkAudioEvent* EventToPlay, EDistrictAudioZone District)
{
	if (GetOwner()->GetLocalRole() != ROLE_Authority)
	{
		UA2SoundComponent* Source;
		switch (District)
		{
		case EDistrictAudioZone::DRIFTBALL: Source = DriftballDistrictMusicComponent; break;
		case EDistrictAudioZone::PARKOUR:   Source = ParkourDistrictMusicComponent; break;
		case EDistrictAudioZone::CLUB:      Source = ClubDistrictMusicComponent; break;
		default:                            Source = GeneralStationMusicComponent; break;
		}
		Source->PostAkEvent(EventToPlay, 0, FOnAkPostEventCallback());
	}

	UAkAudioEvent* DelayedEvent;
	if (EventToPlay == DriftballDistrictTracks[0])
	{
		DelayedEvent = DriftballDistrictTracksDelayed[0];
	}
	else if (EventToPlay == DriftballDistrictTracks[1])
	{
		DelayedEvent = DriftballDistrictTracksDelayed[1];
	}
	else if (EventToPlay == DriftballDistrictTracks[2])
	{
		DelayedEvent = DriftballDistrictTracksDelayed[2];
	}
	else
	{
		return;
	}
	DelayedMusicSource->PostAkEvent(DelayedEvent, 0, FOnAkPostEventCallback());
}

// 0x145376820
void UA2MusicManagerComponent::RegisterDistrictSpeakerLocation(const FTransform& WorldLocation, EDistrictAudioZone District)
{
	// TODO(ida 0x145376820): looks District up in the set at +0x348; for a district not yet placed it moves the matching
	// district music component (Driftball/Parkour/Club/General) to WorldLocation.GetTranslation() via SetWorldLocation and
	// records it (rest of the body unverified).
}

// 0x1453779D0
void UA2MusicManagerComponent::StartDistrictMusicSchedule(EDistrictAudioZone District)
{
	// TODO(ida 0x1453779D0): body not decompiled (unverified guess: picks a random track for District and schedules the next start
	// between MinSecondsBetweenMusicStarts and MaxSecondsBetweenMusicStarts).
}
