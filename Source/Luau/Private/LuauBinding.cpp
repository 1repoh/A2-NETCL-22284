// @reconstructed
// Luau <-> Unreal binding (see LuauBinding.h). Shipping registers each cooked type with LuaType slot 4 (LuaClassType 0x144617680:
// instance metatable Name60 with __tostring 0x14462b390 / __index 0x14462dd00 / __newindex 0x14462f730 / __iter 0x144630380 /
// __eq 0x144630c70 and the tag-69 userdata dtor 0x1446317c0; static metatable TypeName with __tostring 0x144631f00 / __index
// 0x144632760; the static object (tag 68) stored as global Name50). Enums (0x144617c30) go into the global "Enum" table.
#include "LuauBinding.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "LuauDelegateListener.h"
#include "LuauTypes.h"
#include "Serialization/MemoryWriter.h"
#include "Serialization/MemoryReader.h"
#include "UObject/EnumProperty.h"
#include "UObject/StrongObjectPtr.h"
#include "UObject/TextProperty.h"
#include "UObject/UnrealType.h"
#include "USacrificialUClass.h"
#include "UTypeContainer.h"
#include "UUnrealLuaBridge.h"
#include "UnrealLuaBridge/LuauBridgeTypeData.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
#include "lualib.h"
#include "luacode.h"
THIRD_PARTY_INCLUDES_END

DEFINE_LOG_CATEGORY_STATIC(LogLuauBinding, Log, All);

// Set by ULuauClock::Timeout (shipping holder 0x149c07d40); CallUFunction turns the call's result into a Promise.
TSharedPtr<FLuauTimeoutWaiter> GLuauPendingTimeout;

namespace
{
	using namespace LuauBinding;

	struct FObjectUD
	{
		TWeakObjectPtr<UObject> Object;
	};

	struct FStaticClassUD
	{
		UClass* Class;
	};

	struct FStructUD
	{
		const UScriptStruct* Struct;
		uint32 Offset;

		void* Data() { return reinterpret_cast<uint8*>(this) + Offset; }
	};

	struct FMember
	{
		UFunction* Function = nullptr;
		FProperty* Property = nullptr;
		UFunction* Getter = nullptr;
		UFunction* Setter = nullptr;
	};

	TMap<const UClass*, const LuaClassType*> GClassTypes;
	TMap<const UScriptStruct*, const LuaStructType*> GStructTypes;
	TMap<TPair<const UStruct*, FName>, FMember> GMemberCache;
	TMap<TPair<TWeakObjectPtr<UObject>, FMulticastDelegateProperty*>, TUniquePtr<FLuauDelegateBinding>> GDelegateBindings;
	TMap<const LuaType*, LuauBinding::ETypeKind> GTypeKinds;

	const char* const ObjectCacheKey = "A2.ObjectCache";
	const char* const GenericObjectMeta = "A2.UObject";
	const char* const GenericStaticMeta = "A2.UObject.Class";
	const char* const GenericStructMeta = "A2.UStruct";

	// A full object path, or a native "Module.Name" (as the cooked type data stores native types, e.g. "A2.CellStyle"), which is
	// /Script/Module.Name. Full paths win over native names.
	FString FindPath(const FString& A, const FString& B, const TArray<FString>& Others)
	{
		if (A.StartsWith(TEXT("/"))) return A;
		if (B.StartsWith(TEXT("/"))) return B;
		for (const FString& Other : Others)
		{
			if (Other.StartsWith(TEXT("/"))) return Other;
		}
		auto IsNativeName = [](const FString& Name) { return !Name.IsEmpty() && !Name.Contains(TEXT(" ")) && Name.Contains(TEXT(".")) && !Name.Contains(TEXT("/")); };
		if (IsNativeName(A)) return TEXT("/Script/") + A;
		if (IsNativeName(B)) return TEXT("/Script/") + B;
		for (const FString& Other : Others)
		{
			if (IsNativeName(Other)) return TEXT("/Script/") + Other;
		}
		return FString();
	}

	UClass* ResolveClass(const LuaClassType& Type)
	{
		const FString Path = FindPath(Type.Name218, Type.Name230, Type.Names248);
		if (Path.IsEmpty())
		{
			return nullptr;
		}
		UClass* Class = FindObject<UClass>(nullptr, *Path);
		if (Class == nullptr && Path.StartsWith(TEXT("/Game/")))
		{
			Class = LoadObject<UClass>(nullptr, *Path, nullptr, LOAD_NoWarn | LOAD_Quiet);
		}
		return Class;
	}

	UScriptStruct* ResolveStruct(const LuaStructType& Type)
	{
		const FString Path = FindPath(Type.Name220, Type.Name238, TArray<FString>());
		return Path.IsEmpty() ? nullptr : FindObject<UScriptStruct>(nullptr, *Path);
	}

	bool IsWorldParam(const FProperty* Param)
	{
		if (const FObjectPropertyBase* ObjectProp = CastField<FObjectPropertyBase>(Param))
		{
			return ObjectProp->PropertyClass != nullptr && (ObjectProp->PropertyClass->IsChildOf(UWorld::StaticClass())
				|| Param->GetFName() == TEXT("WorldContextObject"));
		}
		return false;
	}

	bool IsInputParam(const FProperty* Param)
	{
		if (Param->HasAnyPropertyFlags(CPF_ReturnParm))
		{
			return false;
		}
		return !Param->HasAnyPropertyFlags(CPF_OutParm) || Param->HasAnyPropertyFlags(CPF_ReferenceParm | CPF_ConstParm);
	}

	bool IsOutputParam(const FProperty* Param)
	{
		return Param->HasAnyPropertyFlags(CPF_OutParm) && !Param->HasAnyPropertyFlags(CPF_ConstParm | CPF_ReturnParm);
	}

