// @reconstructed
// NOTE: Done: SetSpeedText (0x145441720) and NativeConstruct (slot 108, 0x145433ea0, which only tail-jumps to UUserWidget::NativeConstruct).
// NOTE: The real vtable is 0x1484fbc88 (decomp/virtuals is wrong: the ctor was inlined).
#include "UHUDCanvas.h"
#include "Components/TextBlock.h"

// slot 108, 0x145433ea0
void UHUDCanvas::NativeConstruct()
{
	Super::NativeConstruct();
}

// native thunk 0x14532d3a0
// impl 0x145441720
void UHUDCanvas::SetSpeedText(const FText& speed)
{
	speedTextBlock->SetText(speed);
}

// ctor 0x14532a830 (shipping; UUserWidget(const FObjectInitializer&) first)
UHUDCanvas::UHUDCanvas(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	speedometerText = FText::FromString(TEXT("0.00 m/s")); // +0x2E0 (FString temp -> FText 0x1410501e0)
	BlueBoostColor = FLinearColor(0.0f, 0.487426996f, 1.0f, 1.0f); // +0x2F0
	RedBoostColor = FLinearColor(1.0f, 0.0f, 0.1f, 1.0f);           // +0x300
}
