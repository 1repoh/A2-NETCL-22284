// NOTE: mc helper #30. NOT @reconstructed: BindLuauClasses and the AModuleSlot/UModuleState wiring in BeginPlay/EndPlay are TODO.
// NOTE: Real: ctor 0x14538a4b0 (FObjectInitializer forwarded, ictor 0x1453588b0), UpdateColors 0x1453cb5b0, OnDisplayChanged 0x1453af090,
// NOTE:   SetDisplayVisible 0x1453c0cd0; BeginPlay (slot 114, 0x145395210) and EndPlay (slot 115, 0x14539ec60) partly.
// NOTE:   Dtor 0x145361940 compiler-generated. I-sides ILuauPlugin (+0x298, 0x148551F08) and IImGuiDebuggable (+0x2A0): defaults only.
// NOTE: TODO (blocked):
// NOTE:   (1) BindLuauClasses 0x145396360: Luau C API (lua_getfield "_G", class table "whitelistDisplay", getter 0x14537ee00 returns +0x300,
// NOTE:       "getWhitelistDisplay" closure 0x145385840). No Luau library in the project (Theo blocker (C)).
// NOTE:   (2) BeginPlay: 0x1446dd8f0 = AModuleSlot "when ModuleState is ready" (calls the TFunction now if Slot->ModuleState, else queues it in
// NOTE:       Slot +0x308, 64-byte entries); the lambda 0x1453979e0 -> 0x14538ef60. Not declared on AModuleSlot. The ready branch reads
// NOTE:       UModuleState +0x2D2 (bool) and +0x2D8 (TArray<FString>), not declared on UModuleState.
// NOTE:   (3) EndPlay: Slot->ModuleState native multicast +0x748 .Remove(ModuleStateHandle) (0x140fed760), not declared.
// NOTE: Findings: 0x140fc7ec0 = FString::ParseIntoArray, 0x14383aab0 = UTextRenderComponent::SetTextRenderColor; the Team1 text shows
// NOTE:   list [0] and Team0 shows list [1] (shipping order). Original source A2\Source\A2\Private\...\WhitelistDisplay.cpp.
#include "AWhitelistDisplay.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "UAxTextRenderComponent.h"
#include "Components/SceneComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AWhitelistDisplay, ImGuiRegistration) == 0x2A8, "AWhitelistDisplay IImGuiDebuggable +0x2A0: ImGuiRegistration +0x2A8");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, LuauClassName) == 0x2C0, "AWhitelistDisplay::LuauClassName +0x2C0");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, ModuleStateHandle) == 0x2C8, "AWhitelistDisplay::ModuleStateHandle +0x2C8");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, RootScene) == 0x2E0, "AWhitelistDisplay::RootScene +0x2E0");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, TicketManager) == 0x2E8, "AWhitelistDisplay::TicketManager +0x2E8");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, Team0DisplayText) == 0x2F0, "AWhitelistDisplay::Team0DisplayText +0x2F0");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, Team1DisplayText) == 0x2F8, "AWhitelistDisplay::Team1DisplayText +0x2F8");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, WhitelistDisplay) == 0x300, "AWhitelistDisplay::WhitelistDisplay +0x300");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, Unknown310) == 0x310, "AWhitelistDisplay::Unknown310 +0x310");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, Unknown360) == 0x360, "AWhitelistDisplay::Unknown360 +0x360");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, TeamIndex) == 0x368, "AWhitelistDisplay::TeamIndex +0x368");
static_assert(sizeof(AWhitelistDisplay) == 0x370, "AWhitelistDisplay shipping size 0x370");
#endif

// 0x14538a4b0
AWhitelistDisplay::AWhitelistDisplay(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootScene->SetMobility(EComponentMobility::Movable);
	SetRootComponent(RootScene);

	Team0DisplayText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("displayText"));
	Team0DisplayText->SetMobility(EComponentMobility::Movable);
	Team0DisplayText->SetupAttachment(RootScene);

	Team1DisplayText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("display2Text"));
	Team1DisplayText->SetMobility(EComponentMobility::Movable);
	Team1DisplayText->SetupAttachment(RootScene);

	PrimaryActorTick.bCanEverTick = false;
}

