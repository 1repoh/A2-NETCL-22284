// @reconstructed
// NOTE: ctor 0x1445d7990, InitializeComponent 0x144611920, TickComponent 0x144620d30, the cached key lists 0x14460fc10 /
//       0x14460f940 and their filters 0x1445f1e90 / 0x1445f1d90, BindLuauClasses 0x1446007b0 (global Input.Key / Input.Gamepad
//       tables of FKey values) and PreScriptLoad 0x1446168e0 (the script environment's Input).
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
#include "LuauBinding.h"
#include "ULuauVM.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
THIRD_PARTY_INCLUDES_END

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
					ScriptRunner->CallScriptEvent("OnKeyDown", Key); // 0x1445d5470
				}
			}
			else if (PlayerController->WasInputKeyJustReleased(Key))
			{
				if (ULuauScriptRunner* ScriptRunner = GetOwner()->FindComponentByClass<ULuauScriptRunner>())
				{
					ScriptRunner->CallScriptEvent("OnKeyUp", Key);
				}
			}
		}
	}
}

// ILuauPlugin slot 2 (PreScriptLoad), 0x1446168e0 (entered through the +0xA8 sub-object; this = component)
void ULuauInputPlugin::PreScriptLoad(ScriptInfo& Context)
{
	// The script environment gets its own "Input" table whose __index is the global Input table.
	lua_State* L = Context.Env.L;
	if (L == nullptr || Context.Env.Ref == -1 || !lua_checkstack(L, 4))
	{
		return;
	}
	lua_rawgeti(L, LUA_REGISTRYINDEX, Context.Env.Ref);
	lua_createtable(L, 0, 0);
	lua_createtable(L, 0, 1);
	lua_getglobal(L, "Input");
	lua_setfield(L, -2, "__index");
	lua_setmetatable(L, -2);
	lua_setfield(L, -2, "Input");
	lua_pop(L, 1);
}

// native thunk 0x144624cd0, impl 0x1446007b0
void ULuauInputPlugin::BindLuauClasses(ULuauVM* luauVM)
{
	lua_State* L = luauVM != nullptr ? luauVM->GetLuaState() : nullptr;
	if (L == nullptr)
	{
		return;
	}
	// _G.Input = { Key = { <KeyName> = FKey ... }, Gamepad = { <Name without "Gamepad_"> = FKey ... } }
	lua_createtable(L, 0, 2);
	lua_createtable(L, 0, 0);
	for (FKey Key : GetKeyboardKeys())
	{
		const FString KeyName = Key.ToString(); // 0x1411e89b0
		LuauBinding::PushStruct(L, FKey::StaticStruct(), &Key);
		lua_setfield(L, -2, TCHAR_TO_UTF8(*KeyName));
	}
	lua_setfield(L, -2, "Key");
	lua_createtable(L, 0, 0);
	for (FKey Key : GetGamepadKeys())
	{
		const FString FieldName = Key.ToString().Replace(TEXT("Gamepad_"), TEXT("")); // 0x140fcaf90, IgnoreCase
		LuauBinding::PushStruct(L, FKey::StaticStruct(), &Key);
		lua_setfield(L, -2, TCHAR_TO_UTF8(*FieldName));
	}
	lua_setfield(L, -2, "Gamepad");
	lua_setglobal(L, "Input");
}
