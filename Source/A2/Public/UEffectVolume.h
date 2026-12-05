// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "UEffectVolume.generated.h"

class AActor;

// shipping size 0x470
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UEffectVolume : public ULuauBehavior
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	void CheckOverlappingComponents(); // thunk 0x14531df30
	UFUNCTION()
	void OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x14531efd0
	UFUNCTION()
	void OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x14531f0a0


protected:
	bool bEffectApplied = false;  // shipping +0x460 (non-reflected)
	int32 TeamIndexFilter = -1;   // shipping +0x464 (non-reflected; -1 = any team)

	void ApplyEffect();   // shipping 0x145390910
	void RemoveEffect();  // shipping 0x1453ca5a0
};
