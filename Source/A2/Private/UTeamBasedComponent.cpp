// @reconstructed
// NOTE: (mc helper #15) all own code real: ctor 0x14538c500, EndPlay 0x14539ee20 (plain Super tail call), ULuauBehavior game-virtual overrides
// NOTE:   195 0x1453add30, 199 0x1453929e0 (+ lambda: delegate instance vtable 0x148557178, Execute 0x14539f110 -> 0x14537f290),
// NOTE:   202 0x1453a4110 (jmp to ULuauBehavior 0x1446e4b00 = Super), 203 0x1453a8130, helper UpdateTeamColors 0x1453a2880.
// NOTE: dtor 0x145341fd0 is implicit (frees TeamColorsChanged's invocation list, then ULuauBehavior's dtor 0x14469bab0).
// NOTE: Findings: the net var "default__teamID" (FNetworkedNumber, default -1) is read from ServerDataRef (+0x2D0) in slot 195. Team colors come from
// NOTE:   ModuleSlot->TicketManager->TeamColors (slot 195) and ModuleSlot->ModuleState->OnTeamColorsChanged (slot 199). For TeamID 1 the
// NOTE:   broadcast swaps the colors (Secondary, Primary); TeamID <= 0 uses TeamColors[0] in order.
#include "UTeamBasedComponent.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UModuleState.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(ULuauBehavior) == 0x450, "ULuauBehavior shipping size 0x450");
static_assert(STRUCT_OFFSET(UTeamBasedComponent, TeamColorsChanged) == 0x450, "shipping 0x450");
static_assert(STRUCT_OFFSET(UTeamBasedComponent, TeamID) == 0x460, "shipping 0x460");
static_assert(sizeof(UTeamBasedComponent) == 0x470, "UTeamBasedComponent shipping size 0x470");
#endif

// 0x14538c500: ULuauBehavior() 0x1446c0250, TeamID = -1, TeamColorsChanged zeroed (default), ComponentName (+0x360) = FString(ANSI) move-assigned.
UTeamBasedComponent::UTeamBasedComponent()
{
	TeamID = -1;
	ComponentName = FString("teamBasedComponent");
}

// slot 119, 0x14539ee20: jmp ULuauBehavior::EndPlay.
void UTeamBasedComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// slot 195, 0x1453add30 (no Super call).
void UTeamBasedComponent::LuauSlot195_OnGameDataChanged()
{
	float NewTeamID;
	{
		// 0x14463fe20 on ServerDataRef (+0x2D0), bSkipCache = false. The value is read without an IsSet check, through the node's record (inlined:
		// pool 0 -> StoreData +0x1B0, else +0x198; record +0x08 = node; FNetworkedNumber +0x38). The optional is destroyed before the compare.
		TOptional<FNetVarRef> Ref = ServerDataRef.FindLeaf(FName("default__teamID"), false);
		const FNetVarId& Id = Ref.GetValue().Id;
		NewTeamID = static_cast<FNetworkedNumber*>((Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node)->Value;
	}
	if ((float)TeamID != NewTeamID)
	{
		TeamID = (int32)NewTeamID;
		if (ModuleSlot != nullptr)
		{
			if (ModuleSlot->TicketManager != nullptr)
			{
				UpdateTeamColors(ModuleSlot->TicketManager->TeamColors); // copied into the by-value parameter (0x141c19370 + memcpy 28 * Num)
			}
		}
	}
}

// slot 199, 0x1453929e0
void UTeamBasedComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	// ModuleSlot (+0x448) -> ModuleState (+0x300) -> OnTeamColorsChanged (+0x6B8), no null checks. Inlined TMulticastDelegate::Add of a lambda
	// delegate (0x20-byte instance: vtable 0x148557178, handle +0x10, captured this +0x18); the handle is discarded.
	ModuleSlot->ModuleState->OnTeamColorsChanged.AddLambda([this](const TArray<FTeamColor>& TeamColors)
	{
		UpdateTeamColors(TeamColors); // 0x14537f290: copies the array, then calls 0x1453a2880
	});
}

// slot 202, 0x1453a4110: jmp ULuauBehavior 0x1446e4b00.
void UTeamBasedComponent::LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot202_ApplyDefaults(Defaults, Properties);
}

// slot 203, 0x1453a8130
void UTeamBasedComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot203_BuildDefaults(Defaults); // 0x1446e56d0
	// Malloc 0x48 (null-checked new) with the FNetworkedNumber ctor inlined (0x14464c150 type 3, vtable 0x148021310, +0x3C = 0, +0x38 = -1.0f, isnan).
	FNetworkedNumber* Node = new FNetworkedNumber(FName("default__teamID"), -1.0f);
	NetVarTrackNumberAllocation(Node); // 0x144647db0
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node)); // +0x88
	Defaults->ChildIndices.Add(Node->Name, Index); // +0x38, 0x141031ca0
}

// 0x1453a2880. TeamID <= 0: Broadcast(TeamColors[0].Primary, TeamColors[0].Secondary) if Num() > 0. TeamID == 1: Broadcast(TeamColors[1].Secondary,
// TeamColors[1].Primary) if Num() > 1 (index computed from TeamID, 0x1453a2932). FLinearColor(FColor) inlined (sRGB table 0x1494bbde0, A / 255).
// Broadcast = 0x145342090 (ProcessMulticastDelegate 0x14134dc20).
void UTeamBasedComponent::UpdateTeamColors(TArray<FTeamColor> TeamColors)
{
	if (TeamID <= 0)
	{
		if (TeamColors.Num() > 0)
		{
			TeamColorsChanged.Broadcast(FLinearColor(TeamColors[0].Primary), FLinearColor(TeamColors[0].Secondary));
		}
	}
	else if (TeamID == 1)
	{
		if (TeamColors.Num() > TeamID)
		{
			TeamColorsChanged.Broadcast(FLinearColor(TeamColors[TeamID].Secondary), FLinearColor(TeamColors[TeamID].Primary));
		}
	}
}
