// @reconstructed
// NOTE: Complete (mc #37 wired UA2SoundComponent::UpdateMultiplePositions 0x14537d510): RegisterSpeakerLocation places the Gaia announcer once (first speaker), then forwards every
// NOTE:   speaker to the music manager. Ctor (default, tick disabled) and BeginPlay (parent only) are trivial.
// NOTE: Needs UA2AnnouncementManagerComponent::bGaiaAnnouncerPlaced (non-reflected bool at +0x230) - added to that header.
#include "UA2SpeakerManagerComponent.h"
#include "UA2AnnouncementManagerComponent.h"
#include "UA2MusicManagerComponent.h"
#include "UA2SoundComponent.h"

// ctor 0x145360c50
UA2SpeakerManagerComponent::UA2SpeakerManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

// slot 118 (thunk to parent)
void UA2SpeakerManagerComponent::BeginPlay()
{
	Super::BeginPlay();
}

// native thunk 0x1452fff80, impl 0x145376ae0
void UA2SpeakerManagerComponent::RegisterSpeakerLocation(const FTransform& WorldLocation, EDistrictAudioZone District)
{
	UA2AnnouncementManagerComponent* Announcer = AnnouncementManager;
	if (!Announcer->bGaiaAnnouncerPlaced)
	{
		const FQuat Rotation = WorldLocation.GetRotation();
		const FVector UpVector = Rotation.GetAxisZ();
		const FVector FwdVector = Rotation.GetAxisX();
		const FVector Position = WorldLocation.GetTranslation();
		Announcer->GaiaAnnouncerSoundComponent->AddAdditionalStationarySoundPosition(Position, FwdVector, UpVector);
		Announcer->GaiaAnnouncerSoundComponent->SetWorldTransform(WorldLocation, false, nullptr, ETeleportType::None);
		Announcer->GaiaAnnouncerSoundComponent->UpdateMultiplePositions(); // 0x14537d510 (0x145376b27), result unused
		Announcer->bGaiaAnnouncerPlaced = true;
	}
	MusicManager->RegisterDistrictSpeakerLocation(WorldLocation, District);
}
