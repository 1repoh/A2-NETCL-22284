// @reconstructed
// NOTE: done: TeamChange. Ctor is the default ctor (no member init); BeginPlay is a plain Super call (shared jump thunk), so neither is declared.
// NOTE: finding: TeamChange only does Cast<ITicketHolder>(OtherActor) (GetInterfaceAddress 0x1413797c0) and discards the result; teamIndex is unused.
#include "UTeamChangeButton.h"
#include "GameFramework/Actor.h"
#include "UTicketHolder.h"

// native thunk 0x1446adab0
// impl 0x14472b730
void UTeamChangeButton::TeamChange(AActor* OtherActor, int32 teamIndex)
{
	if (OtherActor != nullptr)
	{
		// 0x1413797c0 = UObject::GetInterfaceAddress(UTicketHolder::StaticClass()) (verified: CLASS_Interface flag test, != UInterface,
		// then the implemented-interface walk), i.e. the body of Cast<ITicketHolder>(UObject*). The result is discarded in shipping.
		ITicketHolder* TicketHolder = Cast<ITicketHolder>(OtherActor);
		(void)TicketHolder;
	}
}
