// @reconstructed (mc helper #9; slot 206 ImGui panel and BindLuauClasses completed)
// NOTE: Real: ctor 0x14538acc0, BeginPlay 0x1453953d0 (slot 118), LuaDisableButton 0x1453a8d30, LuaEnableButton 0x1453a8e60,
// NOTE:   SetButtonText 0x1453bde90, SetOnCooldown 0x1453c0360, slots 193 0x1453a3330 (jmp Super), 195 0x1453aa3c0, 202 0x1453a4120,
// NOTE:   203 0x1453a6780, OnPressServer 0x1453a9470, OnDisableServer 0x1453aeea0, OnEnableServer 0x1453af660.
// NOTE:   Dtor 0x14530dd30 is implicit (thunks 0x14530d898 / 0x14530d8a4). I-side: ILuauPlugin (+0x450, I-vtable 0x1484cc608) and
// NOTE:   IImGuiDebuggable (+0x458, 0x1484cc628) carry only the compiler/UHT dtor + adjustor thunks and the interface defaults (no own code).
// NOTE: Absolute layout: IImGuiDebuggable's 0x18 bytes of I-side state (+0x460..+0x477) aren't modeled (mc #11 follow-up), so only the
// NOTE:       own block is asserted (relative to OnButtonPressEvent).
// NOTE: Findings: reflection gives SetButtonText's newText only CPF_Parm (no ConstParm/ReferenceParm): shipping took FString by value (the
// NOTE:   thunk copies it, the impl frees it); the generated header says const FString& (generator issue, rule 2, left as is).
// NOTE:   0x14532b9b0 / 0x14532b9f0 / 0x14532ba40 = AKeypadButton EndCooldown / StartOnCooldown / StartOnCooldownServer UHT callers.
// NOTE:   Unlike most Luau components, slot 203 does NOT call Super (0x1453a6780), and slot 202 adds "onCooldown" to Properties (r8), not Defaults.
#include "UBasicButtonComponent.h"
#include "imgui.h"
#include "A2LuauClasses.h"
#include "AKeypadButton.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UNetEventsManager.h"
#include "UPrefabComponent.h"
#include "Engine/World.h"

// Own non-reflected block, relative to the first own UPROPERTY. Shipping-only: in Development/Editor builds FMulticastScriptDelegate carries
// the delegate race detector (TDelegateAccessHandlerBase, UE_DETECT_DELEGATES_RACE_CONDITIONS), so OnButtonPressEvent is larger there.
// Absolute shipping offsets (OnButtonPressEvent 0x478, keypadButton 0x4B0, sizeof 0x4C0): only relative offsets are asserted, since IImGuiDebuggable's I-side state
// (0x20 bytes at +0x458 in shipping, 8 here) is modeled.
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME && !UE_DETECT_DELEGATES_RACE_CONDITIONS
static_assert(sizeof(ULuauBehavior) == 0x450, "ULuauBehavior shipping size 0x450");
static_assert(STRUCT_OFFSET(UBasicButtonComponent, CachedButtonText) - STRUCT_OFFSET(UBasicButtonComponent, OnButtonPressEvent) == 0x10, "shipping +0x488 - 0x478");
static_assert(STRUCT_OFFSET(UBasicButtonComponent, SavedButtonText) - STRUCT_OFFSET(UBasicButtonComponent, OnButtonPressEvent) == 0x20, "shipping +0x498 - 0x478");
static_assert(STRUCT_OFFSET(UBasicButtonComponent, CooldownLength) - STRUCT_OFFSET(UBasicButtonComponent, OnButtonPressEvent) == 0x30, "shipping +0x4A8 - 0x478");
static_assert(STRUCT_OFFSET(UBasicButtonComponent, bOnCooldown) - STRUCT_OFFSET(UBasicButtonComponent, OnButtonPressEvent) == 0x34, "shipping +0x4AC - 0x478");
static_assert(STRUCT_OFFSET(UBasicButtonComponent, keypadButton) - STRUCT_OFFSET(UBasicButtonComponent, OnButtonPressEvent) == 0x38, "shipping +0x4B0 - 0x478");
#endif

