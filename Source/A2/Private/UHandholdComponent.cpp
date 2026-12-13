// @reconstructed
// NOTE: done: GetGrabbableComponent (impl 0x1454667d0), SetHandHoldColor (impl 0x1454830f0). No virtuals file.
#include "UHandholdComponent.h"
#include "AA2ClimbingHoldActor.h"
#include "UA2CosmeticLoadout.h"
#include "UGrabbableComponent.h"

// native thunk 0x14532c190
UGrabbableComponent* UHandholdComponent::GetGrabbableComponent() const
{
	AActor* Owner = GetOwner();
	if (!Owner || !Owner->IsA<AA2ClimbingHoldActor>())
	{
		return nullptr;
	}
	return Cast<UGrabbableComponent>(Owner->FindComponentByClass(UGrabbableComponent::StaticClass()));
}

// native thunk 0x14532d040
void UHandholdComponent::SetHandHoldColor(const FLinearColor& Color)
{
	if (AA2ClimbingHoldActor* Hold = Cast<AA2ClimbingHoldActor>(GetOwner()))
	{
		Hold->CosmeticLoadout->SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param::BaseColor, Color);
	}
}

// ctor 0x145455a70 (shipping; ULuauBehavior() 0x1446c0250 first)
UHandholdComponent::UHandholdComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ComponentName = FString("handhold"); // +0x360
}
