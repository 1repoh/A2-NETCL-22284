// @reconstructed
// NOTE: first pass. Vtable: UNetObjectPrioritizer slot 89 RemoveConnection (0x14543c4e0) and slot 94 Prioritize (0x145438770) are overridden.
// NOTE: done: RemoveConnection (Super, then ConnectionIDToPlayerController.Remove). Prioritize calls Super, then two helpers.
// NOTE: left: the helpers 0x1454387b0 (~290 insns; calls 0x145427660 x3, 0x144723380) and 0x145438cb0 (calls 0x1453703d0, 0x145340ec0).
// NOTE: The InternalConstructor (0x1452e6d40) only default-initializes the TMap.
#include "UA2IrisSpherePrioritizer.h"

void UA2IrisSpherePrioritizer::RemoveConnection(uint32 ConnectionId)
{
	Super::RemoveConnection(ConnectionId);
	ConnectionIDToPlayerController.Remove(ConnectionId);
}

void UA2IrisSpherePrioritizer::Prioritize(FNetObjectPrioritizationParams& PrioritizationParams)
{
	Super::Prioritize(PrioritizationParams);
	PrioritizeStep1(PrioritizationParams);
	PrioritizeStep2(PrioritizationParams);
}

void UA2IrisSpherePrioritizer::PrioritizeStep1(FNetObjectPrioritizationParams& PrioritizationParams)
{
	// TODO(ida 0x1454387b0)
}

void UA2IrisSpherePrioritizer::PrioritizeStep2(FNetObjectPrioritizationParams& PrioritizationParams)
{
	// TODO(ida 0x145438cb0)
}
