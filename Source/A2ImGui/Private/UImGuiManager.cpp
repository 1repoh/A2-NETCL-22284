// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: Original source file: A2\Source\A2ImGui\Private\ImGuiManager.cpp (UE_LOG records 0x148010050 line 251, 0x1480102e0 line 1549).
// NOTE: ToggleImGui 0x1445c3e50 (added for AVRPlayerController) is real, vendor "ImGui" module property writes included.
// NOTE: Window tree (2026-12-07): RegisterWindow 0x1445c1f80, UnregisterWindow 0x1445c4090, OpenWindow 0x1445c1040, ToggleWindow
// NOTE:   0x1445c3fc0, open/close 0x1445c0f90 / 0x1445c04c0, SaveEnabledWindows 0x1445c3660, the menu bar / window drawing of 0x1445c0550
// NOTE:   (menu 0x1445c3380, window 0x1445c2aa0, preview 0x1445c1b00), Tick 0x1445c3b10, and the window parts of Initialize 0x1445c1240 /
// NOTE:   Deinitialize 0x1445c00a0 are real. Layout: +0xD0 OpenWindows, +0xE0 WindowsByPath, +0x130 RootWindow (0x260-byte records),
// NOTE:   +0x700 ClosedWindows, +0x72C.. frame-time ring (ctor 0x1445b83e0).
// NOTE:   Vendor module (IDI-Systems/UnrealImGui 2995b10 "ImGui", staged 2026-12-07 on A2's Dear ImGui 1.90.6, NetImgui disabled): the world
// NOTE:   delegate binding 0x1445c38b0 (SetRemoteDrawing) and the module input properties 0x1445c1110 are real. Not reconstructed: the NetImgui remote-client bars/keys and A2 fork module
// NOTE:   virtuals, and the +0x48 panel list of 0x1445c0550. The font registration (embedded FontAwesome / proggyTiny data in
// NOTE:   A2ImGuiFontData.inl) is real.
// NOTE: (mc helper #36) IImGuiDebuggable registration: RegisterDebuggable 0x1445c1d30 and DeregisterDebuggable 0x1445c0320 are real.
// NOTE:   Finding: the pending-debuggable list 0x149C07750 is drained by Tick and pruned by DeregisterDebuggable, but nothing in the
// NOTE:   shipping binary adds to it (xrefs: 0x1445c032e, Tick 0x1445c3b10, atexit 0x1472b0610 only), so no debuggable is ever registered
// NOTE:   in shipping and ImGuiPathAnsi stays null.
// NOTE:   ImGui::InputText(const char*, int32, FString&, ...) 0x1445c56b0 (A2ImGui FString wrapper) is real, Dear ImGui calls included
// NOTE:   (ImGui module).
// NOTE: Windows are drawn by the vendor module's world delegate (0x1445c0f80 -> 0x1445c0550(this, false)); NetImgui mode (drawn from Tick)
// NOTE:   is not available (NetImgui disabled).
#include "UImGuiManager.h"
#include "UImGuiDebuggable.h"
#include "Engine/World.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "ImGuiModule.h"
#include "ImGuiModuleProperties.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformMisc.h"
#include "Misc/ConfigCacheIni.h"
#include "A2ImGuiFontData.inl"

// 0x149C07750 (TArray<IImGuiDebuggable*>): pending debuggables. Tick 0x1445c3b10 registers the ones of its world and drops CDOs;
// DeregisterDebuggable removes destroyed ones. No writer exists in the shipping binary.
static TArray<IImGuiDebuggable*> PendingDebuggables;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME && !UE_DETECT_DELEGATES_RACE_CONDITIONS
static_assert(STRUCT_OFFSET(UImGuiManager, Pad_0040) == 0x40, "UImGuiManager::Pad_0040 +0x40 (UTickableWorldSubsystem end)");
static_assert(STRUCT_OFFSET(UImGuiManager, WindowPathsByOwner) == 0x80, "UImGuiManager::WindowPathsByOwner +0x80 (0x1445c03ae, 0x1445c03ca)");
static_assert(STRUCT_OFFSET(UImGuiManager, OpenWindows) == 0xD0, "UImGuiManager::OpenWindows +0xD0 (0x1445c3660)");
static_assert(STRUCT_OFFSET(UImGuiManager, WindowsByPath) == 0xE0, "UImGuiManager::WindowsByPath +0xE0 (0x1445c4090)");
static_assert(STRUCT_OFFSET(UImGuiManager, RootWindow) == 0x130, "UImGuiManager::RootWindow +0x130 (0x1445c1f80)");
static_assert(STRUCT_OFFSET(UImGuiManager, NetImguiPort) == 0x6E0, "UImGuiManager::NetImguiPort +0x6E0 (ctor 0x1445b83e0)");
static_assert(STRUCT_OFFSET(UImGuiManager, ClosedWindows) == 0x700, "UImGuiManager::ClosedWindows +0x700 (0x1445c04c0)");
static_assert(STRUCT_OFFSET(UImGuiManager, bImGuiDelegateBound) == 0x710, "UImGuiManager +0x710 (0x1445c38b0)");
static_assert(STRUCT_OFFSET(UImGuiManager, bLastWantTextInput) == 0x5C, "UImGuiManager +0x5C (0x1445c1110)");
static_assert(STRUCT_OFFSET(UImGuiManager, WorldDelegateHandle) == 0x718 && sizeof(FImGuiDelegateHandle) == 0x10, "UImGuiManager +0x718 (0x1445c38b0)");
static_assert(STRUCT_OFFSET(UImGuiManager, bWorldDelegateSet) == 0x728, "UImGuiManager +0x728 (0x1445c38b0)");
static_assert(STRUCT_OFFSET(UImGuiManager, FrameTimeSamplesPerEntry) == 0x72C, "UImGuiManager +0x72C (Tick 0x1445c3b10)");
static_assert(STRUCT_OFFSET(UImGuiManager, FrameTimeAccumulator) == 0xB34, "UImGuiManager +0xB34 (Tick 0x1445c3b10)");
static_assert(sizeof(FImGuiWindowRecord) == 0x260, "FImGuiWindowRecord size 0x260 (0x1445c1f80 allocation)");
static_assert(STRUCT_OFFSET(FImGuiWindowRecord, Children) == 0x208, "FImGuiWindowRecord::Children +0x208");
static_assert(STRUCT_OFFSET(FImGuiWindowRecord, Draw) == 0x220, "FImGuiWindowRecord::Draw +0x220");
static_assert(STRUCT_OFFSET(FImGuiWindowRecord, Instances) == 0x238, "FImGuiWindowRecord::Instances +0x238");
static_assert(STRUCT_OFFSET(FImGuiWindowRecord, Parent) == 0x258, "FImGuiWindowRecord::Parent +0x258");
static_assert(sizeof(FImGuiWindowInstance) == 0x18, "FImGuiWindowInstance size 0x18");
static_assert(sizeof(UImGuiManager) == 0xB40, "UImGuiManager size 0xB40");
#endif

