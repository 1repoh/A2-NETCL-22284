// @reconstructed
// NOTE: Complete: the only own code is the default ctor 0x14540b660 (AActor ctor + tick bits). Shipping creates NO default
// NOTE:   subobject: Selector is assigned by the Blueprint subclass. Dtor 0x14532b190 is compiler-generated.
#include "ALevelEditorSlotSelector.h"

// shipping 0x14540b660: AActor::AActor(); byte +0x3A |= 6 (PrimaryActorTick.bCanEverTick | bStartWithTickEnabled)
ALevelEditorSlotSelector::ALevelEditorSlotSelector()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

// slot 115, 0x145421c90: the base EndPlay (AActor 0x1434fe890), then the selector component reference is dropped.
void ALevelEditorSlotSelector::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	Selector = nullptr; // +0x298
}
