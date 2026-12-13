// Luau bridge type registry (non-reflected). Reconstructed by mc helper #24 from the serializers/ctors/dtors of the
// TOptional<FLuauBridgeTypeData> that UUnrealLuaBridgeDataAsset holds at +0x40.
// NOTE: layouts, default values, serialization order and destruction are real (cited per member below).
// NOTE: the LuaType virtual interface (11-slot vtable 0x1480129b8, 12 for LuaCompositeType 0x148012b38) is declared in full with
//       the shipping base bodies (pure-virtual strings 0x148012a10.., file Source/Luau/Public/UnrealLuaBridge/UnrealObject.h);
//       LuaEnumType overrides slots 6/7. The remaining subclass overrides are listed in the NOTE at slot 10.
// NOTE: class/member names are INFERRED (except LuaType, from its strings). Shipping offsets in the comments; asserted at the end.
// NOTE: FArchive vtable in this (shipping, MSVC) build: +0x170 Serialize, +0x160 operator<<(FName&), +0x158 operator<<(FText&)
//       (MSVC groups the overloaded operator<< virtuals in reverse order).
#pragma once

#include "CoreMinimal.h"
#include "Misc/Optional.h"
#include "Templates/SharedPointer.h"

struct lua_State;
class FJsonObject;

// Doc block shared by types/values/properties. 0x20 B; MakeShared helper 0x1445d7f80 (value-initialized: no user ctor).
struct FLuaBridgeDocumentation // INFERRED name
{
	FText Description; // +0x00 INFERRED
	FText Details;     // +0x10 INFERRED
};

// 0x1445ed8a0 (TSharedPtr<FLuaBridgeDocumentation> serializer, 5 callers)
inline FArchive& operator<<(FArchive& Ar, TSharedPtr<FLuaBridgeDocumentation>& Doc)
{
	if (Ar.IsLoading())
	{
		bool bHasDoc = true; // shipping pre-loads the temp with 1 on the load path
		Ar << bHasDoc;
		if (bHasDoc)
		{
			Doc = MakeShared<FLuaBridgeDocumentation>();
			Ar << Doc->Description;
			Ar << Doc->Details;
		}
	}
	else
	{
		bool bHasDoc = Doc.IsValid();
		Ar << bHasDoc;
		if (bHasDoc)
		{
			Ar << Doc->Description;
			Ar << Doc->Details;
		}
	}
	return Ar;
}

// Function doc: 0x30 B; MakeShared helper 0x1445d8110 (value-initialized).
struct FLuaBridgeFunctionDocumentation // INFERRED name
{
	FText Description;                                   // +0x00 INFERRED
	FText ReturnDescription;                             // +0x10 INFERRED
	TArray<TSharedPtr<FLuaBridgeDocumentation>> Params;  // +0x20 INFERRED (TArray serializer 0x1445d8460)
};

// 0x1445edb00
inline FArchive& operator<<(FArchive& Ar, TSharedPtr<FLuaBridgeFunctionDocumentation>& Doc)
{
	if (Ar.IsLoading())
	{
		bool bHasDoc = true; // shipping pre-loads the temp with 1 on the load path
		Ar << bHasDoc;
		if (bHasDoc)
		{
			Doc = MakeShared<FLuaBridgeFunctionDocumentation>();
			Ar << Doc->Description;
			Ar << Doc->ReturnDescription;
			Ar << Doc->Params;
		}
	}
	else
	{
		bool bHasDoc = Doc.IsValid();
		Ar << bHasDoc;
		if (bHasDoc)
		{
			Ar << Doc->Description;
			Ar << Doc->ReturnDescription;
			Ar << Doc->Params;
		}
	}
	return Ar;
}

// Type reference ("%s<%s>" formatter): 0x20 B, serializer 0x1445ed7f0 (6 callers).
struct FLuaBridgeTypeRef // INFERRED name
{
	FName TypeName;              // +0x00
	TArray<FName> TemplateArgs;  // +0x08 INFERRED (engine TArray<FName> serializer 0x1411b4a00)
	bool bFlag = false;          // +0x18 INFERRED

	friend FArchive& operator<<(FArchive& Ar, FLuaBridgeTypeRef& Ref)
	{
		Ar << Ref.TypeName;
		Ar << Ref.TemplateArgs;
		Ar << Ref.bFlag;
		return Ar;
	}
};

