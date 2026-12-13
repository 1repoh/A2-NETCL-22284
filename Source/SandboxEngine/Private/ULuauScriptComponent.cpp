// @reconstructed
// NOTE: OnComponentDestroyed is NOT an override here (it is ULuauScriptRunner's, 0x144614250). BeginPlay/EndPlay/TickComponent are plain
// NOTE:   Super jump thunks (not declared): slot 118 0x1446cc050 = jmp ULuauScriptRunner::BeginPlay 0x1445ffe70, slot 121 0x1446fd800 =
// NOTE:   jmp ULuauScriptRunner::TickComponent 0x142f44ce0, so the inherited overrides already match.
// NOTE: ctor 0x1446c0390: clears UActorComponent byte +0x42 bit 1 (no tick) and sets ULuauScriptRunner::bUnknown0A8 (+0xA8) = 1.
// NOTE: prefab scripts: LoadPrefabScripts (the component scripts of the prefab data, compiled after the External Definitions rewrite
// NOTE:   0x1446f21d0), BindExternalReferences (the references blob of each script, hook 0x14471af30 -> 0x1447191c0) and CallScriptFunction
// NOTE:   (the "BeginPlay" call 0x14470ec00).
#include "ULuauScriptComponent.h"
#include "Engine/World.h"
#include "LuauBinding.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "NetworkedObjectPrefab.h"
#include "NetVarStore.h"
#include "UGamemodesManager.h"
#include "ULoadedGameMode.h"
#include "ULuauBehavior.h"
#include "ULuauVM.h"
#include "UModuleStateLuaAPI.h"
#include "UPrefabComponent.h"
#include "GameFramework/Actor.h"
#include "Components/SceneComponent.h"
#include "UObject/WeakObjectPtr.h"
#include "USandboxEngine.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
THIRD_PARTY_INCLUDES_END

DEFINE_LOG_CATEGORY_STATIC(LogLuauScriptComponent, Log, All);

namespace
{
	FNetworkedObjectPrefabData* PrefabDataOf(UPrefabComponent* Prefab)
	{
		if (Prefab == nullptr || Prefab->RootRef.Id.Store == nullptr)
		{
			return nullptr;
		}
		return GetPrefabNode(Prefab->RootRef.Id)->GetData();
	}

	// One entry of a references blob (version 2): uint16 tag, FString local name, uint8 kind, the target prefab id's B/C/D words, FString
	// component key. (The id's A word is not stored; the editor writes ids whose A word is the prefab's own A word or 0.)
	struct FExternalReference
	{
		FString Name;
		uint32 IdB = 0;
		uint32 IdC = 0;
		uint32 IdD = 0;
		FString ComponentKey;
	};

	bool ReadAnsiString(const TArray<uint8>& Bytes, int32& Cursor, FString& Out)
	{
		if (Cursor + 4 > Bytes.Num())
		{
			return false;
		}
		int32 Length = 0;
		FMemory::Memcpy(&Length, Bytes.GetData() + Cursor, 4);
		Cursor += 4;
		if (Length < 0)
		{
			const int32 Chars = -Length;
			if (Cursor + Chars * 2 > Bytes.Num())
			{
				return false;
			}
			Out = FString(Chars - 1, reinterpret_cast<const UTF16CHAR*>(Bytes.GetData() + Cursor));
			Cursor += Chars * 2;
			return true;
		}
		if (Cursor + Length > Bytes.Num())
		{
			return false;
		}
		Out = Length > 0 ? FString(Length - 1, reinterpret_cast<const ANSICHAR*>(Bytes.GetData() + Cursor)) : FString();
		Cursor += Length;
		return true;
	}

