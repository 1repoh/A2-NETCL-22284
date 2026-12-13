// @reconstructed (header) Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2InstancedRenderingTypes.h"
#include "Components/MeshComponent.h"
#include "UA2InstancedSkinningMeshComponent.generated.h"

class UMaterialInstanceDynamic;
class USkeletalMesh;
class FA2InstancedSkinningMeshRenderData;

// One instance slot of the skinning instance buffer (56-byte record, see GetInstance 0x1451ef570).
// Callers (UA2CharacterSceneManagerComponent::TickComponent 0x1453fa2b0) write the transposed 3x4 world matrix (12 floats)
// to *Transform and the animation-instance slot to AnimationData.
struct A2INSTANCEDRENDERING_API FA2InstancedSkinningMeshInstance
{
	float* Transform;          // +0x00
	float* BoneMatrices;       // +0x08 this instance's slice of the pending block's bone palette (NumBones 3x4 matrices; record setup 0x1451f02e0)
	uint64 AnimationData;      // +0x10 caller-set pointer to NumBones 64-byte bone matrices (FA2AnimBlock64), read by the bone worker 0x1451ea820
	float* MaterialData;       // +0x18 80-byte block: 4 x float4, then 2 x float2
	int32 Unknown20;           // +0x20 always 1 (0x1451f02e0)
	int32 NumBones;            // +0x24 (0x1451f02e0)
	int32 NumBones28;          // +0x28 NumBones again (0x1451f02e0)
	int32 Unknown2C;           // +0x2C always 1 (0x1451f02e0)
	int32 LODNumInstances;     // +0x30 instance count of this record's LOD (0x1451f02e0)
	int32 Unknown34;           // +0x34 never written by 0x1451f02e0

	void SetMaterialVector0(const FVector4f& Value);   // 0x1451f1460 (+0x00)
	void SetMaterialVector1(const FVector4f& Value);   // 0x1451f14d0 (+0x10)
	void SetMaterialVector2(const FVector4f& Value);   // 0x1451f14f0 (+0x20)
	void SetMaterialVector3(const FVector4f& Value);   // 0x1451f1510 (+0x30)
	void SetMaterialVector2D0(const FVector2f& Value); // 0x1451f14b0 (+0x40)
	void SetMaterialVector2D1(const FVector2f& Value); // 0x1451f1530 (+0x48)
};

// shipping size 0x5C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2INSTANCEDRENDERING_API UA2InstancedSkinningMeshComponent : public UMeshComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USkeletalMesh> MeshAsset; // 0x0550
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> MID; // 0x0558
	UPROPERTY()
	FA2InstancedMeshMaterialInfo DynamicDataMaterialInfo[3]; // 0x0560

	UA2InstancedSkinningMeshComponent(); // ictor 0x1451e9500 (FObjectInitializer::Get())

	// 0x1451eff70: sets the mesh, default lighting channels, three material-data textures and the MID.
	void SetMesh(USkeletalMesh* InMesh);
	// 0x1451ec180
	void SetInstanceCounts(const TArray<int32>& InCountsPerLOD);
	// 0x1451ef570
	FA2InstancedSkinningMeshInstance* GetInstance(int32 LODIndex, int32 InstanceIndex);
	// 0x1451edfb0: pushes this frame's instance data and binds the current material-data texture.
	void FlushInstanceData();

	virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;                                       // 0x1451ec580 (shared)
	virtual void UpdateBounds() override;                                                                                     // 0x1451e20e0 (shared ICF)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x1451f1ea0 (shared)
	virtual bool RequiresGameThreadEndOfFrameRecreate() const override;                                                     // 0x140f9a580 (return false)
	virtual UMaterialInterface* GetMaterial(int32 ElementIndex) const override;                                               // 0x1451ef5d0
	virtual void GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials = false) const override; // 0x1451efcc0 (shared)
	virtual int32 GetNumMaterials() const override;                                                                           // 0x1451ef6e0 (shared)
	virtual FPrimitiveSceneProxy* CreateSceneProxy() override;                                                                // 0x1451ed1d0

protected:
	virtual void OnRegister() override;                                                // 0x142e059c0 (Super only)
	virtual void OnUnregister() override;                                              // 0x14382f870 (Super only)
	virtual void CreateRenderState_Concurrent(FRegisterComponentContext* Context) override; // 0x1451eca60
	virtual void SendRenderTransform_Concurrent() override;                            // 0x1451f1450 (Super only)
	virtual void SendRenderDynamicData_Concurrent() override;                          // 0x1451f1440 (Super only)
	virtual void DestroyRenderState_Concurrent() override;                             // 0x1451edf30

public:
	// Non-reflected members (shipping offsets asserted in the .cpp).
	int32 CurrentMaterialInfoIndex = 0;                     // +0x5A8
	FA2InstancedSkinningMeshRenderData* RenderData = nullptr; // +0x5B0
	int32 TotalInstanceCount = 0;                           // +0x5B8
};
