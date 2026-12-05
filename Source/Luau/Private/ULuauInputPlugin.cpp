// NOTE: mc helper #21. NOT marked yet. Real: ctor 0x1445d7990, InitializeComponent 0x144611920, TickComponent 0x144620d30
//       (except the script-event dispatch), the cached key lists 0x14460fc10 / 0x14460f940 and their filters 0x1445f1e90 /
//       0x1445f1d90. Left (Luau binding layer, not in the project): BindLuauClasses 0x1446007b0, ILuauPlugin slot 2
//       0x1446168e0, and the "OnKeyDown"/"OnKeyUp" dispatch ULuauScriptRunner 0x1445d5470 in TickComponent.
// NOTE: dtor 0x1445f7400 is compiler-generated (vptr resets + UActorComponent dtor 0x143703ae0).
// NOTE: layout: UActorComponent 0xA8, ILuauPlugin vptr +0xA8, PlayerController +0xB0, sizeof 0xB8 (asserted below).
// NOTE: identified: 0x143d41400 = APlayerController::WasInputKeyJustPressed(FKey) and 0x143d414b0 = WasInputKeyJustReleased
//       (both read PlayerInput at APlayerController+0x410); the DB names "APlayerController::WasInputKeyJust*" on their callees
//       are really UPlayerInput::WasJustPressed/WasJustReleased. 0x14139c630 = EKeys::GetKeyDetails, 0x14139b730 = EKeys::GetAllKeys,
//       0x1497ca9d8/9e0/9e8 = EKeys::NAME_GamepadCategory/NAME_MouseCategory/NAME_KeyboardCategory, 0x1497c87b8 = EKeys::AnyKey,
//       0x1445d78c0 = UWorld::GetSubsystem<ULuauVM>, 0x14371dbb0 = UActorComponent::InitializeComponent,
//       0x14372c3c0 = UActorComponent::TickComponent, ULuauVM +0x458 = its lua_State*.
#include "ULuauInputPlugin.h"
#include "ULuauScriptRunner.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ULuauInputPlugin, PlayerController) == 0xB0, "ULuauInputPlugin::PlayerController +0xB0");
static_assert(sizeof(ULuauInputPlugin) == 0xB8, "ULuauInputPlugin shipping size is 0xB8");
#endif

// 0x14460fc10: function-local static cache, filled once (when empty) from EKeys::GetAllKeys, returned by value.
// Used by TickComponent and BindLuauClasses.
static TArray<FKey> GetKeyboardKeys()
{
	static TArray<FKey> KeyboardKeys;
	if (KeyboardKeys.Num() == 0)
	{
		TArray<FKey> AllKeys;
		EKeys::GetAllKeys(AllKeys);
		// predicate 0x1445f1e90 (takes the key by value): category Key, else Mouse; and not AnyKey
		KeyboardKeys = AllKeys.FilterByPredicate([](FKey Key)
		{
			return (EKeys::GetKeyDetails(Key)->GetMenuCategory() == EKeys::NAME_KeyboardCategory
					|| EKeys::GetKeyDetails(Key)->GetMenuCategory() == EKeys::NAME_MouseCategory)
				&& Key != EKeys::AnyKey;
		});
	}
	return KeyboardKeys;
}

// 0x14460f940: same pattern, gamepad keys. Used by BindLuauClasses only.
static TArray<FKey> GetGamepadKeys()
{
	static TArray<FKey> GamepadKeys;
	if (GamepadKeys.Num() == 0)
	{
		TArray<FKey> AllKeys;
		EKeys::GetAllKeys(AllKeys);
		// predicate 0x1445f1d90 (by value): category Gamepad and not AnyKey
		GamepadKeys = AllKeys.FilterByPredicate([](FKey Key)
		{
			return EKeys::GetKeyDetails(Key)->GetMenuCategory() == EKeys::NAME_GamepadCategory
				&& Key != EKeys::AnyKey;
		});
	}
	return GamepadKeys;
}

// 0x1445d7990: PrimaryComponentTick.bCanEverTick (+0x42 |= 2), then bWantsInitializeComponent (+0x92 |= 0x80)
ULuauInputPlugin::ULuauInputPlugin()
{
	PrimaryComponentTick.bCanEverTick = true;
	bWantsInitializeComponent = true;
}

// slot 116, 0x144611920
void ULuauInputPlugin::InitializeComponent()
{
	Super::InitializeComponent();
	PlayerController = GetWorld()->GetFirstPlayerController();
}

