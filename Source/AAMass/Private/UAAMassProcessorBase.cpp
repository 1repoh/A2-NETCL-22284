// @reconstructed
// NOTE: mc helper #22: ctor (ictor 0x144e5d6e0) complete; dtor (slot 0, 0x144e5d750) is the implicit one (destroys the +0xC0
// NOTE:   query, then ~UMassProcessor 0x144742aa0). No other own virtuals: vtable 0x1482ab1e8 slots 95/96 are UMassProcessor's.
// NOTE: Layout: EntityQuery +0xC0, sizeof 0x360 (asserted for the shipping configuration).
#include "UAAMassProcessorBase.h"

// shipping ictor 0x144e5d6e0
UAAMassProcessorBase::UAAMassProcessorBase()
	: EntityQuery(*this)
{
	bAutoRegisterWithProcessingPhases = false;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(sizeof(UMassProcessor) == 0xC0, "UMassProcessor shipping size 0xC0");
	static_assert(sizeof(FMassEntityQuery) == 0x2A0, "FMassEntityQuery shipping size 0x2A0");
	static_assert(STRUCT_OFFSET(UAAMassProcessorBase, EntityQuery) == 0xC0, "shipping +0xC0");
	static_assert(sizeof(UAAMassProcessorBase) == 0x360, "UAAMassProcessorBase shipping size 0x360");
#endif
}