// 0x149C078C0: the debug windows are shown (toggled by ToggleImGui, saved as "Showing" by 0x1445c3660, read by Initialize).
static bool GImGuiShowing = false;
// 0x149C078B8: the last initialized manager (Initialize 0x1445c1240). Only stored.
static UImGuiManager* GImGuiManager = nullptr;
// 0x149C078C1: set while 0x1445c0550 draws the menu bar and windows.
static bool GImGuiDrawingWindows = false;

namespace
{
	// "ImGuiWindows" section of GGameIni (qword 0x1496d88e8 = the "game-ini:" global of 0x143383420).
	const TCHAR* const ImGuiWindowsSection = TEXT("ImGuiWindows");

	// TCHAR -> ANSI copy into a record's 128-byte buffer (shipping: FTCHARToUTF8-style conversion + unbounded strcpy loop).
	void CopyToRecordString(char (&Dest)[128], const FString& Source)
	{
		FCStringAnsi::Strncpy(Dest, StringCast<ANSICHAR>(*Source).Get(), UE_ARRAY_COUNT(Dest));
	}

	// The FString key EnabledWindows entries are compared / saved with: FString(Path).Replace(" ", "_", IgnoreCase).
	FString MakeEnabledWindowKey(const char* Path)
	{
		return FString(Path).Replace(TEXT(" "), TEXT("_"), ESearchCase::IgnoreCase);
	}

	// 0x1445c5bb0 (A2ImGui helper): text in red (style colour ImGuiCol_Text = {1, 0, 0, 1}).
	void TextRed(const char* Text)
	{
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.f, 0.f, 0.f, 1.f));
		ImGui::Text("%s", Text);
		ImGui::PopStyleColor(1);
	}

	// Tooltip on a disabled menu item (0x1445c3380): IsItemHovered(DelayShort | AllowWhenDisabled) && BeginTooltip.
	void DisabledItemTooltip(const char* Text)
	{
		if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayShort | ImGuiHoveredFlags_AllowWhenDisabled) && ImGui::BeginTooltip())
		{
			ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.f);
			ImGui::TextUnformatted(Text);
			ImGui::PopTextWrapPos();
			ImGui::EndTooltip();
		}
	}

	void DeleteChildRecords(FImGuiWindowRecord& Record)
	{
		for (FImGuiWindowRecord* Child : Record.Children)
		{
			if (Child != nullptr)
			{
				DeleteChildRecords(*Child);
				for (FImGuiWindowInstance& Instance : Child->Instances)
				{
					delete Instance.Draw;
					delete Instance.Name;
				}
				delete Child;
			}
		}
		Record.Children.Empty();
	}
}

