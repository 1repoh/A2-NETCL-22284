// @reconstructed
// NOTE: Complete for what is known: no UFUNCTIONs; real vtable 0x1484940b8; slot 91 OnWorldBeginPlay (0x1454380e0).
// NOTE: Shipping OnWorldBeginPlay does not call Super. The +0x30 int has no other known reader/writer yet (ctor is inlined).
#include "UA2PartySubsystem.h"
#include "Engine/World.h"

// slot 91, shipping 0x1454380e0
void UA2PartySubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	if (UWorld* World = GetWorld())
	{
		if (World->GetNetMode() == NM_ListenServer)
		{
			NextPartyId = 0;
		}
	}
}
