// @reconstructed
// NOTE: done: GetMaterial, ReceiveReactionActivated, ResetColor, SetMaterial.
// NOTE: left: ActivateReaction_Implementation (vtable slot 149, called by exec thunk 0x14401eba0) and the ctor/virtuals
// NOTE: (no virtuals file for this class). TODO(ida): find via UReactiveHitComponent::vftable slot 149.
// NOTE: sub_143B283D0 = UMaterialInstanceDynamic::SetVectorParameterValue.
#include "UReactiveHitComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

// native thunk 0x14401eba0 (vtable slot 149)
void UReactiveHitComponent::ActivateReaction_Implementation()
{
	// TODO(ida): body not in the decomp yet (UReactiveHitComponent::vftable slot 149).
}

// native thunk 0x1453396a0, impl 0x14206be20
UMaterialInstanceDynamic* UReactiveHitComponent::GetMaterial() const
{
	return Material;
}

// native thunk 0x145339ea0
void UReactiveHitComponent::ReceiveReactionActivated()
{
	FadeTimeRemaining = materialFadeDuration;
}

// native thunk 0x145339fb0, impl 0x1453ba7a0
void UReactiveHitComponent::ResetColor()
{
	if (Material)
	{
		Material->SetVectorParameterValue(materialParameterName, baseColor);
	}
}

// native thunk 0x14533a480, impl 0x1453c0190
void UReactiveHitComponent::SetMaterial(UMaterialInstanceDynamic* _material)
{
	Material = _material;
	if (_material)
	{
		_material->SetVectorParameterValue(materialParameterName, baseColor);
	}
}