// slot of UWorldSubsystem::Initialize, 0x1445c1240
void UImGuiManager::Initialize(FSubsystemCollectionBase& Collection)
{
	UE_LOG(LogTemp, Log, TEXT("ImGuiManager Initialize")); // record 0x148010050 (Log)
	bWindowRegistrationEnabled = true; // +0x5B
	ResetWindowTree();                 // root = default record (0x1445beac0)
	GImGuiManager = this;              // 0x149C078B8
	Super::Initialize(Collection);     // 0x1434129a0
	NetImguiPort = 8889;               // +0x6E0
	GConfig->GetBool(ImGuiWindowsSection, TEXT("Showing"), GImGuiShowing, GGameIni);
	bImGuiDelegateBound = false;       // +0x710
	// The embedded fonts go into the vendor module's custom font map (GetProperties vslot +0x90; each only when its name is not there
	// yet, 0x1445c0020 adds), then the atlas is rebuilt (RebuildFontAtlas vslot +0x80, twice; shipping calls an ImGui accessor
	// 0x1444d4c10 in between and discards it). The configs are heap ImFontConfigs (0x90 B, ctor 0x14440f590) held by shared pointers.
	// NOTE: "FontAwesome" and "FontAwesome2" are merge fonts (MergeMode); IDI's module adds custom fonts after its six built-in ones, so
	// they merge into whichever font precedes them in the map's order (shipping's A2 module fork builds its own atlas).
	{
		FImGuiModuleProperties& Properties = FImGuiModule::Get().GetProperties();
		auto AddFont = [&Properties](const TCHAR* Name, const unsigned char* Data, int32 Size, float SizePixels, bool bMerge, const ImWchar* Ranges)
		{
			if (Properties.GetCustomFonts().Contains(FName(Name)))
			{
				return;
			}
			TSharedPtr<ImFontConfig> Config = MakeShared<ImFontConfig>();
			Config->FontData = const_cast<unsigned char*>(Data); // +0x00
			Config->FontDataSize = Size;                         // +0x08
			Config->FontDataOwnedByAtlas = false;                // +0x0C
			Config->SizePixels = SizePixels;                     // +0x14
			Config->PixelSnapH = true;                           // +0x20
			Config->GlyphOffset = ImVec2(0.f, 1.f);              // +0x2C / +0x30
			Config->MergeMode = bMerge;                          // +0x48
			if (Ranges != nullptr)
			{
				Config->GlyphRanges = Ranges;     // +0x38
				Config->GlyphMinAdvanceX = 15.f;  // +0x40
			}
			Properties.AddCustomFont(FName(Name), Config);
		};
		static const ImWchar FontAwesomeRanges[] = { 0xE005, 0xF8FF, 0 };      // 0x1480100a8
		static const ImWchar FontAwesome2Ranges[] = { 0xE005, 0xF8FF, 0 };     // 0x1480100b0
		AddFont(TEXT("FontAwesome"), GA2FontAwesomeData, sizeof(GA2FontAwesomeData), 13.f, true, FontAwesomeRanges);
		AddFont(TEXT("proggyTiny"), GA2ProggyTinyData, sizeof(GA2ProggyTinyData), 10.f, false, nullptr);
		AddFont(TEXT("FontAwesome2"), GA2FontAwesomeData, sizeof(GA2FontAwesomeData), 13.f, true, FontAwesome2Ranges); // looked up as "proggyTinyIcons"
		// RebuildFontAtlas (vslot +0x80), twice as shipping (an ImGui accessor 0x1444d4c10 between them, result discarded). The vendor module
		// keeps the replaced atlas (bitwise Swap) until its contexts have moved on and unlocks it before releasing it (Dear ImGui 1.90 keeps
		// an atlas Locked while a frame uses it; Plugins/UnrealImGui ImGuiContextManager.cpp).
		FImGuiModule::Get().RebuildFontAtlas();
		FImGuiModule::Get().RebuildFontAtlas();
	}
	SetRemoteDrawing(false); // 0x1445c38b0: binds the module's world delegate that draws the windows
}

// 0x1445c38b0. bRemote = NetImgui frames are drawn from Tick instead of the module's world delegate.
void UImGuiManager::SetRemoteDrawing(bool bRemote)
{
	FImGuiModule& Module = FImGuiModule::Get(); // FModuleManager::LoadModuleChecked("ImGui")
	// NOTE: shipping first calls an A2 fork virtual of the module (vslot +0xD0) with bRemote; IDI's FImGuiModule has no counterpart
	// (NetImgui glue, disabled in NetImguiLibrary.Build.cs).
	if (bRemote)
	{
		if (bWorldDelegateSet) // +0x728
		{
			Module.RemoveImGuiDelegate(WorldDelegateHandle); // vslot +0x58, handle +0x718
			bWorldDelegateSet = false;
		}
		// NOTE: shipping then hands the world to another A2 fork virtual (vslot +0x60, NetImgui context); not present in IDI's module.
	}
	else if (!bWorldDelegateSet)
	{
		// delegate = weak(this) + 0x1445c0f80, which calls DrawImGui(false); vslot +0x40 = AddWorldImGuiDelegate(World, Delegate)
		WorldDelegateHandle = Module.AddWorldImGuiDelegate(GetWorld(), FImGuiDelegate::CreateWeakLambda(this, [this]()
		{
			DrawImGui(false);
		}));
		bWorldDelegateSet = true;
	}
	bImGuiDelegateBound = bRemote; // +0x710
}

// 0x1445c1110 (end of DrawImGui): module input properties. While +0x5A is set ImGui gets all input (and the mouse cursor/click events are
// taken from the player controller); otherwise game input sharing follows ImGuiIO::WantTextInput (no sharing while typing).
void UImGuiManager::ApplyModuleInputProperties()
{
	FImGuiModuleProperties& Properties = FImGuiModule::Get().GetProperties(); // vslot +0x90
	if (bUnknown5A) // +0x5A
	{
		Properties.SetInputEnabled(true);            // +0
		Properties.SetKeyboardNavigationEnabled(true); // +1
		Properties.SetKeyboardInputShared(true);     // +3
		Properties.SetGamepadInputShared(true);      // +4
		Properties.SetMouseInputShared(true);        // +5
		if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) // 0x14403b600
		{
			// +0x54C &= ~0xB
			PlayerController->bShowMouseCursor = false;
			PlayerController->bEnableClickEvents = false;
			PlayerController->bEnableMouseOverEvents = false;
		}
		return;
	}
	const bool bWantTextInput = ImGui::GetIO().WantTextInput; // IO +0xCC (0x1444d4c10 = &GImGui->IO)
	if (bWantTextInput != bLastWantTextInput)
	{
		const bool bShare = bLastWantTextInput; // text input just ended -> share again; just started -> stop sharing
		Properties.SetKeyboardInputShared(bShare);
		Properties.SetGamepadInputShared(bShare);
		Properties.SetMouseInputShared(bShare);
		bLastWantTextInput = !bLastWantTextInput;
	}
}

