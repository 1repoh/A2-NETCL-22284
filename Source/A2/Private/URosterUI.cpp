// @reconstructed
// NOTE: done: SetLocations (0x1454c6b80), SetNames (0x1454c7400), SetPlayerCount (0x1454c7c30).
// NOTE: sub_1432F5140(this, 5) = UWidget invalidate with LayoutAndVolatility, i.e. InvalidateLayoutAndVolatility().
// NOTE: NativeConstruct (slot 108, 0x145433ea0) only jumps to UUserWidget::NativeConstruct (0x1432f59a0). The ctor (0x1453384f0) only sets vtables.
#include "URosterUI.h"
#include "Components/TextBlock.h"

// native thunk 0x14533a390
void URosterUI::SetLocations(const FString& Locations)
{
	InvalidateLayoutAndVolatility();
	LocationList->SetText(FText::FromString(Locations));
}

// native thunk 0x14533a510
void URosterUI::SetNames(const FString& Names)
{
	InvalidateLayoutAndVolatility();
	NameList->SetText(FText::FromString(Names));
}

// native thunk 0x14533a750
void URosterUI::SetPlayerCount(uint32 Count)
{
	InvalidateLayoutAndVolatility();
	PlayerCount->SetText(FText::FromString(FString(TEXT("Drifters: ")) + FString::FromInt(Count)));
}

void URosterUI::NativeConstruct()
{
	Super::NativeConstruct();
}
