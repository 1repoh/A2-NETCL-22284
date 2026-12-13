// @reconstructed
// Luau <-> Unreal binding layer. Shipping implements this through the LuaType hierarchy (vtable 0x1480129b8; per-type
// RegisterWithLua slot 4: LuaClassType 0x144617680, LuaEnumType 0x144617c30, LuaStructType 0x144618290) driven by the cooked
// FLuauBridgeTypeData (Content/Config/UnrealLuaBridgeData). Lua names, native names and class paths come from that data;
// marshalling goes through UE reflection (UFunction / FProperty), which is what the cooked data references.
#pragma once

#include "CoreMinimal.h"
#include "LuauRuntime.h"

class UTypeContainer;
class UObject;
class UFunction;
class FProperty;
class UScriptStruct;
class LuaClassType;
class LuaType;
struct FLuaRef;

namespace LuauBinding
{
	// Userdata tags (shipping: 68 = static class object (0x144617680 lua_newuserdatatagged(L, 680, 68)), 69 = object instance
	// (lua_setuserdatadtor(L, 69, 0x1446317c0))). The value-type tags are this reconstruction's.
	enum ETag : int
	{
		TagStaticClass = 68,
		TagObject = 69,
		TagStruct = 70,
		TagVector = 72,
		TagVector2 = 73,
		TagQuat = 74,
		TagTransform = 75,
		TagDateTime = 76,
		TagLinearColor = 77,
	};

	/** World the state belongs to (UTypeContainer::WorldsByState, filled by ULuauVM::Initialize). */
	LUAU_API UWorld* GetWorld(lua_State* L);
	LUAU_API UTypeContainer* GetTypeContainer();

	/** Registers every cooked type of the container on L (UUnrealLuaBridge 0x144611960 + LuaType slot 4). */
	LUAU_API void RegisterTypes(lua_State* L, UTypeContainer* Container);
	/** Registers the built-in value types (Vector, Vector2, New_Quat/Quat, Transform, DateTime, LinearColor). */
	LUAU_API void RegisterBuiltinValueTypes(lua_State* L);
	/** UBasePlugin::BindLuauClasses: Transform, Color, LinearColor, DateTime. */
	LUAU_API void RegisterBasePluginTypes(lua_State* L);
	/** Rebuilds the UClass / UScriptStruct -> cooked type maps from Container (type reload, UTypeContainer::MigrateTo). */
	LUAU_API void RebuildTypeMaps(UTypeContainer* Container);
	/** Records the kind of a cooked type (shipping LuaClassType / LuaStructType both report an empty GetKindName). */
	enum class ETypeKind : uint8 { Class, Struct };
	LUAU_API void NoteTypeKind(const LuaType* Type, ETypeKind Kind);
	LUAU_API void ForgetType(const LuaType* Type);
	/** Frees per-state data (delegate listeners). Called before lua_close. */
	LUAU_API void OnStateClosing(lua_State* L);

	LUAU_API void PushObject(lua_State* L, UObject* Object);
	LUAU_API UObject* ToObject(lua_State* L, int Index);

	LUAU_API void PushVector(lua_State* L, const FVector& Value);
	LUAU_API bool ToVector(lua_State* L, int Index, FVector& Out);
	LUAU_API void PushVector2(lua_State* L, const FVector2D& Value);
	LUAU_API bool ToVector2(lua_State* L, int Index, FVector2D& Out);
	LUAU_API void PushQuat(lua_State* L, const FQuat& Value);
	LUAU_API bool ToQuat(lua_State* L, int Index, FQuat& Out);
	LUAU_API void PushTransform(lua_State* L, const FTransform& Value);
	LUAU_API bool ToTransform(lua_State* L, int Index, FTransform& Out);
	LUAU_API void PushLinearColor(lua_State* L, const FLinearColor& Value);
	LUAU_API bool ToLinearColor(lua_State* L, int Index, FLinearColor& Out);
	LUAU_API void PushDateTime(lua_State* L, const FDateTime& Value);
	LUAU_API bool ToDateTime(lua_State* L, int Index, FDateTime& Out);

