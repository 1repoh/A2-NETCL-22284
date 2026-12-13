// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "NetVarRef.h"
#include "NetworkedVariable.h"
#include "UObject/NoExportTypes.h"
#include "UNetVar.generated.h"


// shipping size 0x98. A blueprint-facing handle on one value: either bound to a live node (Ref, set by the owner, e.g.
// ULuauBlueprintComponent slots 193 / 199) or holding a detached node of its own (LocalNode: Make*, Clone, the default-building pass of
// ULuauBlueprintComponent slot 202). GetValue reads the detached node first, then the bound node, else the type default (exec thunks
// 0x14467e7a0 / ...); SetValue writes the detached node and, when bound, the store through the typed setters (0x1446443b0 / ...).
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UNetVar : public UObject
{
	GENERATED_BODY()

public:
	TOptional<FNetVarRef> Ref;           // +0x28 (bIsSet +0x70)
	TOptional<FNetVarNodePtr> LocalNode; // +0x78 (bIsSet +0x80)
	uint8 Unknown88[0x10] = {};          // +0x88

	// The node GetValue reads: the detached node, else the bound one (pool select inlined as in the thunks), else null.
	FNetworkedVariable* GetValueNode() const;
	void BindRef(const FNetVarRef& InRef);

	virtual void BeginDestroy() override;
};