	void ResolveAccessorName(const UStruct* Struct, FName Name, FMember& Member)
	{
		if (Name.IsNone())
		{
			return;
		}
		if (const UClass* Class = Cast<UClass>(Struct))
		{
			if (UFunction* Function = Class->FindFunctionByName(Name))
			{
				int32 NumInputs = 0;
				for (TFieldIterator<FProperty> It(Function); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
				{
					if (IsInputParam(*It) && !IsWorldParam(*It))
					{
						++NumInputs;
					}
				}
				if (NumInputs == 0 && Function->GetReturnProperty() != nullptr && Member.Getter == nullptr)
				{
					Member.Getter = Function;
				}
				else if (NumInputs == 1 && Member.Setter == nullptr)
				{
					Member.Setter = Function;
				}
				return;
			}
		}
		if (Member.Property == nullptr)
		{
			Member.Property = Struct->FindPropertyByName(Name);
		}
	}

	bool SearchComposite(const UStruct* Struct, const LuaCompositeType& Type, const FString& Key, FMember& Member)
	{
		const UClass* Class = Cast<UClass>(Struct);
		auto SearchFunctions = [&](const auto& Functions)
		{
			for (const FLuaBridgeFunctionInfo& Info : Functions)
			{
				if (Info.Name == Key && Class != nullptr)
				{
					Member.Function = Class->FindFunctionByName(Info.NativeName.IsNone() ? FName(*Info.Name) : Info.NativeName);
					return Member.Function != nullptr;
				}
			}
			return false;
		};
		if (SearchFunctions(Type.Functions) || SearchFunctions(Type.StaticFunctions) || SearchFunctions(Type.NamedFunctions))
		{
			return true;
		}
		auto SearchProperties = [&](const TArray<FLuaBridgePropertyInfo>& Properties)
		{
			for (const FLuaBridgePropertyInfo& Info : Properties)
			{
				if (Info.Name != Key)
				{
					continue;
				}
				if (Info.OptionalName50.IsSet()) ResolveAccessorName(Struct, Info.OptionalName50.GetValue(), Member);
				if (Info.OptionalName5C.IsSet()) ResolveAccessorName(Struct, Info.OptionalName5C.GetValue(), Member);
				if (Info.OptionalString68.IsSet()) ResolveAccessorName(Struct, FName(*Info.OptionalString68.GetValue()), Member);
				if (Member.Getter == nullptr && Member.Property == nullptr)
				{
					Member.Property = Struct->FindPropertyByName(FName(*Info.Name));
				}
				return Member.Getter != nullptr || Member.Property != nullptr;
			}
			return false;
		};
		return SearchProperties(Type.Properties) || SearchProperties(Type.StaticProperties);
	}

	const FMember& ResolveMember(const UStruct* Struct, const char* Key)
	{
		const FName KeyName(Key);
		const TPair<const UStruct*, FName> CacheKey(Struct, KeyName);
		if (const FMember* Cached = GMemberCache.Find(CacheKey))
		{
			return *Cached;
		}

		FMember Member;
		const FString KeyString(UTF8_TO_TCHAR(Key));
		bool bFound = false;
		if (const UClass* Class = Cast<UClass>(Struct))
		{
			for (const UClass* It = Class; It != nullptr && !bFound; It = It->GetSuperClass())
			{
				if (const LuaClassType* const* Type = GClassTypes.Find(It))
				{
					bFound = SearchComposite(Class, **Type, KeyString, Member);
				}
			}
			if (!bFound)
			{
				Member.Function = Class->FindFunctionByName(KeyName);
				bFound = Member.Function != nullptr;
			}
		}
		else if (const LuaStructType* const* Type = GStructTypes.Find(static_cast<const UScriptStruct*>(Struct)))
		{
			bFound = SearchComposite(Struct, **Type, KeyString, Member);
		}
		if (!bFound)
		{
			Member.Property = Struct->FindPropertyByName(KeyName);
			if (Member.Property == nullptr)
			{
				Member.Property = Struct->FindPropertyByName(FName(*(TEXT("b") + KeyString)));
			}
		}
		return GMemberCache.Add(CacheKey, Member);
	}

	// Runs the function on top of Main's stack plus NumArgs arguments in a fresh thread (shipping spawn semantics), so
	// callbacks may yield (Promise:await). Pops them from Main.
	bool ResumeInNewThread(lua_State* Main, int NumArgs, const FString& Context)
	{
		lua_State* Thread = lua_newthread(Main);
		const int ThreadRef = lua_ref(Main, -1);
		lua_pop(Main, 1);
		lua_xmove(Main, Thread, NumArgs + 1);
		const int Status = lua_resume(Thread, nullptr, NumArgs);
		bool bOk = true;
		if (Status != LUA_OK && Status != LUA_YIELD)
		{
			UE_LOG(LogLuauBinding, Error, TEXT("%s: %s"), *Context, *ToDisplayString(Thread, -1));
			bOk = false;
		}
		lua_unref(Main, ThreadRef);
		return bOk;
	}

	// ---- objects ----
	int ObjectIsValid(lua_State* L)
	{
		lua_pushboolean(L, ToObject(L, 1) != nullptr);
		return 1;
	}

	int MethodCall(lua_State* L)
	{
		UFunction* Function = static_cast<UFunction*>(lua_tolightuserdata(L, lua_upvalueindex(1)));
		UObject* Self = ToObject(L, 1);
		if (Self == nullptr)
		{
			luaL_error(L, "'%s' called on an invalid object (use ':' to call methods)", TCHAR_TO_UTF8(*Function->GetName()));
		}
		return CallUFunction(L, Self, Function, 2);
	}

	// component:method(...) forwarded to the owning actor (upvalue 2); argument 1 (the component) is skipped
	int OwnerMethodCall(lua_State* L)
	{
		UFunction* Function = static_cast<UFunction*>(lua_tolightuserdata(L, lua_upvalueindex(1)));
		UObject* Owner = ToObject(L, lua_upvalueindex(2));
		if (Owner == nullptr)
		{
			luaL_error(L, "'%s' called on a component without a valid owner", TCHAR_TO_UTF8(*Function->GetName()));
		}
		return CallUFunction(L, Owner, Function, ToObject(L, 1) != nullptr ? 2 : 1);
	}

	int StaticCall(lua_State* L)
	{
		UFunction* Function = static_cast<UFunction*>(lua_tolightuserdata(L, lua_upvalueindex(1)));
		const int FirstArg = lua_touserdatatagged(L, 1, TagStaticClass) != nullptr ? 2 : 1;
		return CallUFunction(L, Function->GetOwnerClass()->GetDefaultObject(), Function, FirstArg);
	}

	// Drops the bindings whose owner died: unbinds and unroots their USacrificialUClass (shipping purge 0x14460a420, run by the
	// binder every 50 calls; it sweeps the TypeContainer's live-value map +0x1A0 whose entries own these records).
	void PurgeDelegateBindings(UTypeContainer* Container)
	{
		for (auto It = GDelegateBindings.CreateIterator(); It; ++It)
		{
			FLuauDelegateBinding& Binding = *It->Value;
			if (Binding.Owner.IsValid())
			{
				continue;
			}
			if (Binding.Object != nullptr)
			{
				Binding.Object->Binding = nullptr;
				Binding.Object->RemoveFromRoot();
				if (Container != nullptr)
				{
					Container->SacrificialUClasses.Remove(Binding.Object);
				}
			}
			It.RemoveCurrent();
		}
	}

	// The per-(object, delegate) binding (shipping binder 0x144618fe0 binds every delegate of the class eagerly when the object
	// userdata is created (0x1446059c0); the reconstruction binds lazily on the first listen):
	// NewObject<USacrificialUClass> (transient package), rooted (internal flag 0x40000000), appended to
	// Container->SacrificialUClasses, TypeContainer = Container, record +0x28 = the binding; the delegate is bound to "Event" and
	// added through FMulticastDelegateProperty::AddDelegate (vtable +0x1A8).
	FLuauDelegateBinding* FindOrBindDelegate(UTypeContainer* Container, UObject* Owner, FMulticastDelegateProperty* Property)
	{
		const TPair<TWeakObjectPtr<UObject>, FMulticastDelegateProperty*> Key(Owner, Property);
		if (TUniquePtr<FLuauDelegateBinding>* Found = GDelegateBindings.Find(Key))
		{
			return Found->Get();
		}
		if (Container != nullptr && ++Container->DelegateBindCount == 50)
		{
			PurgeDelegateBindings(Container);
			Container->DelegateBindCount = 0;
		}
		TUniquePtr<FLuauDelegateBinding> Binding = MakeUnique<FLuauDelegateBinding>();
		USacrificialUClass* Object = NewObject<USacrificialUClass>(GetTransientPackage());
		Object->AddToRoot();
		if (Container != nullptr)
		{
			Container->SacrificialUClasses.Add(Object);
		}
		Binding->Name = Property->GetName();
		Binding->SignatureFunction = Property->SignatureFunction;
		Binding->Object = Object;
		Object->Binding = Binding.Get();
		Object->TypeContainer = Container;
		Binding->Delegate.BindUFunction(Object, GET_FUNCTION_NAME_CHECKED(USacrificialUClass, Event));
		Binding->Owner = Owner;
		Binding->Property = Property;
		Property->AddDelegate(Binding->Delegate, Owner);
		return GDelegateBindings.Add(Key, MoveTemp(Binding)).Get();
	}

	int DelegateListen(lua_State* L)
	{
		FMulticastDelegateProperty* Property = static_cast<FMulticastDelegateProperty*>(lua_tolightuserdata(L, lua_upvalueindex(1)));
		UObject* Owner = ToObject(L, lua_upvalueindex(2));
		int FunctionIndex = 1;
		while (FunctionIndex <= lua_gettop(L) && !lua_isfunction(L, FunctionIndex))
		{
			++FunctionIndex;
		}
		if (Owner == nullptr || FunctionIndex > lua_gettop(L))
		{
			luaL_error(L, "listen expects a function");
		}
		UTypeContainer* Container = GetTypeContainer();
		FLuauDelegateBinding* Binding = FindOrBindDelegate(Container, Owner, Property);
		Binding->Callbacks.Add(FLuaRef::FromStack(L, FunctionIndex, Container));
		lua_pushnumber(L, Binding->Callbacks.Num());
		return 1;
	}

	void PushDelegate(lua_State* L, FMulticastDelegateProperty* Property, int OwnerIndex)
	{
		const int Owner = lua_absindex(L, OwnerIndex);
		lua_createtable(L, 0, 2);
		lua_pushlightuserdata(L, Property);
		lua_pushvalue(L, Owner);
		lua_pushcclosure(L, &DelegateListen, "listen", 2);
		lua_pushvalue(L, -1);
		lua_setfield(L, -3, "listen");
		lua_setfield(L, -2, "Listen");
	}

	// instance __index (0x14462dd00)
	// Native class extensions (LuauBinding::RegisterNativeProperty / RegisterNativeMethod)
	struct FNativeMember
	{
		LuauBinding::FNativeGetter Getter;
		LuauBinding::FNativeSetter Setter;
		LuauBinding::FNativeMethod Method;
	};
	TMap<TPair<const UClass*, FName>, TUniquePtr<FNativeMember>> GNativeMembers;

	FNativeMember* FindNativeMember(const UClass* Class, const char* Key)
	{
		if (GNativeMembers.Num() == 0)
		{
			return nullptr;
		}
		const FName Name(Key);
		for (const UClass* It = Class; It != nullptr; It = It->GetSuperClass())
		{
			if (TUniquePtr<FNativeMember>* Found = GNativeMembers.Find(TPair<const UClass*, FName>(It, Name)))
			{
				return Found->Get();
			}
		}
		return nullptr;
	}

	int NativeMethodCall(lua_State* L)
	{
		FNativeMember* Member = static_cast<FNativeMember*>(lua_tolightuserdata(L, lua_upvalueindex(1)));
		UObject* Self = ToObject(L, 1);
		if (Self == nullptr)
		{
			luaL_error(L, "method called on an invalid object (use ':' to call methods)");
		}
		return Member->Method(L, Self);
	}

	int ObjectIndex(lua_State* L)
	{
		const char* Key = luaL_checkstring(L, 2);
		UObject* Self = ToObject(L, 1);
		if (FCStringAnsi::Strcmp(Key, "isValid") == 0 || FCStringAnsi::Strcmp(Key, "IsValid") == 0)
		{
			lua_pushcfunction(L, &ObjectIsValid, "isValid");
			return 1;
		}
		if (Self == nullptr)
		{
			lua_pushnil(L);
			return 1;
		}
		if (FNativeMember* Native = FindNativeMember(Self->GetClass(), Key))
		{
			if (Native->Method)
			{
				lua_pushlightuserdata(L, Native);
				lua_pushcclosure(L, &NativeMethodCall, Key, 1);
				return 1;
			}
			if (Native->Getter)
			{
				return Native->Getter(L, Self);
			}
		}
		const FMember& Member = ResolveMember(Self->GetClass(), Key);
		if (Member.Function != nullptr)
		{
			lua_pushlightuserdata(L, Member.Function);
			lua_pushcclosure(L, Member.Function->HasAnyFunctionFlags(FUNC_Static) ? &StaticCall : &MethodCall, Key, 1);
			return 1;
		}
		if (Member.Getter != nullptr)
		{
			lua_settop(L, 0);
			return CallUFunction(L, Self, Member.Getter, 1);
		}
		if (Member.Property != nullptr)
		{
			if (FMulticastDelegateProperty* DelegateProperty = CastField<FMulticastDelegateProperty>(Member.Property))
			{
				PushDelegate(L, DelegateProperty, 1);
				return 1;
			}
			PushProperty(L, Member.Property, Member.Property->ContainerPtrToValuePtr<void>(Self));
			return 1;
		}
		// Blueprint-scripted components (ULuauBlueprintComponent) carry no functions of their own: the script-facing ones are the owning
		// actor blueprint's functions, called on the owner.
		if (const UActorComponent* Component = Cast<UActorComponent>(Self))
		{
			if (AActor* Owner = Component->GetOwner())
			{
				const FMember& OwnerMember = ResolveMember(Owner->GetClass(), Key);
				if (OwnerMember.Function != nullptr)
				{
					lua_pushlightuserdata(L, OwnerMember.Function);
					PushObject(L, Owner);
					lua_pushcclosure(L, &OwnerMethodCall, Key, 2);
					return 1;
				}
				// the owner blueprint's variables and event dispatchers (e.g. a golf tee's onManualStart) resolve on the owner as well
				if (OwnerMember.Property != nullptr)
				{
					if (FMulticastDelegateProperty* DelegateProperty = CastField<FMulticastDelegateProperty>(OwnerMember.Property))
					{
						PushObject(L, Owner);
						PushDelegate(L, DelegateProperty, -1);
						return 1;
					}
					PushProperty(L, OwnerMember.Property, OwnerMember.Property->ContainerPtrToValuePtr<void>(Owner));
					return 1;
				}
				if (OwnerMember.Getter != nullptr)
				{
					lua_settop(L, 0);
					return CallUFunction(L, Owner, OwnerMember.Getter, 1);
				}
			}
		}
		static TSet<const UClass*> GReportedMissing;
		if (!GReportedMissing.Contains(Self->GetClass()))
		{
			GReportedMissing.Add(Self->GetClass());
			FString Functions;
			for (TFieldIterator<UFunction> It(Self->GetClass()); It; ++It)
			{
				if (It->GetOwnerClass() == Self->GetClass())
				{
					Functions += It->GetName() + TEXT(", ");
				}
			}
			UE_LOG(LogLuauBinding, Warning, TEXT("No member '%s' on %s (own functions: %s)"), UTF8_TO_TCHAR(Key), *Self->GetClass()->GetPathName(), *Functions);
		}
		lua_pushnil(L);
		return 1;
	}

	// instance __newindex (0x14462f730)
	int ObjectNewIndex(lua_State* L)
	{
		const char* Key = luaL_checkstring(L, 2);
		UObject* Self = ToObject(L, 1);
		if (Self == nullptr)
		{
			luaL_error(L, "cannot set '%s' on an invalid object", Key);
		}
		if (FNativeMember* Native = FindNativeMember(Self->GetClass(), Key))
		{
			if (Native->Setter)
			{
				Native->Setter(L, Self, 3);
				return 0;
			}
		}
		const FMember& Member = ResolveMember(Self->GetClass(), Key);
		if (Member.Setter != nullptr)
		{
			lua_remove(L, 2);
			lua_remove(L, 1);
			CallUFunction(L, Self, Member.Setter, 1);
			return 0;
		}
		if (Member.Property != nullptr)
		{
			if (!ReadProperty(L, 3, Member.Property, Member.Property->ContainerPtrToValuePtr<void>(Self)))
			{
				luaL_error(L, "invalid value for '%s'", Key);
			}
			return 0;
		}
		luaL_error(L, "'%s' has no member '%s'", TCHAR_TO_UTF8(*Self->GetClass()->GetName()), Key);
	}

	int ObjectToString(lua_State* L)
	{
		UObject* Self = ToObject(L, 1);
		lua_pushstring(L, Self != nullptr ? TCHAR_TO_UTF8(*FString::Printf(TEXT("%s (%s)"), *Self->GetName(), *Self->GetClass()->GetName())) : "<invalid object>");
		return 1;
	}

	int ObjectEq(lua_State* L)
	{
		const FObjectUD* A = static_cast<FObjectUD*>(lua_touserdatatagged(L, 1, TagObject));
		const FObjectUD* B = static_cast<FObjectUD*>(lua_touserdatatagged(L, 2, TagObject));
		lua_pushboolean(L, A != nullptr && B != nullptr && A->Object == B->Object);
		return 1;
	}

	// instance __iter (0x144630380): iterates the object's reflected properties as name, value.
	int ObjectIterNext(lua_State* L)
	{
		UObject* Self = ToObject(L, 1);
		if (Self == nullptr)
		{
			return 0;
		}
		FProperty* Property = lua_isnil(L, 2) ? Self->GetClass()->PropertyLink : nullptr;
		if (Property == nullptr && !lua_isnil(L, 2))
		{
			FProperty* Previous = Self->GetClass()->FindPropertyByName(FName(lua_tostring(L, 2)));
			Property = Previous != nullptr ? Previous->PropertyLinkNext : nullptr;
		}
		while (Property != nullptr && CastField<FMulticastDelegateProperty>(Property) != nullptr)
		{
			Property = Property->PropertyLinkNext;
		}
		if (Property == nullptr)
		{
			return 0;
		}
		lua_pushstring(L, TCHAR_TO_UTF8(*Property->GetName()));
		PushProperty(L, Property, Property->ContainerPtrToValuePtr<void>(Self));
		return 2;
	}

	int ObjectIter(lua_State* L)
	{
		lua_pushcfunction(L, &ObjectIterNext, "next");
		lua_pushvalue(L, 1);
		lua_pushnil(L);
		return 3;
	}

	// static __index (0x144632760)
	int StaticIndex(lua_State* L)
	{
		const FStaticClassUD* Static = static_cast<FStaticClassUD*>(lua_touserdatatagged(L, 1, TagStaticClass));
		const char* Key = luaL_checkstring(L, 2);
		if (Static == nullptr || Static->Class == nullptr)
		{
			lua_pushnil(L);
			return 1;
		}
		const FMember& Member = ResolveMember(Static->Class, Key);
		if (Member.Function != nullptr)
		{
			lua_pushlightuserdata(L, Member.Function);
			lua_pushcclosure(L, &StaticCall, Key, 1);
			return 1;
		}
		if (Member.Property != nullptr)
		{
			PushProperty(L, Member.Property, Member.Property->ContainerPtrToValuePtr<void>(Static->Class->GetDefaultObject()));
			return 1;
		}
		lua_pushnil(L);
		return 1;
	}

	// static __tostring (0x144631f00)
	int StaticToString(lua_State* L)
	{
		const FStaticClassUD* Static = static_cast<FStaticClassUD*>(lua_touserdatatagged(L, 1, TagStaticClass));
		lua_pushstring(L, Static != nullptr && Static->Class != nullptr ? TCHAR_TO_UTF8(*Static->Class->GetName()) : "<class>");
		return 1;
	}

	void MakeObjectMetatable(lua_State* L, const char* Name)
	{
		if (luaL_newmetatable(L, Name) == 0)
		{
			lua_pop(L, 1);
			return;
		}
		lua_pushcfunction(L, &ObjectToString, "__tostring");
		lua_setfield(L, -2, "__tostring");
		lua_pushcfunction(L, &ObjectIndex, "__index");
		lua_setfield(L, -2, "__index");
		lua_pushcfunction(L, &ObjectNewIndex, "__newindex");
		lua_setfield(L, -2, "__newindex");
		lua_pushcfunction(L, &ObjectIter, "__iter");
		lua_setfield(L, -2, "__iter");
		lua_pushcfunction(L, &ObjectEq, "__eq");
		lua_setfield(L, -2, "__eq");
		lua_pushstring(L, Name);
		lua_setfield(L, -2, "__type");
		lua_pop(L, 1);
	}

	void MakeStaticMetatable(lua_State* L, const char* Name)
	{
		if (luaL_newmetatable(L, Name) == 0)
		{
			lua_pop(L, 1);
			return;
		}
		lua_pushcfunction(L, &StaticToString, "__tostring");
		lua_setfield(L, -2, "__tostring");
		lua_pushcfunction(L, &StaticIndex, "__index");
		lua_setfield(L, -2, "__index");
		lua_pop(L, 1);
	}

	// ---- generic structs ----
	FStructUD* NewStructUD(lua_State* L, const UScriptStruct* Struct)
	{
		const uint32 Alignment = FMath::Max<uint32>(Struct->GetMinAlignment(), 8);
		const uint32 Offset = Align<uint32>(sizeof(FStructUD), Alignment) + Alignment;
		void* Memory = lua_newuserdatatagged(L, Offset + Struct->GetStructureSize(), TagStruct);
		FStructUD* UD = static_cast<FStructUD*>(Memory);
		UD->Struct = Struct;
		// the userdata payload is only 8-aligned: place the data at the first aligned address past the header
		const UPTRINT Base = reinterpret_cast<UPTRINT>(Memory) + sizeof(FStructUD);
		UD->Offset = uint32(Align(Base, Alignment) - reinterpret_cast<UPTRINT>(Memory));
		Struct->InitializeStruct(UD->Data());
		const LuaStructType* const* Type = GStructTypes.Find(Struct);
		luaL_getmetatable(L, Type != nullptr ? TCHAR_TO_UTF8(*(*Type)->Name60) : GenericStructMeta);
		if (lua_isnil(L, -1))
		{
			lua_pop(L, 1);
			luaL_getmetatable(L, GenericStructMeta);
		}
		lua_setmetatable(L, -2);
		return UD;
	}

	void StructDtor(lua_State*, void* Memory)
	{
		FStructUD* UD = static_cast<FStructUD*>(Memory);
		if (UD->Struct != nullptr)
		{
			UD->Struct->DestroyStruct(UD->Data());
		}
	}

	int StructIndex(lua_State* L)
	{
		FStructUD* UD = static_cast<FStructUD*>(lua_touserdatatagged(L, 1, TagStruct));
		const char* Key = luaL_checkstring(L, 2);
		const FMember& Member = ResolveMember(UD->Struct, Key);
		if (Member.Property != nullptr)
		{
			PushProperty(L, Member.Property, Member.Property->ContainerPtrToValuePtr<void>(UD->Data()));
			return 1;
		}
		lua_pushnil(L);
		return 1;
	}

	int StructNewIndex(lua_State* L)
	{
		FStructUD* UD = static_cast<FStructUD*>(lua_touserdatatagged(L, 1, TagStruct));
		const char* Key = luaL_checkstring(L, 2);
		const FMember& Member = ResolveMember(UD->Struct, Key);
		if (Member.Property == nullptr || !ReadProperty(L, 3, Member.Property, Member.Property->ContainerPtrToValuePtr<void>(UD->Data())))
		{
			luaL_error(L, "cannot set '%s' on %s", Key, TCHAR_TO_UTF8(*UD->Struct->GetName()));
		}
		return 0;
	}

	int StructToString(lua_State* L)
	{
		FStructUD* UD = static_cast<FStructUD*>(lua_touserdatatagged(L, 1, TagStruct));
		FString Text;
		UD->Struct->ExportText(Text, UD->Data(), nullptr, nullptr, PPF_None, nullptr);
		lua_pushstring(L, TCHAR_TO_UTF8(*FString::Printf(TEXT("%s%s"), *UD->Struct->GetName(), *Text)));
		return 1;
	}

	int StructNew(lua_State* L)
	{
		const UScriptStruct* Struct = static_cast<const UScriptStruct*>(lua_tolightuserdata(L, lua_upvalueindex(1)));
		FStructUD* UD = NewStructUD(L, Struct);
		if (lua_istable(L, 1))
		{
			for (TFieldIterator<FProperty> It(Struct); It; ++It)
			{
				lua_getfield(L, 1, TCHAR_TO_UTF8(*It->GetName()));
				if (lua_isnil(L, -1))
				{
					// script tables use lowerCamel keys for the shipping LuaBridge struct bindings (FGoalInfo: scoringTeam, velocity, ...)
					lua_pop(L, 1);
					FString Lower = It->GetName();
					Lower[0] = FChar::ToLower(Lower[0]);
					lua_getfield(L, 1, TCHAR_TO_UTF8(*Lower));
				}
				if (!lua_isnil(L, -1))
				{
					ReadProperty(L, -1, *It, It->ContainerPtrToValuePtr<void>(UD->Data()));
				}
				lua_pop(L, 1);
			}
		}
		return 1;
	}

	int StructCall(lua_State* L)
	{
		lua_remove(L, 1); // the class table of a __call
		return StructNew(L);
	}

	void MakeStructMetatable(lua_State* L, const char* Name)
	{
		if (luaL_newmetatable(L, Name) == 0)
		{
			lua_pop(L, 1);
			return;
		}
		lua_pushcfunction(L, &StructIndex, "__index");
		lua_setfield(L, -2, "__index");
		lua_pushcfunction(L, &StructNewIndex, "__newindex");
		lua_setfield(L, -2, "__newindex");
		lua_pushcfunction(L, &StructToString, "__tostring");
		lua_setfield(L, -2, "__tostring");
		lua_pushcfunction(L, [](lua_State* S) -> int
		{
			FStructUD* A = static_cast<FStructUD*>(lua_touserdatatagged(S, 1, TagStruct));
			FStructUD* B = static_cast<FStructUD*>(lua_touserdatatagged(S, 2, TagStruct));
			lua_pushboolean(S, A != nullptr && B != nullptr && A->Struct == B->Struct && A->Struct->CompareScriptStruct(A->Data(), B->Data(), PPF_None));
			return 1;
		}, "__eq");
		lua_setfield(L, -2, "__eq");
		lua_pushstring(L, Name);
		lua_setfield(L, -2, "__type");
		lua_pop(L, 1);
	}

	bool IsLuaRefStruct(const UScriptStruct* Struct)
	{
		return Struct == FLuaRef::StaticStruct() || Struct->IsChildOf(FLuaRef::StaticStruct());
	}

	bool GetGlobalExists(lua_State* L, const char* Name)
	{
		lua_getglobal(L, Name);
		const bool bExists = !lua_isnil(L, -1);
		lua_pop(L, 1);
		return bExists;
	}

	int EnumGetItems(lua_State* L)
	{
		lua_createtable(L, 0, 0);
		int Index = 1;
		lua_pushnil(L);
		while (lua_next(L, 1) != 0)
		{
			if (lua_isnumber(L, -1))
			{
				lua_pushvalue(L, -2);
				lua_rawseti(L, -4, Index++);
			}
			lua_pop(L, 1);
		}
		return 1;
	}
}

namespace LuauBinding
{
	void NoteTypeKind(const LuaType* Type, ETypeKind Kind)
	{
		GTypeKinds.Add(Type, Kind);
	}

