// @reconstructed
// NOTE: bin0 helper #6. Done: RegisterRef 0x144651ef0 / ReleaseRef 0x144675a60 (tail jumps through RefTracker +0x28), native member layout asserts.
#include "U_Interface_NetVarSystem.h"
#include "NetVarRef.h"

#if !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UObject) == 0x28, "shipping UObject size 0x28 (reflection.json)");
static_assert(STRUCT_OFFSET(U_Interface_NetVarSystem, RefTracker) == 0x28, "shipping +0x28");
static_assert(STRUCT_OFFSET(U_Interface_NetVarSystem, SubscriptionManager) == 0x30, "shipping +0x30");
static_assert(STRUCT_OFFSET(U_Interface_NetVarSystem, bIsServer) == 0x38, "shipping +0x38 (byte store 0x144668773)");
static_assert(sizeof(U_Interface_NetVarSystem) == 0x40, "shipping size 0x40 (reflection.json)");
#endif

// 0x144651ef0
void U_Interface_NetVarSystem::RegisterRef(const FNetVarId& ParentId, FNetVarRef& Ref)
{
	RefTracker->Register(ParentId, Ref); // 0x144651880
}

// 0x144675a60
void U_Interface_NetVarSystem::ReleaseRef(const FNetVarId& ParentId, FNetVarRef& Ref)
{
	RefTracker->Unregister(ParentId, Ref); // 0x144675870
}