	TArray<FExternalReference> DecodeReferences(const TArray<uint8>& Bytes)
	{
		TArray<FExternalReference> Result;
		if (Bytes.Num() < 9 || Bytes[0] != 2)
		{
			return Result;
		}
		int32 Cursor = 5; // version byte, int32 1
		int32 Count = 0;
		FMemory::Memcpy(&Count, Bytes.GetData() + Cursor, 4);
		Cursor += 4;
		for (int32 Index = 0; Index < Count && Cursor + 2 <= Bytes.Num(); ++Index)
		{
			FExternalReference Reference;
			Cursor += 2; // entry tag (0x2D)
			if (!ReadAnsiString(Bytes, Cursor, Reference.Name) || Cursor + 13 > Bytes.Num())
			{
				break;
			}
			Cursor += 1; // kind (2 = prefab component)
			FMemory::Memcpy(&Reference.IdB, Bytes.GetData() + Cursor, 4);
			FMemory::Memcpy(&Reference.IdC, Bytes.GetData() + Cursor + 4, 4);
			FMemory::Memcpy(&Reference.IdD, Bytes.GetData() + Cursor + 8, 4);
			Cursor += 12;
			if (!ReadAnsiString(Bytes, Cursor, Reference.ComponentKey))
			{
				break;
			}
			Result.Add(MoveTemp(Reference));
		}
		return Result;
	}

	UPrefabComponent* FindPrefabById(USandboxEngine* Engine, uint32 B, uint32 C, uint32 D)
	{
		for (const TPair<FString, TObjectPtr<UPrefabComponent>>& Pair : Engine->objectMap)
		{
			FGuid Guid;
			if (FGuid::Parse(Pair.Key, Guid) && Guid.B == B && Guid.C == C && Guid.D == D)
			{
				return Pair.Value;
			}
		}
		return nullptr;
	}

	ULuauBehavior* FindBehavior(UPrefabComponent* Prefab, const FString& Key)
	{
		if (Prefab == nullptr)
		{
			return nullptr;
		}
		if (const TObjectPtr<ULuauBehavior>* Found = Prefab->CComponentsNameTable.Find(Key))
		{
			return *Found;
		}
		if (const TObjectPtr<ULuauBehavior>* Found = Prefab->CComponentsIDTable.Find(Key))
		{
			return *Found;
		}
		return nullptr;
	}
}

// ---- A2 remake addition (not in the shipping API): "Object", the script's own prefab actor, so user scripts can move it.
//   Object.getLocalPosition() -> Vector, Object.setLocalPosition(Vector)  (relative to the gamemode slot, as the level data)
//   Object.getWorldPosition() -> Vector, Object.setWorldPosition(Vector)
// The actor is held weakly (a userdata upvalue holding an FWeakObjectPtr; trivially destructible).
namespace
{
	AActor* ObjectActorOf(lua_State* L)
	{
		const FWeakObjectPtr* Weak = static_cast<const FWeakObjectPtr*>(lua_touserdata(L, lua_upvalueindex(1)));
		return Weak != nullptr ? Cast<AActor>(Weak->Get()) : nullptr;
	}
	// Object.f(v) and Object:f(v) both work: a leading table argument (the Object table) is skipped
	int ObjectArg(lua_State* L) { return lua_istable(L, 1) ? 2 : 1; }
	int ObjectGetLocalPosition(lua_State* L)
	{
		AActor* Actor = ObjectActorOf(L);
		LuauBinding::PushVector(L, Actor != nullptr && Actor->GetRootComponent() != nullptr ? Actor->GetRootComponent()->GetRelativeLocation() : FVector::ZeroVector);
		return 1;
	}
	int ObjectSetLocalPosition(lua_State* L)
	{
		FVector Value;
		if (AActor* Actor = ObjectActorOf(L); Actor != nullptr && LuauBinding::ToVector(L, ObjectArg(L), Value))
		{
			Actor->SetActorRelativeLocation(Value);
		}
		return 0;
	}
	int ObjectGetWorldPosition(lua_State* L)
	{
		AActor* Actor = ObjectActorOf(L);
		LuauBinding::PushVector(L, Actor != nullptr ? Actor->GetActorLocation() : FVector::ZeroVector);
		return 1;
	}
	int ObjectSetWorldPosition(lua_State* L)
	{
		FVector Value;
		if (AActor* Actor = ObjectActorOf(L); Actor != nullptr && LuauBinding::ToVector(L, ObjectArg(L), Value))
		{
			Actor->SetActorLocation(Value);
		}
		return 0;
	}
	// sets env.Object (the table on top of Env's stack slot) for Actor
	void PushObjectTable(lua_State* L, AActor* Actor)
	{
		lua_createtable(L, 0, 4);
		const struct { const char* Name; lua_CFunction Fn; } Functions[] = { { "getLocalPosition", &ObjectGetLocalPosition }, { "setLocalPosition", &ObjectSetLocalPosition },
			{ "getWorldPosition", &ObjectGetWorldPosition }, { "setWorldPosition", &ObjectSetWorldPosition } };
		for (const auto& Function : Functions)
		{
			new (lua_newuserdata(L, sizeof(FWeakObjectPtr))) FWeakObjectPtr(Actor);
			lua_pushcclosure(L, Function.Fn, Function.Name, 1);
			lua_setfield(L, -2, Function.Name);
		}
	}
}

