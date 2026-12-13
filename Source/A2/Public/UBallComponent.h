// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "UBallComponent.generated.h"

class USphereComponent;

// shipping size 0x240
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UBallComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool inGoal = false; // 0x0230
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USphereComponent> collider; // 0x0238

	UBallComponent(); // 0x14538a9a0

	virtual void OnRegister() override; // slot 102, 0x1453b0b20
	virtual void BeginPlay() override;  // slot 118, 0x145395310
};