// 0x1445c00a0
void UImGuiManager::Deinitialize()
{
	// NOTE: shipping first unbinds the +0x60 delegate list and, when NetImgui was used (+0x40 / +0x710), shuts NetImgui down (NetImgui is
	// disabled here). The module world delegate (+0x718) is removed:
	if (bWorldDelegateSet && FImGuiModule::IsAvailable())
	{
		FImGuiModule::Get().RemoveImGuiDelegate(WorldDelegateHandle);
	}
	bWorldDelegateSet = false;
	ResetWindowTree(); // root = default record (0x1445beac0)
	// Deviation: shipping does not call the parent here (bInitialized stays set); called so UTickableWorldSubsystem stops ticking us.
	Super::Deinitialize();
}

// Root reset of Initialize / Deinitialize. Shipping move-assigns a zeroed record over the root and leaks the child records (the map /
// open lists keep pointing at them); here the children are freed and every list referring to them is emptied (deviation).
void UImGuiManager::ResetWindowTree()
{
	DeleteChildRecords(RootWindow);
	RootWindow = FImGuiWindowRecord();
	WindowsByPath.Empty();
	OpenWindows.Empty();
	ClosedWindows.Empty();
}

// FTickableGameObject::Tick thunk 0x1445c3b10 (this - 0x30)
void UImGuiManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Pending debuggables: register the ones of this world; keep the others unless they are CDOs.
	TArray<IImGuiDebuggable*> Remaining;
	for (IImGuiDebuggable* Debuggable : PendingDebuggables)
	{
		UObject* Object = Debuggable != nullptr ? Debuggable->_getUObject() : nullptr; // vtable +0x08
		// NOTE: shipping dereferences Object unchecked (vtable +0x188 GetWorld); skipped when null here.
		if (Object == nullptr)
		{
			continue;
		}
		if (Object->GetWorld() == GetWorld())
		{
			RegisterDebuggable(Debuggable); // 0x1445c1d30
		}
		else if (!Object->HasAnyFlags(RF_ClassDefaultObject)) // ObjectFlags & 0x10
		{
			Remaining.Add(Debuggable);
		}
	}
	PendingDebuggables = MoveTemp(Remaining);

	// NOTE: when +0x710 is set shipping draws a NetImgui frame here (vendor module context swap, NetImgui::NewFrame, DrawImGui(true),
	// NetImgui::EndFrame) and resets the module's input sharing on first connection. NetImgui is disabled (NetImguiLibrary.Build.cs);
	// the windows are drawn by the module's world delegate (SetRemoteDrawing).

	// Frame-time ring (+0x72C..+0xB3B).
	if (++FrameTimeSampleCounter >= FrameTimeSamplesPerEntry)
	{
		FrameTimeSampleCounter = 0;
		FrameTimeHistory[FrameTimeHistoryIndex] = FrameTimeAccumulator / (float)FrameTimeSamplesPerEntry;
		FrameTimeAccumulator = 0.f;
		if (++FrameTimeHistoryIndex >= 256)
		{
			FrameTimeHistoryIndex = 0;
		}
	}
	FrameTimeAccumulator += DeltaTime;
}

bool UImGuiManager::IsShowingWindows()
{
	return GImGuiShowing;
}

// 0x1445c3e50
void UImGuiManager::ToggleImGui()
{
	// Every branch writes the vendor "ImGui" module's properties (FModuleManager LoadModuleChecked("ImGui") 0x141110160, vslot +0x90:
	// bytes 0 InputEnabled, 1 keyboard navigation, 3/4/5 keyboard/gamepad/mouse input shared).
	FImGuiModuleProperties& Properties = FImGuiModule::Get().GetProperties();
	if (bUnknown5A) // +0x5A
	{
		bUnknown5A = false;
		Properties.SetInputEnabled(true);
		Properties.SetKeyboardNavigationEnabled(true);
		Properties.SetKeyboardInputShared(true);
		Properties.SetGamepadInputShared(true);
		Properties.SetMouseInputShared(true);
		SaveEnabledWindows(); // 0x1445c3660
		if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) // 0x143f835a0 -> 0x14403b600
		{
			// +0x54C |= 0xB
			PlayerController->bShowMouseCursor = true;
			PlayerController->bEnableClickEvents = true;
			PlayerController->bEnableMouseOverEvents = true;
		}
		return;
	}
	GImGuiShowing = !GImGuiShowing;
	if (bImGuiDelegateBound) // +0x710
	{
		SetRemoteDrawing(false); // 0x1445c38b0(this, false): back to the module's world delegate
	}
	Properties.SetInputEnabled(GImGuiShowing);
	Properties.SetKeyboardNavigationEnabled(true);
	Properties.SetKeyboardInputShared(true);
	Properties.SetGamepadInputShared(true);
	Properties.SetMouseInputShared(true);
	SaveEnabledWindows(); // 0x1445c3660
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		// +0x54C bits 0, 1 and 3 = GImGuiShowing
		PlayerController->bShowMouseCursor = GImGuiShowing;
		PlayerController->bEnableClickEvents = GImGuiShowing;
		PlayerController->bEnableMouseOverEvents = GImGuiShowing;
	}
}

