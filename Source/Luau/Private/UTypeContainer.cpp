// @reconstructed
// NOTE: the ictor 0x1445d7bb0 forwards its FObjectInitializer to UObject and only default-constructs members, so the
//       UHT-generated ctor is kept.
// NOTE: built-in types: shipping allocates one LuaType leaf per built-in (vftables 0x14801A810.. listed in RegisterBuiltinTypes);
//       their conversion code lives in the binding layer (LuauBinding.cpp / LuauValueTypes.cpp), so the leaves here only carry
//       the kind name, size and alignment.
#include "UTypeContainer.h"
#include "LuauBinding.h"
#include "UnrealLuaBridge/LuauBridgeTypeData.h"
#include "Dom/JsonObject.h"
#include "lua.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UTypeContainer, Types) == 0x78, "UTypeContainer::Types +0x78");
static_assert(sizeof(TMap<FName, LuaType*>) == 0x50, "TMap 0x50");
static_assert(STRUCT_OFFSET(UTypeContainer, WorldsByState) == 0x118, "UTypeContainer::WorldsByState +0x118");
static_assert(STRUCT_OFFSET(UTypeContainer, OwnedTypes) == 0x178, "UTypeContainer::OwnedTypes +0x178");
static_assert(STRUCT_OFFSET(UTypeContainer, SacrificialUClasses) == 0x190, "UTypeContainer::SacrificialUClasses +0x190");
static_assert(sizeof(UTypeContainer) == 0x200, "UTypeContainer shipping size 0x200");
#endif

namespace
{
	// Built-in leaf type (shipping: one class per built-in, 0x50 B, owner set in the ctor).
	class LuaBuiltinType : public LuaType
	{
	public:
		LuaBuiltinType(FName InKind, int32 InSize, int32 InAlignment)
			: Kind(InKind), Size(InSize), Alignment(InAlignment)
		{
			TypeName = InKind;
		}
		virtual FName GetKindName() const override { return Kind; }
		virtual int32 GetSize() const override { return Size; }
		virtual int32 GetAlignment() const override { return Alignment; }

		FName Kind;
		int32 Size;
		int32 Alignment;
	};
}

// 0x1445ffa80
void UTypeContainer::AddType(const FName& Name, LuaType* Type)
{
	Type->Unknown08 = this;
	Types.Add(Name, Type);
	OwnedTypes.Add(Type);
}

// 0x144607ce0
void UTypeContainer::AddAlias(const FName& Alias, const FName& Existing)
{
	if (LuaType* const* Found = Types.Find(Existing))
	{
		Types.Add(Alias, *Found);
	}
}

// 0x1446124b0
void UTypeContainer::RegisterBuiltinTypes()
{
	struct FBuiltin { const TCHAR* Name; int32 Size; int32 Alignment; };
	static const FBuiltin Builtins[] = {
		{ TEXT("World"), 8, 8 }, { TEXT("Ref"), 0x20, 8 }, { TEXT("Callable"), 0x20, 8 }, { TEXT("float"), 4, 4 },
		{ TEXT("double"), 8, 8 }, { TEXT("int"), 4, 4 }, { TEXT("uint8"), 1, 1 }, { TEXT("uint16"), 2, 2 }, { TEXT("uint32"), 4, 4 },
		{ TEXT("int8"), 1, 1 }, { TEXT("int16"), 2, 2 }, { TEXT("int32"), 4, 4 }, { TEXT("bool"), 1, 1 },
		{ TEXT("Vector"), sizeof(FVector), alignof(FVector) }, { TEXT("Vector2"), sizeof(FVector2D), alignof(FVector2D) },
		{ TEXT("New_Quat"), sizeof(FQuat), alignof(FQuat) }, { TEXT("Transform"), sizeof(FTransform), alignof(FTransform) },
		{ TEXT("DateTime"), sizeof(FDateTime), alignof(FDateTime) }, { TEXT("LinearColor"), sizeof(FLinearColor), alignof(FLinearColor) },
		{ TEXT("String"), sizeof(FString), alignof(FString) }, { TEXT("Text"), sizeof(FText), alignof(FText) },
		{ TEXT("Array"), sizeof(FScriptArray), alignof(FScriptArray) }, { TEXT("Promise"), 0x20, 8 },
	};
	for (const FBuiltin& Builtin : Builtins)
	{
		AddType(FName(Builtin.Name), new LuaBuiltinType(FName(Builtin.Name), Builtin.Size, Builtin.Alignment));
	}
	AddAlias(FName(TEXT("number")), FName(TEXT("float")));
	AddAlias(FName(TEXT("UInt8Value")), FName(TEXT("uint8")));
	AddAlias(FName(TEXT("Vec3")), FName(TEXT("Vector")));
	AddAlias(FName(TEXT("Vec2")), FName(TEXT("Vector2")));
	AddAlias(FName(TEXT("Vector2D")), FName(TEXT("Vector2")));
	AddAlias(FName(TEXT("Quat")), FName(TEXT("New_Quat")));
}

