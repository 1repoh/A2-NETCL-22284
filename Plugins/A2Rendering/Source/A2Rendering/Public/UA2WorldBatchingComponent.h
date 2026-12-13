// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.h"
#include "Components/MeshComponent.h"
#include "UA2WorldBatchingComponent.generated.h"

class UMaterialInstanceDynamic;
class UMaterialInterface;

// shipping size 0x7F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2RENDERING_API UA2WorldBatchingComponent : public UMeshComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> MIDs; // 0x05C0
	UPROPERTY()
	TObjectPtr<UMaterialInterface> LODColorationMaterial; // 0x0670

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;                                                    // 0x1451da1c0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x1451e1590
	virtual void SendRenderDynamicData_Concurrent() override;                                                                 // 0x1451e0a80
	virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;                                       // 0x1451d4e20
	virtual void UpdateBounds() override;                                                                                     // 0x1451e20e0
	virtual UMaterialInterface* GetMaterial(int32 ElementIndex) const override;                                               // 0x1451dbb40
	virtual void GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials = false) const override; // 0x1451dc330
	virtual int32 GetNumMaterials() const override;                                                                           // 0x1451dbb50
	virtual FPrimitiveSceneProxy* CreateSceneProxy() override;                                                                // 0x1451d7c30
};
