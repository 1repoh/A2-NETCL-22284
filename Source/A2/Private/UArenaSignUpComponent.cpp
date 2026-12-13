// @reconstructed
// NOTE: Done: GetTicketManager (inlined in thunk 0x14530a140). ctor 0x14538a930 only sets up ULuauBehavior/ILuauPlugin internals
// NOTE:   and zeroes the native members +0x470/+0x478, so no explicit ctor is declared. BeginPlay (slot 118) is the shared Super thunk.
// NOTE: Left (ULuauBehavior doesn't declare its game virtuals yet, see SandboxEngine/Private/ULuauBehavior.cpp NOTE):
// NOTE:   slot 198 0x1453b3ec0: Super (empty); ArenaSignUpActor = Cast<AArenaSignUpActor>(GetAttachParent()->GetOwner());
// NOTE:     if set: Slot = Cast<AModuleSlot>(ArenaSignUpActor->GetOwner()); if set: handle(+0x478) =
// NOTE:     Slot->ModuleState->[native multicast at UModuleState +0x6E8, undeclared].AddUFunction(this, FName("GetTicketManager"))
// NOTE:     (0x14537ee30 = TMulticastDelegate::AddUFunction).
// NOTE:   slot 199 0x145391110: Super thunk.
// NOTE:   slot 200 0x1453980f0: if Slot && Slot->ModuleState && handle: ModuleState->[+0x6E8].Remove(handle) (0x140fed760); handle = {};
// NOTE:     then Super (0x1446cd5e0).
#include "UArenaSignUpComponent.h"
#include "AArenaSignUpActor.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"

// native thunk 0x14530a140 (body inlined)
void UArenaSignUpComponent::GetTicketManager()
{
	if (Slot && Slot->TicketManager)
	{
		Slot->TicketManager->bUsingArenaSignUp = true;
		TicketManager = Slot->TicketManager;
		ArenaSignUpActor->TicketManager = TicketManager;
		TicketManager->GenerateTeamDisplayStrings();
	}
}

// ctor 0x14538a930 (shipping; ULuauBehavior() 0x1446c0250 first)
UArenaSignUpComponent::UArenaSignUpComponent()
{
	// NOTE: shipping sets no ComponentName here (only the interface subobject pointers and two cleared qwords +0x470 / +0x478).
}
