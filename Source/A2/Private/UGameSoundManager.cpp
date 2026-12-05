// @reconstructed (no own code: verified ctor 0x14538b550, vtable 0x1484e7440)
// NOTE: done: ctor. Verified (mc helper #6, offline capstone): InternalConstructor 0x145321790 tail-jumps to ctor 0x14538b550 without
// NOTE: forwarding the initializer (default ctor). The ctor calls FObjectInitializer::Get 0x1413785e0 and passes it to
// NOTE: USceneComponent(const FObjectInitializer&) 0x1437c1b50 (the parent's default argument), stores the three vtables
// NOTE: (+0x0 0x1484e7440, +0x28 0x1484e7a30, ILuauPlugin +0x230 0x1484e7a70) and one 16-bit 0 at +0x238, which is
// NOTE: startSoundPlayed/endSoundPlayed = false from the header's in-class initializers. Nothing else: no subobjects, no tick settings.
// NOTE: Primary vtable (190 slots) equals USceneComponent's 0x147bd1120 except slot 0, the compiler dtor 0x145321a50 (vtable stores +
// NOTE: USceneComponent dtor 0x1434b5b00). The +0x28 vtable differs only in its dtor thunk 0x145321810.
// NOTE: ILuauPlugin vtable 0x1484e7a70: [0] dtor thunk 0x145321804; [1] 0x14210d740 = this-adjust (-0x208) into the shared body 0x1412ced50
// NOTE: (lea rax,[rcx-0x28]), i.e. it returns the object base (iface - 0x230): the UHT _getUObject that every implementer has;
// NOTE: [2] and [3] = the shared empty body 0x140f9a450, the ILuauPlugin defaults. 30 of the 34 implementers use the empty [2]; only
// NOTE: UA2GravityComponent, ULuauCameraPlugin, UBasePlugin and ULuauInputPlugin override it. So there is no own interface code.
// NOTE: No UFUNCTIONs, no statics. No code calls UGameSoundManager::StaticClass 0x1453203c0.
// NOTE: Cooked data: /Game/netcore/BP_GameSoundManager is an actor BP with a GameSoundManager component template. Its deltas are the
// NOTE: sound/attenuation/concurrency assets; the native defaults (false/null) match the ctor. The gameplay logic lives in that BP graph.
// NOTE: FINDING: reflection marks the 18 object properties as raw pointers (no CPF_TObjectPtr), and the ctor does not initialize them.
// NOTE: The generated header declares TObjectPtr (UPROPERTYs left untouched per rule 2; generator decision for Theo).
#include "UGameSoundManager.h"

// 0x14538b550
UGameSoundManager::UGameSoundManager()
{
	// startSoundPlayed / endSoundPlayed = false come from the in-class initializers (one 16-bit store to +0x238).
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UGameSoundManager, startSoundPlayed) == 0x238, "UGameSoundManager::startSoundPlayed +0x238");
static_assert(STRUCT_OFFSET(UGameSoundManager, endSoundPlayed) == 0x239, "UGameSoundManager::endSoundPlayed +0x239");
static_assert(STRUCT_OFFSET(UGameSoundManager, GameTimeComponent) == 0x240, "UGameSoundManager::GameTimeComponent +0x240");
static_assert(STRUCT_OFFSET(UGameSoundManager, FifteenSecondsRemaining) == 0x2C0, "UGameSoundManager::FifteenSecondsRemaining +0x2C0");
static_assert(sizeof(UGameSoundManager) == 0x2D0, "UGameSoundManager size 0x2D0");
#endif
