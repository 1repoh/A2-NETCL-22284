// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2EffectsProfilingActor.generated.h"


// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2EffectsProfilingActor : public AActor
{
	GENERATED_BODY()

public:
	AA2EffectsProfilingActor(); // ctor 0x145452f00
	UPROPERTY(EditAnywhere, Category="A2")
	bool bDisableBotSound = false; // 0x0298
	UPROPERTY(EditAnywhere, Category="A2")
	int32 NumberOfBots = 0; // 0x029C
	UPROPERTY(EditAnywhere, Category="A2")
	FVector2D RandomDistanceFromCenter; // 0x02A0

	virtual void BeginPlay() override; // slot 114, 0x14545a5a0
};
