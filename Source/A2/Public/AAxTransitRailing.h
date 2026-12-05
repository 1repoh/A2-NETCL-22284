// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AAxTransitRailing.generated.h"

class AAxTransitHandle;
class UInstancedStaticMeshComponent;
class UMaterialInterface;
class UStaticMesh;

// shipping size 0x2D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxTransitRailing : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> HandleMesh; // 0x0298
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<UMaterialInterface>> HandleMeshMaterialOverrides; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 NumHandlesToCreate = 0; // 0x02B0
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnRep_TransitHandles, Category="A2")
	TArray<TObjectPtr<AAxTransitHandle>> TransitHandles; // 0x02B8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> ISMComponent; // 0x02C8

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_TransitHandles(); // thunk 0x1452e3e80

	AAxTransitRailing(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
};