	void ForgetType(const LuaType* Type)
	{
		GTypeKinds.Remove(Type);
	}

	UTypeContainer* GetTypeContainer()
	{
		UUnrealLuaBridge* Bridge = GEngine != nullptr ? GEngine->GetEngineSubsystem<UUnrealLuaBridge>() : nullptr;
		return Bridge != nullptr ? Bridge->TypeContainer.Get() : nullptr;
	}

	UWorld* GetWorld(lua_State* L)
	{
		UTypeContainer* Container = GetTypeContainer();
		if (Container == nullptr)
		{
			return nullptr;
		}
		UWorld* const* World = Container->WorldsByState.Find(lua_mainthread(L));
		return World != nullptr ? *World : nullptr;
	}

	void RebuildTypeMaps(UTypeContainer* Container)
	{
		GClassTypes.Empty();
		GStructTypes.Empty();
		GMemberCache.Empty();
		if (Container == nullptr)
		{
			return;
		}
		for (const TPair<FName, LuaType*>& Pair : Container->Types)
		{
			const LuauBinding::ETypeKind* Kind = GTypeKinds.Find(Pair.Value);
			if (Kind == nullptr)
			{
				continue;
			}
			if (*Kind == LuauBinding::ETypeKind::Class)
			{
				const LuaClassType* Type = static_cast<const LuaClassType*>(Pair.Value);
				if (UClass* Class = ResolveClass(*Type))
				{
					GClassTypes.Add(Class, Type);
				}
				else
				{
					UE_LOG(LogLuauBinding, Log, TEXT("Unresolved class type %s (%s)"), *Pair.Key.ToString(), *Type->Name218);
				}
			}
			else
			{
				const LuaStructType* Type = static_cast<const LuaStructType*>(Pair.Value);
				if (UScriptStruct* Struct = ResolveStruct(*Type))
				{
					GStructTypes.Add(Struct, Type);
				}
				else
				{
					UE_LOG(LogLuauBinding, Log, TEXT("Unresolved struct type %s (%s %s)"), *Pair.Key.ToString(), *Type->Name220, *Type->Name238);
				}
			}
		}
		UE_LOG(LogLuauBinding, Log, TEXT("Luau types: %d classes, %d structs bound (%d types total)"), GClassTypes.Num(), GStructTypes.Num(), Container->Types.Num());
	}

