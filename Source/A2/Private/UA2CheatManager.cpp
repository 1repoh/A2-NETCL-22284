// @reconstructed (no own code: verified ctor 0x14535fa50, vtable 0x148470a40)
// NOTE: Verified (mc helper #6, offline capstone): InternalConstructor 0x1452db470 forwards the initializer (mov rdx, rcx) to ctor
// NOTE: 0x14535fa50, which is UCheatManager's ctor 0x143703160 plus the vtable store only. That is the UHT-generated FObjectInitializer
// NOTE: ctor, so no user ctor is declared here. Primary vtable 0x148470a40 (143 slots) equals UCheatManager's 0x147c96fb0 except
// NOTE: slot 0, the compiler dtor 0x1452dcc50 (vtable store + UCheatManager dtor 0x143703d80). No members beyond UCheatManager
// NOTE: (size 0x88), no interfaces, no UFUNCTIONs (so no exec cheats), no statics. No code calls UA2CheatManager::StaticClass 0x1452d85c0.
// NOTE: Cooked data: /Game/netcore/Debug/BP_A2CheatManager subclasses it. Its CDO only references BP_A2DebugCameraController
// NOTE: (UCheatManager's own property), so there are no native A2 defaults to compare.
#include "UA2CheatManager.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UA2CheatManager) == 0x88, "UA2CheatManager size 0x88");
#endif