// ctor 0x1446c0390
ULuauScriptComponent::ULuauScriptComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bUnknown0A8 = true;
}

void ULuauScriptComponent::LoadPrefabScripts(UPrefabComponent* Prefab)
{
	const FNetworkedObjectPrefabData* Data = PrefabDataOf(Prefab);
	UWorld* World = GetWorld();
	if (Data == nullptr || World == nullptr)
	{
		return;
	}
	const bool bAuthority = World->GetNetMode() != NM_Client;
	ULoadedGameMode* Gamemode = Prefab->Gamemode;
	for (const FNetworkedObjectPrefabComponent& Component : Data->Components)
	{
		if (Component.Script.IsEmpty() || (Component.bServerOnly && !bAuthority))
		{
			continue;
		}
		const FString Path = FPaths::Combine(FolderLocation, Component.Script);
		FString Source;
		if (!FFileHelper::LoadFileToString(Source, *Path))
		{
			UE_LOG(LogLuauScriptComponent, Warning, TEXT("Script %s of prefab %s not found (%s)"), *Component.Script, *Data->Name, *Path);
			continue;
		}
		TArray<FString> ExternalNames;
		UE_LOG(LogLuauScriptComponent, Log, TEXT("Prefab %s: loading script %s"), *Data->Name, *Component.Script);
		const FString Rewritten = LuauBinding::RewriteExternalDefinitions(Source, ExternalNames); // 0x1446f21d0
		LoadScriptSource(Component.Key.ToString(), Rewritten, [Gamemode, Prefab](ScriptInfo& Script)
		{
			// the script environment's "Gamemode" is the gamemode's GamemodeState API
			if (Gamemode != nullptr && Gamemode->ModuleStateLuaAPI != nullptr && Script.Env.L != nullptr)
			{
				lua_State* L = Script.Env.L;
				lua_rawgeti(L, LUA_REGISTRYINDEX, Script.Env.Ref);
				LuauBinding::PushObject(L, Gamemode->ModuleStateLuaAPI);
				lua_setfield(L, -2, "Gamemode");
				lua_pop(L, 1);
			}
			// "Object": this prefab's actor (remake addition, see PushObjectTable)
			if (Prefab != nullptr && Prefab->actor != nullptr && Script.Env.L != nullptr)
			{
				lua_State* L = Script.Env.L;
				lua_rawgeti(L, LUA_REGISTRYINDEX, Script.Env.Ref);
				PushObjectTable(L, Prefab->actor);
				lua_setfield(L, -2, "Object");
				lua_pop(L, 1);
			}
		});
	}
}

