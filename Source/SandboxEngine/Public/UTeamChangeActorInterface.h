// @reconstructed
// NOTE: (mc helper #49) native interface: the I-side virtuals below are the two user slots of ATeamChangeActor's ITeamChangeActorInterface
// NOTE:   vtable 0x1485324c0 (slot 0 dtor thunk 0x1453419a8, slot 1 _getUObject 0x142d9ee78, slot 2 0x14125a960, slot 3 0x1453421e0).
// NOTE:   No interface-side vtable exists in the binary, so the defaults are neutral; names INFERRED from what ATeamChangeActor returns.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/Interface.h"
#include "UTeamChangeActorInterface.generated.h"

class ITeamChangeComponentInterface;
class UPrimitiveComponent;

// shipping size 0x28
UINTERFACE(BlueprintType)
class SANDBOXENGINE_API UTeamChangeActorInterface : public UInterface
{
	GENERATED_BODY()
};

class SANDBOXENGINE_API ITeamChangeActorInterface
{
	GENERATED_BODY()

public:
	// slot 2 (+0x10). ATeamChangeActor: 0x14125a960 = I-this +0x70 = TeamSwitcherMesh +0x310. Caller: ATicketManager::CheckOverlappingPawnTickets
	// 0x14471b000 (GetOverlappingActors on the result).
	virtual UPrimitiveComponent* GetTeamChangeOverlapComponent() { return nullptr; }
	// slot 3 (+0x18). ATeamChangeActor: 0x1453421e0 = TeamChangeComp +0x318 queried for UTeamChangeComponentInterface (0x1413797C0,
	// null when TeamChangeComp is null).
	virtual ITeamChangeComponentInterface* GetTeamChangeComponentInterface() { return nullptr; }
};
