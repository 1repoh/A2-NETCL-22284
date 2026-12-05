// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AAxTextRenderActor.generated.h"

class UAxTextRenderComponent;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxTextRenderActor : public AActor
{
	GENERATED_BODY()

public:
	// ctor 0x1453d66b0 (InternalConstructor 0x145301fd0 forwards the initializer)
	AAxTextRenderActor(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> TextRender; // 0x0298
};
