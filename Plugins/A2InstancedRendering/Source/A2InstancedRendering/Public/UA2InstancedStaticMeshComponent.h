// @reconstructed (header) Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2InstancedRenderingTypes.h"
#include "Components/MeshComponent.h"
#include "UA2InstancedStaticMeshComponent.generated.h"

class UMaterialInstanceDynamic;
class UStaticMesh;
class UStaticMeshComponent;
class FA2InstancedStaticMeshRenderData;

// One instance slot of the static instance buffer (32-byte record, see GetInstance 0x1451ef5a0).
// Callers write the transposed 3x4 world matrix (12 floats) to *Transform.
struct A2INSTANCEDRENDERING_API FA2InstancedStaticMeshInstance
{
	float* Transform;          // +0x00
	FVector4f* CustomData;     // +0x08
	int32 Unknown10;           // +0x10 always 1 (written by the record setup 0x1451f04d0; no reader in A2InstancedRendering)
	int32 Unknown14;           // +0x14 always 1 (0x1451f04d0)
	int32 LODNumInstances;     // +0x18 instance count of this record's LOD (0x1451f04d0)
	int32 Unknown1C;           // +0x1C never written by 0x1451f04d0

	// 0x1451f1480
	void SetCustomData(int32 Index, const FVector4f& Value);
	// 0x1451f1550: writes CustomData[4]; the scene manager packs two UV vectors into it.
	void SetCustomData4(const FVector4f& Value);
};

// shipping size 0x590
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2INSTANCEDRENDERING_API UA2InstancedStaticMeshComponent : public UMeshComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UStaticMesh> MeshAsset; // 0x0550
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> MID; // 0x0558
	UPROPERTY()
	TArray<FA2InstancedMeshMaterialInfo> DynamicDataMaterialInfo; // 0x0560

	UA2InstancedStaticMeshComponent(); // ictor 0x1451e9630 (FObjectInitializer::Get())

	// 0x1451f00d0: takes the mesh and lighting channels of InComponent; with bInUseDynamicData, three material-data textures.
	void InitFromStaticMeshComponent(UStaticMeshComponent* InComponent, bool bInUseDynamicData);
	// 0x1451ec1d0
	void SetInstanceCounts(const TArray<int32>& InCountsPerLOD);
	// 0x1451ef5a0
	FA2InstancedStaticMeshInstance* GetInstance(int32 LODIndex, int32 InstanceIndex);
	// 0x1451ee1a0: pushes this frame's instance data and binds the current material-data texture.
	void FlushInstanceData();

	virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;                                       // 0x1451ec580 (shared)
	virtual void UpdateBounds() override;                                                                                     // 0x1451e20e0 (shared ICF)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x1451f1ea0 (shared)
	virtual bool RequiresGameThreadEndOfFrameRecreate() const override;                                                     // 0x140f9a580 (return false)
	virtual UMaterialInterface* GetMaterial(int32 ElementIndex) const override;                                               // 0x1451ef660
	virtual void GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials = false) const override; // 0x1451efcc0 (shared)
	virtual int32 GetNumMaterials() const override;                                                                           // 0x1451ef6e0 (shared)
	virtual FPrimitiveSceneProxy* CreateSceneProxy() override;                                                                // 0x1451ed2e0

protected:
	virtual void OnRegister() override;                                                // 0x142e059c0 (Super only)
	virtual void OnUnregister() override;                                              // 0x14382f870 (Super only)
	virtual void CreateRenderState_Concurrent(FRegisterComponentContext* Context) override; // 0x1451ecb90
	virtual void SendRenderTransform_Concurrent() override;                            // 0x1451f1450 (Super only)
	virtual void SendRenderDynamicData_Concurrent() override;                          // 0x1451f1440 (Super only)
	virtual void DestroyRenderState_Concurrent() override;                             // 0x1451edf70

public:
	// Non-reflected members (shipping offsets asserted in the .cpp).
	int32 CurrentMaterialInfoIndex = 0;                  // +0x570
	bool bUseDynamicData = false;                        // +0x574
	FA2InstancedStaticMeshRenderData* RenderData = nullptr; // +0x578
	int32 TotalInstanceCount = 0;                        // +0x580
	float LightingScale = 0.f;                           // +0x584 copied into the count block (+0x28) by UpdateDynamicData 0x1451f2080 -> VF GLightingScale
};