// 0x1445c1d30
void UImGuiManager::RegisterDebuggable(IImGuiDebuggable* Debuggable)
{
	if (Debuggable == nullptr)
	{
		return;
	}
	UObject* Object = Debuggable->_getUObject();
	if (Object == nullptr)
	{
		return;
	}
	UWorld* World = Object->GetWorld();
	if (World == nullptr)
	{
		return;
	}
	UImGuiManager* Manager = World->GetSubsystem<UImGuiManager>(); // 0x1445be300
	if (Manager == nullptr)
	{
		return;
	}

	// Raw delegate on I-vtable slot 2 (instance vtable 0x14733b4d0, method = vcall thunk 0x140fa09b0).
	FSimpleDelegate DrawDelegate = FSimpleDelegate::CreateRaw(Debuggable, &IImGuiDebuggable::Unknown_ImGuiSlot2);
	Debuggable->ImGuiPathAnsi = MakeUnique<FImGuiDebuggablePathAnsi>(*Debuggable->Unknown_ImGuiSlot3());
	Manager->RegisterWindow(Debuggable->ImGuiPathAnsi->Get(), Object, DrawDelegate, FImGuiWindowInstanceNameDelegate());
}

// 0x1445c0320
void UImGuiManager::DeregisterDebuggable(IImGuiDebuggable* Debuggable)
{
	PendingDebuggables.Remove(Debuggable); // 0x1411f7970
	if (Debuggable == nullptr)
	{
		return;
	}
	UObject* Object = Debuggable->_getUObject();
	if (Object == nullptr)
	{
		return;
	}
	UWorld* World = Object->GetWorld();
	if (World == nullptr)
	{
		return;
	}
	UImGuiManager* Manager = World->GetSubsystem<UImGuiManager>(); // 0x1445be300
	if (Manager == nullptr)
	{
		return;
	}
	if (Manager->WindowPathsByOwner.Contains(Object))
	{
		for (const char* Path : Manager->WindowPathsByOwner[Object])
		{
			Manager->UnregisterWindow(Path, Object); // 0x1445c4090
		}
	}
}

// 0x1445c1f80
void UImGuiManager::RegisterWindow(const char* Path, UObject* Owner, const FSimpleDelegate& DrawDelegate, const FImGuiWindowInstanceNameDelegate& InstanceName)
{
	if (!bWindowRegistrationEnabled) // +0x5B
	{
		return;
	}
	const FString PathString(Path);
	if (PathString.Len() > 126)
	{
		UE_LOG(LogTemp, Error, TEXT("Tried to register Debug Method with a string thats too long, Please decrease the length of the path or increase the NameSize Buffer")); // ImGuiManager.cpp:1549
		return;
	}
	WindowPathsByOwner.FindOrAdd(Owner).Add(Path);

	// Walk / create the menu tree along the "/"-separated segments (segment match: FString equality, case-insensitive).
	TArray<FString> Segments;
	PathString.ParseIntoArray(Segments, TEXT("/"), true);
	FImGuiWindowRecord* Record = &RootWindow; // +0x130
	for (const FString& Segment : Segments)
	{
		FImGuiWindowRecord* Found = nullptr;
		for (FImGuiWindowRecord* Child : Record->Children) // +0x208
		{
			if (FString(Child->Name) == Segment)
			{
				Found = Child;
				break;
			}
		}
		if (Found == nullptr)
		{
			Found = new FImGuiWindowRecord(); // 0x260 bytes (0x145361530)
			CopyToRecordString(Found->Name, Segment);
			CopyToRecordString(Found->Title, Segment);
			CopyToRecordString(Found->Label, Segment);
			Found->Manager = this;      // +0x250
			Found->Parent = Record;     // +0x258
			Record->Children.Add(Found);
		}
		Record = Found;
	}

	// Shipping builds Name + "%c", Name + "%s" and Name + "%p" here; only the length of the first is checked.
	const FString RecordName(Record->Name);
	if ((RecordName + TEXT("%c")).Len() > 126)
	{
		UE_LOG(LogTemp, Error, TEXT("Tried to register Debug Method with a string thats too long, Please decrease the length of the path or increase the NameSize Buffer")); // record 0x148010408
		return;
	}

	Record->bIsWindow = true; // +0x218
	if (Record->Draw.IsBound()) // DelegateSize && instance && vtable +0x30 (IsSafeToExecute)
	{
		// The path is already bound: keep every binding as an instance (the first one is the record's own delegate).
		if (Record->Instances.Num() == 0)
		{
			FImGuiWindowInstance& First = Record->Instances.AddDefaulted_GetRef();
			First.Owner = Owner; // shipping stores the NEW owner here too (0x14338bc80 on the Owner argument)
			First.Draw = &Record->Draw;
			First.Name = nullptr;
		}
		FImGuiWindowInstance& Instance = Record->Instances.AddDefaulted_GetRef();
		Instance.Owner = Owner;
		Instance.Draw = new FSimpleDelegate(DrawDelegate);
		Instance.Name = InstanceName.IsBound() ? new FImGuiWindowInstanceNameDelegate(InstanceName) : nullptr;
	}
	else
	{
		Record->Draw = DrawDelegate; // +0x220 (0x143471080)
		Record->Owner = Owner;       // +0x230 (0x14338bc80)
	}
	Record->WindowFlags = ImGuiWindowFlags_NoFocusOnAppearing; // +0x248 = 0x1000
	Record->bUnregistered = false;                             // +0x202
	CopyToRecordString(Record->Path, PathString);              // +0x180
	CopyToRecordString(Record->Label, RecordName);             // +0x080
	CopyToRecordString(Record->Title, RecordName);             // +0x100
	WindowsByPath.Add(Path, Record);                           // +0xE0 (0x14323cad0)

	// Re-open windows saved as enabled.
	TArray<FString> EnabledWindows;
	GConfig->GetArray(ImGuiWindowsSection, TEXT("EnabledWindows"), EnabledWindows, GGameIni); // 0x1430bcf50
	if (EnabledWindows.Contains(MakeEnabledWindowKey(Path)) && !Record->bOpen)
	{
		OpenWindowRecord(Record, false); // 0x1445c0f90
	}
}

