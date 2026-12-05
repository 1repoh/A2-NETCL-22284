// NOTE: mc helper #26. FLuaRef runtime. NOT marked: the lua_* calls are TODO(ida) until LuauLib is wired in. Real: the
// NOTE:   layout (0x20, asserted), the GLuaRefCount bookkeeping, and the GClosedLuaStates guard. FLuaCallable/FLuaTable add nothing.
#include "LuauTypes.h"
#include "UTypeContainer.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(FLuaRef, TypeContainer) == 0x00, "FLuaRef::TypeContainer +0x00");
static_assert(STRUCT_OFFSET(FLuaRef, L) == 0x08, "FLuaRef::L +0x08");
static_assert(STRUCT_OFFSET(FLuaRef, Unknown10) == 0x10, "FLuaRef::Unknown10 +0x10");
static_assert(STRUCT_OFFSET(FLuaRef, Ref) == 0x18, "FLuaRef::Ref +0x18");
static_assert(sizeof(FLuaRef) == 0x20, "FLuaRef shipping size is 0x20");
static_assert(sizeof(FLuaCallable) == 0x20, "FLuaCallable shipping size is 0x20");
static_assert(sizeof(FLuaTable) == 0x20, "FLuaTable shipping size is 0x20");
#endif

// 0x1445c7530
FLuaRef::FLuaRef()
	: TypeContainer(nullptr)
{
}

FLuaRef::FLuaRef(const FLuaRef& Other)
	: TypeContainer(Other.TypeContainer)
	, L(Other.L)
	, Unknown10(0)
	, Ref(Other.Ref)
{
	if (L != nullptr)
	{
		// TODO(ida 0x144624e6b): lua_rawgeti(L, LUA_REGISTRYINDEX, Ref) (0x146e3f9f0).
		++GLuaRefCount;
		// TODO(ida 0x144624e7e): Ref = lua_ref(L, -1) (0x146e3feb0); lua_settop(L, -2) (0x146e40570).
	}
}

FLuaRef::FLuaRef(FLuaRef&& Other)
	: TypeContainer(Other.TypeContainer)
	, L(Other.L)
	, Unknown10(0)
	, Ref(Other.Ref)
{
	if (Other.L != nullptr)
	{
		// TODO(ida 0x144608010): lua_gettop(Other.L) [discarded] (0x146e3ed00).
		Other.L = nullptr;
		Other.Ref = -1;
		// TODO(ida 0x144608010): lua_gettop(L) [discarded].
	}
}

// inlined in 0x1445c7610
FLuaRef& FLuaRef::operator=(const FLuaRef& Other)
{
	if (this != &Other && Other.L != nullptr)
	{
		Release();
		L = Other.L;
		TypeContainer = Other.TypeContainer;
		// TODO(ida 0x1445c7610): lua_rawgeti(L, LUA_REGISTRYINDEX, Other.Ref).
		++GLuaRefCount;
		// TODO(ida 0x1445c7610): Ref = lua_ref(L, -1); lua_settop(L, -2).
	}
	return *this;
}

// 0x1445eba50
FLuaRef::~FLuaRef()
{
	if (L == nullptr)
	{
		return;
	}
	// TODO(ida 0x1445eba50): lua_gettop(L) [discarded].
	if (Ref == -1 || L == nullptr)
	{
		// TODO(ida 0x1445eba50): lua_gettop(L) [discarded].
		return;
	}
	if (GClosedLuaStates.Contains(L))
	{
		return;
	}
	// TODO(ida 0x1445eba50): lua_unref(L, Ref) (0x146e40d50).
	--GLuaRefCount;
	Ref = -1;
	// TODO(ida 0x1445eba50): lua_gettop(L) [discarded].
}

// 0x14460a1d0
void FLuaRef::Release()
{
	if (Ref != -1 && L != nullptr && !GClosedLuaStates.Contains(L))
	{
		// TODO(ida 0x14460a1d0): lua_unref(L, Ref) (0x146e40d50).
		--GLuaRefCount;
		Ref = -1;
	}
}
