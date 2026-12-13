// @reconstructed
// NOTE: Done (mc helper #7, offline capstone reads; IDA was down): ctor (ictor 0x1451e9500), all 14 own vtable overrides (the 4 engine thunks
// NOTE:   OnRegister/OnUnregister/SendRenderTransform/SendRenderDynamicData are Super-only; CalcBounds/UpdateBounds/Tick/GetUsedMaterials/
// NOTE:   GetNumMaterials are ICF-shared with UA2InstancedStaticMeshComponent), the non-virtual API called by UA2CharacterSceneManagerComponent
// NOTE:   (SetMesh 0x1451eff70, SetInstanceCounts 0x1451ec180, GetInstance 0x1451ef570, FlushInstanceData 0x1451edfb0, the
// NOTE:   FA2InstancedSkinningMeshInstance setters 0x1451f1460..0x1451f1530), the scene proxy (ctor inlined in 0x1451ed1d0, GetTypeHash,
// NOTE:   GetViewRelevance, GetMemoryFootprint) and the render data's LOD loop (ctor 0x1451e9890, first part) / ReleaseResources 0x1451f1320.
// NOTE:   Layout asserted (0x5C0). FA2InstancedMeshMaterialInfo::Init/UpdateTexture live in UA2InstancedStaticMeshComponent.cpp.
// NOTE: Render side (cluster F; Maya decoded the VFs, InitResources, GetDynamicMeshElements and the bone worker; Theo the count
// NOTE:   block, free list, record setup, upload and update path from IDA 0x1451ebd20 / 0x1451f02e0 / 0x1451f1ed0 / 0x1451f31f0 /
// NOTE:   0x1451f2e00 / 0x1451f2230 / 0x1451ee7c0 and the ctor tail of 0x1451e9890): done 1:1. Shipping quirks kept: only section 0
// NOTE:   of each LOD gets the per-frame buffers; ref-bases and bone-map buffers are uploaded only when (re)created.
// NOTE: Findings: the material-data buffer index advances as (Index + 1) & 0x11, i.e. it alternates 0/1 although 3 textures exist.
#include "UA2InstancedSkinningMeshComponent.h"
#include "A2InstancedRenderPools.h"
#include "A2InstancedVertexFactories.h"
#include "Async/ParallelFor.h"
#include "MaterialDomain.h"
#include "Materials/Material.h"
#include "RenderingThread.h"
#include "SceneManagement.h"
#include "UA2CharacterLightingSettings.h"
#include "Animation/Skeleton.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/SkinnedAssetCommon.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialRelevance.h"
#include "Misc/App.h"
#include "PrimitiveSceneProxy.h"
#include "PrimitiveViewRelevance.h"
#include "RenderDeferredCleanup.h"
#include "RenderResource.h"
#include "Rendering/SkeletalMeshLODRenderData.h"
#include "Rendering/SkeletalMeshRenderData.h"
#include "SceneInterface.h"

// ---------------------------------------------------------------------------------------------------------------------
// Instance records
// ---------------------------------------------------------------------------------------------------------------------

// 0x1451f1460
void FA2InstancedSkinningMeshInstance::SetMaterialVector0(const FVector4f& Value)
{
	MaterialData[0] = Value.X;
	MaterialData[1] = Value.Y;
	MaterialData[2] = Value.Z;
	MaterialData[3] = Value.W;
}

// 0x1451f14d0
void FA2InstancedSkinningMeshInstance::SetMaterialVector1(const FVector4f& Value)
{
	MaterialData[4] = Value.X;
	MaterialData[5] = Value.Y;
	MaterialData[6] = Value.Z;
	MaterialData[7] = Value.W;
}

// 0x1451f14f0
void FA2InstancedSkinningMeshInstance::SetMaterialVector2(const FVector4f& Value)
{
	MaterialData[8] = Value.X;
	MaterialData[9] = Value.Y;
	MaterialData[10] = Value.Z;
	MaterialData[11] = Value.W;
}

// 0x1451f1510
void FA2InstancedSkinningMeshInstance::SetMaterialVector3(const FVector4f& Value)
{
	MaterialData[12] = Value.X;
	MaterialData[13] = Value.Y;
	MaterialData[14] = Value.Z;
	MaterialData[15] = Value.W;
}

// 0x1451f14b0
void FA2InstancedSkinningMeshInstance::SetMaterialVector2D0(const FVector2f& Value)
{
	MaterialData[16] = Value.X;
	MaterialData[17] = Value.Y;
}

// 0x1451f1530
void FA2InstancedSkinningMeshInstance::SetMaterialVector2D1(const FVector2f& Value)
{
	MaterialData[18] = Value.X;
	MaterialData[19] = Value.Y;
}

// ---------------------------------------------------------------------------------------------------------------------
// Count block (0x58 bytes) and its free list (pop inlined in 0x1451ebd20, push 0x1451ee7c0)
// ---------------------------------------------------------------------------------------------------------------------

// Per-LOD entry (16 bytes).
struct FA2SkinningLODCount
{
	int32 NumInstances;        // +0x00
	int32 InstanceBaseOffset;  // +0x04 running sum of the previous LODs' counts
	int32 BoneMapNum;          // +0x08 RenderSections[0].BoneMap.Num() of this LOD
	int32 BoneMapBaseOffset;   // +0x0C start of this LOD's bone map in BoneMap
};

