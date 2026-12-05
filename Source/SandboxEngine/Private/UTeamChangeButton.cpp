// @reconstructed
// NOTE: done: TeamChange. Ctor is the default ctor (no member init); BeginPlay is a plain Super call (shared jump thunk), so neither is declared.
// NOTE: finding: TeamChange only does an interface/class query on OtherActor against UTicketHolder and discards the result; teamIndex is unused.
#include "UTeamChangeButton.h"
#include "GameFramework/Actor.h"
#include "UTicketHolder.h"

// native thunk 0x1446adab0
// impl 0x14472b730
void UTeamChangeButton::TeamChange(AActor* OtherActor, int32 teamIndex)
{
	if (OtherActor != nullptr)
	{
		// TODO(ida 0x1413797C0): query(OtherActor, UTicketHolder::StaticClass()) with the result discarded
		// (likely FindComponentByInterface / Implements check; remaining logic probably compiled out).
		(void)UTicketHolder::StaticClass();
	}
}