// 0x144612f00
void UTypeContainer::LoadTypeData(const FLuauBridgeTypeData& TypeData)
{
	for (const TPair<FString, LuaEnumType>& Pair : TypeData.EnumTypes)
	{
		AddType(FName(*Pair.Key), new LuaEnumType(Pair.Value));
	}
	for (const TPair<FString, LuaEnumType>& Pair : TypeData.EnumTypes50)
	{
		if (!Types.Contains(FName(*Pair.Key)))
		{
			AddType(FName(*Pair.Key), new LuaEnumType(Pair.Value));
		}
	}
	for (const TPair<FString, LuaStructType>& Pair : TypeData.StructTypes)
	{
		LuaStructType* Type = new LuaStructType(Pair.Value);
		LuauBinding::NoteTypeKind(Type, LuauBinding::ETypeKind::Struct);
		AddType(FName(*Pair.Key), Type);
	}
	for (const TPair<FString, LuaClassType>& Pair : TypeData.ClassTypes)
	{
		LuaClassType* Type = new LuaClassType(Pair.Value);
		LuauBinding::NoteTypeKind(Type, LuauBinding::ETypeKind::Class);
		AddType(FName(*Pair.Key), Type);
	}
}

// 0x144621bb0
void UTypeContainer::MigrateTo(UTypeContainer* NewContainer)
{
	// Shipping maps every old type to the new type of the same name and re-points the live Lua values. The binding layer
	// keys its live values by UClass / UScriptStruct (never by LuaType*), so only its type maps need rebuilding.
	NewContainer->WorldsByState = WorldsByState;
	LuauBinding::RebuildTypeMaps(NewContainer);
}

// slot 24, 0x144609c60
void UTypeContainer::FinishDestroy()
{
	Types.Empty();
	for (LuaType* Type : OwnedTypes)
	{
		LuauBinding::ForgetType(Type);
		delete Type;
	}
	OwnedTypes.Empty();
	Super::FinishDestroy();
}

// ---------------------------------------------------------------------------------------------------------------------
// LuaType virtual bodies that are not inline (LuauBridgeTypeData.h)
// ---------------------------------------------------------------------------------------------------------------------

// slot 10, 0x14460f090: a new, empty FJsonObject (shared object Malloc 0x60, 0x14116eca0); the by-value Context is only freed.
TSharedPtr<FJsonObject> LuaType::DescribeTypeJson(FString Context) const
{
	return MakeShared<FJsonObject>();
}

// LuaEnumType slot 6, 0x144607250
void LuaEnumType::ConvertLuaValueToCpp(lua_State* L, int32 Index, void* OutValue) const
{
	*static_cast<int64*>(OutValue) = *static_cast<const int64*>(lua_touserdatatagged(L, Index, Unknown50)); // 0x146e40bf0, tag +0x50
}

// LuaEnumType slot 7, 0x144605d50
void LuaEnumType::ConvertCppToLuaValue(const void* Value, lua_State* L) const
{
	// Shipping asks for 4 bytes and stores 8 (Luau rounds userdata blocks to 8 bytes, so the store stays inside the allocation).
	void* Data = lua_newuserdatatagged(L, 4, Unknown50);       // 0x146e3f0f0
	lua_getfield(L, LUA_REGISTRYINDEX, TCHAR_TO_UTF8(*Name58)); // 0x146e3ea30 (-10000): the metatable named after the enum
	lua_setmetatable(L, -2);                                   // 0x146e40310
	*static_cast<int64*>(Data) = *static_cast<const int64*>(Value);
}
