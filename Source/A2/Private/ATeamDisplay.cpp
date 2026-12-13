// NOTE: (mc #55) NOT complete (see "left"), so no @reconstructed marker (the earlier one was premature).
// NOTE: done: ctor (0x14538a0d0), BeginPlay (slot 114, 0x145395180) with its ModuleState-ready lambda (invoker 0x1453979D0 -> body
// NOTE:   0x14538eac0; the earlier "0x1453979c0" was 0x10 low, the old selector-base bug), EndPlay (slot 115, 0x14539eb80; shipping does NOT
// NOTE:   call AActor::EndPlay), non-reflected layout (asserted below).
// NOTE: ctor FIX: the subobject names are the ANSI literals "objectPrefabComponent" / "displayText" / "teamName" (FName_Ansi; they match the
// NOTE:   cooked BP_TeamDisplay CDO subobjects in cdo_subobjects.json). The old "teamDisplay" / "teamNameText" were wrong ("teamDisplay" is
// NOTE:   the LuauClassName literal stored at +0x2C0).
// NOTE: Lambda Execute bodies: ModuleState +0x760 -> 0x14538dfd0 (instance vtable 0x1485572B0); +0x6B8 and +0x6E8 share the ICF'd
// NOTE:   instance vtable 0x148557318 whose Execute 0x14539f120 is `UpdateColors impl 0x1453caf60`; +0x700 -> 0x14539f340 (TicketManager = null).
#include "ATeamDisplay.h"
#include "A2LuauClasses.h"
#include "AModuleSlot.h"
#include "UModuleState.h"
#include "UPrefabComponent.h"
#include "UAxTextRenderComponent.h"
#include "ATicketManager.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ATeamDisplay, LuauClassName) == 0x2C0, "ATeamDisplay::LuauClassName +0x2C0");
static_assert(STRUCT_OFFSET(ATeamDisplay, TeamDisplayStringsChangedHandle) == 0x2C8, "ATeamDisplay +0x2C8 (EndPlay 0x14539eb80)");
static_assert(STRUCT_OFFSET(ATeamDisplay, TicketManagerSpawnedHandle) == 0x2D0, "ATeamDisplay +0x2D0 (EndPlay 0x14539eb80)");
static_assert(STRUCT_OFFSET(ATeamDisplay, TicketManagerRemovedHandle) == 0x2D8, "ATeamDisplay +0x2D8 (EndPlay 0x14539eb80)");
static_assert(STRUCT_OFFSET(ATeamDisplay, ObjectPrefabComp) == 0x2E0, "ATeamDisplay::ObjectPrefabComp 0x2E0");
static_assert(STRUCT_OFFSET(ATeamDisplay, Unknown2E8) == 0x2E8, "ATeamDisplay +0x2E8");
static_assert(STRUCT_OFFSET(ATeamDisplay, TicketManager) == 0x2F8, "ATeamDisplay::TicketManager 0x2F8");
static_assert(STRUCT_OFFSET(ATeamDisplay, DisplayText) == 0x300, "ATeamDisplay::DisplayText 0x300");
static_assert(STRUCT_OFFSET(ATeamDisplay, TeamNameText) == 0x308, "ATeamDisplay::TeamNameText 0x308");
static_assert(STRUCT_OFFSET(ATeamDisplay, TeamDisplay) == 0x310, "ATeamDisplay::TeamDisplay 0x310");
static_assert(STRUCT_OFFSET(ATeamDisplay, Unknown318) == 0x318, "ATeamDisplay +0x318");
static_assert(STRUCT_OFFSET(ATeamDisplay, Unknown320) == 0x320, "ATeamDisplay +0x320 TSet");
static_assert(STRUCT_OFFSET(ATeamDisplay, Unknown370) == 0x370, "ATeamDisplay +0x370");
static_assert(STRUCT_OFFSET(ATeamDisplay, TeamIndex) == 0x378, "ATeamDisplay::TeamIndex 0x378");
static_assert(sizeof(ATeamDisplay) == 0x380, "ATeamDisplay shipping size 0x380");
#endif

// 0x14538a0d0 (FObjectInitializer forwarded). Member init: LuauClassName "teamDisplay", +0x2C8..+0x2D8 / +0x2E8 / +0x2F0 / +0x318 zeroed,
// default TSet at +0x320, +0x370 = 0. SetMobility is vtable +0x5A8 with 0 (Static).
ATeamDisplay::ATeamDisplay(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ObjectPrefabComp = CreateDefaultSubobject<UPrefabComponent>("objectPrefabComponent");
	SetRootComponent(ObjectPrefabComp);
	ObjectPrefabComp->SetMobility(EComponentMobility::Static);

	DisplayText = CreateDefaultSubobject<UAxTextRenderComponent>("displayText");
	DisplayText->SetMobility(EComponentMobility::Static);
	DisplayText->SetupAttachment(ObjectPrefabComp);

	TeamNameText = CreateDefaultSubobject<UAxTextRenderComponent>("teamName");
	TeamNameText->SetMobility(EComponentMobility::Static);
	TeamNameText->SetupAttachment(ObjectPrefabComp);

	PrimaryActorTick.bCanEverTick = false; // byte +0x3A &= ~2
}

