// @reconstructed
// NOTE: done: BeginPlay. Ctor 0x1447168a0 is a default ctor that only initializes the native ILuauPlugin/ImGui bookkeeping
// NOTE:   (plugin name "ticketChecker" at +0x2C8, native containers +0x2D8..+0x330), not modeled; no ctor declared.
#include "ATicketChecker.h"
#include "UPrefabComponent.h"

// slot 114, 0x14471a560
void ATicketChecker::BeginPlay()
{
	Super::BeginPlay();
	objectPrefabComponent = FindComponentByClass<UPrefabComponent>();
}