// Inlined in every leaf read here (0x1453aa3c0, 0x1453aeea0): the leaf's node through its record, without an IsSet check and without the
// pending-replacement lookup (pool 0 -> StoreData +0x1B0, else +0x198; record +0x08 = node). Same expression as UTeamBasedComponent slot 195.
static FORCEINLINE FNetworkedVariable* BasicButtonLeafNode(const TOptional<FNetVarRef>& Ref)
{
	const FNetVarId& Id = Ref.GetValue().Id;
	return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
}

// 0x14538acc0 (ictor 0x14530cfd0). Own members via header initializers: OnButtonPressEvent {}, CachedButtonText "" / SavedButtonText ""
// (ANSI ""), CooldownLength -1, bOnCooldown false, keypadButton null.
UBasicButtonComponent::UBasicButtonComponent()
{
	ComponentName = FString("basicButton"); // +0x360, move-assigned from a temporary
	DefaultNetVarNames = { FName("default__buttonText"), FName("default__cooldownLength") }; // +0x370: Reset + Append (0x1453906c0)
}

// slot 118, 0x1453953d0. GetOwner() is read and cast twice; the second result is used without a null check (as in shipping).
void UBasicButtonComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1446cc040
	keypadButton = Cast<AKeypadButton>(GetOwner());
	Cast<AKeypadButton>(GetOwner())->OnLocalButtonPressedNative.BindUObject(this, &UBasicButtonComponent::HandleKeypadButtonPressed);
}

// slot 193, 0x1453a3330: jmp 0x1446dff80.
void UBasicButtonComponent::LuauSlot193_BindPrefab()
{
	Super::LuauSlot193_BindPrefab();
}

// slot 195, 0x1453aa3c0 (no Super call). Each leaf optional is destroyed right after its value is read.
void UBasicButtonComponent::LuauSlot195_OnGameDataChanged()
{
	TOptional<FNetVarRef> TextRef = GameDataRef.FindLeaf(FName("buttonText"), false); // 0x14463fe20
	FString NewText = static_cast<FNetworkedString*>(BasicButtonLeafNode(TextRef))->Value;
	TextRef.Reset();

	TOptional<FNetVarRef> LengthRef = GameDataRef.FindLeaf(FName("cooldownLength"), false);
	const float NewCooldownLength = static_cast<FNetworkedNumber*>(BasicButtonLeafNode(LengthRef))->Value;
	LengthRef.Reset();

	TOptional<FNetVarRef> CooldownRef = GameDataRef.FindLeaf(FName("onCooldown"), false);
	const bool bNewOnCooldown = static_cast<FNetworkedBool*>(BasicButtonLeafNode(CooldownRef))->Value;
	CooldownRef.Reset();

	if (!(NewText == CachedButtonText)) // FString == (length compare, then Stricmp 0x140ff44f0)
	{
		CachedButtonText = FStringView(NewText); // 0x140fc1250 (range assign, Len())
		if (keypadButton != nullptr)
		{
			keypadButton->SetButtonText(CachedButtonText); // 0x14543fe60
		}
	}
	if (NewCooldownLength != CooldownLength)
	{
		CooldownLength = NewCooldownLength;
	}
	if (bNewOnCooldown != bOnCooldown)
	{
		bOnCooldown = bNewOnCooldown;
		if (bNewOnCooldown)
		{
			keypadButton->StartOnCooldown(CooldownLength); // 0x14532b9f0
			keypadButton->SetButtonText(FString("COOLDOWN"));
		}
		else
		{
			keypadButton->EndCooldown(); // 0x14532b9b0
			keypadButton->SetButtonText(CachedButtonText);
			// Shipping still evaluates GetWorld() and, when non-null, UWorld::InternalGetNetMode; the result is unused (its use was compiled out).
			UWorld* World = GetWorld();
			if (World != nullptr)
			{
				World->GetNetMode();
			}
		}
	}
}

// slot 199, 0x1453913e0
void UBasicButtonComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	UNetEventsManager* Manager = GetWorld()->GetSubsystem<UNetEventsManager>(); // 0x1446b2e20, once
	// AddServerListener 0x145382670 (EventID by value: the operator+ result is passed straight in).
	Manager->AddServerListener(this, &UBasicButtonComponent::OnPressServer, ObjectPrefabComponent->NetworkGUId + FString("_ButtonComponent_OnPress_Server"));
	Manager->AddServerListener(this, &UBasicButtonComponent::OnDisableServer, ObjectPrefabComponent->NetworkGUId + FString("_ButtonComponent_OnDisable_Server"));
	Manager->AddServerListener(this, &UBasicButtonComponent::OnEnableServer, ObjectPrefabComponent->NetworkGUId + FString("_ButtonComponent_OnEnable_Server"));
}