// Property entry: 0x80 B. Serializer 0x1445eddf0, dtor 0x1445ec1c0 (also the inlined loop in 0x1445eb240).
struct FLuaBridgePropertyInfo // INFERRED name
{
	FLuaBridgeTypeRef Type;                    // +0x00
	FString Name;                              // +0x20
	int32 Value30 = 0;                         // +0x30 INFERRED (plain int32)
	TOptional<int32> Optional34;               // +0x34 INFERRED (4-byte payload; TOptional::Serialize 0x14461f7d0)
	TSharedPtr<FLuaBridgeDocumentation> Doc;   // +0x40
	TOptional<FName> OptionalName50;           // +0x50 INFERRED (TOptional<FName> serializer 0x1445d4390)
	TOptional<FName> OptionalName5C;           // +0x5C INFERRED
	TOptional<FString> OptionalString68;       // +0x68 INFERRED (bIsSet +0x78; serializer inlined)

	friend FArchive& operator<<(FArchive& Ar, FLuaBridgePropertyInfo& Info)
	{
		Ar << Info.Type;
		Ar << Info.Name;
		Ar << Info.Value30;
		Ar << Info.Optional34;
		Ar << Info.Doc;
		Ar << Info.OptionalName50;
		Ar << Info.OptionalName5C;
		Ar << Info.OptionalString68;
		return Ar;
	}
};

// Function entry: 0x68 B. Serializer inlined in TArray serializer 0x1445d9710; dtor 0x1445eb780 (11 callers).
struct FLuaBridgeFunctionInfo // INFERRED name
{
	FString Name;                                       // +0x00
	FName NativeName;                                   // +0x10 INFERRED
	TArray<FLuaBridgeTypeRef> ParamTypes;               // +0x18 INFERRED (TArray serializer 0x1445d9d80)
	TArray<FString> ParamNames;                         // +0x28 INFERRED (engine TArray<FString> serializer 0x140fd3c30)
	FLuaBridgeTypeRef ReturnType;                       // +0x38 INFERRED
	TSharedPtr<FLuaBridgeFunctionDocumentation> Doc;    // +0x58

	friend FArchive& operator<<(FArchive& Ar, FLuaBridgeFunctionInfo& Info)
	{
		Ar << Info.Name;
		Ar << Info.NativeName;
		Ar << Info.ParamTypes;
		Ar << Info.ParamNames;
		Ar << Info.ReturnType;
		Ar << Info.Doc;
		return Ar;
	}
};

// Function entry with an extra name: 0x80 B. Serializer 0x1445edd70 (extra string first, then the base fields inlined).
struct FLuaBridgeNamedFunctionInfo : public FLuaBridgeFunctionInfo // INFERRED name
{
	FString ExtraName;   // +0x68 INFERRED
	void* Unknown78;     // +0x78 INFERRED: never initialized, serialized or freed by shipping (TArray load path 0x1445d99a0 zeroes only up to +0x78)

	friend FArchive& operator<<(FArchive& Ar, FLuaBridgeNamedFunctionInfo& Info)
	{
		Ar << Info.ExtraName;
		Ar << static_cast<FLuaBridgeFunctionInfo&>(Info);
		return Ar;
	}
};

// Enum value entry: 0x28 B. Serializer 0x1445edfb0, dtor 0x142d74290.
struct FLuaBridgeEnumValue // INFERRED name
{
	FString Name;                              // +0x00
	int64 Value = 0;                           // +0x10 (8-byte raw serialize; INFERRED signedness)
	TSharedPtr<FLuaBridgeDocumentation> Doc;   // +0x18

	friend FArchive& operator<<(FArchive& Ar, FLuaBridgeEnumValue& Entry)
	{
		Ar << Entry.Value;
		Ar << Entry.Name;
		Ar << Entry.Doc;
		return Ar;
	}
};

