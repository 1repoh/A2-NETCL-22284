// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
class UA2SoundComponent;

#include "UA2AudioSubsystem.generated.h"


// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2AudioSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:

	UA2AudioSubsystem();

	void RegisterSoundComponent(UA2SoundComponent* SoundComponent);   // shipping 0x1453f2e90
	void UnregisterSoundComponent(UA2SoundComponent* SoundComponent); // shipping 0x145404120

	// Non-reflected state, driven from AAxGameState::Tick (0x1453f8eb0), which runs the per-frame speaker budget loop inline.
	TArray<UA2SoundComponent*> SoundComponents; // shipping +0x30
	int32 FramesSinceSort = 0;                  // +0x40 (re-sort by listener distance via sub_1453d1440 after 360 frames)
	int32 UpdateCursor = 0;                     // +0x44 (wrapped to 0 when >= SoundComponents.Num())
	int32 UpdatesThisFrame = 0;                 // +0x48
	int32 MaxUpdatesPerFrame = 50;              // +0x4C
};