// 0x1445c4090
void UImGuiManager::UnregisterWindow(const char* Path, UObject* Owner)
{
	(void)Owner; // unused in shipping too
	FImGuiWindowRecord** Found = WindowsByPath.Find(Path);
	FImGuiWindowRecord* Record = Found != nullptr ? *Found : nullptr;
	if (Record == nullptr || !Record->bOpen) // shipping acts only on records that are currently open (+0x200)
	{
		return;
	}
	Record->Draw.Unbind();        // +0x220
	Record->bUnregistered = true; // +0x202
	if (Record->Manager != nullptr && Record->bOpen) // +0x250
	{
		Record->Manager->ClosedWindows.Add(Record); // +0x700
		Record->bOpen = false;
	}
}

// 0x1445c0f90
void UImGuiManager::OpenWindowRecord(FImGuiWindowRecord* Record, bool bSave)
{
	if (Record->bOpen || OpenWindows.Contains(Record))
	{
		return;
	}
	OpenWindows.Add(Record); // +0xD0
	Record->bOpen = true;
	if (bSave)
	{
		SaveEnabledWindows(); // 0x1445c3660
	}
}

// 0x1445c04c0
void UImGuiManager::CloseWindowRecord(FImGuiWindowRecord* Record, bool bSave)
{
	if (!Record->bOpen)
	{
		return;
	}
	ClosedWindows.Add(Record); // +0x700
	Record->bOpen = false;
	if (bSave)
	{
		SaveEnabledWindows();
	}
}

// 0x1445c1040
void UImGuiManager::OpenWindow(const char* Path, bool bSave)
{
	// NOTE: shipping dereferences the map lookup unchecked (a path that was never registered crashes); checked here.
	FImGuiWindowRecord** Found = WindowsByPath.Find(Path);
	if (Found != nullptr && *Found != nullptr && !(*Found)->bOpen)
	{
		OpenWindowRecord(*Found, bSave);
	}
}

// 0x1445c3fc0
void UImGuiManager::ToggleWindow(const char* Path, bool bSave)
{
	// NOTE: unchecked map lookup in shipping, as in OpenWindow.
	FImGuiWindowRecord** Found = WindowsByPath.Find(Path);
	if (Found == nullptr || *Found == nullptr)
	{
		return;
	}
	if ((*Found)->bOpen)
	{
		CloseWindowRecord(*Found, bSave); // 0x1445c04c0
	}
	else
	{
		OpenWindowRecord(*Found, bSave); // 0x1445c0f90
	}
}

// 0x1445c3660
void UImGuiManager::SaveEnabledWindows()
{
	GConfig->EmptySection(ImGuiWindowsSection, GGameIni); // 0x1430b7920
	TArray<FString> EnabledWindows;
	for (FImGuiWindowRecord* Record : OpenWindows)
	{
		if (!ClosedWindows.Contains(Record))
		{
			EnabledWindows.Add(MakeEnabledWindowKey(Record->Path)); // +0x180
		}
	}
	GConfig->SetArray(ImGuiWindowsSection, TEXT("EnabledWindows"), EnabledWindows, GGameIni); // 0x1430c9540
	GConfig->SetBool(ImGuiWindowsSection, TEXT("Showing"), GImGuiShowing, GGameIni);          // 0x1430c9150
	GConfig->Flush(false, GGameIni);
}

