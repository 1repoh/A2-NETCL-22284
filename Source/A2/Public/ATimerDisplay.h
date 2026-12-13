// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "ULuauPlugin.h"
#include "ATimerDisplay.generated.h"

class UAxTextRenderComponent;
class UGameTimeComponent;
class UStaticMeshComponent;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ATimerDisplay : public AActor, public ILuauPlugin
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> TimerDisplayMesh; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> gameTimeText; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> countdownTimeText; // 0x02B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGameTimeComponent> gameTimeComponent; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float storedGameTime = 0.f; // 0x02C0

	ATimerDisplay(); // 0x14538a300

	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x1453c8040
};