// slot 114, 0x145395210
void AWhitelistDisplay::BeginPlay()
{
	Super::BeginPlay();
	AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner());
	// TODO(ida 0x1446dd8f0): Slot->(when ModuleState ready)([this](UModuleState* State) { 0x14538ef60(this, State); }) - see NOTE (2).
	//   Shipping passes Slot without a null check.
	if (Slot->ModuleState)
	{
		UpdateColors();
		// TODO(ida 0x145395210): OnDisplayChanged(ModuleState +0x2D2 (bool), copy of ModuleState +0x2D8 (TArray<FString>)) - fields not declared.
	}
	else
	{
		SetDisplayVisible(false);
	}
}

// slot 115, 0x14539ec60
void AWhitelistDisplay::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()))
	{
		if (Slot->ModuleState && ModuleStateHandle.IsValid())
		{
			// TODO(ida 0x140fed760): Slot->ModuleState-><native multicast +0x748>.Remove(ModuleStateHandle) - see NOTE (3).
			ModuleStateHandle.Reset();
		}
	}
	Super::EndPlay(EndPlayReason);
}

// 0x1453c0cd0
void AWhitelistDisplay::SetDisplayVisible(bool bVisible)
{
	if (RootScene)
	{
		RootScene->SetVisibility(bVisible, true);
		RootScene->SetHiddenInGame(!bVisible, true);
	}
	if (Team0DisplayText && Team1DisplayText)
	{
		Team0DisplayText->SetHiddenInGame(!bVisible, true);
		Team1DisplayText->SetHiddenInGame(!bVisible, true);
	}
}

// native thunk 0x14537e550, impl 0x145396360
void AWhitelistDisplay::BindLuauClasses(ULuauVM* luauVM)
{
	// TODO(ida 0x145396360): Luau binding of "whitelistDisplay" / "getWhitelistDisplay" - see NOTE (1).
}

// native thunk 0x14537e8f0, impl 0x1453af090
void AWhitelistDisplay::OnDisplayChanged(bool bUseWhitelist, const TArray<FString>& WhitelistStrings)
{
	if (!bUseWhitelist)
	{
		SetDisplayVisible(false);
		return;
	}
	if (!RootScene->IsVisible())
	{
		SetDisplayVisible(true);
	}

	TArray<FString> List0;
	TArray<FString> List1;
	FString Text0;
	FString Text1;
	WhitelistStrings[0].ParseIntoArray(List0, TEXT(","), true);
	WhitelistStrings[1].ParseIntoArray(List1, TEXT(","), true);
	for (const FString& Entry : List0)
	{
		FString Name = Entry;
		if (Name.Len() > 14)
		{
			Name = Name.Left(12) + FString("...");
		}
		Text0 += Name + FString(TEXT("\n"));
	}
	for (const FString& Entry : List1)
	{
		FString Name = Entry;
		if (Name.Len() > 14)
		{
			Name = Name.Left(12) + FString("...");
		}
		Text1 += Name + FString(TEXT("\n"));
	}

	if (Team1DisplayText)
	{
		if (Text0.IsEmpty())
		{
			Team1DisplayText->SetText(FText::FromString(FString("empty")));
		}
		else
		{
			Team1DisplayText->SetText(FText::FromString(Text0));
		}
	}
	if (Team0DisplayText)
	{
		if (Text1.IsEmpty())
		{
			Team0DisplayText->SetText(FText::FromString(FString("empty")));
		}
		else
		{
			Team0DisplayText->SetText(FText::FromString(Text1));
		}
	}
}

// native thunk 0x14537edd0, impl 0x1453cb5b0
void AWhitelistDisplay::UpdateColors() const
{
	if (TicketManager)
	{
		if (Team1DisplayText)
		{
			Team1DisplayText->SetTextRenderColor(TicketManager->TeamColors[0].Primary); // 0x14383aab0
		}
		if (Team0DisplayText)
		{
			Team0DisplayText->SetTextRenderColor(TicketManager->TeamColors[1].Primary);
		}
	}
}
