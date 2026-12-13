// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AKeypadParent.generated.h"

class AKeypadButton;
class UMaterial;
class USceneComponent;
class UStaticMesh;
class UTextRenderComponent;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AKeypadParent : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UTextRenderComponent> ipTextRender; // 0x0298
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> ParentActor; // 0x02A0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<AKeypadButton>> Keys; // 0x02A8
	/** Non-reflected: the IP:port string typed on the keypad. */
	FString EnteredIP; // shipping +0x2B8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterial> OnMaterial; // 0x02C8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> buttonBaseMesh; // 0x02D0

	UFUNCTION()
	void CreateKeypad(); // thunk 0x14532c090
	UFUNCTION()
	void CreateTemplateIP(); // thunk 0x14532c0b0
	UFUNCTION()
	void HandleButtonPressed(const FString& buttonValue); // thunk 0x14532c1c0

	AKeypadParent(); // 0x14540b290
	virtual void BeginPlay() override; // slot 114, 0x145416c60
};
