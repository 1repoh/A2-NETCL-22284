// NOTE: mc helper #33 verify sweep.
// NOTE: Done: hidden members (4 native multicast delegates +0x30/+0x48/+0x60/+0x78, layout asserted), the 3 non-virtual
// NOTE:   player-map functions RegisterPlayer 0x1452d6b90, UnregisterPawn 0x1452d6c40, UnregisterLevelEditorPawn
// NOTE:   0x1452d6d70 (names inferred from behaviour). Ctor: ictor 0x1452d5970 = UWorldSubsystem() 0x143f6eee0 + vftable
// NOTE:   0x148463820 + default member init only (delegates: CompactionThreshold 2; TMaps: 128/-1 TSet defaults), so the
// NOTE:   UHT default ctor. vtable 0x148463820 (95 slots) = UWorldSubsystem 0x147f25688 except slot 0 (dtor 0x1452d5a70).
// NOTE:   0 UFUNCTIONs. Accessor 0x1452d6ee0 = World->GetSubsystem<ULevelEditorMinimalSubsystem>() (8 call sites, all in
// NOTE:   ALevelEditorPawn 0x1452d7500/0x1452d76c0/0x1452d7dc0/0x1452d8040 and AVRPawn 0x1454e7b00/0x145502070).
// NOTE: The UGamemodesManager +0xC8 bool (bPlayersInLevelEditor) written by all 3 functions is now declared and written
// NOTE:   (SandboxEngine is a private circular dependency). The param type of OnLevelEditorPawnStarted (+0x60) is ALevelEditorPawn's
// NOTE:   native non-UINTERFACE base at +0x320.
// NOTE: (0x1452d7799) that base is a 19-slot native interface (vtable 0x148465118: camera/movement/selection accessors, slot 17
// NOTE:   0x1452d7250 = ILevelEditorLocalPlayer off-axis projection). It is not declared: adding it as a base of ALevelEditorPawn would
// NOTE:   change the reflected class layout, and shipping has no C++ binder of OnLevelEditorPawnStarted, so the parameter type is
// NOTE:   never observed by a listener. APawn* stays as the parameter type.
#include "ULevelEditorMinimalSubsystem.h"
#include "Engine/World.h"
#include "UGamemodesManager.h"

// Inlined tail of all three player-map functions: GetWorld() (0x143f835a0) ->
// GetSubsystem<UGamemodesManager> (0x1446b2da0) -> bPlayersInLevelEditor (+0xC8) = !PlayersInLevelEditor.IsEmpty()
// (Num +0xA0 != NumFree +0xCC). Shipping does not null-check the subsystem; the check here only avoids a crash.
static void UpdateGamemodesLevelEditorFlag(ULevelEditorMinimalSubsystem* Subsystem)
{
	const bool bAnyPlayer = !Subsystem->PlayersInLevelEditor.IsEmpty();
	if (UGamemodesManager* GamemodesManager = Subsystem->GetWorld()->GetSubsystem<UGamemodesManager>())
	{
		GamemodesManager->bPlayersInLevelEditor = bAnyPlayer;
	}
}


#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UWorldSubsystem) == 0x30, "UWorldSubsystem shipping size 0x30");
static_assert(STRUCT_OFFSET(ULevelEditorMinimalSubsystem, OnDelegate30) == 0x30, "shipping +0x30");
static_assert(STRUCT_OFFSET(ULevelEditorMinimalSubsystem, OnLevelEditorInputSetup) == 0x48, "shipping +0x48");
static_assert(STRUCT_OFFSET(ULevelEditorMinimalSubsystem, OnLevelEditorPawnStarted) == 0x60, "shipping +0x60");
static_assert(STRUCT_OFFSET(ULevelEditorMinimalSubsystem, OnLevelEditorPawnEnded) == 0x78, "shipping +0x78");
static_assert(STRUCT_OFFSET(ULevelEditorMinimalSubsystem, MainConfiguration) == 0x90, "shipping +0x90");
static_assert(STRUCT_OFFSET(ULevelEditorMinimalSubsystem, PlayersInLevelEditor) == 0x98, "shipping +0x98");
static_assert(STRUCT_OFFSET(ULevelEditorMinimalSubsystem, Inverse_PlayersInLevelEditor) == 0xE8, "shipping +0xE8");
static_assert(sizeof(ULevelEditorMinimalSubsystem) == 0x138, "ULevelEditorMinimalSubsystem shipping size 0x138");
#endif

// 0x1452d6b90. Only caller: AVRPawn 0x145502070 (entering the level editor with the spawned ALevelEditorPawn).
void ULevelEditorMinimalSubsystem::RegisterPlayer(APawn* Pawn, ALevelEditorPawn* EditorPawn)
{
	if (Pawn && EditorPawn)
	{
		Inverse_PlayersInLevelEditor.Add(EditorPawn, Pawn);
		PlayersInLevelEditor.Add(Pawn, EditorPawn);
	}

	UpdateGamemodesLevelEditorFlag(this); // 0x1452d6c05..0x1452d6c24
}

// 0x1452d6c40. Only caller: AVRPawn::EndPlay 0x1454e7b00.
void ULevelEditorMinimalSubsystem::UnregisterPawn(APawn* Pawn)
{
	if (PlayersInLevelEditor.Contains(Pawn))
	{
		ALevelEditorPawn* EditorPawn = PlayersInLevelEditor[Pawn];
		PlayersInLevelEditor.Remove(Pawn);
		Inverse_PlayersInLevelEditor.Remove(EditorPawn);
	}

	UpdateGamemodesLevelEditorFlag(this); // 0x1452d6d54
}

// 0x1452d6d70. Callers: ALevelEditorPawn::EndPlay 0x1452d7500 (tail call) and ALevelEditorPawn 0x1452d7dc0.
void ULevelEditorMinimalSubsystem::UnregisterLevelEditorPawn(ALevelEditorPawn* EditorPawn)
{
	if (Inverse_PlayersInLevelEditor.Contains(EditorPawn))
	{
		APawn* Pawn = Inverse_PlayersInLevelEditor[EditorPawn];
		PlayersInLevelEditor.Remove(Pawn);
		Inverse_PlayersInLevelEditor.Remove(EditorPawn);
	}

	UpdateGamemodesLevelEditorFlag(this); // 0x1452d6e80
}