// Root of the Luau bridge type hierarchy (shipping name; vftable 0x1480129b8). 0x50 B; ctor always inlined.
class LuaType
{
public:
	virtual ~LuaType() = default; // slot 0 (0x1445f6d60)
	// slot 1, 0x141f2c7b0: FName from an ANSI literal (FName_Ansi 0x14113a1b0, FNAME_Add); base "" (0x14733bb60). Name INFERRED.
	virtual FName GetKindName() const { return FName(""); }
	// slots 2/3, 0x1446102d0 / 0x14460f260: PURE_VIRTUAL bodies (LowLevelFatalError, names 0x148012a10 / 0x148012a88, return 0).
	virtual int32 GetSize() const PURE_VIRTUAL(LuaType::GetSize, return 0;);
	virtual int32 GetAlignment() const PURE_VIRTUAL(LuaType::GetAlignment, return 0;);
	// slot 4, 0x1415b0460 (ICF-shared empty body that only destroys the by-value FString): registers the type in a Luau state. The
	// LuaEnumType override 0x144617c30 shows the shape: luaL_newmetatable(Name58), a "__tostring" closure (upvalue = this), a value
	// table stored as field Name of the table below it, the global "Enum" table, then one tagged userdata per enum value.
	// Name INFERRED.
	virtual void RegisterInLua(lua_State* L, FString Name) {}
	// slot 5, 0x140f9a450 (empty): called on every registered type by UUnrealLuaBridge::ReloadTypes 0x144603a90 after the
	// type data is loaded. Composite overrides 0x14461db80 / 0x14461f250 / 0x14461edc0 walk Properties (+0x70). Name INFERRED.
	virtual void PostTypesLoaded() {}
	// slot 6, 0x144606e30: PURE_VIRTUAL (UnrealObject.h:42, "ConvertLuaValueToCpp"). (L, stack index, destination); see LuaEnumType
	// 0x144607250 for the parameter evidence.
	virtual void ConvertLuaValueToCpp(lua_State* L, int32 Index, void* OutValue) const PURE_VIRTUAL(LuaType::ConvertLuaValueToCpp, );
	// slot 7, 0x144604fc0: PURE_VIRTUAL ("ConvertCppToLuaValue"). (source, L): pushes the value; see LuaEnumType 0x144605d50.
	virtual void ConvertCppToLuaValue(const void* Value, lua_State* L) const PURE_VIRTUAL(LuaType::ConvertCppToLuaValue, );
	// slot 8, 0x140f9a450: empty in every known vtable (LuaType / composite / enum). NOTE: no override and no caller were identified, so
	// its parameters are unknown; declared without any.
	virtual void Unknown8() {}
	// slot 9, 0x14460ece0 (this, ret, FString by value): returns "" (the parameter is copied and freed). Overrides: composite
	// 0x14460ed90 -> 0x14460a870, enum 0x14460f030 -> 0x14460cba0 (type-description string builders). Name INFERRED.
	virtual FString DescribeType(FString Context) const { return FString(TEXT("")); }
	// slot 10, 0x14460f090 (this, ret, FString by value): returns a new empty FJsonObject (Malloc 0x60 shared object, 0x14116eca0).
	// Composite override 0x14460f170 -> 0x14460cfd0 (JSON description builder); the enum keeps the base. Name INFERRED.
	virtual TSharedPtr<class FJsonObject> DescribeTypeJson(FString Context) const;
	// NOTE: the subclass overrides of slots 4 (struct 0x144618290, class 0x144617680), 9 and 10 (composite / enum builders) are not
	// reconstructed here: they build the runtime Luau metatables and type descriptions that the native binding layer in
	// LuauBinding.cpp (owned by the lead in this pass) provides today, so a second registration path would conflict with it.

	void* Unknown08 = nullptr;  // +0x08 the owning UTypeContainer (UTypeContainer::AddType 0x1445ffa80 writes it; built-ins get it in their ctor)
	bool bUnknown10 = false;    // +0x10 INFERRED
	FName TypeName;             // +0x14 (serialized by LuaCompositeType)
	FString Unknown20;          // +0x20 INFERRED
	FText Text30;               // +0x30 INFERRED (FText::FText() 0x141039300)
	FText Text40;               // +0x40 INFERRED
};

// Enum type: 0x118 B, vftable 0x148012c58 (11 slots). Ctor 0x1445e8750 (value-initialized by the map: no user ctor),
// dtor 0x1445ec4b0, serializer 0x1445ee1d0.
class LuaEnumType : public LuaType // INFERRED name
{
public:
	virtual FName GetKindName() const override { return FName("Enum"); } // slot 1, 0x14460f610 (ANSI literal 0x14738011c)
	// slot 6, 0x144607250: *(int64*)OutValue = *(int64*)lua_touserdatatagged(L, Index, Unknown50) (no null check).
	virtual void ConvertLuaValueToCpp(lua_State* L, int32 Index, void* OutValue) const override;
	// slot 7, 0x144605d50: a 4-byte userdata tagged Unknown50 (lua_newuserdatatagged), metatable = the registry entry named Name58
	// (lua_getfield(LUA_REGISTRYINDEX) + lua_setmetatable(-2)), then the 8-byte value copied in.
	virtual void ConvertCppToLuaValue(const void* Value, lua_State* L) const override;