	void RegisterTypes(lua_State* L, UTypeContainer* Container)
	{
		lua_setuserdatadtor(L, TagStruct, &StructDtor);
		MakeObjectMetatable(L, GenericObjectMeta);
		MakeStaticMetatable(L, GenericStaticMeta);
		MakeStructMetatable(L, GenericStructMeta);

		// weak-valued object cache: one userdata per live UObject, so objects work as table keys
		lua_createtable(L, 0, 0);
		lua_createtable(L, 0, 1);
		lua_pushstring(L, "v");
		lua_setfield(L, -2, "__mode");
		lua_setmetatable(L, -2);
		lua_setfield(L, LUA_REGISTRYINDEX, ObjectCacheKey);

		RegisterBuiltinValueTypes(L);

		// 0x144611960: Enum = {}
		lua_createtable(L, 0, 0);
		lua_setglobal(L, "Enum");

		if (Container == nullptr)
		{
			return;
		}
		if (GClassTypes.Num() == 0 && GStructTypes.Num() == 0)
		{
			RebuildTypeMaps(Container);
		}

		for (const TPair<FName, LuaType*>& Pair : Container->Types)
		{
			const FName Kind = Pair.Value->GetKindName();
			if (Kind == FName(TEXT("Enum")))
			{
				// 0x144617c30: Enum[Name] = { Item = Value, ... }
				const LuaEnumType* Type = static_cast<const LuaEnumType*>(Pair.Value);
				lua_getglobal(L, "Enum");
				lua_createtable(L, 0, Type->ValuesByName.Num());
				for (const TPair<FName, FLuaBridgeEnumValue>& Value : Type->ValuesByName)
				{
					lua_pushnumber(L, double(Value.Value.Value));
					lua_setfield(L, -2, TCHAR_TO_UTF8(*Value.Value.Name));
				}
				lua_pushcfunction(L, &EnumGetItems, "GetEnumItems");
				lua_setfield(L, -2, "GetEnumItems");
				lua_setfield(L, -2, TCHAR_TO_UTF8(*Pair.Key.ToString()));
				lua_pop(L, 1);
			}
		}

		for (const TPair<const UClass*, const LuaClassType*>& Pair : GClassTypes)
		{
			const LuaClassType& Type = *Pair.Value;
			const FTCHARToUTF8 InstanceMeta(*Type.Name60);
			const FTCHARToUTF8 StaticMeta(*Type.TypeName.ToString());
			MakeObjectMetatable(L, InstanceMeta.Get());
			MakeStaticMetatable(L, StaticMeta.Get());
			const FTCHARToUTF8 GlobalName(*Type.Name50);
			if (Type.Name50.IsEmpty() || GetGlobalExists(L, GlobalName.Get()))
			{
				continue;
			}
			FStaticClassUD* Static = static_cast<FStaticClassUD*>(lua_newuserdatatagged(L, sizeof(FStaticClassUD), TagStaticClass));
			Static->Class = const_cast<UClass*>(Pair.Key);
			luaL_getmetatable(L, StaticMeta.Get());
			lua_setmetatable(L, -2);
			lua_setglobal(L, GlobalName.Get());
		}

		for (const TPair<const UScriptStruct*, const LuaStructType*>& Pair : GStructTypes)
		{
			const LuaStructType& Type = *Pair.Value;
			// The cooked struct entries store the native path ("A2.CellStyle") here: the Lua global is the struct name after the module.
			FString ScriptName = Type.Name50;
			int32 Dot = INDEX_NONE;
			if (ScriptName.FindLastChar(TEXT('.'), Dot))
			{
				ScriptName.RightChopInline(Dot + 1);
			}
			MakeStructMetatable(L, TCHAR_TO_UTF8(Type.Name60.IsEmpty() ? *ScriptName : *Type.Name60));
			const FTCHARToUTF8 GlobalName(*ScriptName);
			if (ScriptName.IsEmpty() || GetGlobalExists(L, GlobalName.Get()))
			{
				continue;
			}
			lua_createtable(L, 0, 1);
			lua_pushlightuserdata(L, const_cast<UScriptStruct*>(Pair.Key));
			lua_pushcclosure(L, &StructNew, "new", 1);
			lua_setfield(L, -2, "new");
			lua_setglobal(L, GlobalName.Get());
		}
	}

