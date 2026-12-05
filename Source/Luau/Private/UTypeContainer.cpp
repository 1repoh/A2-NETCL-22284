// NOTE: partial (mc helper #28): layout of the reflected member, the +0x78 type map and sizeof asserted; the 3 entry points
//       UUnrealLuaBridge calls are declared with TODO bodies. The Lua type system (LuaType leaf classes, struct types) is a
//       separate scope.
// NOTE: ctor: the ictor 0x1445d7bb0 forwards its FObjectInitializer to UObject and only default-constructs members, so the
//       UHT-generated ctor is kept.
// NOTE: left: ~UTypeContainer 0x1445f75d0 / FinishDestroy 0x144609c60 (slot 24), AddType 0x1445ffa80, AddArrayLikeType
//       0x1445ff9a0 (used for "Array"/"Promise"), AddAlias 0x144607ce0 (e.g. "number" -> "float"), and the members in the padding.
#include "UTypeContainer.h"
#include "UnrealLuaBridge/LuauBridgeTypeData.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UTypeContainer, Types) == 0x78, "UTypeContainer::Types +0x78");
static_assert(sizeof(TMap<FName, LuaType*>) == 0x50, "TMap 0x50");
static_assert(STRUCT_OFFSET(UTypeContainer, SacrificialUClasses) == 0x190, "UTypeContainer::SacrificialUClasses +0x190");
static_assert(sizeof(UTypeContainer) == 0x200, "UTypeContainer shipping size 0x200");
#endif

// 0x1446124b0
void UTypeContainer::RegisterBuiltinTypes()
{
	// TODO(ida 0x1446124b0): new LuaType subclass (0x50 B, owner = this) or struct type (0x350 B) + AddType 0x1445ffa80 /
	// AddArrayLikeType 0x1445ff9a0 / AddAlias 0x144607ce0, in this order: "World" (vft 0x14801A810), (0x14801B920 name,
	// vft 0x14801A7A0), "Callable" 0x14801A720, "float" 0x14801B660, alias "number"->"float", "double" 0x14801B6B8,
	// "int" 0x14801B710, "uint8" 0x14801B768, "uint16" 0x14801B7C0, "uint32" 0x14801B818, "int8" 0x14801B870,
	// "int16" 0x14801B8C8, "int32" 0x14801B710, alias "UInt8Value"->"uint8", "bool" 0x14801A5E8, "Vector" (ctor 0x1445e9a00),
	// alias "Vec3", "Vector2" (0x1445e8840), aliases "Vec2"/"Vector2D", "New_Quat" (0x1445e7080), alias "Quat",
	// (off_14957C498) 0x1445e7f90, (off_14957C458) 0x1445e52b0, "LinearColor" 0x1445e5c30, "String" 0x14801A660,
	// "Text" 0x14801A6C8, Array-like: "Array" 0x14801ABF8, "Promise" 0x14801AC70. Needs the LuaType leaf classes (own scope).
}

// 0x144612f00
void UTypeContainer::LoadTypeData(const FLuauBridgeTypeData& TypeData)
{
	// TODO(ida 0x144612f00): per enum/struct/class entry: new type (0x145361530 alloc; ctors 0x1445e68a0 / 0x1445e6350),
	// copy from TypeData, AddType 0x1445ffa80.
}

// 0x144621bb0
void UTypeContainer::MigrateTo(UTypeContainer* NewContainer)
{
	// TODO(ida 0x144621bb0): called on the previous container with the new one (0x890 B; FName hashing 0x141145bf0,
	// 0x143fa7f20 per entry, 0x1445d4dd0).
}