	int32 Unknown50 = 0x46;                             // +0x50 INFERRED (ctor default 0x46)
	FString Name58;                                     // +0x58 INFERRED
	FString Name68;                                     // +0x68 INFERRED
	TMap<FName, FLuaBridgeEnumValue> ValuesByName;      // +0x78 (map serializer 0x1445d85f0, GetTypeHash(FName))
	TMap<int64, FLuaBridgeEnumValue> ValuesByValue;     // +0xC8 (map serializer 0x1445d9470, 64-bit key hash *23)

	friend FArchive& operator<<(FArchive& Ar, LuaEnumType& Type)
	{
		Ar << Type.Unknown50;
		Ar << Type.ValuesByValue;
		Ar << Type.ValuesByName;
		Ar << Type.Name58;
		Ar << Type.Name68;
		return Ar;
	}
};

// Shared base of the two composite types: 0x210 B, vftable 0x148012b38 (12 slots). Ctor 0x1445e6d40 (out of line; all
// members default-constructed), dtor 0x1445ebc70, serializer 0x1445ee030.
class LuaCompositeType : public LuaType // INFERRED name
{
public:
	// slot 11 (new in this class), 0x140f9a560 (`xor eax,eax; ret`). NOTE: no caller or override was identified, so its name and
	// parameters are unknown; it returns 0 as in shipping.
	virtual void* Unknown11() const { return nullptr; }

	FString Name50;                                            // +0x50 INFERRED
	FString Name60;                                            // +0x60 INFERRED
	TArray<FLuaBridgePropertyInfo> Properties;                 // +0x70 INFERRED (TArray serializer 0x1445d9bd0)
	TArray<FLuaBridgePropertyInfo> StaticProperties;           // +0x80 INFERRED
	TArray<FLuaBridgeFunctionInfo> Functions;                  // +0x90 INFERRED (TArray serializer 0x1445d9710)
	TArray<FLuaBridgeFunctionInfo> StaticFunctions;            // +0xA0 INFERRED
	TArray<FLuaBridgeNamedFunctionInfo> NamedFunctions;        // +0xB0 INFERRED (TArray serializer 0x1445d99a0)
	TMap<FName, FLuaBridgePropertyInfo> PropertyLookup;        // +0xC0 INFERRED key type (8 B); not serialized (Empty 0x1446092d0)
	TMap<FName, FLuaBridgeFunctionInfo> FunctionLookup;        // +0x110 INFERRED; not serialized (Empty 0x144608f70)
	TMap<FName, FLuaBridgeFunctionInfo> StaticFunctionLookup;  // +0x160 INFERRED; not serialized (Empty 0x144608f70)
	TMap<FName, FLuaBridgeNamedFunctionInfo> NamedFunctionLookup; // +0x1B0 INFERRED; not serialized (Empty 0x144609110)
	TSharedPtr<FLuaBridgeDocumentation> Doc;                   // +0x200

	friend FArchive& operator<<(FArchive& Ar, LuaCompositeType& Type)
	{
		Ar << Type.Name50;
		Ar << Type.Name60;
		Ar << Type.TypeName;
		Ar << Type.Properties;
		Ar << Type.StaticProperties;
		Ar << Type.Functions;
		Ar << Type.StaticFunctions;
		Ar << Type.NamedFunctions;
		Ar << Type.Doc;
		return Ar;
	}
};

// 0x250 B, vftable 0x148012b98. Value-initialized by the map (pair ctor 0x1445e4a70 memsets, then the implicit ctor).
// Serializer 0x1445ee270.
class LuaStructType : public LuaCompositeType // INFERRED name
{
public:
	bool bUnknown210 = false;   // +0x210 INFERRED
	int32 Unknown214 = 0;       // +0x214 INFERRED
	int32 Unknown218 = 1;       // +0x218 INFERRED
	FString Name220 = "";       // +0x220 INFERRED (shipping builds it from an empty ANSI literal)
	void* Unknown230 = nullptr; // +0x230 INFERRED (not serialized)
	FString Name238 = "";       // +0x238 INFERRED (empty ANSI literal)
	void* Unknown248 = nullptr; // +0x248 INFERRED (not serialized)

