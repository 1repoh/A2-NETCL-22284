// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2GameObjectSceneManagerComponent.generated.h"

class AActor;
class UA2SceneGameObject;
class UA2SceneGameObjectRenderer;
class UStaticMeshComponent;

// shipping size 0xF0
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2GameObjectSceneManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UA2SceneGameObject>> GameObjectScene; // 0x00A8
	UPROPERTY()
	TArray<TObjectPtr<UA2SceneGameObjectRenderer>> SceneGameObjectRenderers; // 0x00B8
	UPROPERTY()
	TObjectPtr<AActor> ActorForRendering; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector ActorForRenderingLocation; // 0x00D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableGameObjectScene = false; // 0x00E8

	UFUNCTION(BlueprintCallable, Category="A2")
	void RegisterGameObject(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics); // thunk 0x1452e43a0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void RegisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics); // thunk 0x1452e4470
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnregisterGameObject(UStaticMeshComponent* A2StaticMeshComponent); // thunk 0x1452e4530
	UFUNCTION(BlueprintCallable, Category="A2")
	static void UnregisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent); // thunk 0x1452e45c0
};
