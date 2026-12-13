// @reconstructed
// NOTE: Done: PlayDistrictMusic_Implementation (slot 190), BeginPlay control flow, ctor scalar defaults.
// NOTE: Done: ctor containers (+0x258 TrackHistory, +0x2A8 DistrictTimers, +0x348 DistrictSpeakerPlaced), BeginPlay client timer (20 s),
// NOTE:   RegisterDistrictSpeakerLocation 0x145376820, StartDistrictMusicSchedule 0x1453779D0 (+ PlayNextDistrictTrack 0x1453746d0, PickNextTrack
// NOTE:   0x1453753e0). The dtor 0x1452ed880 only destroys the containers.
// NOTE: Finding: PlayDistrictMusic also triggers the matching "delayed" Driftball track on DelayedMusicSource when the played
// NOTE:   event is DriftballDistrictTracks[0..2] (indices are not bounds-checked in shipping).
#include "UA2MusicManagerComponent.h"
#include "UA2SoundComponent.h"
#include "AkGameObject.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "AVRPawn.h"

// ctor 0x14535fe50 (default ctor via FObjectInitializer::Get)
UA2MusicManagerComponent::UA2MusicManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	MinSecondsBetweenMusicStarts = 600.0;
	MaxSecondsBetweenMusicStarts = 900.0;
	// 0x14535fe50: TrackHistory gets one {-1, -1} entry per track list (+0x3A8 / +0x3B8 / +0x3C8 / +0x3D8), DistrictSpeakerPlaced a false
	// entry and DistrictTimers an empty handle for each district 0..3.
	TrackHistory.Add(&GeneralStationTracks, FTrackHistory());
	TrackHistory.Add(&DriftballDistrictTracks, FTrackHistory());
	TrackHistory.Add(&ParkourDistrictTracks, FTrackHistory());
	TrackHistory.Add(&ClubDistrictTracks, FTrackHistory());
	for (uint8 District = 0; District != 4; ++District)
	{
		DistrictSpeakerPlaced.Add(static_cast<EDistrictAudioZone>(District), false);
	}
	for (uint8 District = 0; District != 4; ++District)
	{
		DistrictTimers.Add(static_cast<EDistrictAudioZone>(District), FTimerHandle());
	}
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
		// 0x145363e0a..0x145363e9a: a one-shot 20 s timer (handle kept in a local) whose weak-this lambda (instance vtable 0x1485536C8,
		// body 0x145361570) subscribes every music source to the local pawn's arena enter/exit events and refreshes its Wwise position.
		FTimerHandle Handle;
		World->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
			{
				for (UA2SoundComponent* Source : { DriftballDistrictMusicComponent.Get(), ParkourDistrictMusicComponent.Get(), ClubDistrictMusicComponent.Get(),
					GeneralStationMusicComponent.Get(), DelayedMusicSource.Get() })
				{
					Source->SubscribeToPlayerEnterExitArena(LocalPawn);
					Source->UpdateMultiplePositions(); // 0x14537d510
				}
			}
		}), 20.0f, false, -1.0f);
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
	UA2SoundComponent* Source;
	switch (District)
	{
	case EDistrictAudioZone::DRIFTBALL: Source = DriftballDistrictMusicComponent; break;
	case EDistrictAudioZone::PARKOUR:   Source = ParkourDistrictMusicComponent; break;
	case EDistrictAudioZone::CLUB:      Source = ClubDistrictMusicComponent; break;
	default:                            Source = GeneralStationMusicComponent; break;
	}
	const bool* bPlaced = DistrictSpeakerPlaced.Find(District); // +0x348 (shipping reads the entry unchecked)
	if (bPlaced != nullptr && *bPlaced)
	{
		// further speakers of the district become extra stationary positions, oriented like this component
		Source->AddAdditionalStationarySoundPosition(WorldLocation.GetTranslation(), GetForwardVector(), GetUpVector()); // 0x1457f1400, GetUpVector
		return;
	}
	if ((uint8)District <= 3)
	{
		// the first speaker moves the district source there
		Source->SetWorldLocation(WorldLocation.GetTranslation(), false, nullptr, ETeleportType::None); // 0x1457529c0
		Source->UpdateMultiplePositions(); // 0x14537d510
	}
	DistrictSpeakerPlaced.FindOrAdd(District) = true;
}