	void OnStateClosing(lua_State* L)
	{
		// drop the closing state's listeners from every delegate binding
		for (TPair<TPair<TWeakObjectPtr<UObject>, FMulticastDelegateProperty*>, TUniquePtr<FLuauDelegateBinding>>& Pair : GDelegateBindings)
		{
			Pair.Value->Callbacks.RemoveAll([L](const FLuaRef& Ref) { return Ref.L == nullptr || lua_mainthread(Ref.L) == L; });
		}
	}

	void PushObject(lua_State* L, UObject* Object)
	{
		if (Object == nullptr || !IsValid(Object))
		{
			lua_pushnil(L);
			return;
		}
		lua_getfield(L, LUA_REGISTRYINDEX, ObjectCacheKey);
		lua_pushlightuserdata(L, Object);
		lua_rawget(L, -2);
		if (const FObjectUD* Cached = static_cast<FObjectUD*>(lua_touserdatatagged(L, -1, TagObject)))
		{
			if (Cached->Object.Get() == Object)
			{
				lua_remove(L, -2);
				return;
			}
		}
		lua_pop(L, 1);

		FObjectUD* UD = static_cast<FObjectUD*>(lua_newuserdatatagged(L, sizeof(FObjectUD), TagObject));
		new (UD) FObjectUD{ Object };
		FString MetaName(UTF8_TO_TCHAR(GenericObjectMeta));
		for (const UClass* Class = Object->GetClass(); Class != nullptr; Class = Class->GetSuperClass())
		{
			if (const LuaClassType* const* Type = GClassTypes.Find(Class))
			{
				MetaName = (*Type)->Name60;
				break;
			}
		}
		luaL_getmetatable(L, TCHAR_TO_UTF8(*MetaName));
		if (lua_isnil(L, -1))
		{
			lua_pop(L, 1);
			luaL_getmetatable(L, GenericObjectMeta);
		}
		lua_setmetatable(L, -2);

		lua_pushlightuserdata(L, Object);
		lua_pushvalue(L, -2);
		lua_rawset(L, -4);
		lua_remove(L, -2);
	}

	UObject* ToObject(lua_State* L, int Index)
	{
		if (const FObjectUD* UD = static_cast<FObjectUD*>(lua_touserdatatagged(L, Index, TagObject)))
		{
			return UD->Object.Get();
		}
		if (const FStaticClassUD* Static = static_cast<FStaticClassUD*>(lua_touserdatatagged(L, Index, TagStaticClass)))
		{
			return Static->Class;
		}
		return nullptr;
	}

	FString ToDisplayString(lua_State* L, int Index)
	{
		size_t Length = 0;
		const char* Text = luaL_tolstring(L, Index, &Length);
		const FString Result = Text != nullptr ? FString(UTF8_TO_TCHAR(Text)) : FString();
		lua_pop(L, 1);
		return Result;
	}