struct FA2SkinningCountBlock
{
	TArray<FA2SkinningLODCount> Counts;  // +0x00
	TArray<FMatrix3x4> RefBasesInv;      // +0x10 NumBones entries (copied from the render data by 0x1451f31f0) -> RefBasesInvMatrixBuffer
	TArray<FMatrix3x4> InstanceMatrices; // +0x20 one per instance -> InstanceMatricesBuffer
	TArray<FMatrix3x4> BoneMatrices;     // +0x30 NumBones per instance (bone worker 0x1451ea820) -> BoneMatricesBuffer
	TArray<uint16> BoneMap;              // +0x40 RenderSections[0].BoneMap of every LOD, appended -> BoneMapBuffer
	uint8* CustomData;                   // +0x50 = the pending FA2InstancedTextureUpload's data (80 bytes per instance), or null
};

static TA2CountBlockPool<FA2SkinningCountBlock> GA2SkinningCountBlockPool;

// dword_1495C1AC0 = 8: instances per ParallelFor batch of the bone worker.
static int32 GA2BoneBatchSize = 8;

// ---------------------------------------------------------------------------------------------------------------------
// Render data (0xD8 bytes, vtable 0x1483f0200: [0] dtor 0x1451eaff0, [1] ReleaseResources 0x1451f1320)
// ---------------------------------------------------------------------------------------------------------------------

// One entry per mesh LOD (0x30 bytes).
struct FA2InstancedSkinningMeshLOD
{
	TArray<FRenderResource*> Resources;          // +0x00 one skinning vertex factory per render section; released by ReleaseResources
	FSkeletalMeshRenderData* MeshRenderData;      // +0x10
	int32 LODIndex;                               // +0x18
	ERHIFeatureLevel::Type FeatureLevel;          // +0x1C
	void* Unknown20;                              // +0x20 zeroed by the ctor, no other use in the decoded render data code
	void* Unknown28;                              // +0x28 zeroed by the ctor, no other use in the decoded render data code

	FA2InstancedSkinningMeshLOD(FSkeletalMeshRenderData* InMeshRenderData, int32 InLODIndex, ERHIFeatureLevel::Type InFeatureLevel)
		: MeshRenderData(InMeshRenderData)
		, LODIndex(InLODIndex)
		, FeatureLevel(InFeatureLevel)
		, Unknown20(nullptr)
		, Unknown28(nullptr)
	{
	}

	// 0x1451f07d0 (render command lambda 0x1451ea580, "InitA2InstancedSkinningVertexFactory"; Maya + IDA)
	// One vertex factory (0x198 bytes, ctor 0x1451e9810) per render section. The last LOD (when there is more than one) uses the
	// Zero variant (vtable 0x1483F1D58, no bones), every other LOD the Default variant (0x1483F1C98). Bone streams come from the skin
	// weight data buffer, interleaved [indices][weights]; only 4 influences are fetched and 16-bit types are read as UByte4 (shipping).
	void InitResources(int32 InLODIndex, FSkeletalMeshLODRenderData& LODRenderData, bool bIsLastLOD, ERHIFeatureLevel::Type InFeatureLevel)
	{
		for (FRenderResource* Resource : Resources)
		{
			delete Resource;
		}
		Resources.Reset(LODRenderData.RenderSections.Num());
		const int32 NumVertices = LODRenderData.GetNumVertices();
		for (int32 SectionIndex = 0; SectionIndex < LODRenderData.RenderSections.Num(); ++SectionIndex)
		{
			FA2InstancedSkinningVertexFactoryBase* VertexFactory = bIsLastLOD
				? static_cast<FA2InstancedSkinningVertexFactoryBase*>(new TA2InstancedSkinningVertexFactoryZero(FeatureLevel, NumVertices))
				: static_cast<FA2InstancedSkinningVertexFactoryBase*>(new TA2InstancedSkinningVertexFactoryDefault(FeatureLevel, NumVertices));
			Resources.Add(VertexFactory);
			FStaticMeshVertexBuffers* VertexBuffers = &LODRenderData.StaticVertexBuffers;
			FSkinWeightVertexBuffer* SkinWeights = &LODRenderData.SkinWeightVertexBuffer;
			ENQUEUE_RENDER_COMMAND(InitA2InstancedSkinningVertexFactory)(
				[VertexFactory, VertexBuffers, SkinWeights](FRHICommandListImmediate& RHICmdList)
				{
					FA2InstancedSkinningDataType Data;
					VertexBuffers->PositionVertexBuffer.BindPositionVertexBuffer(VertexFactory, Data);
					VertexBuffers->StaticMeshVertexBuffer.BindTangentVertexBuffer(VertexFactory, Data);
					VertexBuffers->StaticMeshVertexBuffer.BindPackedTexCoordVertexBuffer(VertexFactory, Data, 4);
					const uint32 NumInfluences = SkinWeights->GetMaxBoneInfluences();
					const uint32 IndexBytes = SkinWeights->Use16BitBoneIndex() ? 2 : 1;
					const uint32 WeightBytes = SkinWeights->Use16BitBoneWeight() ? 2 : 1;
					const uint32 Stride = NumInfluences * (IndexBytes + WeightBytes);
					const FVertexBuffer* WeightData = SkinWeights->GetDataVertexBuffer();
					Data.BoneIndices = FVertexStreamComponent(WeightData, 0, Stride, VET_UByte4);
					Data.BoneWeights = FVertexStreamComponent(WeightData, NumInfluences * IndexBytes, Stride, VET_UByte4N);
					Data.NumBoneInfluences = NumInfluences;
					Data.ColorComponentsSRV = nullptr;
					Data.ColorIndexMask = 0;
					VertexFactory->SetData(RHICmdList, Data);
					VertexFactory->InitResource(RHICmdList);
				});
			BeginInitResource(VertexFactory);                    // 0x142d53350(VF, 0)
		}
	}
};

