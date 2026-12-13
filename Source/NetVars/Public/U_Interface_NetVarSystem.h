// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// bin0 helper #6 (Theo-approved 2026-12-05): non-reflected native members. Reflection: UObject ends at 0x28, this class is 0x40 with 0 properties,
// and its only subclass is UNetVarSystem; the three slots below fill 0x28..0x40 exactly (asserted in U_Interface_NetVarSystem.cpp).
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "UObject/NoExportTypes.h"
#include "U_Interface_NetVarSystem.generated.h"

struct FNetVarId;
struct FNetVarRef;
class FNetVarRefTracker;
class FNetVarSubscriptionManager;

// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API U_Interface_NetVarSystem : public UObject
{
	GENERATED_BODY()

public:
	// 0x144651ef0: RefTracker->Register(ParentId, Ref) (tail jump to 0x144651880).
	void RegisterRef(const FNetVarId& ParentId, FNetVarRef& Ref);
	// 0x144675a60: RefTracker->Unregister(ParentId, Ref) (tail jump to 0x144675870).
	void ReleaseRef(const FNetVarId& ParentId, FNetVarRef& Ref);

	// slot 22, 0x144656270: deletes RefTracker (dtor 0x14464e0c0 + Free), then UObject::BeginDestroy.
	virtual void BeginDestroy() override;

	// Non-reflected. The live refs of this system register here (FNetVarRef::Holder == this). UNetVarSystem's ctor 0x14464c430 sets it to
	// (+0x78)->+0x08 (the 0x60-byte object built with 0x144649060, whose +0x58 is the store).
	FNetVarRefTracker* RefTracker;                    // +0x28
	// Non-reflected. BindToWorld 0x145379f90 calls Subscribe on it; UNetVarSystem's ctor 0x14464c430 sets it at its end (8-byte allocation).
	FNetVarSubscriptionManager* SubscriptionManager;  // +0x30
	// Non-reflected. The word at +0x38 is zeroed right after the UObject base ctor in 0x14464c430 (= this class's inlined ctor);
	// UNetVarSystem::CreateEndpoint 0x144668680 then writes the BYTE +0x38 = bServer (0x144668773 `mov byte ptr [rdi+0x38], sil`).
	// NOTE: name inferred (from that store; no reader of +0x38 / +0x39 found, the members are complete as data).
	uint8 bIsServer = 0;                              // +0x38
	uint8 Unknown39 = 0;                              // +0x39 (the high byte of the ctor's word store)
};