	void PushStruct(lua_State* L, const UScriptStruct* Struct, const void* Data)
	{
		if (Struct == TBaseStructure<FVector>::Get()) { PushVector(L, *static_cast<const FVector*>(Data)); return; }
		if (Struct == TBaseStructure<FVector2D>::Get()) { PushVector2(L, *static_cast<const FVector2D*>(Data)); return; }
		if (Struct == TBaseStructure<FQuat>::Get()) { PushQuat(L, *static_cast<const FQuat*>(Data)); return; }
		if (Struct == TBaseStructure<FRotator>::Get()) { PushQuat(L, static_cast<const FRotator*>(Data)->Quaternion()); return; }
		if (Struct == TBaseStructure<FTransform>::Get()) { PushTransform(L, *static_cast<const FTransform*>(Data)); return; }
		if (Struct == TBaseStructure<FLinearColor>::Get()) { PushLinearColor(L, *static_cast<const FLinearColor*>(Data)); return; }
		if (Struct == TBaseStructure<FColor>::Get()) { PushLinearColor(L, FLinearColor(*static_cast<const FColor*>(Data))); return; }
		if (Struct == TBaseStructure<FDateTime>::Get()) { PushDateTime(L, *static_cast<const FDateTime*>(Data)); return; }
		if (IsLuaRefStruct(Struct))
		{
			static_cast<const FLuaRef*>(Data)->Push(L);
			return;
		}
		FStructUD* UD = NewStructUD(L, Struct);
		Struct->CopyScriptStruct(UD->Data(), Data);
	}

	void PushProperty(lua_State* L, const FProperty* Property, const void* ValuePtr)
	{
		if (const FBoolProperty* Bool = CastField<FBoolProperty>(Property))
		{
			lua_pushboolean(L, Bool->GetPropertyValue(ValuePtr));
		}
		else if (const FEnumProperty* EnumProp = CastField<FEnumProperty>(Property))
		{
			lua_pushnumber(L, double(EnumProp->GetUnderlyingProperty()->GetSignedIntPropertyValue(ValuePtr)));
		}
		else if (const FNumericProperty* Numeric = CastField<FNumericProperty>(Property))
		{
			if (Numeric->IsFloatingPoint())
			{
				lua_pushnumber(L, Numeric->GetFloatingPointPropertyValue(ValuePtr));
			}
			else if (CastField<FUInt64Property>(Property) != nullptr || CastField<FUInt32Property>(Property) != nullptr)
			{
				lua_pushnumber(L, double(Numeric->GetUnsignedIntPropertyValue(ValuePtr)));
			}
			else
			{
				lua_pushnumber(L, double(Numeric->GetSignedIntPropertyValue(ValuePtr)));
			}
		}
		else if (const FStrProperty* Str = CastField<FStrProperty>(Property))
		{
			lua_pushstring(L, TCHAR_TO_UTF8(*Str->GetPropertyValue(ValuePtr)));
		}
		else if (const FNameProperty* Name = CastField<FNameProperty>(Property))
		{
			lua_pushstring(L, TCHAR_TO_UTF8(*Name->GetPropertyValue(ValuePtr).ToString()));
		}
		else if (const FTextProperty* Text = CastField<FTextProperty>(Property))
		{
			lua_pushstring(L, TCHAR_TO_UTF8(*Text->GetPropertyValue(ValuePtr).ToString()));
		}
		else if (const FObjectPropertyBase* Object = CastField<FObjectPropertyBase>(Property))
		{
			PushObject(L, Object->GetObjectPropertyValue(ValuePtr));
		}
		else if (const FStructProperty* Struct = CastField<FStructProperty>(Property))
		{
			PushStruct(L, Struct->Struct, ValuePtr);
		}
		else if (const FArrayProperty* Array = CastField<FArrayProperty>(Property))
		{
			FScriptArrayHelper Helper(Array, ValuePtr);
			lua_createtable(L, Helper.Num(), 0);
			for (int32 Index = 0; Index < Helper.Num(); ++Index)
			{
				PushProperty(L, Array->Inner, Helper.GetRawPtr(Index));
				lua_rawseti(L, -2, Index + 1);
			}
		}
		else if (const FSetProperty* Set = CastField<FSetProperty>(Property))
		{
			FScriptSetHelper Helper(Set, ValuePtr);
			lua_createtable(L, Helper.Num(), 0);
			int Out = 1;
			for (FScriptSetHelper::FIterator It(Helper); It; ++It)
			{
				PushProperty(L, Set->ElementProp, Helper.GetElementPtr(It));
				lua_rawseti(L, -2, Out++);
			}
		}
		else if (const FMapProperty* Map = CastField<FMapProperty>(Property))
		{
			FScriptMapHelper Helper(Map, ValuePtr);
			lua_createtable(L, 0, Helper.Num());
			for (FScriptMapHelper::FIterator It(Helper); It; ++It)
			{
				PushProperty(L, Map->KeyProp, Helper.GetKeyPtr(It));
				PushProperty(L, Map->ValueProp, Helper.GetValuePtr(It));
				lua_rawset(L, -3);
			}
		}
		else
		{
			lua_pushnil(L);
		}
	}

	bool ReadProperty(lua_State* L, int Index, const FProperty* Property, void* ValuePtr)
	{
		Index = lua_absindex(L, Index);
		const int Type = lua_type(L, Index);
		if (const FBoolProperty* Bool = CastField<FBoolProperty>(Property))
		{
			Bool->SetPropertyValue(ValuePtr, lua_toboolean(L, Index) != 0);
			return true;
		}
		if (const FEnumProperty* EnumProp = CastField<FEnumProperty>(Property))
		{
			if (Type != LUA_TNUMBER) return false;
			EnumProp->GetUnderlyingProperty()->SetIntPropertyValue(ValuePtr, int64(lua_tonumber(L, Index)));
			return true;
		}
		if (const FNumericProperty* Numeric = CastField<FNumericProperty>(Property))
		{
			if (Type != LUA_TNUMBER && !(Type == LUA_TSTRING && lua_isnumber(L, Index)))
			{
				if (Type == LUA_TBOOLEAN && !Numeric->IsFloatingPoint())
				{
					Numeric->SetIntPropertyValue(ValuePtr, int64(lua_toboolean(L, Index)));
					return true;
				}
				return false;
			}
			const double Value = lua_tonumber(L, Index);
			if (Numeric->IsFloatingPoint())
			{
				Numeric->SetFloatingPointPropertyValue(ValuePtr, Value);
			}
			else if (CastField<FUInt64Property>(Property) != nullptr)
			{
				Numeric->SetIntPropertyValue(ValuePtr, uint64(Value));
			}
			else
			{
				Numeric->SetIntPropertyValue(ValuePtr, int64(Value));
			}
			return true;
		}
		if (const FStrProperty* Str = CastField<FStrProperty>(Property))
		{
			Str->SetPropertyValue(ValuePtr, Type == LUA_TSTRING || Type == LUA_TNUMBER ? FString(UTF8_TO_TCHAR(lua_tostring(L, Index))) : ToDisplayString(L, Index));
			return true;
		}
		if (const FNameProperty* Name = CastField<FNameProperty>(Property))
		{
			if (Type != LUA_TSTRING) return false;
			Name->SetPropertyValue(ValuePtr, FName(UTF8_TO_TCHAR(lua_tostring(L, Index))));
			return true;
		}
		if (const FTextProperty* Text = CastField<FTextProperty>(Property))
		{
			Text->SetPropertyValue(ValuePtr, FText::FromString(Type == LUA_TSTRING || Type == LUA_TNUMBER ? FString(UTF8_TO_TCHAR(lua_tostring(L, Index))) : ToDisplayString(L, Index)));
			return true;
		}
		if (const FObjectPropertyBase* Object = CastField<FObjectPropertyBase>(Property))
		{
			if (Type == LUA_TNIL)
			{
				Object->SetObjectPropertyValue(ValuePtr, nullptr);
				return true;
			}
			UObject* Value = ToObject(L, Index);
			if (Value != nullptr && Object->PropertyClass != nullptr && !Value->IsA(Object->PropertyClass))
			{
				if (const FClassProperty* ClassProp = CastField<FClassProperty>(Property))
				{
					if (UClass* AsClass = Cast<UClass>(Value); AsClass != nullptr && AsClass->IsChildOf(ClassProp->MetaClass))
					{
						Object->SetObjectPropertyValue(ValuePtr, Value);
						return true;
					}
				}
				return false;
			}
			Object->SetObjectPropertyValue(ValuePtr, Value);
			return Value != nullptr;
		}
		if (const FStructProperty* StructProp = CastField<FStructProperty>(Property))
		{
			const UScriptStruct* Struct = StructProp->Struct;
			if (Struct == TBaseStructure<FVector>::Get()) return ToVector(L, Index, *static_cast<FVector*>(ValuePtr));
			if (Struct == TBaseStructure<FVector2D>::Get()) return ToVector2(L, Index, *static_cast<FVector2D*>(ValuePtr));
			if (Struct == TBaseStructure<FQuat>::Get()) return ToQuat(L, Index, *static_cast<FQuat*>(ValuePtr));
			if (Struct == TBaseStructure<FRotator>::Get())
			{
				FQuat Quat;
				FVector Euler;
				if (ToQuat(L, Index, Quat)) { *static_cast<FRotator*>(ValuePtr) = Quat.Rotator(); return true; }
				if (ToVector(L, Index, Euler)) { *static_cast<FRotator*>(ValuePtr) = FRotator::MakeFromEuler(Euler); return true; }
				return false;
			}
			if (Struct == TBaseStructure<FTransform>::Get()) return ToTransform(L, Index, *static_cast<FTransform*>(ValuePtr));
			if (Struct == TBaseStructure<FLinearColor>::Get()) return ToLinearColor(L, Index, *static_cast<FLinearColor*>(ValuePtr));
			if (Struct == TBaseStructure<FColor>::Get())
			{
				FLinearColor Color;
				if (!ToLinearColor(L, Index, Color)) return false;
				*static_cast<FColor*>(ValuePtr) = Color.ToFColor(true);
				return true;
			}
			if (Struct == TBaseStructure<FDateTime>::Get()) return ToDateTime(L, Index, *static_cast<FDateTime*>(ValuePtr));
			if (IsLuaRefStruct(Struct))
			{
				*static_cast<FLuaRef*>(ValuePtr) = FLuaRef::FromStack(L, Index, GetTypeContainer());
				return true;
			}
			if (FStructUD* UD = static_cast<FStructUD*>(lua_touserdatatagged(L, Index, TagStruct)))
			{
				if (UD->Struct != Struct && !UD->Struct->IsChildOf(Struct)) return false;
				Struct->CopyScriptStruct(ValuePtr, UD->Data());
				return true;
			}
			if (Type == LUA_TTABLE)
			{
				for (TFieldIterator<FProperty> It(Struct); It; ++It)
				{
					lua_getfield(L, Index, TCHAR_TO_UTF8(*It->GetName()));
					if (!lua_isnil(L, -1))
					{
						ReadProperty(L, -1, *It, It->ContainerPtrToValuePtr<void>(ValuePtr));
					}
					lua_pop(L, 1);
				}
				return true;
			}
			return false;
		}
		if (const FArrayProperty* Array = CastField<FArrayProperty>(Property))
		{
			if (Type != LUA_TTABLE) return false;
			FScriptArrayHelper Helper(Array, ValuePtr);
			const int Count = lua_objlen(L, Index);
			Helper.Resize(Count);
			for (int Element = 0; Element < Count; ++Element)
			{
				lua_rawgeti(L, Index, Element + 1);
				ReadProperty(L, -1, Array->Inner, Helper.GetRawPtr(Element));
				lua_pop(L, 1);
			}
			return true;
		}
		if (const FSetProperty* Set = CastField<FSetProperty>(Property))
		{
			if (Type != LUA_TTABLE) return false;
			FScriptSetHelper Helper(Set, ValuePtr);
			Helper.EmptyElements();
			const int Count = lua_objlen(L, Index);
			for (int Element = 0; Element < Count; ++Element)
			{
				const int32 NewIndex = Helper.AddDefaultValue_Invalid_NeedsRehash();
				lua_rawgeti(L, Index, Element + 1);
				ReadProperty(L, -1, Set->ElementProp, Helper.GetElementPtr(NewIndex));
				lua_pop(L, 1);
			}
			Helper.Rehash();
			return true;
		}
		if (const FMapProperty* Map = CastField<FMapProperty>(Property))
		{
			if (Type != LUA_TTABLE) return false;
			FScriptMapHelper Helper(Map, ValuePtr);
			Helper.EmptyValues();
			lua_pushnil(L);
			while (lua_next(L, Index) != 0)
			{
				const int32 NewIndex = Helper.AddDefaultValue_Invalid_NeedsRehash();
				ReadProperty(L, -2, Map->KeyProp, Helper.GetKeyPtr(NewIndex));
				ReadProperty(L, -1, Map->ValueProp, Helper.GetValuePtr(NewIndex));
				lua_pop(L, 1);
			}
			Helper.Rehash();
			return true;
		}
		return false;
	}