class FA2InstancedSkinningMeshRenderData : public FDeferredCleanupInterface
{
public:
	// 0x1451e9890
	FA2InstancedSkinningMeshRenderData(UA2InstancedSkinningMeshComponent* InComponent, FSkeletalMeshRenderData* InMeshRenderData, ERHIFeatureLevel::Type InFeatureLevel)
		: FeatureLevel(InFeatureLevel)
		, Component(InComponent)
		, MeshRenderData(InMeshRenderData)
	{
		LODs.Reserve(MeshRenderData->LODRenderData.Num());
		for (int32 LODIndex = 0; LODIndex < MeshRenderData->LODRenderData.Num(); ++LODIndex)
		{
			new(LODs) FA2InstancedSkinningMeshLOD(MeshRenderData, LODIndex, InFeatureLevel);
			if (MeshRenderData->LODRenderData.IsValidIndex(LODIndex) && MeshRenderData->LODRenderData[LODIndex].GetNumVertices() > 0) // +0x104
			{
				const bool bIsLastLOD = MeshRenderData->LODRenderData.Num() > 1 && LODIndex == MeshRenderData->LODRenderData.Num() - 1;
				LODs[LODIndex].InitResources(LODIndex, MeshRenderData->LODRenderData[LODIndex], bIsLastLOD, InFeatureLevel);
			}
		}
		SkeletalMesh = Component->MeshAsset;
		// The skeleton's reference skeleton (vslot 129 GetSkeleton, FinalRefBoneInfo at skeleton +0x68) gives the parent indices; the
		// mesh's GetRefBasesInvMatrix (vslot 112) is stored transposed as 3x4 rows (M[0][r], M[1][r], M[2][r], M[3][r]).
		const FReferenceSkeleton& RefSkeleton = static_cast<const USkeletalMesh*>(SkeletalMesh)->GetSkeleton()->GetReferenceSkeleton();
		const TArray<FMatrix44f>& RefBasesInvMatrix = SkeletalMesh->GetRefBasesInvMatrix();
		const int32 NumBones = RefSkeleton.GetRefBoneInfo().Num();
		ParentIndices.SetNumZeroed(NumBones);
		RefBasesInv.SetNumUninitialized(NumBones);
		for (int32 BoneIndex = 0; BoneIndex < NumBones; ++BoneIndex)
		{
			ParentIndices[BoneIndex] = RefSkeleton.GetRefBoneInfo()[BoneIndex].ParentIndex;
			A2TransposeTo3x4(RefBasesInv[BoneIndex], RefBasesInvMatrix[BoneIndex]);
		}
		bUnknown58 = true;
		PendingUpload = nullptr;
	}

	// 0x1451f1320
	virtual void ReleaseResources()
	{
		for (int32 LODIndex = 0; LODIndex < LODs.Num(); ++LODIndex)
		{
			for (int32 ResourceIndex = 0; ResourceIndex < LODs[LODIndex].Resources.Num(); ++ResourceIndex)
			{
				BeginReleaseResource(LODs[LODIndex].Resources[ResourceIndex]);
			}
		}
	}

	// 0x1451ebd20 (tail call from UA2InstancedSkinningMeshComponent::SetInstanceCounts)
	void SetInstanceCounts(const TArray<int32>& InCountsPerLOD)
	{
		FA2SkinningCountBlock* Block = GA2SkinningCountBlockPool.Pop();
		const int32 NumBones = ParentIndices.Num();
		PendingInstanceCounts = Block;
		Block->BoneMap.Reset();
		Block->Counts.SetNumUninitialized(InCountsPerLOD.Num());
		int32 TotalInstances = 0;
		for (int32 LODIndex = 0; LODIndex < InCountsPerLOD.Num(); ++LODIndex)
		{
			const TArray<FBoneIndexType>& SectionBoneMap = MeshRenderData->LODRenderData[LODIndex].RenderSections[0].BoneMap;
			Block->Counts[LODIndex].NumInstances = InCountsPerLOD[LODIndex];
			Block->Counts[LODIndex].InstanceBaseOffset = TotalInstances;
			Block->Counts[LODIndex].BoneMapBaseOffset = Block->BoneMap.Num();
			Block->BoneMap.Append(SectionBoneMap);
			TotalInstances += InCountsPerLOD[LODIndex];
			Block->Counts[LODIndex].BoneMapNum = SectionBoneMap.Num();
		}
		Block->RefBasesInv.SetNumUninitialized(NumBones, EAllowShrinking::No);
		Block->InstanceMatrices.SetNumUninitialized(TotalInstances, EAllowShrinking::No);
		Block->BoneMatrices.SetNumUninitialized(NumBones * TotalInstances, EAllowShrinking::No);
		Block->CustomData = nullptr;
		PendingUpload = nullptr;
		if (TotalInstances > 0)
		{
			// Unlike the static render data there is no bUseDynamicData test and no null test of the material info here (shipping).
			FA2InstancedMeshMaterialInfo* Info = &Component->DynamicDataMaterialInfo[Component->CurrentMaterialInfoIndex];
			FA2InstancedTextureUpload* Upload = new FA2InstancedTextureUpload();
			PendingUpload = Upload;
			Upload->Region = FUpdateTextureRegion2D(0, 0, 0, 0, Info->Width, Block->InstanceMatrices.Num());
			Upload->Data.SetNumZeroed(80 * Block->InstanceMatrices.Num());  // 5 float4 per instance
			Block->CustomData = Upload->Data.GetData();
		}
		InitInstanceRecords();
	}