// slot 202, 0x1453a4120: Super, then FNetworkedBool "onCooldown" = false is added to Properties.
void UBasicButtonComponent::LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot202_ApplyDefaults(Defaults, Properties); // 0x1446e4b00
	// Malloc 0x40 (null-checked new): 0x14464c150 type 2, vtable 0x148021308, +0x38 = false, +0x3C = 0.
	FNetworkedBool* Node = new FNetworkedBool(FName("onCooldown"), false);
	NetVarTrackBoolAllocation(Node); // 0x144647ed0
	const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node)); // +0x88
	Properties->ChildIndices.Add(Node->Name, Index);                    // +0x38, 0x141031ca0
}

// slot 203, 0x1453a6780 (no Super call).
void UBasicButtonComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	{
		const FString DefaultButtonText("Press Me!"); // built first, freed after the add
		// Malloc 0x50: 0x14464c150 type 4, vtable 0x148021318, +0x38 = copy of the text, +0x48 = 0x200.
		FNetworkedString* TextNode = new FNetworkedString(FName("default__buttonText"), DefaultButtonText);
		NetVarTrackStringAllocation(TextNode); // 0x144647e40
		const int32 Index = Defaults->Children.Add(FNetVarNodePtr(TextNode));
		Defaults->ChildIndices.Add(TextNode->Name, Index);
	}
	// Malloc 0x48: 0x14464c150 type 3, vtable 0x148021310, +0x38 = 0.0f, +0x3C = 0.
	FNetworkedNumber* LengthNode = new FNetworkedNumber(FName("default__cooldownLength"), 0.0f);
	NetVarTrackNumberAllocation(LengthNode); // 0x144647db0
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(LengthNode));
	Defaults->ChildIndices.Add(LengthNode->Name, Index);
}