// 0x1453779D0
void UA2MusicManagerComponent::StartDistrictMusicSchedule(EDistrictAudioZone District)
{
	if (GetOwner()->GetLocalRole() != ROLE_Authority)
	{
		return;
	}
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}
	FTimerManager& TimerManager = World->GetTimerManager();
	FTimerHandle& Handle = DistrictTimers.FindOrAdd(District); // +0x2A8 (unchecked in shipping)
	// an existing, non-paused timer is cleared first (FindTimer 0x145f80870 status byte +1 != Paused)
	if (TimerManager.TimerExists(Handle) && !TimerManager.IsTimerPaused(Handle))
	{
		TimerManager.ClearTimer(Handle); // 0x145f8bfb0
	}
	Handle.Invalidate();
	// rate = Min + (Max - Min) * FRand (rand() & 0x7FFF scaled by 0x1473C6D8C), computed in double and narrowed to float
	const float RandomUnit = (float)(rand() & 0x7FFF) * (1.0f / 32767.0f);
	const float Rate = (float)(MinSecondsBetweenMusicStarts + (double)RandomUnit * (MaxSecondsBetweenMusicStarts - MinSecondsBetweenMusicStarts));
	// delegate instance vtable 0x1485B3798: UObject method 0x1453746d0 with the district as payload
	TimerManager.SetTimer(Handle, FTimerDelegate::CreateUObject(this, &UA2MusicManagerComponent::PlayNextDistrictTrack, District), Rate, false, -1.0f);
}

// 0x1453746d0
void UA2MusicManagerComponent::PlayNextDistrictTrack(EDistrictAudioZone District)
{
	const TArray<TObjectPtr<UAkAudioEvent>>* Tracks;
	switch (District)
	{
	case EDistrictAudioZone::DRIFTBALL: Tracks = &DriftballDistrictTracks; break;
	case EDistrictAudioZone::PARKOUR:   Tracks = &ParkourDistrictTracks; break;
	case EDistrictAudioZone::CLUB:      Tracks = &ClubDistrictTracks; break;
	default:                            Tracks = &GeneralStationTracks; break;
	}
	PlayDistrictMusic(PickNextTrack(Tracks), District); // multicast caller 0x14534e290
	StartDistrictMusicSchedule(District);
}

// 0x1453753e0
UAkAudioEvent* UA2MusicManagerComponent::PickNextTrack(const TArray<TObjectPtr<UAkAudioEvent>>* Tracks)
{
	const int32 Num = Tracks->Num();
	FTrackHistory& History = TrackHistory.FindOrAdd(Tracks); // shipping reads the entry unchecked
	if (Num <= 0)
	{
		return nullptr;
	}
	if (Num == 2)
	{
		// alternate
		if (History.LastIndex != 0)
		{
			History.LastIndex = 0;
			return (*Tracks)[0];
		}
		History.LastIndex = 1;
		return (*Tracks)[1];
	}
	if (Num == 1)
	{
		// Deviation: shipping draws in the loop below for one track too, which never terminates once LastIndex is 0.
		History.PreviousIndex = History.LastIndex;
		History.LastIndex = 0;
		return (*Tracks)[0];
	}
	int32 Index;
	do
	{
		Index = FMath::Min((int32)((float)(rand() & 0x7FFF) * 0.000030518509f * (float)Num), Num - 1);
	}
	while (Index == History.LastIndex || Index == History.PreviousIndex);
	History.PreviousIndex = History.LastIndex;
	History.LastIndex = Index;
	return (*Tracks)[Index];
}