	// 0x1451f02e0: one 56-byte record per instance, pointing into the pending block's instance matrices (48 bytes per instance),
	// bone palette (48 * NumBones bytes per instance) and custom data (80 bytes per instance; advanced even when null, as in shipping).
	void InitInstanceRecords()
	{
		LODInstances.SetNum(PendingInstanceCounts->Counts.Num());
		uint8* TransformCursor = reinterpret_cast<uint8*>(PendingInstanceCounts->InstanceMatrices.GetData());
		uint8* BoneCursor = reinterpret_cast<uint8*>(PendingInstanceCounts->BoneMatrices.GetData());
		uint8* CustomDataCursor = PendingInstanceCounts->CustomData;
		const int32 NumBones = ParentIndices.Num();
		for (int32 LODIndex = 0; LODIndex < PendingInstanceCounts->Counts.Num(); ++LODIndex)
		{
			const int32 NumInstances = PendingInstanceCounts->Counts[LODIndex].NumInstances;
			TArray<FA2InstancedSkinningMeshInstance>& Instances = LODInstances[LODIndex];
			Instances.SetNumUninitialized(NumInstances, EAllowShrinking::No);
			for (int32 InstanceIndex = 0; InstanceIndex < Instances.Num(); ++InstanceIndex)
			{
				FA2InstancedSkinningMeshInstance& Instance = Instances[InstanceIndex];
				Instance.Transform = reinterpret_cast<float*>(TransformCursor);
				TransformCursor += 48;
				Instance.BoneMatrices = reinterpret_cast<float*>(BoneCursor);
				BoneCursor += 48 * NumBones;
				Instance.MaterialData = reinterpret_cast<float*>(CustomDataCursor);
				CustomDataCursor += 80;
				Instance.AnimationData = 0;
				Instance.Unknown20 = 1;
				Instance.NumBones = NumBones;
				Instance.NumBones28 = NumBones;
				Instance.Unknown2C = 1;
				Instance.LODNumInstances = NumInstances;
			}
		}
	}

	// 0x1451ea820 (ParallelFor body via 0x1451ec6f0): for every instance of the batch, Dest[0] = Transpose3x4(Src[0]) and
	// Dest[Remap[b]] = Transpose3x4(Src[b]) for b >= 1, where Src = the instance's caller-set bone matrices (AnimationData) and
	// Dest = its slice of the pending block's bone palette. No hierarchy composition on the CPU.
	static void BuildBoneMatricesBatch(const FA2InstancedSkinningMeshRenderData* RenderData, int32 LODIndex, int32 NumBones, int32 NumInstances, const TArray<int32>& Remap, int32 BatchIndex)
	{
		const int32 BatchSize = GA2BoneBatchSize;
		for (int32 InstanceIndex = BatchIndex * BatchSize; InstanceIndex < NumInstances && InstanceIndex < BatchSize * (BatchIndex + 1); ++InstanceIndex)
		{
			const FA2InstancedSkinningMeshInstance& Instance = RenderData->LODInstances[LODIndex][InstanceIndex];
			FMatrix3x4* Dest = reinterpret_cast<FMatrix3x4*>(Instance.BoneMatrices);
			const FMatrix44f* Src = reinterpret_cast<const FMatrix44f*>(Instance.AnimationData);
			A2TransposeTo3x4(Dest[0], Src[0]);
			for (int32 BoneIndex = 1; BoneIndex < NumBones; ++BoneIndex)
			{
				A2TransposeTo3x4(Dest[Remap[BoneIndex]], Src[BoneIndex]);
			}
		}
	}

	// 0x1451f31f0
	void BuildBoneMatrices()
	{
		FMemory::Memcpy(PendingInstanceCounts->RefBasesInv.GetData(), RefBasesInv.GetData(), 48 * RefBasesInv.Num());
		const int32 NumBones = RefBasesInv.Num();
		for (int32 LODIndex = 0; LODIndex < PendingInstanceCounts->Counts.Num(); ++LODIndex)
		{
			const int32 NumLODs = MeshRenderData->LODRenderData.Num();
			if (NumLODs > 1 && LODIndex == NumLODs - 1)
			{
				continue;  // the last LOD uses the Zero vertex factory (no bones)
			}
			const int32 NumInstances = LODInstances[LODIndex].Num();
			TArray<FMatrix44f> UnusedBoneScratch;            // shipping allocates NumBones entries here and frees them unused
			UnusedBoneScratch.Reserve(NumBones);
			USkeleton* Skeleton = SkeletalMesh->GetSkeleton();
PRAGMA_DISABLE_DEPRECATION_WARNINGS
			Skeleton->GetMeshLinkupIndex(SkeletalMesh);      // 0x1436290e0, result unused
PRAGMA_ENABLE_DEPRECATION_WARNINGS
			const TArray<int32> Remap = Skeleton->FindOrAddMeshLinkupData(SkeletalMesh).SkeletonToMeshTable; // 0x143626480, copied
			const int32 NumBatches = (NumInstances + GA2BoneBatchSize - 1) / GA2BoneBatchSize;
			// Shipping passes an uninitialized stack byte as the EParallelForFlags argument (0x1451f31f0 +0x..); None here.
			ParallelFor(TEXT("ParallelFor Task"), NumBatches, 1,
				[this, LODIndex, NumBones, NumInstances, &Remap](int32 BatchIndex)
				{
					BuildBoneMatricesBatch(this, LODIndex, NumBones, NumInstances, Remap, BatchIndex);
				});
		}
	}

