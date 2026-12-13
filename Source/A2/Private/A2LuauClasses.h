// Shared helpers for the A2 plugins' BindLuauClasses (shipping LuaBridge registrations: a global class table on _G, properties as
// member-offset getter / setter closures, functions as member-function closures). Here they become native members of the UClass in the
// Luau object binding (LuauBinding::RegisterNativeProperty / RegisterNativeMethod).
#pragma once

#include "CoreMinimal.h"
#include "LuauBinding.h"
#include "ULuauVM.h"
#include "UObject/UObjectIterator.h"
#include "Engine/World.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
#include "lualib.h"
THIRD_PARTY_INCLUDES_END

namespace A2LuauClasses
{
	inline lua_State* StateOf(ULuauVM* VM)
	{
		return VM != nullptr ? VM->GetLuaState() : nullptr;
	}

	// int32 member property (shipping addProperty with the member offset as the closure upvalue)
	template<typename TClass>
	void IntProperty(const char* Name, int32 TClass::* Member, bool bWritable = true)
	{
		LuauBinding::RegisterNativeProperty(TClass::StaticClass(), Name,
			[Member](lua_State* L, UObject* Self) { lua_pushnumber(L, static_cast<TClass*>(Self)->*Member); return 1; },
			bWritable ? LuauBinding::FNativeSetter([Member](lua_State* L, UObject* Self, int Index) { static_cast<TClass*>(Self)->*Member = (int32)luaL_checknumber(L, Index); })
			          : LuauBinding::FNativeSetter());
	}

	template<typename TClass>
	void FloatProperty(const char* Name, float TClass::* Member, bool bWritable = true)
	{
		LuauBinding::RegisterNativeProperty(TClass::StaticClass(), Name,
			[Member](lua_State* L, UObject* Self) { lua_pushnumber(L, static_cast<TClass*>(Self)->*Member); return 1; },
			bWritable ? LuauBinding::FNativeSetter([Member](lua_State* L, UObject* Self, int Index) { static_cast<TClass*>(Self)->*Member = (float)luaL_checknumber(L, Index); })
			          : LuauBinding::FNativeSetter());
	}

	template<typename TClass>
	void BoolProperty(const char* Name, bool TClass::* Member, bool bWritable = true)
	{
		LuauBinding::RegisterNativeProperty(TClass::StaticClass(), Name,
			[Member](lua_State* L, UObject* Self) { lua_pushboolean(L, static_cast<TClass*>(Self)->*Member); return 1; },
			bWritable ? LuauBinding::FNativeSetter([Member](lua_State* L, UObject* Self, int Index) { static_cast<TClass*>(Self)->*Member = lua_toboolean(L, Index) != 0; })
			          : LuauBinding::FNativeSetter());
	}

	template<typename TClass, typename TObject>
	void ObjectProperty(const char* Name, TObjectPtr<TObject> TClass::* Member)
	{
		LuauBinding::RegisterNativeProperty(TClass::StaticClass(), Name,
			[Member](lua_State* L, UObject* Self) { LuauBinding::PushObject(L, (static_cast<TClass*>(Self)->*Member).Get()); return 1; },
			[Member](lua_State* L, UObject* Self, int Index) { static_cast<TClass*>(Self)->*Member = Cast<TObject>(LuauBinding::ToObject(L, Index)); });
	}

	template<typename TClass>
	void ByteProperty(const char* Name, uint8 TClass::* Member)
	{
		LuauBinding::RegisterNativeProperty(TClass::StaticClass(), Name,
			[Member](lua_State* L, UObject* Self) { lua_pushnumber(L, static_cast<TClass*>(Self)->*Member); return 1; },
			[Member](lua_State* L, UObject* Self, int Index) { static_cast<TClass*>(Self)->*Member = (uint8)luaL_checknumber(L, Index); });
	}

	// closure returning the first live instance of the UClass in upvalue 1 in this state's world (nil when there is none)
	inline int ReturnInstanceOf(lua_State* L)
	{
		const UClass* Class = static_cast<const UClass*>(lua_tolightuserdata(L, lua_upvalueindex(1)));
		UWorld* World = LuauBinding::GetWorld(L);
		for (TObjectIterator<UObject> It(RF_ClassDefaultObject, true); It; ++It)
		{
			if (It->IsA(Class) && (World == nullptr || It->GetWorld() == World) && IsValid(*It))
			{
				LuauBinding::PushObject(L, *It);
				return 1;
			}
		}
		lua_pushnil(L);
		return 1;
	}

	// Shipping pattern: _G.<ClassName> class table with a <GetterName> function returning the component (BindLuauClasses is static, so the
	// lookup happens at call time: the first live instance of Class in the state's world).
	inline void ClassWithInstanceGetter(ULuauVM* VM, const char* ClassName, const char* GetterName, const UClass* Instance)
	{
		lua_State* L = StateOf(VM);
		if (L == nullptr || Instance == nullptr)
		{
			return;
		}
		LuauBinding::EnsureGlobalClassTable(L, ClassName);
		lua_getglobal(L, ClassName);
		lua_pushlightuserdata(L, const_cast<UClass*>(Instance));
		lua_pushcclosure(L, &ReturnInstanceOf, GetterName, 1);
		lua_setfield(L, -2, GetterName);
		lua_pop(L, 1);
	}
}