// slot 121, 0x144620d30
void ULuauInputPlugin::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// 0x144620d48..0x144620d55: shipping evaluates GetWorld() once and discards the result (an ensure()/verify() or an
	// unused local in the source; indistinguishable in shipping), then calls it again for the net-mode test.
	(void)GetWorld();
	// 0x144620d71..0x144620d79: InternalGetNetMode() == NM_ListenServer (2) skips the whole body.
	if (GetWorld()->GetNetMode() != NM_ListenServer)
	{
		for (FKey Key : GetKeyboardKeys())
		{
			// No null check on PlayerController in shipping.
			if (PlayerController->WasInputKeyJustPressed(Key))
			{
				// Shipping copies Key for the event before this lookup (0x144620e1f).
				if (ULuauScriptRunner* ScriptRunner = GetOwner()->FindComponentByClass<ULuauScriptRunner>())
				{
					// TODO(ida 0x1445d5470): ScriptRunner->"call script event"("OnKeyDown", Key copy) (ANSI name, FKey by
					//   reference). ULuauScriptRunner member, Luau layer: for each loaded script (TArray @+0x140, 32-byte
					//   {FString, lua_State* +0x10, int32 Ref +0x18}) look up the global function by name and pcall it with
					//   the key; on error it reports "Native Event '<name>'...". Needs ULuauScriptRunner + Luau layer.
				}
			}
			else if (PlayerController->WasInputKeyJustReleased(Key))
			{
				if (ULuauScriptRunner* ScriptRunner = GetOwner()->FindComponentByClass<ULuauScriptRunner>())
				{
					// TODO(ida 0x1445d5470): ScriptRunner->"call script event"("OnKeyUp", Key copy), as above.
				}
			}
		}
	}
}

// ILuauPlugin slot 2, 0x1446168e0 (entered through the +0xA8 sub-object; this = component)
void ULuauInputPlugin::Unknown_LuauSlot2(FUnknownLuauScriptContext& Context)
{
	// TODO(ida 0x1446168e0): Luau binding layer. Shipping, in order:
	//   1. 0x1445f79f0(Context, std::function capturing this (vtable 0x14801bd40, call 0x144623d30 -> 0x1445d4950)):
	//      opens a binding namespace on Context's lua_State (+0x10) and runs the callback on it.
	//   2. L = GetWorld()->GetSubsystem<ULuauVM>() (0x1445d78c0) -> lua_State* at ULuauVM +0x458; if lua_checkstack(L, 1)
	//      (0x146e3e420): lua_getfield(L, LUA_GLOBALSINDEX, "Input") and InputRef = lua_ref(L, -1), pop; else InputRef = -1.
	//   3. On Context's state (if lua_checkstack): lua_pushstring(L2, "Input", 5) (0x146e3f520).
	//   4. Builds a metatable on the context's environment table (0x1445e7ee0 / 0x144629130) with __index = the global
	//      "Input" table (lua_rawgeti REGISTRY InputRef, setfield "__index" 0x146e40240, setmetatable 0x146e40310), then
	//      lua_unref's the temporary refs (0x146e40d50).
}

// native thunk 0x144624cd0, impl 0x1446007b0
void ULuauInputPlugin::BindLuauClasses(ULuauVM* luauVM)
{
	// TODO(ida 0x1446007b0): Luau binding layer (lua_State* = luauVM +0x458, not declared on ULuauVM). Shipping, in order:
	//   lua_getfield(L, LUA_GLOBALSINDEX, "_G") (0x146e3ea30); namespace "Input" (0x1445e65a0); class "Key" (0x1445e40e0);
	//   pop the two outer stack guards.
	for (FKey Key : GetKeyboardKeys())
	{
		const FString KeyName = Key.ToString(); // 0x1411e89b0
		// TODO(ida 0x1446007b0): converter 0x140fcfa60 (128-char inline TCHAR->narrow); push a full userdata (tag 31,
		//   dtor 0x1445cae00) holding a copy of Key with class metatable 0x1445de690, and add it as static property
		//   Input.Key[<KeyName>] (0x144623ec0).
	}
	// TODO(ida 0x1446007b0): then on the Key class: ctor-like userdata (tag 15, 0x1445cdab0) with metatable 0x1445dd1c0;
	//   "__eq" (0x146e3f5e0 / 0x146e3fc10); a light userdata of ToString 0x1411e89b0 with 0x1445dc350 and
	//   "__tostring" set on both the class and the const-class metatables; pop 4; namespace "Gamepad" under "Input".
	for (FKey Key : GetGamepadKeys())
	{
		const FString FieldName = Key.ToString().Replace(TEXT("Gamepad_"), TEXT("")); // 0x140fcaf90, IgnoreCase
		// TODO(ida 0x1446007b0): push a userdata copy of Key (tag 31, 0x1445cae00 / 0x1445de690) as static property
		//   Input.Gamepad[<FieldName>] (0x144623ec0), plus a pushed closure 0x144629320 set via 0x144623fb0 under the
		//   same name.
	}
	// TODO(ida 0x1446007b0): endNamespace x2 (lua_settop -2 each), restore the "_G" guard.
}