	// 0x1451f1ed0
	void UpdateDynamicData()
	{
		FA2SkinningCountBlock* Block = PendingInstanceCounts;
		BuildBoneMatrices();
		FA2InstancedMeshMaterialInfo* Info = &Component->DynamicDataMaterialInfo[Component->CurrentMaterialInfoIndex];
		if (Info && PendingInstanceCounts->CustomData)
		{
			Info->UpdateTexture(PendingUpload);
		}
		ENQUEUE_RENDER_COMMAND(FA2InstancedSkinningMeshObjectUpdateDynamicDataCommand)(
			[this, Block](FRHICommandListImmediate& RHICmdList)
			{
				UpdateDynamicData_RenderThread(RHICmdList, Block);
			});
		PendingInstanceCounts = nullptr;
	}

	// 0x1451f2e00
	void UpdateDynamicData_RenderThread(FRHICommandListBase& RHICmdList, FA2SkinningCountBlock* NewCounts)
	{
		check(IsInRenderingThread());
		if (RenderInstanceCounts)
		{
			// 0x1451ee7c0
			RenderInstanceCounts->Counts.Reset();
			RenderInstanceCounts->RefBasesInv.Reset();
			GA2SkinningCountBlockPool.Push(RenderInstanceCounts);
		}
		RenderInstanceCounts = NewCounts;
		UploadBuffers(RHICmdList);
		const float LightingScale = GetDefault<UA2CharacterLightingSettings>()->CharacterLightingScale;
		for (int32 LODIndex = 0; LODIndex < RenderInstanceCounts->Counts.Num(); ++LODIndex)
		{
			// Only section 0's vertex factory gets the per-frame data (shipping; GetDynamicMeshElements draws every section).
			FA2InstancedSkinningVertexFactoryBase* VertexFactory = static_cast<FA2InstancedSkinningVertexFactoryBase*>(LODs[LODIndex].Resources[0]);
			const TArray<FBoneIndexType> UnusedBoneMap = MeshRenderData->LODRenderData[LODIndex].RenderSections[0].BoneMap; // copied and freed unused
			VertexFactory->InstanceMatrices = InstanceMatricesBuffer;
			VertexFactory->BoneMatrices = BoneMatricesBuffer;
			VertexFactory->BoneMap = BoneMapBuffer;
			VertexFactory->RefBasesInvMatrix = RefBasesInvMatrixBuffer;
			VertexFactory->InstanceBaseOffset = RenderInstanceCounts->Counts[LODIndex].InstanceBaseOffset;
			VertexFactory->NumBones = RenderInstanceCounts->RefBasesInv.Num();
			VertexFactory->BoneMapBaseOffset = RenderInstanceCounts->Counts[LODIndex].BoneMapBaseOffset;
			VertexFactory->LightingScale = LightingScale;
		}
	}

	// 0x1451f2230: nothing when there are no instances; instance and bone matrices are rewritten every time, the ref-bases and
	// bone-map buffers only when they are (re)created.
	void UploadBuffers(FRHICommandListBase& RHICmdList)
	{
		const int32 NumInstanceMatrices = RenderInstanceCounts->InstanceMatrices.Num();
		if (NumInstanceMatrices == 0)
		{
			return;
		}
		A2UploadPooledBuffer(GA2SkinningMatrixBufferPool, RHICmdList, InstanceMatricesBuffer, RenderInstanceCounts->InstanceMatrices.GetData(), 48 * NumInstanceMatrices);
		A2UploadPooledBuffer(GA2SkinningMatrixBufferPool, RHICmdList, BoneMatricesBuffer, RenderInstanceCounts->BoneMatrices.GetData(), 48 * RenderInstanceCounts->BoneMatrices.Num());
		A2UploadPooledBuffer(GA2SkinningMatrixBufferPool, RHICmdList, RefBasesInvMatrixBuffer, RenderInstanceCounts->RefBasesInv.GetData(), 48 * RenderInstanceCounts->RefBasesInv.Num(), false);
		A2UploadPooledBuffer(GA2BoneMapPool, RHICmdList, BoneMapBuffer, RenderInstanceCounts->BoneMap.GetData(), 2 * RenderInstanceCounts->BoneMap.Num(), false);
	}

	ERHIFeatureLevel::Type FeatureLevel;                            // +0x08
	UA2InstancedSkinningMeshComponent* Component;                   // +0x10
	USkeletalMesh* SkeletalMesh;                                    // +0x18 (set after the LOD loop)
	FSkeletalMeshRenderData* MeshRenderData;                        // +0x20
	TArray<FA2InstancedSkinningMeshLOD> LODs;                       // +0x28
	TArray<int32> ParentIndices;                                    // +0x38 (Num at +0x40 = NumBones for SetInstanceCounts)
	TArray<FMatrix3x4> RefBasesInv;                                 // +0x48 (Num at +0x50 = NumBones for 0x1451f31f0)
	bool bUnknown58 = false;                                        // +0x58 set to true at the end of the ctor; no reader in the decoded code
	FA2SkinningCountBlock* PendingInstanceCounts = nullptr;         // +0x60 game-thread count block
	FA2SkinningCountBlock* RenderInstanceCounts = nullptr;          // +0x68 render-thread count block (read by GetDynamicMeshElements)
	TArray<TArray<FA2InstancedSkinningMeshInstance>> LODInstances;  // +0x70
	FA2InstancedTextureUpload* PendingUpload = nullptr;             // +0x80 handed to FA2InstancedMeshMaterialInfo::UpdateTexture
	FVertexBufferAndSRV InstanceMatricesBuffer;                     // +0x88 skinning matrix pool
	FVertexBufferAndSRV BoneMatricesBuffer;                         // +0x98 skinning matrix pool
	FVertexBufferAndSRV BoneMapBuffer;                              // +0xA8 bone-map pool
	FVertexBufferAndSRV RefBasesInvMatrixBuffer;                    // +0xB8 skinning matrix pool
	TArray<uint8> UnknownC8;                                        // +0xC8 only freed (dtor helper 0x1451ea170); element type unknown, no writer in the decoded code
};

