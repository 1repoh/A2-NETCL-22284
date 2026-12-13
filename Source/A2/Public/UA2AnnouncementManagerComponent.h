// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "UA2AnnouncementManagerComponent.generated.h"

class UA2SoundComponent;
class UAkAudioEvent;

// shipping size 0x400
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2AnnouncementManagerComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	bool bGaiaAnnouncerPlaced = false; // shipping +0x230 (set by UA2SpeakerManagerComponent::RegisterSpeakerLocation)
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> GaiaAnnouncerSoundComponent; // 0x02A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	double TimeBetweenNonUrgentAnnouncements = 0.0; // 0x02A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> GeneralAnnouncementAkEvents; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> NewChallengeAvailableAkEvents_GENERAL; // 0x02C0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> NewChallengeAvailableAkEvents_DRIFTBALL; // 0x02D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> NewChallengeAvailableAkEvents_PARKOUR; // 0x02E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> NewChallengeAvailableAkEvents_CLUB; // 0x02F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> DriftballTournamentSignUpAvailableAkEvents; // 0x0300
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventBoardsUpdatedAkEvents; // 0x0310
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityInfoBoardsUpdatedAkEvents_GENERAL; // 0x0320
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityInfoBoardsUpdatedAkEvents_DRIFTBALL; // 0x0330
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityInfoBoardsUpdatedAkEvents_PARKOUR; // 0x0340
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityInfoBoardsUpdatedAkEvents_CLUB; // 0x0350
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> ScraprunStartsIn10MinutesAkEvents; // 0x0360
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> ScraprunStartsIn5MinutesAkEvents; // 0x0370
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> ScraprunStartsIn2MinutesAkEvents; // 0x0380
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityWelcomeAkEvents; // 0x0390
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventStartsIn5MinsAkEvents_GENERAL; // 0x03A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventStartsIn5MinsAkEvents_DRIFTBALL; // 0x03B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventStartsIn5MinsAkEvents_PARKOUR; // 0x03C0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventStartsIn5MinsAkEvents_CLUB; // 0x03D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityNextRoundStartingNowAkEvents; // 0x03E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventIsOverAkEvents; // 0x03F0

	UFUNCTION(NetMulticast, Reliable)
	void PlayAnnouncementEvent(UAkAudioEvent* EventToPlay); // thunk 0x1452df1c0

	UA2AnnouncementManagerComponent();

	virtual void BeginPlay() override;

	// Non-reflected members (shipping offsets)
	FTimerHandle AnnouncementTimerHandle; // shipping +0x238 (server; looping, TimeBetweenNonUrgentAnnouncements)
	TArray<TObjectPtr<UAkAudioEvent>> PendingAnnouncements; // shipping +0x240 (3 null entries built in the ctor; played first)
	// shipping +0x250 (0x50 bytes): key = address of one of the event-array UPROPERTYs (PointerHash), value = the last two
	//   indices picked from it ({-1, -1} from ctor 0x14535ec50). Used by the no-repeat picker 0x1453753e0.
	struct FAnnouncementPickState
	{
		int32 LastIndex = -1;     // +0x0 (TSet element +0x08: key ptr @0, this value @8, HashNextId @0x10)
		int32 PreviousIndex = -1; // +0x4 (TSet element +0x0C)
	};
	TMap<const TArray<TObjectPtr<UAkAudioEvent>>*, FAnnouncementPickState> AnnouncementArrayState;

private:
	void PlayNextAnnouncement(); // shipping 0x145374300 (timer callback)
};
