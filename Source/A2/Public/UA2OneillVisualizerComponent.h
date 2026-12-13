// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "Engine/EngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UA2OneillVisualizerComponent.generated.h"


// shipping size 0xE8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2OneillVisualizerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	bool bDrawSegments = false; // 0x00A8
	UPROPERTY(EditAnywhere, Category="A2")
	bool bDrawGravityDirection = false; // 0x00A9
	UPROPERTY(EditAnywhere, Category="A2")
	bool bDrawTransitionSlices = false; // 0x00AA
	UPROPERTY(EditAnywhere, Category="A2")
	float LineSpacing = 0.f; // 0x00AC
	UPROPERTY(EditAnywhere, Category="A2")
	TEnumAsByte<ESceneDepthPriorityGroup> DrawDepthPriorityGroup; // 0x00B0
	UPROPERTY(EditAnywhere, Category="A2")
	FLinearColor SidesColor; // 0x00B4
	UPROPERTY(EditAnywhere, Category="A2")
	FLinearColor GravityColor; // 0x00C4
	UPROPERTY(EditAnywhere, Category="A2")
	FLinearColor TransitionColor; // 0x00D4

	UA2OneillVisualizerComponent(); // 0x145360950
	virtual void BeginPlay() override; // slot 118, 0x1446cc040
};