// ---------------------------------------------------------------------------------------------------------------------
// Scene proxy (0x260 bytes, vtable 0x1483f1a00)
// ---------------------------------------------------------------------------------------------------------------------

class FA2InstancedSkinningMeshSceneProxy final : public FPrimitiveSceneProxy
{
public:
	// Inlined into UA2InstancedSkinningMeshComponent::CreateSceneProxy 0x1451ed1d0.
	FA2InstancedSkinningMeshSceneProxy(UA2InstancedSkinningMeshComponent* InComponent, USkeletalMesh* InSkeletalMesh, FA2InstancedSkinningMeshRenderData* InRenderData)
		: FPrimitiveSceneProxy(InComponent)
		, Component(InComponent)
		, MaterialRelevance(InComponent->GetMaterialRelevance(GetScene().GetFeatureLevel()))
		, FeatureLevel(GetScene().GetFeatureLevel())
		, SkeletalMesh(InSkeletalMesh)
		, RenderData(InRenderData)
		, MeshRenderData(InSkeletalMesh->GetResourceForRendering())
	{
	}

	// 0x1451efca0
	virtual SIZE_T GetTypeHash() const override
	{
		static size_t UniquePointer;
		return reinterpret_cast<size_t>(&UniquePointer);
	}

	// 0x1451ee9c0 (disassembly-diffed against the static proxy 0x1451eee30 by Maya). Shipping also calls SkeletalMesh vfuncs +0x338
	// and, for LOD > 0, +0x3D0 per section and discards both results; the material is always Component->MID or the default material.
	virtual void GetDynamicMeshElements(const TArray<const FSceneView*>& Views, const FSceneViewFamily& ViewFamily, uint32 VisibilityMap, FMeshElementCollector& Collector) const override
	{
		if (!RenderData || !RenderData->RenderInstanceCounts)
		{
			return;
		}
		const TArray<FA2SkinningLODCount>& Counts = RenderData->RenderInstanceCounts->Counts;
		for (int32 ViewIndex = 0; ViewIndex < Views.Num(); ++ViewIndex)
		{
			if (!(VisibilityMap & (1u << ViewIndex)))
			{
				continue;
			}
			for (int32 LODIndex = 0; LODIndex < Counts.Num(); ++LODIndex)
			{
				const int32 NumInstances = Counts[LODIndex].NumInstances;
				if (NumInstances <= 0)
				{
					continue;
				}
				const FSkeletalMeshLODRenderData& LOD = MeshRenderData->LODRenderData[LODIndex];
				for (int32 SectionIndex = 0; SectionIndex < LOD.RenderSections.Num(); ++SectionIndex)
				{
					const FVertexFactory* VertexFactory = static_cast<const FVertexFactory*>(RenderData->LODs[LODIndex].Resources[SectionIndex]);
					if (!VertexFactory)
					{
						continue;
					}
					const FSkelMeshRenderSection& Section = LOD.RenderSections[SectionIndex];
					FMeshBatch& Mesh = Collector.AllocateMesh();
					Mesh.VertexFactory = VertexFactory;
					UMaterialInterface* Material = Component->MID ? static_cast<UMaterialInterface*>(Component->MID) : UMaterial::GetDefaultMaterial(MD_Surface);
					if (Material)
					{
						Mesh.MaterialRenderProxy = Material->GetRenderProxy();
					}
					FMeshBatchElement& Element = Mesh.Elements[0];
					Element.FirstIndex = Section.BaseIndex;
					Element.IndexBuffer = LOD.MultiSizeIndexContainer.GetIndexBuffer();
					Element.MinVertexIndex = Section.BaseVertexIndex;
					Element.MaxVertexIndex = Section.BaseVertexIndex + LOD.GetNumVertices() - 1;
					Element.PrimitiveUniformBuffer = GetUniformBuffer();
					Element.NumPrimitives = Section.NumTriangles;
					Element.NumInstances = NumInstances;
					Mesh.Type = PT_TriangleList;
					Mesh.bSelectable = false;
					Mesh.ReverseCulling = IsLocalToWorldDeterminantNegative();
					Mesh.CastShadow = false;
					Mesh.bCanApplyViewModeOverrides = true;
					if (Mesh.MaterialRenderProxy)
					{
						Collector.AddMesh(ViewIndex, Mesh);
					}
				}
			}
		}
	}

	// 0x1451efd10 (shared with the static proxy)
	virtual FPrimitiveViewRelevance GetViewRelevance(const FSceneView* View) const override
	{
		FPrimitiveViewRelevance Result;
		Result.bDrawRelevance = IsShown(View);
		Result.bShadowRelevance = false;
		Result.bDynamicRelevance = true;
		Result.bRenderInMainPass = true;
		Result.bRenderCustomDepth = false;
		Result.bRenderInDepthPass = false;
		Result.bUsesLightingChannels = GetLightingChannelMask() != GetDefaultLightingChannelMask();
		Result.bVelocityRelevance = false;
		Result.bTranslucentSelfShadow = false;
		MaterialRelevance.SetPrimitiveViewRelevance(Result);
		return Result;
	}

	// 0x1451ef6b0 (shared with the static proxy)
	virtual uint32 GetMemoryFootprint() const override
	{
		return (uint32)(sizeof(*this) + GetAllocatedSize());
	}

