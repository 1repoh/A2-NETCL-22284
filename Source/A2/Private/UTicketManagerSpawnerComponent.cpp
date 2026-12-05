// @reconstructed
// NOTE: done: GetSpawnedTicketManager. KillTicketManager and SpawnTicketManager are virtual in shipping (the exec thunks
// NOTE: dispatch through vtable slot 210 / 209, passing both maps by value). Their bodies aren't in the decomp yet (no virtuals
// NOTE: file): TODO(ida UTicketManagerSpawnerComponent::vftable slots 209/210).
#include "UTicketManagerSpawnerComponent.h"
#include "ATicketManager.h"

// native thunk 0x145350c30, impl 0x1453a1280
ATicketManager* UTicketManagerSpawnerComponent::GetSpawnedTicketManager()
{
	return SpawnedTicketManager;
}

// native thunk 0x1453514b0 (vtable slot 210)
void UTicketManagerSpawnerComponent::KillTicketManager()
{
	// TODO(ida): vftable slot 210 body.
}

// native thunk 0x145355620 (vtable slot 209)
void UTicketManagerSpawnerComponent::SpawnTicketManager(const TMap<FName, float>& NewMaximumTeamSizes, const TMap<FName, float>& NewTeamColors)
{
	// TODO(ida): vftable slot 209 body.
}