void ULuauScriptComponent::BindExternalReferences(UPrefabComponent* Prefab)
{
	const FNetworkedObjectPrefabData* Data = PrefabDataOf(Prefab);
	USandboxEngine* Engine = Prefab != nullptr && Prefab->Gamemode != nullptr ? Prefab->Gamemode->ObjectPrefabManagerSystem.Get() : nullptr;
	if (Data == nullptr || Engine == nullptr)
	{
		return;
	}
	for (ScriptInfo& Script : Scripts)
	{
		lua_State* L = Script.Env.L;
		if (L == nullptr || Script.Env.Ref == -1)
		{
			continue;
		}
		lua_rawgeti(L, LUA_REGISTRYINDEX, Script.Env.Ref);
		const int Env = lua_gettop(L);

		if (const FNetworkedObjectPrefabReference* References = Data->References.Find(FName(*Script.Name)))
		{
			for (const FExternalReference& Reference : DecodeReferences(References->Bytes))
			{
				UPrefabComponent* Target = FindPrefabById(Engine, Reference.IdB, Reference.IdC, Reference.IdD);
				ULuauBehavior* Behavior = FindBehavior(Target, Reference.ComponentKey);
				if (Behavior == nullptr)
				{
					UE_LOG(LogLuauScriptComponent, Verbose, TEXT("%s: external definition %s (%s) not found (prefab %s: %s)"), *Script.Name, *Reference.Name, *Reference.ComponentKey, Target ? *Target->PrefabName : TEXT("missing"), Target ? *FString::Join([Target]() { TArray<FString> Names; for (const auto& Pair : Target->CComponentsIDTable) { Names.Add(Pair.Key + TEXT("=") + GetNameSafe(Pair.Value ? Pair.Value->GetClass() : nullptr)); } return Names; }(), TEXT(", ")) : TEXT(""));
					continue;
				}
				LuauBinding::PushObject(L, Behavior);
				lua_setfield(L, Env, TCHAR_TO_UTF8(*Reference.Name));
			}
		}

		// "props": the component's configured values over the script's defaults
		for (const FNetworkedObjectPrefabComponent& Component : Data->Components)
		{
			if (Component.Key != FName(*Script.Name) || Component.Props.Num() == 0)
			{
				continue;
			}
			lua_getfield(L, Env, "props");
			if (!lua_istable(L, -1))
			{
				lua_pop(L, 1);
				lua_createtable(L, 0, Component.Props.Num());
				lua_pushvalue(L, -1);
				lua_setfield(L, Env, "props");
			}
			for (const FNetworkedObjectPrefabComponentProp& Prop : Component.Props)
			{
				const FNetworkedVariable* Value = Prop.Value;
				if (Value == nullptr)
				{
					continue;
				}
				if (Value->Type == GNetVarTypeId_Number) lua_pushnumber(L, static_cast<const FNetworkedNumber*>(Value)->Value);
				else if (Value->Type == GNetVarTypeId_Bool) lua_pushboolean(L, static_cast<const FNetworkedBool*>(Value)->Value);
				else if (Value->Type == GNetVarTypeId_String) lua_pushstring(L, TCHAR_TO_UTF8(*static_cast<const FNetworkedString*>(Value)->Value));
				else if (Value->Type == GNetVarTypeId_Vector3) LuauBinding::PushVector(L, static_cast<const FNetworkedVector3*>(Value)->Value);
				else continue;
				lua_setfield(L, -2, TCHAR_TO_UTF8(*Prop.Key));
			}
			lua_pop(L, 1);
		}
		lua_settop(L, Env - 1);
	}
}

void ULuauScriptComponent::CallScriptFunction(const char* Name)
{
	for (ScriptInfo& Script : Scripts)
	{
		lua_State* L = Script.Env.L;
		if (L == nullptr || Script.Env.Ref == -1)
		{
			continue;
		}
		lua_rawgeti(L, LUA_REGISTRYINDEX, Script.Env.Ref);
		lua_getfield(L, -1, Name);
		if (lua_isfunction(L, -1))
		{
			const FLuaRef Function = FLuaRef::FromStack(L, -1);
			lua_pop(L, 2);
			LuauBinding::CallRef(Function, FString::Printf(TEXT("%s:%s"), *Script.Name, UTF8_TO_TCHAR(Name)));
		}
		else
		{
			lua_pop(L, 2);
		}
	}
}
