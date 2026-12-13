// @reconstructed
// NOTE: done: ctor (InternalConstructor 0x1452db240), RegisterSoundComponent (0x1453f2e90), UnregisterSoundComponent (0x145404120).
// NOTE: Real vtable 0x14846eb68 (95 slots; the decomp name off_14846EB58 is 0x10 early). Only the dtor differs from UWorldSubsystem
// NOTE: (0x147f25688), so there are no virtual overrides. The speaker budget loop that uses the members lives inline in
// NOTE: AAxGameState::Tick (0x1453f8eb0): every 360 frames it re-sorts by listener distance (sub_1453d1440), then updates up to
// NOTE: MaxUpdatesPerFrame components per frame (sub_14537d510).
#include "UA2AudioSubsystem.h"
#include "UA2SoundComponent.h"

UA2AudioSubsystem::UA2AudioSubsystem()
{
	MaxUpdatesPerFrame = 50;
}

void UA2AudioSubsystem::RegisterSoundComponent(UA2SoundComponent* SoundComponent)
{
	SoundComponents.Add(SoundComponent);
}

void UA2AudioSubsystem::UnregisterSoundComponent(UA2SoundComponent* SoundComponent)
{
	SoundComponents.Remove(SoundComponent);
}