	friend FArchive& operator<<(FArchive& Ar, LuaStructType& Type)
	{
		Ar << static_cast<LuaCompositeType&>(Type);
		Ar << Type.bUnknown210;
		Ar << Type.Name220;
		Ar << Type.Name238;
		Ar << Type.Unknown214;
		Ar << Type.Unknown218;
		return Ar;
	}
};

// 0x2A8 B, vftable 0x148012bf8. User-provided ctor (pair ctor 0x1445e49a0 has no memset), dtor 0x1445ec400, serializer 0x1445ee0d0.
class LuaClassType : public LuaCompositeType // INFERRED name
{
public:
	LuaClassType() {}

	int32 Unknown210 = 0;       // +0x210 INFERRED
	int32 Unknown214 = 1;       // +0x214 INFERRED
	FString Name218;            // +0x218 INFERRED
	void* Unknown228 = nullptr; // +0x228 INFERRED (not serialized)
	FString Name230;            // +0x230 INFERRED
	void* Unknown240 = nullptr; // +0x240 INFERRED (not serialized)
	TArray<FString> Names248;   // +0x248 INFERRED (engine TArray<FString> serializer 0x140fd3c30)
	TSet<FName> Set258;         // +0x258 INFERRED element type (engine TSet dtor 0x1411b7890); not serialized

	friend FArchive& operator<<(FArchive& Ar, LuaClassType& Type)
	{
		Ar << static_cast<LuaCompositeType&>(Type);
		Ar << Type.Name218;
		Ar << Type.Name230;
		Ar << Type.Names248;
		Ar << Type.Unknown210;
		Ar << Type.Unknown214;
		return Ar;
	}
};

// The registry: 0x140 B, value-initialized by TOptional::Emplace (memset + implicit ctor in 0x14461f930).
// Dtor/Reset = 0x14461c210 (destroys +0xF0, +0xA0, +0x50, +0x00: declaration order below).
struct FLuauBridgeTypeData // INFERRED name
{
	TMap<FString, LuaEnumType> EnumTypes;          // +0x00 INFERRED (map serializer 0x1445d8e90, element 0x1445d3b20)
	TMap<FString, LuaEnumType> EnumTypes50;        // +0x50 INFERRED (map serializer 0x1445d8ba0, element 0x1445d3830)
	TMap<FString, LuaStructType> StructTypes;      // +0xA0 INFERRED (map serializer 0x1445d9180, element 0x1445d3e00)
	TMap<FString, LuaClassType> ClassTypes;        // +0xF0 INFERRED (map serializer 0x1445d88b0, element 0x1445d35b0)

