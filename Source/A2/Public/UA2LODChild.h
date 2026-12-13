// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/Interface.h"
#include "UA2LODChild.generated.h"


// shipping size 0x28
UINTERFACE(BlueprintType)
class A2_API UA2LODChild : public UInterface
{
	GENERATED_BODY()
};

// mc helper #23: native-side layout from the implementers' IA2LODChild subobjects (vptr + 0x8 data = 0x10: UA2PlayerEntity +0xD0,
// ADiscEntity +0x2B8 (next base at +0x2C8), UPropMovementComponent +0x110) and their slot-2 overrides, which all receive
// (UA2LODComponent +0xAC float, +0xB0 bool) from UA2LODComponent::RegisterChild 0x1454bebe0. Vtable: 0 dtor, 1 _getUObject, 2 OnLODUpdated.
class A2_API IA2LODChild
{
	GENERATED_BODY()

public:
	/** vtable slot 2 (name inferred). Default body = shipping 0x1452ee230 (the slot UPropMovementComponent's IA2LODChild vtable
	 *  0x14855ac78 keeps): stores both values. Overridden by UA2PlayerEntity 0x145435080, APlayerRenderer 0x145434d70, ADiscEntity 0x1453745e0. */
	virtual void OnLODUpdated(float Distance, bool bInView);

	// Non-reflected (shipping offsets relative to the IA2LODChild subobject; ctor defaults from UA2PlayerEntity ctor 0x14540df90 +0xD8/+0xDC)
	float LODDistance = 0.f;   // +0x8
	bool bLODInView = true;    // +0xC
};