// slot 206, 0x1453b5430 (base: empty).
void UBasicButtonComponent::LuauSlot206_DrawImGuiDebug()
{
	// gameData (key 0x149C09028) / serverData (0x149C09020) of the prefab, FindOrAdd 0x1446b1b40 on RootRef
	TOptional<FNetVarRef> GameData = RootRef.Holder != nullptr ? RootRef.FindChild(FName("gameData"), false) : TOptional<FNetVarRef>();
	TOptional<FNetVarRef> TextLeaf = GameData.IsSet() ? GameData.GetValue().FindLeaf(FName("buttonText"), false) : TOptional<FNetVarRef>();
	FString Text;
	if (TextLeaf.IsSet())
	{
		const FNetVarRef& Ref = TextLeaf.GetValue();
		const FNetworkedVariable* Node = (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
		if (Node != nullptr && Node->Type == GNetVarTypeId_String)
		{
			Text = static_cast<const FNetworkedString*>(Node)->Value;
		}
	}
	if (ImGui::Button("Press")) // 0x144440d30
	{
		HandleKeypadButtonPressed(Text);
	}
	if (TextLeaf.IsSet())
	{
		char Buffer[100];
		FCStringAnsi::Strncpy(Buffer, TCHAR_TO_UTF8(*Text), UE_ARRAY_COUNT(Buffer));
		if (ImGui::InputText("Text", Buffer, UE_ARRAY_COUNT(Buffer))) // 0x1445c56b0
		{
			const FString NewText = UTF8_TO_TCHAR(Buffer);
			if (TOptional<FNetVarRef> ServerData = RootRef.FindChild(FName("serverData"), false))
			{
				if (TOptional<FNetVarRef> Default = ServerData.GetValue().FindLeaf(FName("default__buttonText"), false))
				{
					NetVarSetString(Default.GetValue(), NewText); // 0x144644120
				}
			}
			NetVarSetString(TextLeaf.GetValue(), NewText);
		}
	}
	else if (GameData.IsSet() && ImGui::Button("Add Text"))
	{
		FNetVarRef::AddChild(GameData.GetValue(), NetVarMakeStringNode(FName("buttonText"))); // 0x144643350 + 0x14463bd40
	}
	ImGui::Button("PressServer"); // result unused in shipping
}

// 0x1453a93a0
void UBasicButtonComponent::HandleKeypadButtonPressed(const FString& ButtonValue)
{
	// NOTE: shipping takes ButtonValue by value (native delegate TDelegate<void(FString)>); AKeypadButton declares it const FString&.
	//   The call behaves the same (the copy shipping frees at the end, tail jump 0x1410153a0, is the only difference).
	if (!bOnCooldown || CooldownLength == 0.0f)
	{
		GetWorld()->GetSubsystem<UNetEventsManager>()->SendEvent(ObjectPrefabComponent->NetworkGUId + FString("_ButtonComponent_OnPress_Server"));
	}
}

// 0x1453a9470 (server listener "<GUID>_ButtonComponent_OnPress_Server")
void UBasicButtonComponent::OnPressServer()
{
	UWorld* World = GetWorld();
	if (World && World->IsNetMode(NM_Client))
	{
		return;
	}
	if (CooldownLength > 0.0f)
	{
		NetVarSetBool(GameDataRef.FindLeaf(FName("onCooldown"), false).GetValue(), true); // 0x14463fe20 + 0x1446443b0
		keypadButton->StartOnCooldownServer(CooldownLength); // 0x14532ba40
	}
	OnButtonPressEvent.Broadcast(); // 0x143232340
}

// 0x1453aeea0 (server listener "<GUID>_ButtonComponent_OnDisable_Server")
void UBasicButtonComponent::OnDisableServer()
{
	UWorld* World = GetWorld();
	if (World && World->IsNetMode(NM_Client))
	{
		return;
	}
	NetVarSetBool(GameDataRef.FindLeaf(FName("onCooldown"), false).GetValue(), true);
	{
		TOptional<FNetVarRef> TextRef = GameDataRef.FindLeaf(FName("buttonText"), false);
		SavedButtonText = static_cast<FNetworkedString*>(BasicButtonLeafNode(TextRef))->Value; // FString::operator=
	}
	{
		TOptional<FNetVarRef> TextRef = GameDataRef.FindLeaf(FName("buttonText"), false);
		NetVarSetString(TextRef.GetValue(), FString("COOL\nDOWN")); // 0x144644120
	}
	keypadButton->StartOnCooldownServer(999999.0f); // 0x14532ba40, literal 0x1485575f4 = 0x497423F0
}

// 0x1453af660 (server listener "<GUID>_ButtonComponent_OnEnable_Server")
void UBasicButtonComponent::OnEnableServer()
{
	UWorld* World = GetWorld();
	if (World && World->IsNetMode(NM_Client))
	{
		return;
	}
	NetVarSetBool(GameDataRef.FindLeaf(FName("onCooldown"), false).GetValue(), false);
}

// native thunk 0x14530eda0, impl 0x1453964a0
void UBasicButtonComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// 0x1453964a0: the class table _G.BasicButton (LuaBridge beginClass; its members come from reflection here)
	if (lua_State* L = A2LuauClasses::StateOf(luauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "BasicButton");
	}
}

// native thunk 0x14530f660, impl 0x1453a8d30
void UBasicButtonComponent::LuaDisableButton()
{
	GetWorld()->GetSubsystem<UNetEventsManager>()->SendEvent(ObjectPrefabComponent->NetworkGUId + FString("_ButtonComponent_OnDisable_Server"));
}

// native thunk 0x14530f680, impl 0x1453a8e60
void UBasicButtonComponent::LuaEnableButton()
{
	GetWorld()->GetSubsystem<UNetEventsManager>()->SendEvent(ObjectPrefabComponent->NetworkGUId + FString("_ButtonComponent_OnEnable_Server"));
}

// native thunk 0x14530fa80, impl 0x1453bde90. The temporary optional is destroyed right after the set (no IsSet check in shipping).
void UBasicButtonComponent::SetButtonText(const FString& newText)
{
	NetVarSetString(GameDataRef.FindLeaf(FName("buttonText"), false).GetValue(), newText); // 0x14463fe20 + 0x144644120
}

// native thunk 0x14530fce0, impl 0x1453c0360
void UBasicButtonComponent::SetOnCooldown(bool newBool)
{
	NetVarSetBool(GameDataRef.FindLeaf(FName("onCooldown"), false).GetValue(), newBool); // 0x14463fe20 + 0x1446443b0
}
