// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "ALevelEditorGizmoParent.generated.h"

class UActorComponent;
class UMaterialInstance;
class UStaticMeshComponent;

// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ALevelEditorGizmoParent : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> XMat; // 0x0298
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> YMat; // 0x02A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> ZMat; // 0x02A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> HoveredMat; // 0x02B0

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void LevelEditorComponentSpawned(UActorComponent* ActorComponent);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMembersInLESelectable(UActorComponent* ActorComponent, const TArray<UStaticMeshComponent*>& X, const TArray<UStaticMeshComponent*>& Y, const TArray<UStaticMeshComponent*>& Z); // thunk 0x14532d0d0

	ALevelEditorGizmoParent();
};
