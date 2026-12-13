// @reconstructed
// NOTE: Done: SetText (0x1453c0c40). The real vtable is 0x1484d5560 and has no overrides besides the destructor.
#include "UDataTableEntry.h"
#include "Components/TextBlock.h"

// native thunk 0x14531a430
// impl 0x1453c0c40
void UDataTableEntry::SetText(const FString& Text)
{
	textBlock->SetText(FText::FromString(Text));
}
