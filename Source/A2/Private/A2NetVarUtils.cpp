// @reconstructed
#include "A2NetVarUtils.h"
#include "NetVarSubscriptionRegistry.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "Engine/World.h"

// 0x145404b90
void A2UnsubscribeNetVar(UObject* Listener, FNetVarSubscriptionHandle Handle)
{
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(Listener->GetWorld())->netVarSystem; // vtable +0x188 GetWorld, manager +0x58
	if (NetVarSystem != nullptr)
	{
		NetVarSystem->SubscriptionRegistry->Unregister(Listener, Handle); // +0x80, 0x14467c280
	}
}
