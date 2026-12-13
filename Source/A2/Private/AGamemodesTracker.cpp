// @reconstructed
// NOTE: mc helper #30 + #35. All own code real.
// NOTE: Real: ctor 0x1453899b0 (FObjectInitializer forwarded, ictor 0x14531cef0), GetLifetimeReplicatedProps (slot 62, 0x1453a0e00),
// NOTE:   BeginPlay (slot 114, 0x145394190), Tick (slot 158, 0x1453c7010), UpdatePlayerCounts 0x1453b4480 (timer callback),
// NOTE:   ConvertSlotIDToName 0x145398a50, GlobalGetGamemodesInfo 0x1453a2330, OnRep_TrackedModes (empty: thunk calls the shared empty body).
// NOTE:   Slot 84 ValidateGeneratedRepEnums is UHT-generated; dtor 0x14531d390 compiler-generated.
// NOTE: Tick reads the per-world list through ATicketManager::GetTicketManagers (0x144723380, registry 0x14957EDD0, declared by mc #35
// NOTE:   in SandboxEngine). The registry writers live in ATicketManager (OnRep_ModuleSlot lambda 0x1447192c0, EndPlay 0x14471f060), which
// NOTE:   are not reconstructed yet, so the list stays empty in this build until that owner lands them.
// NOTE: Findings: original source A2\Source\A2\Private\Gamemodes\GamemodesTracker.cpp (lines 63, 140). The static TWeakObjectPtr 0x149C59130 is
// NOTE:   set by BeginPlay. ConvertSlotIDToName's impl frees its argument, so the original took FString by value (reflection declares const&).
// NOTE:   UpdatePlayerCounts uses TMap::FindChecked (no null check on a missing key in shipping) and ends with ForceNetUpdate (vtable +0x6C8).
#include "AGamemodesTracker.h"
#include "ATicketManager.h"
#include "AModuleSlot.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Net/UnrealNetwork.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AGamemodesTracker, TimeSinceBeginPlay) == 0x298, "AGamemodesTracker::TimeSinceBeginPlay +0x298");
static_assert(STRUCT_OFFSET(AGamemodesTracker, bTrackedModesBuilt) == 0x29C, "AGamemodesTracker::bTrackedModesBuilt +0x29C");
static_assert(STRUCT_OFFSET(AGamemodesTracker, LastTicketManagerCount) == 0x2A0, "AGamemodesTracker::LastTicketManagerCount +0x2A0");
static_assert(STRUCT_OFFSET(AGamemodesTracker, UpdatePlayerCountsTimer) == 0x2A8, "AGamemodesTracker::UpdatePlayerCountsTimer +0x2A8");
static_assert(STRUCT_OFFSET(AGamemodesTracker, ticketManagers) == 0x2B0, "AGamemodesTracker::ticketManagers +0x2B0");
static_assert(STRUCT_OFFSET(AGamemodesTracker, trackedModes) == 0x300, "AGamemodesTracker::trackedModes +0x300");
static_assert(sizeof(AGamemodesTracker) == 0x310, "AGamemodesTracker shipping size 0x310");
#endif

namespace
{
	// shipping global 0x149C59130, set in BeginPlay, read by GlobalGetGamemodesInfo.
	static TWeakObjectPtr<AGamemodesTracker> GGamemodesTracker;
}

// 0x1453899b0
AGamemodesTracker::AGamemodesTracker(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bReplicates = true;
	bAlwaysRelevant = true;
	PrimaryActorTick.bCanEverTick = true;
}

void AGamemodesTracker::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AGamemodesTracker, trackedModes);
}

// slot 114, 0x145394190
void AGamemodesTracker::BeginPlay()
{
	Super::BeginPlay();
	GGamemodesTracker = this;
	if (GetLocalRole() != ROLE_Authority)
	{
		return;
	}
	GetWorldTimerManager().SetTimer(UpdatePlayerCountsTimer, this, &AGamemodesTracker::UpdatePlayerCounts, 10.0f, true); // 0x143fcc4a0, first delay -1
}

