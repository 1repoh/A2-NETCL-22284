// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "Engine/TimerHandle.h"
#include "UA2MusicManagerComponent.generated.h"

class UA2SoundComponent;
class UAkAudioEvent;

// shipping size 0x400
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2MusicManagerComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> GeneralStationMusicComponent; // 0x0230
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> DriftballDistrictMusicComponent; // 0x0238
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> ParkourDistrictMusicComponent; // 0x0240
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> ClubDistrictMusicComponent; // 0x0248
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> DelayedMusicSource; // 0x0250
	UPROPERTY(EditDefaultsOnly, Category="A2")
	double MinSecondsBetweenMusicStarts = 0.0; // 0x0398
	UPROPERTY(EditDefaultsOnly, Category="A2")
	double MaxSecondsBetweenMusicStarts = 0.0; // 0x03A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> GeneralStationTracks; // 0x03A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> DriftballDistrictTracks; // 0x03B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> ParkourDistrictTracks; // 0x03C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> ClubDistrictTracks; // 0x03D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> DriftballDistrictTracksDelayed; // 0x03E8

	UFUNCTION(NetMulticast, Reliable)
	void PlayDistrictMusic(UAkAudioEvent* EventToPlay, EDistrictAudioZone District); // thunk 0x1452ef970

	UA2MusicManagerComponent();

	virtual void BeginPlay() override;

	// 0x145376820: called by UA2SpeakerManagerComponent::RegisterSpeakerLocation
	void RegisterDistrictSpeakerLocation(const FTransform& WorldLocation, EDistrictAudioZone District);

private:
	// 0x1453779D0: server-side per-district music scheduling, called from BeginPlay for districts 1..3
	void StartDistrictMusicSchedule(EDistrictAudioZone District);
	// 0x1453746d0: the district timer callback: picks a track (0x1453753e0), multicasts it, reschedules.
	void PlayNextDistrictTrack(EDistrictAudioZone District);
	// 0x1453753e0: two tracks alternate; three or more are drawn at random, never repeating the last two picks.
	UAkAudioEvent* PickNextTrack(const TArray<TObjectPtr<UAkAudioEvent>>* Tracks);

	// Non-reflected state (ctor 0x14535fe50). Names INFERRED.
	struct FTrackHistory
	{
		int32 LastIndex = -1;     // +0x00
		int32 PreviousIndex = -1; // +0x04
	};
	TMap<const TArray<TObjectPtr<UAkAudioEvent>>*, FTrackHistory> TrackHistory; // +0x258, one entry per district track list
	TMap<EDistrictAudioZone, FTimerHandle> DistrictTimers;                     // +0x2A8, one per district
	// +0x2F8: a fourth map, default-initialised only (no reader found).
	TMap<EDistrictAudioZone, bool> DistrictSpeakerPlaced;                       // +0x348, one per district
};
