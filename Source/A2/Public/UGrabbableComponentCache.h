// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UGrabbableComponentCache.generated.h"

class AGrabbableActor;


// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class A2_API UGrabbableComponentCache : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

	// Non-reflected members (shipping offsets)
	TArray<AGrabbableActor*> GrabPool; // shipping +0x30
};
