// @reconstructed
// NOTE: Done: ctor (partial), BeginPlay (partial), PlayAnnouncementEvent_Implementation (slot 190, 0x145375870).
// NOTE: Done (bin1c): BeginPlay authority path 0x1453774a0 + its timer callback 0x145374300 (PlayNextAnnouncement).
// NOTE: Done (bin1 #5): ctor's +0x250 pick-state map (0x14535ec50), no-repeat picker 0x1453753e0, client 15 s lambda 0x14536f0c0.
// NOTE: The lambda's tail call 0x14537d510 = UA2SoundComponent::UpdateMultiplePositions (declared by bin3 #5) is wired.
// NOTE: Finding: AActor +0x158 = Role (== ROLE_Authority checks).
#include "UA2AnnouncementManagerComponent.h"
#include "AVRPawn.h"
#include "UA2SoundComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

// shipping 0x1453753e0: random pick that avoids the last two picks (two entries simply alternate).
// NOTE: shipping loops forever for a 1-entry array on its second pick (index 0 always equals LastIndex); kept as is.
static UAkAudioEvent* PickAnnouncementEvent(const TArray<TObjectPtr<UAkAudioEvent>>& Events,
	TMap<const TArray<TObjectPtr<UAkAudioEvent>>*, UA2AnnouncementManagerComponent::FAnnouncementPickState>& States)
{
	const int32 Num = Events.Num();
	if (Num == 2)
	{
		UA2AnnouncementManagerComponent::FAnnouncementPickState& State = States.FindChecked(&Events);
		if (State.LastIndex != 0)
		{
			State.LastIndex = 0;
			return Events[0];
		}
		State.LastIndex = 1;
		return Events[1];
	}
	if (Num != 1 && Num <= 0)
	{
		return nullptr;
	}
	int32 Index;
	do
	{
		// Inlined FMath::RandHelper: Min((int32)((rand() & 0x7FFF) * 0.000030518509f * Num), Num - 1), 0 when Num <= 0
		// (/fp:fast turns FRand's `/ 32767.f` into that multiply).
		Index = FMath::RandHelper(Num);
	}
	while (Index == States.FindChecked(&Events).LastIndex || Index == States.FindChecked(&Events).PreviousIndex);
	UA2AnnouncementManagerComponent::FAnnouncementPickState& State = States.FindChecked(&Events);
	const int32 OldLast = State.LastIndex;
	State.LastIndex = Index;
	State.PreviousIndex = OldLast;
	return Events[Index];
}

UA2AnnouncementManagerComponent::UA2AnnouncementManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	TimeBetweenNonUrgentAnnouncements = 600.0;
	PendingAnnouncements.Init(nullptr, 3);
	// shipping 0x14535ec50: every event array except CommunityEventBoardsUpdated, ScraprunStartsIn2Minutes and CommunityWelcome
	// is registered with {-1, -1} (shipping order).
	AnnouncementArrayState.Add(&GeneralAnnouncementAkEvents, FAnnouncementPickState());
	AnnouncementArrayState.Add(&NewChallengeAvailableAkEvents_GENERAL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&NewChallengeAvailableAkEvents_DRIFTBALL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&NewChallengeAvailableAkEvents_PARKOUR, FAnnouncementPickState());
	AnnouncementArrayState.Add(&NewChallengeAvailableAkEvents_CLUB, FAnnouncementPickState());
	AnnouncementArrayState.Add(&DriftballTournamentSignUpAvailableAkEvents, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityInfoBoardsUpdatedAkEvents_GENERAL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityInfoBoardsUpdatedAkEvents_DRIFTBALL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityInfoBoardsUpdatedAkEvents_PARKOUR, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityInfoBoardsUpdatedAkEvents_CLUB, FAnnouncementPickState());
	AnnouncementArrayState.Add(&ScraprunStartsIn10MinutesAkEvents, FAnnouncementPickState());
	AnnouncementArrayState.Add(&ScraprunStartsIn5MinutesAkEvents, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityEventStartsIn5MinsAkEvents_GENERAL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityEventStartsIn5MinsAkEvents_DRIFTBALL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityEventStartsIn5MinsAkEvents_PARKOUR, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityEventStartsIn5MinsAkEvents_CLUB, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityNextRoundStartingNowAkEvents, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityEventIsOverAkEvents, FAnnouncementPickState());
}

// vtable slot 118, shipping 0x145363850
void UA2AnnouncementManagerComponent::BeginPlay()
{
	Super::BeginPlay();
	if (GetOwnerRole() == ROLE_Authority)
	{
		// shipping 0x1453774a0 (inlined server path)
		if (UWorld* World = GetWorld())
		{
			FTimerManager& TimerManager = World->GetTimerManager();
			if (TimerManager.IsTimerActive(AnnouncementTimerHandle))
			{
				TimerManager.ClearTimer(AnnouncementTimerHandle);
			}
			TimerManager.SetTimer(AnnouncementTimerHandle, FTimerDelegate::CreateUObject(this, &UA2AnnouncementManagerComponent::PlayNextAnnouncement),
				(float)TimeBetweenNonUrgentAnnouncements, true, -1.f);
		}
		return;
	}
	if (UWorld* World = GetWorld())
	{
		FTimerHandle TimerHandle;
		World->GetTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			// shipping 0x14536f0c0 (weak lambda, vtable 0x148553660)
			if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
			{
				GaiaAnnouncerSoundComponent->SubscribeToPlayerEnterExitArena(LocalPawn); // 0x14537a0c0
				GaiaAnnouncerSoundComponent->UpdateMultiplePositions(); // 0x14537d510 (tail call; result unused)
			}
		}), 15.f, false, -1.f);
	}
}

// native thunk 0x1452df1c0 (virtual slot 190, 0x145375870)
void UA2AnnouncementManagerComponent::PlayAnnouncementEvent_Implementation(UAkAudioEvent* EventToPlay)
{
	if (GetOwnerRole() != ROLE_Authority)
	{
		// Shipping calls the virtual PostAkEvent (vtable +0x600) with (EventToPlay, 0, empty callback, ...).
		GaiaAnnouncerSoundComponent->PostAkEvent(EventToPlay, 0, FOnAkPostEventCallback());
	}
}

// shipping 0x145374300: server timer callback
void UA2AnnouncementManagerComponent::PlayNextAnnouncement()
{
	int32 Index = 0;
	for (; Index < PendingAnnouncements.Num(); ++Index)
	{
		if (PendingAnnouncements[Index])
		{
			PlayAnnouncementEvent(PendingAnnouncements[Index]);
			PendingAnnouncements[Index] = nullptr;
			break;
		}
	}
	if (Index == PendingAnnouncements.Num())
	{
		PlayAnnouncementEvent(PickAnnouncementEvent(GeneralAnnouncementAkEvents, AnnouncementArrayState));
	}
}
