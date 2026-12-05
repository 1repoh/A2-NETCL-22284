// @reconstructed (no own code: verified ctor 0x14495a440, vtable 0x14739fc20)
// NOTE: done: ctor. Verified (mc helper #6, offline capstone): InternalConstructor 0x14532a810 tail-jumps to ctor 0x14495a440 without
// NOTE: forwarding the initializer (default ctor). The ctor is UObject::UObject() 0x14136f3a0 plus the vtable store only.
// NOTE: Vtable 0x14739fc20 is the shared empty-UObject vtable (also ULuauNetwork's, mc #5): it equals UObject's 0x14739de28 except slot 0,
// NOTE: the shared implicit dtor 0x1411b9cd0 (vtable store + UObject dtor 0x14136f8a0). No members beyond UObject (size 0x28),
// NOTE: no interfaces, no UFUNCTIONs, no statics. No code calls UAxHeadlessClientManager::StaticClass 0x14532a010.
// NOTE: Cooked data: no asset references AxHeadlessClientManager (asset registry), so there are no CDO deltas to check.
#include "UAxHeadlessClientManager.h"

// 0x14495a440
UAxHeadlessClientManager::UAxHeadlessClientManager()
{
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UAxHeadlessClientManager) == 0x28, "UAxHeadlessClientManager size 0x28");
#endif