	UA2InstancedSkinningMeshComponent* Component;       // +0x228
	FMaterialRelevance MaterialRelevance;               // +0x230
	TEnumAsByte<ERHIFeatureLevel::Type> FeatureLevel;   // +0x238
	USkeletalMesh* SkeletalMesh;                        // +0x240
	FA2InstancedSkinningMeshRenderData* RenderData;     // +0x248
	FSkeletalMeshRenderData* MeshRenderData;            // +0x250
};

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2InstancedSkinningMeshComponent, MeshAsset) == 0x550, "UA2InstancedSkinningMeshComponent::MeshAsset +0x550");
static_assert(STRUCT_OFFSET(UA2InstancedSkinningMeshComponent, MID) == 0x558, "UA2InstancedSkinningMeshComponent::MID +0x558");
static_assert(STRUCT_OFFSET(UA2InstancedSkinningMeshComponent, DynamicDataMaterialInfo) == 0x560, "UA2InstancedSkinningMeshComponent::DynamicDataMaterialInfo +0x560");
static_assert(STRUCT_OFFSET(UA2InstancedSkinningMeshComponent, CurrentMaterialInfoIndex) == 0x5A8, "UA2InstancedSkinningMeshComponent::CurrentMaterialInfoIndex +0x5A8");
static_assert(STRUCT_OFFSET(UA2InstancedSkinningMeshComponent, RenderData) == 0x5B0, "UA2InstancedSkinningMeshComponent::RenderData +0x5B0");
static_assert(STRUCT_OFFSET(UA2InstancedSkinningMeshComponent, TotalInstanceCount) == 0x5B8, "UA2InstancedSkinningMeshComponent::TotalInstanceCount +0x5B8");
static_assert(sizeof(UA2InstancedSkinningMeshComponent) == 0x5C0, "UA2InstancedSkinningMeshComponent shipping size 0x5C0");
static_assert(sizeof(FA2InstancedSkinningMeshInstance) == 0x38, "FA2InstancedSkinningMeshInstance 0x38");
static_assert(sizeof(FA2InstancedSkinningMeshLOD) == 0x30, "FA2InstancedSkinningMeshLOD 0x30");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshRenderData, LODs) == 0x28, "FA2InstancedSkinningMeshRenderData::LODs +0x28");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshRenderData, LODInstances) == 0x70, "FA2InstancedSkinningMeshRenderData::LODInstances +0x70");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshRenderData, ParentIndices) == 0x38, "FA2InstancedSkinningMeshRenderData::ParentIndices +0x38");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshRenderData, RefBasesInv) == 0x48, "FA2InstancedSkinningMeshRenderData::RefBasesInv +0x48");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshRenderData, bUnknown58) == 0x58, "FA2InstancedSkinningMeshRenderData +0x58");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshRenderData, PendingInstanceCounts) == 0x60, "FA2InstancedSkinningMeshRenderData::PendingInstanceCounts +0x60");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshRenderData, PendingUpload) == 0x80, "FA2InstancedSkinningMeshRenderData::PendingUpload +0x80");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshRenderData, InstanceMatricesBuffer) == 0x88, "FA2InstancedSkinningMeshRenderData::InstanceMatricesBuffer +0x88");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshRenderData, RefBasesInvMatrixBuffer) == 0xB8, "FA2InstancedSkinningMeshRenderData::RefBasesInvMatrixBuffer +0xB8");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshRenderData, UnknownC8) == 0xC8, "FA2InstancedSkinningMeshRenderData +0xC8");
static_assert(sizeof(FA2SkinningCountBlock) == 0x58, "FA2SkinningCountBlock 0x58");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshInstance, LODNumInstances) == 0x30, "FA2InstancedSkinningMeshInstance::LODNumInstances +0x30");
static_assert(sizeof(FA2InstancedSkinningMeshRenderData) == 0xD8, "FA2InstancedSkinningMeshRenderData 0xD8");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshSceneProxy, Component) == 0x228, "FA2InstancedSkinningMeshSceneProxy::Component +0x228");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshSceneProxy, FeatureLevel) == 0x238, "FA2InstancedSkinningMeshSceneProxy::FeatureLevel +0x238");
static_assert(STRUCT_OFFSET(FA2InstancedSkinningMeshSceneProxy, MeshRenderData) == 0x250, "FA2InstancedSkinningMeshSceneProxy::MeshRenderData +0x250");
static_assert(sizeof(FA2InstancedSkinningMeshSceneProxy) == 0x260, "FA2InstancedSkinningMeshSceneProxy 0x260");
#endif

// ---------------------------------------------------------------------------------------------------------------------
// UA2InstancedSkinningMeshComponent
// ---------------------------------------------------------------------------------------------------------------------

// ictor 0x1451e9500 (the three DynamicDataMaterialInfo defaults come from FA2InstancedMeshMaterialInfo's member initializers)
UA2InstancedSkinningMeshComponent::UA2InstancedSkinningMeshComponent()
{
	bAutoActivate = true;
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PrePhysics;
	Mobility = EComponentMobility::Movable;
}

// 0x1451eff70
void UA2InstancedSkinningMeshComponent::SetMesh(USkeletalMesh* InMesh)
{
	if (!FApp::CanEverRender())
	{
		return;
	}
	MeshAsset = InMesh;
	LightingChannels = FLightingChannels();
	InMesh->GetSkeleton()->FindOrAddMeshLinkupData(InMesh);
	for (FA2InstancedMeshMaterialInfo& Info : DynamicDataMaterialInfo)
	{
		Info.Init(this, 0x50, 0x200, PF_A32B32G32R32F);
	}
	if (UMaterialInterface* Material = GetMaterial(0))
	{
		MID = UMaterialInstanceDynamic::Create(Material, this);
	}
	MarkRenderStateDirty();
}

