// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "MassEntityTraitBase.h"
#include "UA2MassPhysicsEntityTrait.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UA2MassPhysicsEntityTrait : public UMassEntityTraitBase
{
	GENERATED_BODY()

public:

	// engine pure virtuals (bodies to reconstruct)
	virtual void BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const override;
};
