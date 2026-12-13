// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2DiscInteractionDebug.generated.h"

class USceneComponent;
class UTextRenderComponent;

// shipping size 0x2A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2DiscInteractionDebug : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> RootComp; // 0x0298
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UTextRenderComponent> text; // 0x02A0

	AA2DiscInteractionDebug();

	// vtable 0x148478788 (ICF-shared with AForcefield): slot 114 0x143033410 / slot 158 0x14303e6e0 are jmp thunks to AActor::BeginPlay / Tick.
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