	/** Pushes the value of Property stored at ValuePtr (the property's own storage, not the container). */
	LUAU_API void PushProperty(lua_State* L, const FProperty* Property, const void* ValuePtr);
	/** Reads Lua value Index into the property storage at ValuePtr. Returns false on a type mismatch. */
	LUAU_API bool ReadProperty(lua_State* L, int Index, const FProperty* Property, void* ValuePtr);
	LUAU_API void PushStruct(lua_State* L, const UScriptStruct* Struct, const void* Data);

	/** Calls Function on Target with the Lua arguments starting at FirstArg; World parameters are filled from the state.
	 *  Pushes the return value and out parameters; returns how many values were pushed. Raises a Lua error on failure. */
	LUAU_API int CallUFunction(lua_State* L, UObject* Target, UFunction* Function, int FirstArg);

	/** Converts any Lua value to a display string (luaL_tolstring). */
	LUAU_API FString ToDisplayString(lua_State* L, int Index);

	/** lua_pcall with error logging. Context names the call in the log. Pops the error on failure. */
	LUAU_API bool PCall(lua_State* L, int NumArgs, int NumResults, const FString& Context);

	/** Compiles Source and loads it as a function whose environment is the table at EnvIndex. Leaves the function on the stack. */
	LUAU_API bool LoadChunk(lua_State* L, const FString& ChunkName, const FString& Source, int EnvIndex, FString& OutError);

	// Native class extensions, the counterpart of the shipping LuaBridge registrations in the plugins' BindLuauClasses (beginClass /
	// addProperty / addFunction on a global class table): extra members of objects of Class (and subclasses) that reflection does not show.
	// Getter pushes one value; Setter reads the value at ValueIndex; Method reads its arguments from index 2 and returns the result count.
	using FNativeGetter = TFunction<int(lua_State* L, UObject* Self)>;
	using FNativeSetter = TFunction<void(lua_State* L, UObject* Self, int ValueIndex)>;
	using FNativeMethod = TFunction<int(lua_State* L, UObject* Self)>;
	LUAU_API void RegisterNativeProperty(const UClass* Class, const char* Name, FNativeGetter Getter, FNativeSetter Setter = nullptr);
	LUAU_API void RegisterNativeMethod(const UClass* Class, const char* Name, FNativeMethod Method);
	// The global class table (shipping beginClass on _G): an empty table named ClassName, created once per state.
	LUAU_API void EnsureGlobalClassTable(lua_State* L, const char* ClassName);
	// A struct constructor global (shipping LuaBridge beginClass<Struct> with a __call constructor): Name.new{...} and Name{...}.
	LUAU_API void RegisterStructGlobal(lua_State* L, const char* Name, const UScriptStruct* Struct);
	// Lua value <-> bytes (shipping 0x14460cd40, used by the net events that carry an FLuaRef payload: UEventComponent's *_Data events).
	// nil, booleans, numbers, strings, vectors and tables (recursively); other values travel as nil.
	LUAU_API void SerializeValue(lua_State* L, int Index, TArray<uint8>& Out);
	LUAU_API bool DeserializeValue(lua_State* L, const TArray<uint8>& In); // pushes one value

	/** Creates a script environment table that falls back to the globals (setmetatable({}, {__index = _G})). Leaves it on the stack. */
	LUAU_API void NewEnvironment(lua_State* L);

	/** The "External Definitions" rewrite SandboxEngine applies before compiling a script (shipping 0x1446f21d0): top-level
	 *  "local Name: T = nil" / "= {}" statements become global assignments; OutNames lists those names. Returns Source unchanged on a parse error. */
	LUAU_API FString RewriteExternalDefinitions(const FString& Source, TArray<FString>& OutNames);

	/** Calls the Lua function referenced by Function with no arguments under pcall. */
	LUAU_API bool CallRef(const FLuaRef& Function, const FString& Context);
	/** As CallRef, with arguments pushed by PushArgs (returns how many it pushed). Runs in a new thread so the callback may yield. */
	LUAU_API bool CallRefWith(const FLuaRef& Function, const FString& Context, TFunctionRef<int(lua_State*)> PushArgs);
}
