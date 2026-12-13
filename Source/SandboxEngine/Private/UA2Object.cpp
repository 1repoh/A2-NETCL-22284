// @reconstructed
// NOTE: done: GetGamePosition (inlined in thunk). No ctor/virtual dump for this class.
#include "UA2Object.h"

// native thunk 0x14469e850
FVector UA2Object::GetGamePosition()
{
	return GetComponentLocation();
}

// ctor 0x1446c0080 (shipping; ULuauBehavior() 0x1446c0250 first)
UA2Object::UA2Object()
{
	ComponentName = FString("A2Object"); // +0x360 (ULuauBehavior base defaults are the inlined base ctor)
}