	int CallUFunction(lua_State* L, UObject* Target, UFunction* Function, int FirstArg)
	{
		if (Target == nullptr || Function == nullptr)
		{
			luaL_error(L, "invalid native call");
		}
		const int Top = lua_gettop(L);
		uint8* Params = static_cast<uint8*>(FMemory_Alloca_Aligned(FMath::Max<int32>(Function->ParmsSize, 1), Function->GetMinAlignment()));
		FMemory::Memzero(Params, Function->ParmsSize);
		for (TFieldIterator<FProperty> It(Function); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
		{
			It->InitializeValue_InContainer(Params);
		}

		auto DestroyParams = [&]()
		{
			for (TFieldIterator<FProperty> It(Function); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
			{
				It->DestroyValue_InContainer(Params);
			}
		};

		int Arg = FirstArg;
		FString BadArgument;
		for (TFieldIterator<FProperty> It(Function); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
		{
			FProperty* Param = *It;
			void* Value = Param->ContainerPtrToValuePtr<void>(Params);
			if (IsWorldParam(Param))
			{
				CastField<FObjectPropertyBase>(Param)->SetObjectPropertyValue(Value, GetWorld(L));
				continue;
			}
			if (!IsInputParam(Param))
			{
				continue;
			}
			if (Arg <= Top && !lua_isnil(L, Arg) && !ReadProperty(L, Arg, Param, Value))
			{
				BadArgument = FString::Printf(TEXT("bad argument #%d (%s) to '%s': %s"), Arg - FirstArg + 1, *Param->GetName(),
					*Function->GetName(), *ToDisplayString(L, Arg));
				break;
			}
			++Arg;
		}
		if (!BadArgument.IsEmpty())
		{
			DestroyParams();
			luaL_error(L, "%s", TCHAR_TO_UTF8(*BadArgument));
		}

		Target->ProcessEvent(Function, Params);

		int Results = 0;
		if (GLuauPendingTimeout.IsValid())
		{
			// ULuauClock::Timeout: the result is a Promise resolved by ULuauClock::ProcessTimers.
			TSharedPtr<FLuauTimeoutWaiter> Waiter = MoveTemp(GLuauPendingTimeout);
			GLuauPendingTimeout.Reset();
			DestroyParams();
			lua_getglobal(L, "Promise");
			lua_getfield(L, -1, "new");
			lua_remove(L, -2);
			lua_pushlightuserdata(L, Waiter.Get());
			lua_pushcclosure(L, [](lua_State* S) -> int
			{
				FLuauTimeoutWaiter* Pending = static_cast<FLuauTimeoutWaiter*>(lua_tolightuserdata(S, lua_upvalueindex(1)));
				Pending->Resolve = FLuaRef::FromStack(S, 1, GetTypeContainer());
				return 0;
			}, "timeout", 1);
			lua_call(L, 1, 1);
			return 1;
		}

		if (FProperty* Return = Function->GetReturnProperty())
		{
			PushProperty(L, Return, Return->ContainerPtrToValuePtr<void>(Params));
			++Results;
		}
		for (TFieldIterator<FProperty> It(Function); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
		{
			if (IsOutputParam(*It) && !IsWorldParam(*It))
			{
				PushProperty(L, *It, It->ContainerPtrToValuePtr<void>(Params));
				++Results;
			}
		}
		DestroyParams();
		return Results;
	}

	bool PCall(lua_State* L, int NumArgs, int NumResults, const FString& Context)
	{
		if (lua_pcall(L, NumArgs, NumResults, 0) != LUA_OK)
		{
			UE_LOG(LogLuauBinding, Error, TEXT("%s: %s"), *Context, *ToDisplayString(L, -1));
			lua_pop(L, 1);
			return false;
		}
		return true;
	}

	bool LoadChunk(lua_State* L, const FString& ChunkName, const FString& Source, int EnvIndex, FString& OutError)
	{
		EnvIndex = lua_absindex(L, EnvIndex);
		const FTCHARToUTF8 Utf8(*Source);
		size_t BytecodeSize = 0;
		char* Bytecode = luau_compile(Utf8.Get(), Utf8.Length(), nullptr, &BytecodeSize);
		const FTCHARToUTF8 Name(*ChunkName);
		const int Status = luau_load(L, Name.Get(), Bytecode, BytecodeSize, EnvIndex);
		free(Bytecode);
		if (Status != 0)
		{
			OutError = ToDisplayString(L, -1);
			lua_pop(L, 1);
			return false;
		}
		return true;
	}

	void NewEnvironment(lua_State* L)
	{
		lua_createtable(L, 0, 0);
		lua_createtable(L, 0, 1);
		lua_pushvalue(L, LUA_GLOBALSINDEX);
		lua_setfield(L, -2, "__index");
		lua_setmetatable(L, -2);
		// "safeenv" lets the VM keep its global fast paths for the environment's builtins
		lua_setsafeenv(L, -1, true);
	}

	bool CallRef(const FLuaRef& Function, const FString& Context)
	{
		if (!Function.IsValid())
		{
			return false;
		}
		Function.Push(Function.L);
		return ResumeInNewThread(Function.L, 0, Context);
	}

	bool CallRefWith(const FLuaRef& Function, const FString& Context, TFunctionRef<int(lua_State*)> PushArgs)
	{
		if (!Function.IsValid())
		{
			return false;
		}
		Function.Push(Function.L);
		const int NumArgs = PushArgs(Function.L);
		return ResumeInNewThread(Function.L, NumArgs, Context);
	}

	void RegisterNativeProperty(const UClass* Class, const char* Name, FNativeGetter Getter, FNativeSetter Setter)
	{
		TUniquePtr<FNativeMember>& Member = GNativeMembers.FindOrAdd(TPair<const UClass*, FName>(Class, FName(Name)));
		Member = MakeUnique<FNativeMember>();
		Member->Getter = MoveTemp(Getter);
		Member->Setter = MoveTemp(Setter);
		GMemberCache.Empty();
	}

	void RegisterNativeMethod(const UClass* Class, const char* Name, FNativeMethod Method)
	{
		TUniquePtr<FNativeMember>& Member = GNativeMembers.FindOrAdd(TPair<const UClass*, FName>(Class, FName(Name)));
		Member = MakeUnique<FNativeMember>();
		Member->Method = MoveTemp(Method);
		GMemberCache.Empty();
	}

	void RegisterStructGlobal(lua_State* L, const char* Name, const UScriptStruct* Struct)
	{
		lua_createtable(L, 0, 1);
		lua_pushlightuserdata(L, const_cast<UScriptStruct*>(Struct));
		lua_pushcclosure(L, &StructNew, "new", 1);
		lua_setfield(L, -2, "new");
		lua_createtable(L, 0, 1);
		lua_pushlightuserdata(L, const_cast<UScriptStruct*>(Struct));
		lua_pushcclosure(L, &StructCall, "__call", 1);
		lua_setfield(L, -2, "__call");
		lua_setmetatable(L, -2);
		lua_setglobal(L, Name);
	}

	void EnsureGlobalClassTable(lua_State* L, const char* ClassName)
	{
		lua_getglobal(L, ClassName);
		const bool bExists = !lua_isnil(L, -1);
		lua_pop(L, 1);
		if (!bExists)
		{
			lua_createtable(L, 0, 0);
			lua_setglobal(L, ClassName);
		}
	}
}

// ---- ULuauDelegateListener ----
void ULuauDelegateListener::Dispatch()
{
}

void ULuauDelegateListener::ProcessEvent(UFunction* Function, void* Parms)
{
	if (Function == nullptr || Function->GetFName() != GET_FUNCTION_NAME_CHECKED(ULuauDelegateListener, Dispatch) || !Callback.IsValid())
	{
		Super::ProcessEvent(Function, Parms);
		return;
	}
	if (GClosedLuaStates.Contains(Callback.L))
	{
		return;
	}
	LuauBinding::CallRefWith(Callback, TEXT("Delegate listener"), [this, Parms](lua_State* L)
	{
		int NumArgs = 0;
		if (SignatureFunction != nullptr && Parms != nullptr)
		{
			for (TFieldIterator<FProperty> It(SignatureFunction); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
			{
				if (!It->HasAnyPropertyFlags(CPF_ReturnParm))
				{
					LuauBinding::PushProperty(L, *It, It->ContainerPtrToValuePtr<void>(Parms));
					++NumArgs;
				}
			}
		}
		return NumArgs;
	});
}

extern "C" LUAULIB_API int a2luau_rewrite_external_definitions(const char* Source, size_t Size, char** OutSource, size_t* OutSize, char** OutNames);
extern "C" LUAULIB_API void a2luau_free(void* Memory);

FString LuauBinding::RewriteExternalDefinitions(const FString& Source, TArray<FString>& OutNames)
{
	const FTCHARToUTF8 Utf8(*Source);
	char* Rewritten = nullptr;
	char* Names = nullptr;
	size_t RewrittenSize = 0;
	const int Count = a2luau_rewrite_external_definitions(Utf8.Get(), Utf8.Length(), &Rewritten, &RewrittenSize, &Names);
	FString Result = Source;
	if (Count >= 0 && Rewritten != nullptr)
	{
		Result = FString(UTF8_TO_TCHAR(Rewritten));
		FString(UTF8_TO_TCHAR(Names)).ParseIntoArrayLines(OutNames);
	}
	a2luau_free(Rewritten);
	a2luau_free(Names);
	return Result;
}

// ---- Lua value serialization (net event payloads) ----
namespace
{
	enum class ELuaValueTag : uint8 { Nil = 0, False = 1, True = 2, Number = 3, String = 4, Vector = 5, Table = 6 };

	void WriteValue(lua_State* L, int Index, FMemoryWriter& Ar, int Depth)
	{
		Index = lua_absindex(L, Index);
		auto Tag = [&Ar](ELuaValueTag Value) { uint8 Byte = (uint8)Value; Ar << Byte; };
		switch (lua_type(L, Index))
		{
		case LUA_TBOOLEAN:
			Tag(lua_toboolean(L, Index) ? ELuaValueTag::True : ELuaValueTag::False);
			return;
		case LUA_TNUMBER:
		{
			Tag(ELuaValueTag::Number);
			double Number = lua_tonumber(L, Index);
			Ar << Number;
			return;
		}
		case LUA_TSTRING:
		{
			Tag(ELuaValueTag::String);
			size_t Length = 0;
			const char* Text = lua_tolstring(L, Index, &Length);
			int32 Size = (int32)Length;
			Ar << Size;
			Ar.Serialize(const_cast<char*>(Text), Size);
			return;
		}
		case LUA_TTABLE:
		{
			if (Depth > 32)
			{
				break;
			}
			Tag(ELuaValueTag::Table);
			TArray<TPair<int, int>> Pairs;
			int32 Count = 0;
			lua_pushnil(L);
			while (lua_next(L, Index) != 0)
			{
				++Count;
				lua_pop(L, 1);
			}
			Ar << Count;
			lua_pushnil(L);
			while (lua_next(L, Index) != 0)
			{
				WriteValue(L, -2, Ar, Depth + 1);
				WriteValue(L, -1, Ar, Depth + 1);
				lua_pop(L, 1);
			}
			return;
		}
		default:
		{
			FVector Vector;
			if (LuauBinding::ToVector(L, Index, Vector))
			{
				Tag(ELuaValueTag::Vector);
				Ar << Vector;
				return;
			}
			break;
		}
		}
		Tag(ELuaValueTag::Nil);
	}

	bool ReadValue(lua_State* L, FMemoryReader& Ar, int Depth)
	{
		uint8 Byte = 0;
		Ar << Byte;
		if (Ar.IsError() || Depth > 32)
		{
			lua_pushnil(L);
			return false;
		}
		switch ((ELuaValueTag)Byte)
		{
		case ELuaValueTag::False: lua_pushboolean(L, 0); return true;
		case ELuaValueTag::True: lua_pushboolean(L, 1); return true;
		case ELuaValueTag::Number: { double Number = 0; Ar << Number; lua_pushnumber(L, Number); return !Ar.IsError(); }
		case ELuaValueTag::String:
		{
			int32 Size = 0;
			Ar << Size;
			if (Size < 0 || Size > Ar.TotalSize() - Ar.Tell())
			{
				lua_pushnil(L);
				return false;
			}
			TArray<char> Text;
			Text.SetNumUninitialized(Size);
			Ar.Serialize(Text.GetData(), Size);
			lua_pushlstring(L, Text.GetData(), Size);
			return true;
		}
		case ELuaValueTag::Vector: { FVector Vector; Ar << Vector; LuauBinding::PushVector(L, Vector); return !Ar.IsError(); }
		case ELuaValueTag::Table:
		{
			int32 Count = 0;
			Ar << Count;
			lua_createtable(L, 0, FMath::Clamp(Count, 0, 1024));
			for (int32 Entry = 0; Entry < Count && !Ar.IsError(); ++Entry)
			{
				ReadValue(L, Ar, Depth + 1);
				ReadValue(L, Ar, Depth + 1);
				if (lua_isnil(L, -2))
				{
					lua_pop(L, 2);
					continue;
				}
				lua_rawset(L, -3);
			}
			return !Ar.IsError();
		}
		default: lua_pushnil(L); return true;
		}
	}
}

namespace LuauBinding
{
	void SerializeValue(lua_State* L, int Index, TArray<uint8>& Out)
	{
		FMemoryWriter Writer(Out);
		WriteValue(L, Index, Writer, 0);
	}

	bool DeserializeValue(lua_State* L, const TArray<uint8>& In)
	{
		FMemoryReader Reader(In);
		return ReadValue(L, Reader, 0);
	}
}
