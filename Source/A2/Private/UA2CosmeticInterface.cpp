// @reconstructed
// NOTE: Done. The exec thunk 0x14484ce80 just dispatches to I-vtable +0x10 (GetCosmeticLoadout); every implementer
// NOTE:   (APlayerRenderer, AA2RedCoinActor, ...) overrides it. The interface's own body isn't in the decomp (likely pure
// NOTE:   virtual / purecall in shipping), so the default returns nullptr.
#include "UA2CosmeticInterface.h"

// native thunk 0x14484ce80 (I-vtable +0x10)
UA2CosmeticLoadout* IA2CosmeticInterface::GetCosmeticLoadout()
{
	return nullptr;
}