// 0x1445c0550 (bRemote: called from Tick in NetImgui mode; the vendor world-delegate thunk 0x1445c0f80 passes false)
void UImGuiManager::DrawImGui(bool bRemote)
{
	ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable; // |= 0x40
	if (bImGuiDelegateBound && !bRemote)
	{
		return;
	}
	if (GImGuiShowing)
	{
		if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
		{
			// +0x54C |= 0xA
			PlayerController->bEnableClickEvents = true;
			PlayerController->bEnableMouseOverEvents = true;
		}
	}
	// NOTE: shipping then copies an io flag to +0x78, draws the NetImgui "##IsConnected" side bars ("ImGui Remotely Connected, Press
	// Alt+Shift+S To Toggle Visibility of Remote Connection" / "Remote Imgui Connected But Hidden, ...") for connected remote viewports,
	// handles Alt+Shift+S / E / A (remote visibility +0x59, +0x5A, disconnect all), runs the +0x60 delegate list and the vendor module's own
	// world draw (0x144448990). All of that is vendor module / NetImgui glue (not staged). Alt+Shift+E (+0x5A) is kept:
	if (ImGui::IsKeyDown(ImGuiMod_Shift) && ImGui::IsKeyDown(ImGuiMod_Alt) && ImGui::IsKeyPressed(ImGuiKey_E, true))
	{
		bUnknown5A = !bUnknown5A;
	}
	if (!GImGuiShowing && !bImGuiDelegateBound)
	{
		return;
	}

	GImGuiDrawingWindows = true;
	if (bUnknown5A)
	{
		ImGui::BeginDisabled(true);
	}
	ImGuiIO& IO = ImGui::GetIO();
	if (IO.Fonts != nullptr && IO.Fonts->Fonts.Size > 0)
	{
		ImGui::SetCurrentFont(IO.Fonts->Fonts.Data[0]); // 0x14452a1d0 (Data[0]: ImVector::operator[] would pull in IM_ASSERT, whose target A2ImGuiAssertFailed is not exported by ImGuiLibrary)
	}
	bool bMenuBar = false;
	// ImGuiWindowFlags 0x508 = NoScrollbar | NoSavedSettings | MenuBar
	if (ImGui::BeginViewportSideBar("##PresentationMenuBar", nullptr, ImGuiDir_Up, ImGui::GetFrameHeight(),
		ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_MenuBar))
	{
		bMenuBar = ImGui::BeginMenuBar();
	}
	if (bMenuBar)
	{
		DrawWindowMenu(&RootWindow); // 0x1445c3380
		if (ImGui::BeginMenu("Game", true))
		{
			if (ImGui::MenuItem("Exit", "", false, true))
			{
				FPlatformMisc::RequestExit(false, TEXT("ImGuiManager")); // 0x142fed8b0(0, nullptr)
			}
			if (ImGui::MenuItem("Force Exit", "", false, true))
			{
				FPlatformMisc::RequestExit(true, TEXT("ImGuiManager"));
			}
			ImGui::EndMenu();
		}
		// Windows closed since the last frame leave the open list.
		for (FImGuiWindowRecord* Closed : ClosedWindows)
		{
			OpenWindows.Remove(Closed);
		}
		ClosedWindows.Reset();
		for (int32 Index = 0; Index < OpenWindows.Num(); ++Index)
		{
			if (OpenWindows[Index] != nullptr)
			{
				DrawWindow(OpenWindows[Index]); // 0x1445c2aa0
			}
		}
		ImGui::EndMenuBar();
	}
	// NOTE: the +0x48 panel list (vendor panel interfaces queued through 0x149C07770) is drawn here in shipping; not staged.
	ApplyModuleInputProperties(); // 0x1445c1110
	ImGui::End();
	if (bUnknown5A)
	{
		ImGui::EndDisabled();
	}
	GImGuiDrawingWindows = false;
}

// 0x1445c3380
void UImGuiManager::DrawWindowMenu(FImGuiWindowRecord* Parent)
{
	static const ImVec4 OpenWindowColor(1.f, 1.f, 0.5f, 1.f); // 0x148010490
	for (FImGuiWindowRecord* Child : Parent->Children)
	{
		if (!Child->bIsWindow)
		{
			if (ImGui::BeginMenu(Child->Name, true))
			{
				DrawWindowMenu(Child);
				ImGui::EndMenu();
			}
			continue;
		}
		if (!Child->Draw.IsBound())
		{
			ImGui::BeginDisabled(true);
			ImGui::MenuItem(Child->Label, nullptr, false, true);
			DisabledItemTooltip("Window is not bound to an enabled view");
			ImGui::EndDisabled();
			continue;
		}
		if (Child->bUnregistered)
		{
			ImGui::BeginDisabled(true);
			ImGui::MenuItem(Child->Label, nullptr, false, true);
			DisabledItemTooltip("Window is not bound to anything anymore");
			ImGui::EndDisabled();
			continue;
		}
		if (Child->bOpen)
		{
			ImGui::PushStyleColor(ImGuiCol_Text, OpenWindowColor);
		}
		if (ImGui::BeginMenu(Child->Label, true))
		{
			if (Child->bOpen)
			{
				ImGui::PopStyleColor(1);
			}
			if (ImGui::IsItemClicked(0))
			{
				UImGuiManager* Manager = Child->Manager; // +0x250
				if (Child->bOpen)
				{
					Manager->ClosedWindows.Add(Child);
					Child->bOpen = false;
					Manager->SaveEnabledWindows();
				}
				else if (!Manager->OpenWindows.Contains(Child))
				{
					Manager->OpenWindows.Add(Child);
					Child->bOpen = true;
					Manager->SaveEnabledWindows();
				}
			}
			if (!Child->bUnregistered)
			{
				DrawWindowPreview(Child); // 0x1445c1b00
			}
			ImGui::EndMenu();
			if (!Child->bOpen)
			{
				continue;
			}
			ImGui::PushStyleColor(ImGuiCol_Text, OpenWindowColor);
		}
		if (Child->bOpen)
		{
			ImGui::PopStyleColor(1);
		}
	}
}

// 0x1445c1b00: the window's content shown inside its menu.
void UImGuiManager::DrawWindowPreview(FImGuiWindowRecord* Record)
{
	if (!Record->Owner.IsValid()) // +0x230
	{
		TextRed("Stale Objects"); // 0x1445c5bb0
		return;
	}
	if (!Record->Draw.IsBound())
	{
		ImGui::Text("Window is not bound to object"); // 0x144586d30
		return;
	}
	Record->Draw.Execute(); // vtable +0x58
}