// slot 114, 0x145395180. The slot is passed to CallWhenModuleStateReady 0x1446dd8f0 without a null check (as shipping does).
void ATeamDisplay::BeginPlay()
{
	AModuleSlot* Slot = Cast<AModuleSlot>(GetAttachParentActor()); // 0x1435045b0
	// TFunction functor vtable 0x14733D608, invoker 0x1453979D0 -> body 0x14538eac0 (captures this).
	Slot->CallWhenModuleStateReady([this](UModuleState* State)
	{
		// State +0x760 (instance vtable 0x1485572B0, Execute -> 0x14538dfd0); handle -> +0x2C8
		TeamDisplayStringsChangedHandle = State->OnTeamDisplayStringsChanged.AddLambda([this](const TArray<FString>& TeamDisplayStrings)
		{
			GetWorld(); // result unused in shipping
			if (TeamIndex >= 0 && TeamIndex < TeamDisplayStrings.Num()) // TeamIndex +0x378
			{
				const FString DisplayString = TeamDisplayStrings[TeamIndex];
				if (DisplayText != nullptr) // +0x300
				{
					DisplayText->SetText(FText::FromString(DisplayString)); // UTextRenderComponent::SetText
				}
			}
			UpdateColors(); // impl 0x1453caf60
		});
		// State +0x6B8: the returned handle is discarded in shipping (never removed).
		State->OnTeamColorsChanged.AddLambda([this](const TArray<FTeamColor>& TeamColors)
		{
			UpdateColors(); // Execute 0x14539f120 -> impl 0x1453caf60
		});
		// State +0x6E8; handle -> +0x2D0
		TicketManagerSpawnedHandle = State->OnTicketManagerSpawned.AddLambda([this](ATicketManager* Manager)
		{
			UpdateColors(); // same ICF'd Execute 0x14539f120
		});
		// State +0x700; handle -> +0x2D8
		TicketManagerRemovedHandle = State->OnTicketManagerRemoved.AddLambda([this]()
		{
			TicketManager = nullptr; // Execute 0x14539f340: +0x2F8 = 0
		});
	});
	Super::BeginPlay(); // tail jmp AActor::BeginPlay 0x1434f65a0
}

// slot 115, 0x14539eb80. Shipping returns without calling AActor::EndPlay.
void ATeamDisplay::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (AModuleSlot* Slot = Cast<AModuleSlot>(GetAttachParentActor()))
	{
		if (Slot->ModuleState != nullptr) // +0x300, re-read for every removal
		{
			if (TeamDisplayStringsChangedHandle.IsValid())
			{
				Slot->ModuleState->OnTeamDisplayStringsChanged.Remove(TeamDisplayStringsChangedHandle); // +0x760, 0x140fed760
				TeamDisplayStringsChangedHandle.Reset();
			}
			if (TicketManagerSpawnedHandle.IsValid())
			{
				Slot->ModuleState->OnTicketManagerSpawned.Remove(TicketManagerSpawnedHandle); // +0x6E8
				TicketManagerSpawnedHandle.Reset();
			}
			if (TicketManagerRemovedHandle.IsValid())
			{
				Slot->ModuleState->OnTicketManagerRemoved.Remove(TicketManagerRemovedHandle); // +0x700
				TicketManagerRemovedHandle.Reset();
			}
		}
	}
}

// native thunk 0x14534d900
void ATeamDisplay::BindLuauClasses(ULuauVM* luauVM)
{
	// _G.teamDisplay with "getTeamDisplay" returning the instance (shipping closures over the class table)
	A2LuauClasses::ClassWithInstanceGetter(luauVM, "teamDisplay", "getTeamDisplay", ATeamDisplay::StaticClass());
}

// native thunk 0x1453563c0, impl 0x1453caf60
void ATeamDisplay::UpdateColors()
{
	AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()); // 0x1455645b0
	if (Slot == nullptr || Slot->TicketManager == nullptr || Slot->ModuleState == nullptr || Slot->ModuleState->ConfigRef.Holder == nullptr)
	{
		return;
	}
	TicketManager = Slot->TicketManager; // +0x2F8 = slot +0x438
	if (TeamIndex < 0 || TeamIndex >= TicketManager->TeamColors.Num()) // +0x378
	{
		return;
	}
	if (DisplayText != nullptr && TeamNameText != nullptr)
	{
		const FTeamColor Color = TicketManager->TeamColors[TeamIndex]; // 28-byte element
		DisplayText->SetTextRenderColor(Color.Primary);
		TeamNameText->SetTextRenderColor(Color.Primary);
		const TCHAR* Suffix = TeamIndex != 0 ? TEXT(" (Away)") : TEXT(" (Home)");
		// the gamemode config's "Team0Name" / "Team1Name" (module state +0xE8)
		FString ConfigName;
		if (TOptional<FNetVarRef> NameRef = Slot->ModuleState->ConfigRef.FindLeaf(FName(TeamIndex == 1 ? TEXT("Team1Name") : TEXT("Team0Name")), false))
		{
			const FNetVarRef& Ref = NameRef.GetValue();
			const FNetworkedVariable* Node = (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
			if (Node != nullptr && Node->Type == GNetVarTypeId_String)
			{
				ConfigName = static_cast<const FNetworkedString*>(Node)->Value;
			}
		}
		if (!ConfigName.IsEmpty())
		{
			TeamNameText->SetText(FText::FromString(ConfigName + Suffix)); // 0x14588e450
		}
		else if (Color.TeamName == FName("NoPreference"))
		{
			TeamNameText->SetText(FText::FromString(TeamIndex != 0 ? TEXT("Away Team") : TEXT("Home Team")));
		}
		else
		{
			TeamNameText->SetText(FText::FromString(Color.TeamName.ToString() + Suffix));
		}
	}
	TicketManager->TeamDisplays.AddUnique(this); // manager +0x3B0
}
