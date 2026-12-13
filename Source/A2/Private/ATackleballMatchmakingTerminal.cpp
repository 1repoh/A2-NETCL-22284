// @reconstructed
// NOTE: done: ctor, BeginPlay (all of it). mc helper #2, offline capstone.
// NOTE: InternalConstructor 0x145341790 -> ctor 0x1453d7130 (default ctor). Primary vtable 0x1485308b0 (227 slots) vs AActor
// NOTE: 0x147c11bd8 differs only in slot 0 (compiler dtor 0x145341b40) and 114 BeginPlay = 0x143033410 (shared ICF body: tail-jump
// NOTE: to AActor::BeginPlay 0x1434f65a0, i.e. Super-only). No interfaces, no UFUNCTIONs, no tick settings.
// NOTE: Ctor: 3x CreateDefaultSubobject<UStaticMeshComponent> with ANSI names (FName ctor 0x14113a1b0), SetRootComponent 0x14351e670,
// NOTE: SetupAttachment 0x1437f3690 (socket NAME_None) of both buttons to TerminalMesh (re-read from +0x298).
// NOTE: Not found in any cooked map/BP (grep of Extracted), so there are no CDO deltas to compare.
#include "ATackleballMatchmakingTerminal.h"
#include "Components/StaticMeshComponent.h"

// 0x1453d7130
ATackleballMatchmakingTerminal::ATackleballMatchmakingTerminal()
{
	TerminalMesh = CreateDefaultSubobject<UStaticMeshComponent>("TerminalMesh");
	SetRootComponent(TerminalMesh);

	JoinQueueButton = CreateDefaultSubobject<UStaticMeshComponent>("JoinQueueButton");
	JoinQueueButton->SetupAttachment(TerminalMesh);

	LeaveQueueButton = CreateDefaultSubobject<UStaticMeshComponent>("LeaveQueueButton");
	LeaveQueueButton->SetupAttachment(TerminalMesh);
}

// slot 114, 0x143033410
void ATackleballMatchmakingTerminal::BeginPlay()
{
	Super::BeginPlay();
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ATackleballMatchmakingTerminal, TerminalMesh) == 0x298, "ATackleballMatchmakingTerminal::TerminalMesh +0x298");
static_assert(STRUCT_OFFSET(ATackleballMatchmakingTerminal, JoinQueueButton) == 0x2A0, "ATackleballMatchmakingTerminal::JoinQueueButton +0x2A0");
static_assert(STRUCT_OFFSET(ATackleballMatchmakingTerminal, LeaveQueueButton) == 0x2A8, "ATackleballMatchmakingTerminal::LeaveQueueButton +0x2A8");
static_assert(sizeof(ATackleballMatchmakingTerminal) == 0x2B0, "ATackleballMatchmakingTerminal size 0x2B0");
#endif
