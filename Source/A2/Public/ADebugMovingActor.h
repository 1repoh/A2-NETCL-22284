// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ADebugMovingActor.generated.h"


// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ADebugMovingActor : public AActor, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float speed = 0.f; // 0x02B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxDistance = 0.f; // 0x02BC
};