// 0x1445c2aa0
void UImGuiManager::DrawWindow(FImGuiWindowRecord* Record)
{
	if (!Record->Draw.IsBound())
	{
		return;
	}
	ImGui::PushID(Record->Path); // +0x180
	ImGui::SetNextWindowSizeConstraints(ImVec2(100.f, 100.f), ImVec2(2000.f, 2000.f), nullptr, nullptr);
	Record->Instances.RemoveAll([](const FImGuiWindowInstance& Instance) { return !Instance.Owner.IsValid(); }); // order kept
	if (Record->Instances.Num() <= 0)
	{
		ImGui::PushID("Presentation");
		if (ImGui::Begin(Record->Label, &Record->bOpen, Record->WindowFlags)) // +0x80, +0x200, +0x248
		{
			if (ImGui::IsItemHovered(0))
			{
				ImGui::SetTooltip("[%s]", Record->Path);
			}
			Record->Draw.Execute(); // vtable +0x58 (no IsBound re-check in shipping)
		}
		if (!Record->bOpen) // closed with the title-bar button
		{
			Record->bOpen = true;
			CloseWindowRecord(Record, true); // inlined in shipping
		}
		ImGui::End();
		ImGui::PopID();
	}
	else
	{
		if (ImGui::Begin(Record->Label, &Record->bOpen, Record->WindowFlags))
		{
			for (int32 Index = 0; Index < Record->Instances.Num(); ++Index)
			{
				FImGuiWindowInstance& Instance = Record->Instances[Index];
				FString InstanceLabel = FString::Printf(TEXT("Instance %d"), Index);
				if (Instance.Name != nullptr)
				{
					InstanceLabel = Instance.Name->Execute(); // vtable +0x58 (unchecked in shipping)
				}
				ImGui::PushID(Index);
				if (ImGui::CollapsingHeader(StringCast<ANSICHAR>(*InstanceLabel).Get(), 0))
				{
					if (Instance.Owner.IsValid())
					{
						// NOTE: shipping calls Begin(Label, &bOpen, flags) again here (re-entering the same window without a matching End);
						// that nested Begin is skipped. Its body: tooltip + the instance's draw delegate.
						if (ImGui::IsItemHovered(0))
						{
							ImGui::SetTooltip("[%s]", Record->Path);
						}
						if (Instance.Draw == nullptr || !Instance.Draw->ExecuteIfBound()) // vtable +0x60 (ExecuteIfSafe)
						{
							UE_LOG(LogTemp, Warning, TEXT("ImGui window instance %d of %hs is not bound"), Index, Record->Path); // record 0x14800ff18
						}
					}
					else
					{
						TextRed("Destroyed"); // 0x1445c5bb0
					}
				}
				ImGui::PopID();
			}
		}
		if (!Record->bOpen)
		{
			Record->bOpen = true;
			CloseWindowRecord(Record, true);
		}
		ImGui::End();
	}
	ImGui::PopID();
}

// 0x1445c56b0
bool ImGui::InputText(const char* Label, int32 BufSize, FString& Text, ImGuiInputTextFlags Flags, ImGuiInputTextCallback Callback, void* UserData)
{
	if (Text.Len() > BufSize || BufSize > 1024)
	{
		ImGui::TextDisabled("Text is too long... Cant edit or view"); // 0x144586e00, literal 0x1480104d8
		return false;
	}

	Text.Reserve(BufSize); // 0x140fcb8f0
	char Buffer[1024];
	if (Text.Len() <= BufSize)
	{
		strcpy_s(Buffer, Text.Len() + 1, StringCast<ANSICHAR>(*Text).Get());
	}
	else
	{
		strcpy_s(Buffer, BufSize, StringCast<ANSICHAR>(*Text).Get());
	}

	const bool bChanged = ImGui::InputText(Label, Buffer, BufSize, Flags, Callback, UserData); // 0x1444e7f50
	if (bChanged)
	{
		Text = FString(Buffer);
	}
	return bChanged;
}

// slot 91 (UWorldSubsystem::OnWorldBeginPlay), 0x1445c1b90. No Super call in shipping.
void UImGuiManager::OnWorldBeginPlay(UWorld& InWorld)
{
	if (bImGuiDelegateBound) // +0x710
	{
		return;
	}
	// NOTE: shipping first sets the vendor module's input properties: FModuleManager "ImGui" (0x141110160) vslot +0x90 -> properties,
	// [0] bInputEnabled = [4] bGamepadInputShared = GImGuiShowing (0x149C078C0), [5] bMouseInputShared = [3] bKeyboardInputShared =
	// [1] bKeyboardNavigationEnabled = true. FImGuiModule is not staged in this project (see the file NOTE).
	RegisterWindow("Game/Performance", this, FSimpleDelegate::CreateUObject(this, &UImGuiManager::DrawPerformanceWindow), FImGuiWindowInstanceNameDelegate());
}

// 0x1445c32c0
void UImGuiManager::DrawPerformanceWindow()
{
	// 0x1445c5da0 (A2 helper): the io.Framerate line
	const float Framerate = ImGui::GetIO().Framerate;
	ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / Framerate, Framerate);
	ImGui::Spacing();                                                                      // 0x1445693d0
	ImGui::SliderInt("# of frames to average", &FrameTimeSamplesPerEntry, 1, 50, "%d", 0); // 0x144568720
	ImGui::PlotLines("", FrameTimeHistory, 256, FrameTimeHistoryIndex, "Frame time ms", FLT_MAX, FLT_MAX, ImVec2(0.f, 100.f), sizeof(float)); // 0x14450ba00
	// Shipping pushes the item width at the end without a matching pop (0x1444d3be0 GetContentRegionAvail, 0x144511240 PushItemWidth).
	ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x);
}