	// Inlined into TOptional<FLuauBridgeTypeData>::Serialize 0x14461f930 (note +0xF0 before +0xA0).
	friend FArchive& operator<<(FArchive& Ar, FLuauBridgeTypeData& Data)
	{
		Ar << Data.EnumTypes;
		Ar << Data.EnumTypes50;
		Ar << Data.ClassTypes;
		Ar << Data.StructTypes;
		return Ar;
	}
};

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FLuaBridgeDocumentation) == 0x20, "FLuaBridgeDocumentation 0x20");
static_assert(sizeof(FLuaBridgeFunctionDocumentation) == 0x30, "FLuaBridgeFunctionDocumentation 0x30");
static_assert(sizeof(FLuaBridgeTypeRef) == 0x20, "FLuaBridgeTypeRef 0x20");
static_assert(STRUCT_OFFSET(FLuaBridgeTypeRef, bFlag) == 0x18, "FLuaBridgeTypeRef +0x18");
static_assert(sizeof(FLuaBridgePropertyInfo) == 0x80, "FLuaBridgePropertyInfo 0x80");
static_assert(STRUCT_OFFSET(FLuaBridgePropertyInfo, Value30) == 0x30, "FLuaBridgePropertyInfo +0x30");
static_assert(STRUCT_OFFSET(FLuaBridgePropertyInfo, Optional34) == 0x34, "FLuaBridgePropertyInfo +0x34");
static_assert(STRUCT_OFFSET(FLuaBridgePropertyInfo, Doc) == 0x40, "FLuaBridgePropertyInfo +0x40");
static_assert(STRUCT_OFFSET(FLuaBridgePropertyInfo, OptionalName50) == 0x50, "FLuaBridgePropertyInfo +0x50");
static_assert(STRUCT_OFFSET(FLuaBridgePropertyInfo, OptionalName5C) == 0x5C, "FLuaBridgePropertyInfo +0x5C");
static_assert(STRUCT_OFFSET(FLuaBridgePropertyInfo, OptionalString68) == 0x68, "FLuaBridgePropertyInfo +0x68");
static_assert(sizeof(FLuaBridgeFunctionInfo) == 0x68, "FLuaBridgeFunctionInfo 0x68");
static_assert(STRUCT_OFFSET(FLuaBridgeFunctionInfo, NativeName) == 0x10, "FLuaBridgeFunctionInfo +0x10");
static_assert(STRUCT_OFFSET(FLuaBridgeFunctionInfo, ReturnType) == 0x38, "FLuaBridgeFunctionInfo +0x38");
static_assert(STRUCT_OFFSET(FLuaBridgeFunctionInfo, Doc) == 0x58, "FLuaBridgeFunctionInfo +0x58");
static_assert(sizeof(FLuaBridgeNamedFunctionInfo) == 0x80, "FLuaBridgeNamedFunctionInfo 0x80");
static_assert(STRUCT_OFFSET(FLuaBridgeNamedFunctionInfo, ExtraName) == 0x68, "FLuaBridgeNamedFunctionInfo +0x68");
static_assert(sizeof(FLuaBridgeEnumValue) == 0x28, "FLuaBridgeEnumValue 0x28");
static_assert(sizeof(LuaType) == 0x50, "LuaType 0x50");
static_assert(STRUCT_OFFSET(LuaType, TypeName) == 0x14, "LuaType +0x14");
static_assert(STRUCT_OFFSET(LuaType, Unknown20) == 0x20, "LuaType +0x20");
static_assert(STRUCT_OFFSET(LuaType, Text40) == 0x40, "LuaType +0x40");
static_assert(sizeof(LuaEnumType) == 0x118, "LuaEnumType 0x118");
static_assert(STRUCT_OFFSET(LuaEnumType, ValuesByName) == 0x78, "LuaEnumType +0x78");
static_assert(STRUCT_OFFSET(LuaEnumType, ValuesByValue) == 0xC8, "LuaEnumType +0xC8");
static_assert(sizeof(LuaCompositeType) == 0x210, "LuaCompositeType 0x210");
static_assert(STRUCT_OFFSET(LuaCompositeType, Properties) == 0x70, "LuaCompositeType +0x70");
static_assert(STRUCT_OFFSET(LuaCompositeType, NamedFunctions) == 0xB0, "LuaCompositeType +0xB0");
static_assert(STRUCT_OFFSET(LuaCompositeType, PropertyLookup) == 0xC0, "LuaCompositeType +0xC0");
static_assert(STRUCT_OFFSET(LuaCompositeType, NamedFunctionLookup) == 0x1B0, "LuaCompositeType +0x1B0");
static_assert(STRUCT_OFFSET(LuaCompositeType, Doc) == 0x200, "LuaCompositeType +0x200");
static_assert(sizeof(LuaStructType) == 0x250, "LuaStructType 0x250");
static_assert(STRUCT_OFFSET(LuaStructType, bUnknown210) == 0x210, "LuaStructType +0x210");
static_assert(STRUCT_OFFSET(LuaStructType, Name220) == 0x220, "LuaStructType +0x220");
static_assert(STRUCT_OFFSET(LuaStructType, Name238) == 0x238, "LuaStructType +0x238");
static_assert(sizeof(LuaClassType) == 0x2A8, "LuaClassType 0x2A8");
static_assert(STRUCT_OFFSET(LuaClassType, Name218) == 0x218, "LuaClassType +0x218");
static_assert(STRUCT_OFFSET(LuaClassType, Names248) == 0x248, "LuaClassType +0x248");
static_assert(STRUCT_OFFSET(LuaClassType, Set258) == 0x258, "LuaClassType +0x258");
static_assert(sizeof(FLuauBridgeTypeData) == 0x140, "FLuauBridgeTypeData 0x140");
static_assert(STRUCT_OFFSET(FLuauBridgeTypeData, EnumTypes50) == 0x50, "FLuauBridgeTypeData +0x50");
static_assert(STRUCT_OFFSET(FLuauBridgeTypeData, StructTypes) == 0xA0, "FLuauBridgeTypeData +0xA0");
static_assert(STRUCT_OFFSET(FLuauBridgeTypeData, ClassTypes) == 0xF0, "FLuauBridgeTypeData +0xF0");
#endif
