// @reconstructed
// NOTE: no native UFUNCTIONs; the virtuals dump only shows a (COMDAT-folded) default ctor/dtor with engine-default member init, so nothing to reconstruct. CAVEAT: if this class's ctor was inlined into InternalConstructor the dump shows the parent's vtable; re-check with scratchpadbin2	oolstcheck_all.py.
#include "UTeamColors.h"

// ctor 0x144718280 (shipping; UActorComponent() first): both arrays filled with the same 10 colors.
UTeamColors::UTeamColors()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	const TArray<FLinearColor> DefaultColors = {
		FLinearColor(1.0f, 0.0f, 0.0f, 1.0f),
		FLinearColor(1.0f, 1.0f, 0.0f, 1.0f),
		FLinearColor(0.0f, 1.0f, 0.0f, 1.0f),
		FLinearColor(1.0f, 0.3f, 0.0f, 1.0f),
		FLinearColor(0.0f, 0.0f, 1.0f, 1.0f),
		FLinearColor(0.6f, 0.2f, 0.8f, 1.0f),
		FLinearColor(0.0f, 1.0f, 1.0f, 1.0f),
		FLinearColor(1.0f, 0.0f, 1.0f, 1.0f),
		FLinearColor(0.0f, 0.3f, 0.2f, 1.0f),
		FLinearColor(0.2f, 0.8f, 0.2f, 1.0f),
	};
	primaryColors = DefaultColors;   // +0xA8
	secondaryColors = DefaultColors; // +0xB8
}