// 0x1451ec180
void UA2InstancedSkinningMeshComponent::SetInstanceCounts(const TArray<int32>& InCountsPerLOD)
{
	TotalInstanceCount = 0;
	for (int32 Count : InCountsPerLOD)
	{
		TotalInstanceCount += Count;
	}
	if (RenderData)
	{
		RenderData->SetInstanceCounts(InCountsPerLOD);
	}
}

// 0x1451ef570 (shipping does no range checks)
FA2InstancedSkinningMeshInstance* UA2InstancedSkinningMeshComponent::GetInstance(int32 LODIndex, int32 InstanceIndex)
{
	if (RenderData == nullptr)
	{
		return nullptr;
	}
	return &RenderData->LODInstances[LODIndex][InstanceIndex];
}

// 0x1451edfb0
void UA2InstancedSkinningMeshComponent::FlushInstanceData()
{
	if (RenderData)
	{
		RenderData->UpdateDynamicData();
		SetWorldLocation(Bounds.Origin);
		const FA2InstancedMeshMaterialInfo& Info = DynamicDataMaterialInfo[CurrentMaterialInfoIndex];
		static const FName MaterialInstanceDataInfoName(TEXT("MaterialInstanceDataInfo"));
		static const FName MaterialInstanceDataTextureName(TEXT("MaterialInstanceDataTexture"));
		MID->SetVectorParameterValue(MaterialInstanceDataInfoName, FLinearColor((float)TotalInstanceCount, (float)Info.Width, (float)Info.Height, 1.0f));
		MID->SetTextureParameterValue(MaterialInstanceDataTextureName, Info.MaterialTexture);
		CurrentMaterialInfoIndex = (CurrentMaterialInfoIndex + 1) & 0x11; // shipping literal (0x1451ee0f5)
	}
}

// 0x1451ec580 (shared with UA2InstancedStaticMeshComponent)
FBoxSphereBounds UA2InstancedSkinningMeshComponent::CalcBounds(const FTransform& LocalToWorld) const
{
	FBoxSphereBounds NewBounds(FVector::ZeroVector, FVector(10000000.0), 10000000.0);
	const float ZJitter = FMath::FRandRange(-0.1f, 0.1f);
	NewBounds.Origin = GetOwner()->GetActorLocation();
	NewBounds.Origin.Z += ZJitter;
	return NewBounds;
}

// 0x1451e20e0 (ICF-shared with UA2WorldBatchingComponent::UpdateBounds)
void UA2InstancedSkinningMeshComponent::UpdateBounds()
{
	Bounds = CalcBounds(FTransform::Identity); // shipping passes a global identity transform
}

// 0x1451f1ea0 (shared)
void UA2InstancedSkinningMeshComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateBounds();
	MarkRenderDynamicDataDirty();
}

// 0x140f9a580 (shared "return false")
bool UA2InstancedSkinningMeshComponent::RequiresGameThreadEndOfFrameRecreate() const
{
	return false;
}

// 0x1451ef5d0
UMaterialInterface* UA2InstancedSkinningMeshComponent::GetMaterial(int32 ElementIndex) const
{
	if (MeshAsset && MeshAsset->GetMaterials().IsValidIndex(ElementIndex) && MeshAsset->GetMaterials()[ElementIndex].MaterialInterface)
	{
		return MeshAsset->GetMaterials()[ElementIndex].MaterialInterface;
	}
	return nullptr;
}

// 0x1451efcc0 (shared)
void UA2InstancedSkinningMeshComponent::GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials) const
{
	OutMaterials.Add(MID);
}

// 0x1451ef6e0 (shared)
int32 UA2InstancedSkinningMeshComponent::GetNumMaterials() const
{
	return MeshAsset != nullptr ? 1 : 0;
}

// 0x1451ed1d0
FPrimitiveSceneProxy* UA2InstancedSkinningMeshComponent::CreateSceneProxy()
{
	if (MeshAsset == nullptr || MeshAsset->GetResourceForRendering() == nullptr)
	{
		return nullptr;
	}
	return new FA2InstancedSkinningMeshSceneProxy(this, MeshAsset, RenderData);
}

// 0x142e059c0 (tail jump to the parent)
void UA2InstancedSkinningMeshComponent::OnRegister()
{
	Super::OnRegister();
}

// 0x14382f870 (tail jump to the parent)
void UA2InstancedSkinningMeshComponent::OnUnregister()
{
	Super::OnUnregister();
}

// 0x1451eca60
void UA2InstancedSkinningMeshComponent::CreateRenderState_Concurrent(FRegisterComponentContext* Context)
{
	if (MeshAsset && FApp::CanEverRender())
	{
		const ERHIFeatureLevel::Type FeatureLevel = GetWorld()->GetFeatureLevel();
		FSkeletalMeshRenderData* MeshRenderData = MeshAsset->GetResourceForRendering();
		RenderData = new FA2InstancedSkinningMeshRenderData(this, MeshRenderData, FeatureLevel);
	}
	Super::CreateRenderState_Concurrent(Context);
}

// 0x1451f1450 (tail jump to the parent)
void UA2InstancedSkinningMeshComponent::SendRenderTransform_Concurrent()
{
	Super::SendRenderTransform_Concurrent();
}

// 0x1451f1440 (tail jump to the parent)
void UA2InstancedSkinningMeshComponent::SendRenderDynamicData_Concurrent()
{
	Super::SendRenderDynamicData_Concurrent();
}

// 0x1451edf30
void UA2InstancedSkinningMeshComponent::DestroyRenderState_Concurrent()
{
	Super::DestroyRenderState_Concurrent();
	if (RenderData)
	{
		RenderData->ReleaseResources();
		BeginCleanup(RenderData);
		RenderData = nullptr;
	}
}