// slot 158, 0x1453c7010
void AGamemodesTracker::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (GetLocalRole() != ROLE_Authority)
	{
		return;
	}
	if (TimeSinceBeginPlay < 5.0f)
	{
		TimeSinceBeginPlay += DeltaSeconds;
		return;
	}

	TArray<ATicketManager*> TicketManagers = ATicketManager::GetTicketManagers(GetWorld()); // 0x144723380
	if (LastTicketManagerCount != TicketManagers.Num())
	{
		UE_LOG(LogTemp, Display, TEXT("New TM count detected, rebuilding trackedModes!"));
		ticketManagers.Empty();
		trackedModes.Empty();
		for (int32 Index = 0; Index < TicketManagers.Num(); ++Index)
		{
			ATicketManager* TicketManager = TicketManagers[Index];
			if (TicketManager && TicketManager->SlotID.Len() > 0)
			{
				ticketManagers.Add(TicketManager->SlotID, TicketManager); // 0x14117e7f0
			}
		}
		for (const TPair<FString, TObjectPtr<ATicketManager>>& Pair : ticketManagers)
		{
			FGamemodeInfo Info;
			Info.slotID = Pair.Key;
			if (AModuleSlot* ModuleSlot = Pair.Value->ModuleSlot)
			{
				Info.slotIDPrefix = ModuleSlot->SlotIDPrefix; // +0x408
				Info.VisibleName = ModuleSlot->VisibleName;   // +0x3A0
			}
			else
			{
				Info.slotIDPrefix = FString("Error_");
				Info.VisibleName = FString("Not Loaded On Server");
			}
			trackedModes.Add(Info);
		}
		UpdatePlayerCounts();
		LastTicketManagerCount = TicketManagers.Num();
		bTrackedModesBuilt = true;
	}
}

// 0x1453b4480 (timer callback, 10 s looping; also called after each rebuild)
void AGamemodesTracker::UpdatePlayerCounts()
{
	for (int32 Index = 0; Index < trackedModes.Num(); ++Index)
	{
		ATicketManager* TicketManager = ticketManagers.FindChecked(trackedModes[Index].slotID); // 0x1410023d0, no null check on the pair
		if (TicketManager)
		{
			trackedModes[Index].currentPlayers = 0;
			trackedModes[Index].maxPlayers = 0;
			for (int32 Team = 0; Team < TicketManager->TeamSizes.Num(); ++Team)
			{
				trackedModes[Index].currentPlayers += TicketManager->TeamSizes[Team];
			}
			for (int32 Team = 0; Team < TicketManager->MaxTeamSizes.Num(); ++Team)
			{
				trackedModes[Index].maxPlayers += TicketManager->MaxTeamSizes[Team];
			}
		}
	}
	ForceNetUpdate();
}

// native thunk 0x14531df50, impl 0x145398a50 (case-insensitive compares against ANSI literals, FPlatformString::Stricmp 0x140ff4540)
FString AGamemodesTracker::ConvertSlotIDToName(const FString& slotID)
{
	if (slotID == "Jakeball_ArenaCentral_876948288")
	{
		return FString("Plaza Stadium");
	}
	if (slotID == "Jakeball_90479250")
	{
		return FString("Plaza East");
	}
	if (slotID == "Jakeball_2129250091")
	{
		return FString("Plaza West");
	}
	if (slotID == "Jakeball_1440032419")
	{
		return FString("Complex East");
	}
	if (slotID == "Jakeball_785478998")
	{
		return FString("Complex West");
	}
	if (slotID == "Jakeball_2033155888")
	{
		return FString("The Dungeon");
	}
	return FString(slotID == "Jakeball_240767331" ? "Stadium Prime" : "");
}

// native thunk 0x14531ea60, impl 0x1453a2330
TArray<FGamemodeInfo> AGamemodesTracker::GlobalGetGamemodesInfo()
{
	if (GGamemodesTracker.IsValid()) // 0x14138c260
	{
		return GGamemodesTracker.Get()->trackedModes;
	}
	UE_LOG(LogTemp, Error, TEXT("No GamemodesTracker in scene, cannot return GamemodesInfo!"));
	return TArray<FGamemodeInfo>();
}

// native thunk 0x1452e3e80: calls the shared empty body 0x140f9a450.
void AGamemodesTracker::OnRep_TrackedModes()
{
}
