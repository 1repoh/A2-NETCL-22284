// @reconstructed
// NOTE: Done (mc helper #7, offline capstone reads; IDA was down): ctor (ictor 0x1451e9630), all 14 own vtable overrides (the 4 engine thunks
// NOTE:   OnRegister/OnUnregister/SendRenderTransform/SendRenderDynamicData are Super-only), the non-virtual API called by
// NOTE:   UA2CharacterSceneManagerComponent (InitFromStaticMeshComponent 0x1451f00d0, SetInstanceCounts 0x1451ec1d0, GetInstance 0x1451ef5a0,
// NOTE:   FlushInstanceData 0x1451ee1a0, FA2InstancedStaticMeshInstance setters 0x1451f1480/0x1451f1550), FA2InstancedMeshMaterialInfo
// NOTE:   (Init 0x1451efda0, UpdateTexture 0x1451f3420 + cleanup lambda 0x1451ea4d0), the scene proxy (ctor inlined in 0x1451ed2e0, GetTypeHash,
// NOTE:   GetViewRelevance, GetMemoryFootprint) and the render data ctor 0x1451e9ec0 / ReleaseResources 0x1451f13b0. Layout asserted (0x590).
// NOTE: Render side (cluster F; Maya decoded the VF, InitResources and GetDynamicMeshElements; Theo the count block,
// NOTE:   upload and update path from IDA 0x1451ec1d0 / 0x1451f04d0 / 0x1451f2080 / 0x1451f2fe0 / 0x1451f2b70): done 1:1.
// NOTE:   Shipping quirk kept: only section 0 of each LOD gets the per-frame instance buffer.
// NOTE: Findings: CalcBounds returns a 1e7 box at the owner's location with a FRandRange(-0.1, 0.1) Z jitter (shared with the skinning
// NOTE:   component); the material-data buffer index advances as (Index + 1) & 0x11, i.e. it alternates 0/1 although 3 textures exist.
#include "UA2InstancedStaticMeshComponent.h"
#include "A2InstancedRenderPools.h"
#include "A2InstancedVertexFactories.h"
#include "MaterialDomain.h"
#include "Materials/Material.h"
#include "RenderingThread.h"
#include "SceneManagement.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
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
#include "RHITypes.h"
#include "SceneInterface.h"
#include "StaticMeshResources.h"

// ---------------------------------------------------------------------------------------------------------------------
// Material-data texture (FA2InstancedMeshMaterialInfo, shared by both instanced components)
// ---------------------------------------------------------------------------------------------------------------------

// FA2InstancedTextureUpload (0x28 bytes) is declared in A2InstancedRenderPools.h (shared with the skinning render data).

// 0x1451efda0
void FA2InstancedMeshMaterialInfo::Init(UObject* Outer, int32 InRowBytes, int32 InHeight, EPixelFormat InPixelFormat)
{
	const FName TextureName = MakeUniqueObjectName(Outer, UTexture2D::StaticClass(), NAME_Package); // shipping passes EName 207
	PixelFormat = InPixelFormat;
	BytesPerPixel = GPixelFormats[InPixelFormat].BlockBytes;
	Width = InRowBytes / BytesPerPixel;
	Height = InHeight;
	MaterialTexture = UTexture2D::CreateTransient(Width, Height, InPixelFormat, TextureName);
	MaterialTexture->CompressionSettings = TC_HDR_F32;
	MaterialTexture->SRGB = false;
	MaterialTexture->AddressX = TA_Clamp;
	MaterialTexture->AddressY = TA_Clamp;
	MaterialTexture->Filter = TF_Nearest;
	MaterialTexture->UpdateResource();

	FA2InstancedTextureUpload* Upload = new FA2InstancedTextureUpload();
	Upload->Region = FUpdateTextureRegion2D(0, 0, 0, 0, Width, Height);
	Upload->Data.SetNumZeroed(BytesPerPixel * Width * Height);
	if (Upload->Data.GetData())
	{
		FMemory::Memzero(Upload->Data.GetData(), BytesPerPixel * Width * Height);
		UpdateTexture(Upload);
	}
}

// 0x1451f3420 (cleanup lambda 0x1451ea4d0)
void FA2InstancedMeshMaterialInfo::UpdateTexture(FA2InstancedTextureUpload* Upload)
{
	MaterialTexture->UpdateTextureRegions(0, 1, &Upload->Region, BytesPerPixel * Width, BytesPerPixel, Upload->Data.GetData(),
		[Upload](uint8* SrcData, const FUpdateTextureRegion2D* Regions)
		{
			Upload->Data.SetNumZeroed(0);
			delete Upload;
		});
}

// ---------------------------------------------------------------------------------------------------------------------
// Instance records
// ---------------------------------------------------------------------------------------------------------------------

// 0x1451f1480
void FA2InstancedStaticMeshInstance::SetCustomData(int32 Index, const FVector4f& Value)
{
	CustomData[Index] = Value;
}

// 0x1451f1550
void FA2InstancedStaticMeshInstance::SetCustomData4(const FVector4f& Value)
{
	CustomData[4] = Value;
}

// ---------------------------------------------------------------------------------------------------------------------
// Pools shared with the skinning component (A2InstancedRenderPools.h)
// ---------------------------------------------------------------------------------------------------------------------

FVertexBufferAndSRV FA2MatrixBufferPoolPolicy::CreateResource(FRHICommandListBase& RHICmdList, FSharedPoolPolicyData::CreationArguments Args)
{
	const uint32 BufferSize = GetPoolBucketSize(GetPoolBucketIndex(Args));
	FVertexBufferAndSRV Buffer;
	FRHIResourceCreateInfo CreateInfo(TEXT("FA2MatrixBufferPoolPolicy"));
	Buffer.VertexBufferRHI = RHICmdList.CreateVertexBuffer(BufferSize, (BUF_Dynamic | BUF_ShaderResource), CreateInfo);
	Buffer.VertexBufferSRV = RHICmdList.CreateShaderResourceView(Buffer.VertexBufferRHI, sizeof(FVector4f), PF_A32B32G32R32F);
	return Buffer;
}

FSharedPoolPolicyData::CreationArguments FA2MatrixBufferPoolPolicy::GetCreationArguments(const FVertexBufferAndSRV& Resource)
{
	return Resource.VertexBufferRHI->GetSize();
}

void FA2MatrixBufferPoolPolicy::FreeResource(FVertexBufferAndSRV Resource)
{
}

FVertexBufferAndSRV FA2BoneMapPoolPolicy::CreateResource(FRHICommandListBase& RHICmdList, FSharedPoolPolicyData::CreationArguments Args)
{
	const uint32 BufferSize = GetPoolBucketSize(GetPoolBucketIndex(Args));
	FVertexBufferAndSRV Buffer;
	FRHIResourceCreateInfo CreateInfo(TEXT("FA2BoneMapPoolPolicy"));
	Buffer.VertexBufferRHI = RHICmdList.CreateVertexBuffer(BufferSize, (BUF_Dynamic | BUF_ShaderResource), CreateInfo);
	Buffer.VertexBufferSRV = RHICmdList.CreateShaderResourceView(Buffer.VertexBufferRHI, sizeof(uint16), PF_R16_UINT);
	return Buffer;
}

FSharedPoolPolicyData::CreationArguments FA2BoneMapPoolPolicy::GetCreationArguments(const FVertexBufferAndSRV& Resource)
{
	return Resource.VertexBufferRHI->GetSize();
}

void FA2BoneMapPoolPolicy::FreeResource(FVertexBufferAndSRV Resource)
{
}

TStatId FA2MatrixBufferPool::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(FA2MatrixBufferPool, STATGROUP_Tickables);
}

TStatId FA2BoneMapPool::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(FA2BoneMapPool, STATGROUP_Tickables);
}

TGlobalResource<FA2MatrixBufferPool> GA2MatrixBufferPool;
TGlobalResource<FA2BoneMapPool> GA2BoneMapPool;
TGlobalResource<FA2MatrixBufferPool> GA2SkinningMatrixBufferPool;
TA2CountBlockPool<FA2InstanceCountBlock> GA2InstanceCountBlockPool;

// ---------------------------------------------------------------------------------------------------------------------
// Render data (0x80 bytes, vtable 0x1483f0e20: [0] dtor 0x1451eb0f0, [1] ReleaseResources 0x1451f13b0)
// ---------------------------------------------------------------------------------------------------------------------

// One entry per mesh LOD (0x28 bytes).
struct FA2InstancedStaticMeshLOD
{
	TArray<FRenderResource*> Resources;      // +0x00 one FA2BaseInstancedStaticMeshVertexFactory per section; released by ReleaseResources
	FStaticMeshRenderData* MeshRenderData;    // +0x10
	int32 LODIndex;                           // +0x18
	ERHIFeatureLevel::Type FeatureLevel;      // +0x1C
	void* Unknown20;                          // +0x20 zeroed by the ctor, no other use found in the decoded render data code

	FA2InstancedStaticMeshLOD(FStaticMeshRenderData* InMeshRenderData, int32 InLODIndex, ERHIFeatureLevel::Type InFeatureLevel)
		: MeshRenderData(InMeshRenderData)
		, LODIndex(InLODIndex)
		, FeatureLevel(InFeatureLevel)
		, Unknown20(nullptr)
	{
	}

	// 0x1451f0ae0 (render command lambda 0x1451ea710, "InitA2InstancedStaticMeshVertexFactory"; decoded by Maya, cluster F)
	// One vertex factory per section, all identical. No vertex colour stream (ColorComponentsSRV stays null).
	void InitResources(int32 InLODIndex, FStaticMeshLODResources& LODResource, ERHIFeatureLevel::Type InFeatureLevel)
	{
		for (FRenderResource* Resource : Resources)
		{
			delete Resource;
		}
		Resources.Reset(LODResource.Sections.Num());
		const int32 NumVertices = LODResource.GetNumVertices();
		for (int32 SectionIndex = 0; SectionIndex < LODResource.Sections.Num(); ++SectionIndex)
		{
			FA2BaseInstancedStaticMeshVertexFactory* VertexFactory = new FA2BaseInstancedStaticMeshVertexFactory(FeatureLevel, NumVertices);
			Resources.Add(VertexFactory);
			FStaticMeshVertexBuffers* VertexBuffers = &LODResource.VertexBuffers;
			ENQUEUE_RENDER_COMMAND(InitA2InstancedStaticMeshVertexFactory)(
				[VertexFactory, VertexBuffers](FRHICommandListImmediate& RHICmdList)
				{
					FStaticMeshDataType Data;
					VertexBuffers->PositionVertexBuffer.BindPositionVertexBuffer(VertexFactory, Data);
					VertexBuffers->StaticMeshVertexBuffer.BindTangentVertexBuffer(VertexFactory, Data);
					VertexBuffers->StaticMeshVertexBuffer.BindPackedTexCoordVertexBuffer(VertexFactory, Data, 4);
					Data.ColorComponentsSRV = nullptr;      // shipping: +0xB0 = 0
					VertexFactory->SetData(RHICmdList, Data);
					VertexFactory->InitResource(RHICmdList);
				});
			BeginInitResource(VertexFactory);              // 0x142d53350(VF, 0)
		}
	}
};

class FA2InstancedStaticMeshRenderData : public FDeferredCleanupInterface
{
public:
	// 0x1451e9ec0
	FA2InstancedStaticMeshRenderData(UA2InstancedStaticMeshComponent* InComponent, FStaticMeshRenderData* InMeshRenderData, ERHIFeatureLevel::Type InFeatureLevel)
		: FeatureLevel(InFeatureLevel)
		, Component(InComponent)
		, MeshRenderData(InMeshRenderData)
	{
		LODs.Reserve(MeshRenderData->LODResources.Num());
		for (int32 LODIndex = 0; LODIndex < MeshRenderData->LODResources.Num(); ++LODIndex)
		{
			new(LODs) FA2InstancedStaticMeshLOD(MeshRenderData, LODIndex, InFeatureLevel);
			if (MeshRenderData->LODResources.IsValidIndex(LODIndex) && MeshRenderData->LODResources[LODIndex].GetNumVertices() > 0)
			{
				LODs[LODIndex].InitResources(LODIndex, MeshRenderData->LODResources[LODIndex], InFeatureLevel);
			}
		}
	}

	// 0x1451f13b0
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

	// Inlined into UA2InstancedStaticMeshComponent::SetInstanceCounts 0x1451ec1d0 (0x1451ec212..0x1451ec477).
	void SetInstanceCounts(const TArray<int32>& InCountsPerLOD)
	{
		FA2InstanceCountBlock* Block = GA2InstanceCountBlockPool.Pop();
		PendingInstanceCounts = Block;
		Block->Counts.SetNumUninitialized(InCountsPerLOD.Num());
		int32 TotalInstances = 0;
		for (int32 LODIndex = 0; LODIndex < InCountsPerLOD.Num(); ++LODIndex)
		{
			Block->Counts[LODIndex].NumInstances = InCountsPerLOD[LODIndex];
			Block->Counts[LODIndex].InstanceBaseOffset = TotalInstances;
			TotalInstances += InCountsPerLOD[LODIndex];
		}
		Block->Matrices.SetNumUninitialized(TotalInstances, EAllowShrinking::No);
		Block->CustomData = nullptr;
		PendingUpload = nullptr;
		if (TotalInstances > 0 && Component->bUseDynamicData)
		{
			if (FA2InstancedMeshMaterialInfo* Info = &Component->DynamicDataMaterialInfo[Component->CurrentMaterialInfoIndex])
			{
				FA2InstancedTextureUpload* Upload = new FA2InstancedTextureUpload();
				PendingUpload = Upload;
				Upload->Region = FUpdateTextureRegion2D(0, 0, 0, 0, Info->Width, Block->Matrices.Num());
				Upload->Data.SetNumZeroed(80 * Block->Matrices.Num());  // 5 float4 per instance
				Block->CustomData = Upload->Data.GetData();
			}
		}
		InitInstanceRecords();
	}

	// 0x1451f04d0: one 32-byte record per instance, pointing into the pending block's transform array (48 bytes per instance) and
	// custom data (80 bytes per instance; the pointer is advanced from CustomData even when it is null, as in shipping).
	void InitInstanceRecords()
	{
		LODInstances.SetNum(PendingInstanceCounts->Counts.Num());
		uint8* TransformCursor = reinterpret_cast<uint8*>(PendingInstanceCounts->Matrices.GetData());
		uint8* CustomDataCursor = PendingInstanceCounts->CustomData;
		for (int32 LODIndex = 0; LODIndex < PendingInstanceCounts->Counts.Num(); ++LODIndex)
		{
			const int32 NumInstances = PendingInstanceCounts->Counts[LODIndex].NumInstances;
			TArray<FA2InstancedStaticMeshInstance>& Instances = LODInstances[LODIndex];
			Instances.SetNumUninitialized(NumInstances, EAllowShrinking::No);
			for (int32 InstanceIndex = 0; InstanceIndex < Instances.Num(); ++InstanceIndex)
			{
				FA2InstancedStaticMeshInstance& Instance = Instances[InstanceIndex];
				Instance.Transform = reinterpret_cast<float*>(TransformCursor);
				TransformCursor += 48;
				Instance.CustomData = reinterpret_cast<FVector4f*>(CustomDataCursor);
				CustomDataCursor += 80;
				Instance.Unknown10 = 1;
				Instance.Unknown14 = 1;
				Instance.LODNumInstances = NumInstances;
			}
		}
	}

	// 0x1451f2080
	void UpdateDynamicData()
	{
		FA2InstanceCountBlock* Block = PendingInstanceCounts;
		if (Component->bUseDynamicData == true)
		{
			FA2InstancedMeshMaterialInfo* Info = &Component->DynamicDataMaterialInfo[Component->CurrentMaterialInfoIndex];
			if (Info && Block->CustomData)
			{
				Info->UpdateTexture(PendingUpload);
			}
		}
		Block->LightingScale = Component->LightingScale;
		ENQUEUE_RENDER_COMMAND(FA2InstancedStaticMeshObjectUpdateDynamicDataCommand)(
			[this, Block](FRHICommandListImmediate& RHICmdList)
			{
				UpdateDynamicData_RenderThread(RHICmdList, Block);
			});
		PendingInstanceCounts = nullptr;
	}

	// 0x1451f2fe0
	void UpdateDynamicData_RenderThread(FRHICommandListBase& RHICmdList, FA2InstanceCountBlock* NewCounts)
	{
		check(IsInRenderingThread());
		if (RenderInstanceCounts)
		{
			RenderInstanceCounts->Counts.Reset();
			GA2InstanceCountBlockPool.Push(RenderInstanceCounts);
		}
		RenderInstanceCounts = NewCounts;
		UploadInstanceBuffer(RHICmdList);
		for (int32 LODIndex = 0; LODIndex < RenderInstanceCounts->Counts.Num(); ++LODIndex)
		{
			// Only section 0's vertex factory gets the per-frame data (shipping; GetDynamicMeshElements draws every section).
			FA2BaseInstancedStaticMeshVertexFactory* VertexFactory = static_cast<FA2BaseInstancedStaticMeshVertexFactory*>(LODs[LODIndex].Resources[0]);
			VertexFactory->InstanceMatrices = InstanceMatricesBuffer;   // 0x1451ea430
			VertexFactory->LightingScale = RenderInstanceCounts->LightingScale;
			VertexFactory->InstanceBaseOffset = RenderInstanceCounts->Counts[LODIndex].InstanceBaseOffset;
		}
	}

	// 0x1451f2b70
	void UploadInstanceBuffer(FRHICommandListBase& RHICmdList)
	{
		const int32 NumMatrices = RenderInstanceCounts->Matrices.Num();
		if (NumMatrices != 0)
		{
			A2UploadPooledBuffer(GA2MatrixBufferPool, RHICmdList, InstanceMatricesBuffer, RenderInstanceCounts->Matrices.GetData(), 48 * NumMatrices);
		}
	}

	ERHIFeatureLevel::Type FeatureLevel;                          // +0x08
	UA2InstancedStaticMeshComponent* Component;                   // +0x10
	void* Unknown18;                                              // +0x18 not set by the ctor and not read by the decoded render data code
	FStaticMeshRenderData* MeshRenderData;                        // +0x20
	TArray<FA2InstancedStaticMeshLOD> LODs;                       // +0x28
	FA2InstanceCountBlock* PendingInstanceCounts = nullptr;       // +0x38 game-thread count block
	FA2InstanceCountBlock* RenderInstanceCounts = nullptr;        // +0x40 render-thread count block (read by GetDynamicMeshElements)
	TArray<TArray<FA2InstancedStaticMeshInstance>> LODInstances;  // +0x48
	FA2InstancedTextureUpload* PendingUpload = nullptr;           // +0x58 handed to FA2InstancedMeshMaterialInfo::UpdateTexture
	FVertexBufferAndSRV InstanceMatricesBuffer;                   // +0x60 matrix pool buffer (released by the dtor helper 0x1451ea2a0)
	TArray<uint8> Unknown70;                                      // +0x70 only freed (by 0x1451ea2a0); element type unknown, no writer in the decoded code
};

// ---------------------------------------------------------------------------------------------------------------------
// Scene proxy (0x260 bytes, vtable 0x1483f2110)
// ---------------------------------------------------------------------------------------------------------------------

class FA2InstancedStaticMeshSceneProxy final : public FPrimitiveSceneProxy
{
public:
	// Inlined into UA2InstancedStaticMeshComponent::CreateSceneProxy 0x1451ed2e0.
	FA2InstancedStaticMeshSceneProxy(UA2InstancedStaticMeshComponent* InComponent, UStaticMesh* InStaticMesh, FA2InstancedStaticMeshRenderData* InRenderData)
		: FPrimitiveSceneProxy(InComponent)
		, Component(InComponent)
		, MaterialRelevance(InComponent->GetMaterialRelevance(GetScene().GetFeatureLevel()))
		, FeatureLevel(GetScene().GetFeatureLevel())
		, StaticMesh(InStaticMesh)
		, RenderData(InRenderData)
		, MeshRenderData(InStaticMesh->GetRenderData())
	{
	}

	// 0x1451efcb0
	virtual SIZE_T GetTypeHash() const override
	{
		static size_t UniquePointer;
		return reinterpret_cast<size_t>(&UniquePointer);
	}

	// 0x1451eee30 (decoded by Maya from the disassembly, cluster F)
	virtual void GetDynamicMeshElements(const TArray<const FSceneView*>& Views, const FSceneViewFamily& ViewFamily, uint32 VisibilityMap, FMeshElementCollector& Collector) const override
	{
		if (!RenderData || !RenderData->RenderInstanceCounts)
		{
			return;
		}
		const TArray<FA2InstanceLODCount>& Counts = RenderData->RenderInstanceCounts->Counts;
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
				const FStaticMeshLODResources& LOD = MeshRenderData->LODResources[LODIndex];
				for (int32 SectionIndex = 0; SectionIndex < LOD.Sections.Num(); ++SectionIndex)
				{
					const FVertexFactory* VertexFactory = static_cast<const FVertexFactory*>(RenderData->LODs[LODIndex].Resources[SectionIndex]);
					if (!VertexFactory)
					{
						continue;
					}
					const FStaticMeshSection& Section = LOD.Sections[SectionIndex];
					FMeshBatch& Mesh = Collector.AllocateMesh();
					Mesh.VertexFactory = VertexFactory;
					UMaterialInterface* Material = Component->MID ? static_cast<UMaterialInterface*>(Component->MID) : UMaterial::GetDefaultMaterial(MD_Surface);
					if (Material)
					{
						Mesh.MaterialRenderProxy = Material->GetRenderProxy();
					}
					FMeshBatchElement& Element = Mesh.Elements[0];
					Element.FirstIndex = Section.FirstIndex;
					Element.IndexBuffer = &LOD.IndexBuffer;
					Element.MaxVertexIndex = Section.MaxVertexIndex;
					Element.PrimitiveUniformBuffer = GetUniformBuffer();
					Element.NumPrimitives = Section.NumTriangles;
					Element.NumInstances = NumInstances;
					Element.MinVertexIndex = Section.MinVertexIndex;
					// FMeshBatch flag word +0xC4: Type = PT_TriangleList, bSelectable 0, ReverseCulling, CastShadow 0, bCanApplyViewModeOverrides 1.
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

	// 0x1451efd10 (shared with the skinning proxy)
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

	// 0x1451ef6b0 (shared with the skinning proxy)
	virtual uint32 GetMemoryFootprint() const override
	{
		return (uint32)(sizeof(*this) + GetAllocatedSize());
	}

	UA2InstancedStaticMeshComponent* Component;        // +0x228 (GetDynamicMeshElements reads Component->MID)
	FMaterialRelevance MaterialRelevance;              // +0x230
	TEnumAsByte<ERHIFeatureLevel::Type> FeatureLevel;  // +0x238
	UStaticMesh* StaticMesh;                           // +0x240
	FA2InstancedStaticMeshRenderData* RenderData;      // +0x248
	FStaticMeshRenderData* MeshRenderData;             // +0x250
};

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2InstancedStaticMeshComponent, MeshAsset) == 0x550, "UA2InstancedStaticMeshComponent::MeshAsset +0x550");
static_assert(STRUCT_OFFSET(UA2InstancedStaticMeshComponent, MID) == 0x558, "UA2InstancedStaticMeshComponent::MID +0x558");
static_assert(STRUCT_OFFSET(UA2InstancedStaticMeshComponent, DynamicDataMaterialInfo) == 0x560, "UA2InstancedStaticMeshComponent::DynamicDataMaterialInfo +0x560");
static_assert(STRUCT_OFFSET(UA2InstancedStaticMeshComponent, CurrentMaterialInfoIndex) == 0x570, "UA2InstancedStaticMeshComponent::CurrentMaterialInfoIndex +0x570");
static_assert(STRUCT_OFFSET(UA2InstancedStaticMeshComponent, bUseDynamicData) == 0x574, "UA2InstancedStaticMeshComponent::bUseDynamicData +0x574");
static_assert(STRUCT_OFFSET(UA2InstancedStaticMeshComponent, RenderData) == 0x578, "UA2InstancedStaticMeshComponent::RenderData +0x578");
static_assert(STRUCT_OFFSET(UA2InstancedStaticMeshComponent, TotalInstanceCount) == 0x580, "UA2InstancedStaticMeshComponent::TotalInstanceCount +0x580");
static_assert(STRUCT_OFFSET(UA2InstancedStaticMeshComponent, LightingScale) == 0x584, "UA2InstancedStaticMeshComponent::LightingScale +0x584");
static_assert(sizeof(UA2InstancedStaticMeshComponent) == 0x590, "UA2InstancedStaticMeshComponent shipping size 0x590");
static_assert(STRUCT_OFFSET(FA2InstancedMeshMaterialInfo, PixelFormat) == 0x08, "FA2InstancedMeshMaterialInfo::PixelFormat +0x08");
static_assert(STRUCT_OFFSET(FA2InstancedMeshMaterialInfo, Width) == 0x0C, "FA2InstancedMeshMaterialInfo::Width +0x0C");
static_assert(STRUCT_OFFSET(FA2InstancedMeshMaterialInfo, Height) == 0x10, "FA2InstancedMeshMaterialInfo::Height +0x10");
static_assert(STRUCT_OFFSET(FA2InstancedMeshMaterialInfo, BytesPerPixel) == 0x14, "FA2InstancedMeshMaterialInfo::BytesPerPixel +0x14");
static_assert(sizeof(FA2InstancedMeshMaterialInfo) == 0x18, "FA2InstancedMeshMaterialInfo shipping size 0x18");
static_assert(sizeof(FA2InstancedTextureUpload) == 0x28, "FA2InstancedTextureUpload 0x28");
static_assert(sizeof(FA2InstancedStaticMeshInstance) == 0x20, "FA2InstancedStaticMeshInstance 0x20");
static_assert(sizeof(FA2InstancedStaticMeshLOD) == 0x28, "FA2InstancedStaticMeshLOD 0x28");
static_assert(STRUCT_OFFSET(FA2InstancedStaticMeshRenderData, LODs) == 0x28, "FA2InstancedStaticMeshRenderData::LODs +0x28");
static_assert(STRUCT_OFFSET(FA2InstancedStaticMeshRenderData, LODInstances) == 0x48, "FA2InstancedStaticMeshRenderData::LODInstances +0x48");
static_assert(STRUCT_OFFSET(FA2InstancedStaticMeshRenderData, PendingInstanceCounts) == 0x38, "FA2InstancedStaticMeshRenderData::PendingInstanceCounts +0x38");
static_assert(STRUCT_OFFSET(FA2InstancedStaticMeshRenderData, RenderInstanceCounts) == 0x40, "FA2InstancedStaticMeshRenderData::RenderInstanceCounts +0x40");
static_assert(STRUCT_OFFSET(FA2InstancedStaticMeshRenderData, PendingUpload) == 0x58, "FA2InstancedStaticMeshRenderData::PendingUpload +0x58");
static_assert(STRUCT_OFFSET(FA2InstancedStaticMeshRenderData, InstanceMatricesBuffer) == 0x60, "FA2InstancedStaticMeshRenderData::InstanceMatricesBuffer +0x60");
static_assert(STRUCT_OFFSET(FA2InstanceCountBlock, CustomData) == 0x20, "FA2InstanceCountBlock::CustomData +0x20");
static_assert(STRUCT_OFFSET(FA2InstanceCountBlock, LightingScale) == 0x28, "FA2InstanceCountBlock::LightingScale +0x28");
static_assert(sizeof(FA2InstanceCountBlock) == 0x30, "FA2InstanceCountBlock 0x30");
static_assert(sizeof(FMatrix3x4) == 48, "FMatrix3x4 48 bytes");
static_assert(STRUCT_OFFSET(FA2InstancedStaticMeshInstance, LODNumInstances) == 0x18, "FA2InstancedStaticMeshInstance::LODNumInstances +0x18");
static_assert(sizeof(FA2InstancedStaticMeshRenderData) == 0x80, "FA2InstancedStaticMeshRenderData 0x80");
static_assert(STRUCT_OFFSET(FA2InstancedStaticMeshSceneProxy, Component) == 0x228, "FA2InstancedStaticMeshSceneProxy::Component +0x228");
static_assert(STRUCT_OFFSET(FA2InstancedStaticMeshSceneProxy, FeatureLevel) == 0x238, "FA2InstancedStaticMeshSceneProxy::FeatureLevel +0x238");
static_assert(STRUCT_OFFSET(FA2InstancedStaticMeshSceneProxy, MeshRenderData) == 0x250, "FA2InstancedStaticMeshSceneProxy::MeshRenderData +0x250");
static_assert(sizeof(FA2InstancedStaticMeshSceneProxy) == 0x260, "FA2InstancedStaticMeshSceneProxy 0x260");
#endif

// ---------------------------------------------------------------------------------------------------------------------
// UA2InstancedStaticMeshComponent
// ---------------------------------------------------------------------------------------------------------------------

// ictor 0x1451e9630
UA2InstancedStaticMeshComponent::UA2InstancedStaticMeshComponent()
{
	bAutoActivate = true;
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PrePhysics;
	Mobility = EComponentMobility::Movable;
}

// 0x1451f00d0
void UA2InstancedStaticMeshComponent::InitFromStaticMeshComponent(UStaticMeshComponent* InComponent, bool bInUseDynamicData)
{
	UStaticMesh* SourceMesh = InComponent->GetStaticMesh();
	if (!FApp::CanEverRender())
	{
		return;
	}
	MeshAsset = SourceMesh;
	LightingChannels = InComponent->LightingChannels;
	bUseDynamicData = bInUseDynamicData;
	if (bInUseDynamicData == true)
	{
		DynamicDataMaterialInfo.SetNum(3);
		for (int32 Index = 0; Index < 3; ++Index)
		{
			DynamicDataMaterialInfo[Index].Init(this, 0x50, 0x200, PF_A32B32G32R32F);
		}
	}
	if (UMaterialInterface* Material = GetMaterial(0))
	{
		MID = UMaterialInstanceDynamic::Create(Material, this);
	}
	MarkRenderStateDirty();
}

// 0x1451ec1d0
void UA2InstancedStaticMeshComponent::SetInstanceCounts(const TArray<int32>& InCountsPerLOD)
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

// 0x1451ef5a0 (shipping does no range checks)
FA2InstancedStaticMeshInstance* UA2InstancedStaticMeshComponent::GetInstance(int32 LODIndex, int32 InstanceIndex)
{
	if (RenderData == nullptr)
	{
		return nullptr;
	}
	return &RenderData->LODInstances[LODIndex][InstanceIndex];
}

// 0x1451ee1a0
void UA2InstancedStaticMeshComponent::FlushInstanceData()
{
	if (RenderData)
	{
		RenderData->UpdateDynamicData();
		SetWorldLocation(Bounds.Origin);
		if (bUseDynamicData)
		{
			if (FA2InstancedMeshMaterialInfo* Info = &DynamicDataMaterialInfo[CurrentMaterialInfoIndex])
			{
				static const FName MaterialInstanceDataInfoName(TEXT("MaterialInstanceDataInfo"));
				static const FName MaterialInstanceDataTextureName(TEXT("MaterialInstanceDataTexture"));
				MID->SetVectorParameterValue(MaterialInstanceDataInfoName, FLinearColor((float)TotalInstanceCount, (float)Info->Width, (float)Info->Height, 1.0f));
				MID->SetTextureParameterValue(MaterialInstanceDataTextureName, Info->MaterialTexture);
				CurrentMaterialInfoIndex = (CurrentMaterialInfoIndex + 1) & 0x11; // shipping literal (0x1451ee30c)
			}
		}
	}
}

// 0x1451ec580 (shared with UA2InstancedSkinningMeshComponent)
FBoxSphereBounds UA2InstancedStaticMeshComponent::CalcBounds(const FTransform& LocalToWorld) const
{
	FBoxSphereBounds NewBounds(FVector::ZeroVector, FVector(10000000.0), 10000000.0);
	const float ZJitter = FMath::FRandRange(-0.1f, 0.1f);
	NewBounds.Origin = GetOwner()->GetActorLocation();
	NewBounds.Origin.Z += ZJitter;
	return NewBounds;
}

// 0x1451e20e0 (ICF-shared with UA2WorldBatchingComponent::UpdateBounds)
void UA2InstancedStaticMeshComponent::UpdateBounds()
{
	Bounds = CalcBounds(FTransform::Identity); // shipping passes a global identity transform
}

// 0x1451f1ea0 (shared)
void UA2InstancedStaticMeshComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateBounds();
	MarkRenderDynamicDataDirty();
}

// 0x140f9a580 (shared "return false")
bool UA2InstancedStaticMeshComponent::RequiresGameThreadEndOfFrameRecreate() const
{
	return false;
}

// 0x1451ef660
UMaterialInterface* UA2InstancedStaticMeshComponent::GetMaterial(int32 ElementIndex) const
{
	UMaterialInterface* Material = MeshAsset->GetMaterial(ElementIndex);
	if (UMaterialInstanceDynamic* DynamicMaterial = Cast<UMaterialInstanceDynamic>(Material))
	{
		return DynamicMaterial->Parent;
	}
	return Material;
}

// 0x1451efcc0 (shared)
void UA2InstancedStaticMeshComponent::GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials) const
{
	OutMaterials.Add(MID);
}

// 0x1451ef6e0 (shared)
int32 UA2InstancedStaticMeshComponent::GetNumMaterials() const
{
	return MeshAsset != nullptr ? 1 : 0;
}

// 0x1451ed2e0
FPrimitiveSceneProxy* UA2InstancedStaticMeshComponent::CreateSceneProxy()
{
	if (MeshAsset == nullptr || MeshAsset->GetRenderData() == nullptr)
	{
		return nullptr;
	}
	return new FA2InstancedStaticMeshSceneProxy(this, MeshAsset, RenderData);
}

// 0x142e059c0 (tail jump to the parent)
void UA2InstancedStaticMeshComponent::OnRegister()
{
	Super::OnRegister();
}

// 0x14382f870 (tail jump to the parent)
void UA2InstancedStaticMeshComponent::OnUnregister()
{
	Super::OnUnregister();
}

// 0x1451ecb90
void UA2InstancedStaticMeshComponent::CreateRenderState_Concurrent(FRegisterComponentContext* Context)
{
	if (MeshAsset && FApp::CanEverRender())
	{
		const ERHIFeatureLevel::Type FeatureLevel = GetWorld()->GetFeatureLevel();
		FStaticMeshRenderData* MeshRenderData = MeshAsset->GetRenderData();
		RenderData = new FA2InstancedStaticMeshRenderData(this, MeshRenderData, FeatureLevel);
	}
	Super::CreateRenderState_Concurrent(Context);
}

// 0x1451f1450 (tail jump to the parent)
void UA2InstancedStaticMeshComponent::SendRenderTransform_Concurrent()
{
	Super::SendRenderTransform_Concurrent();
}

// 0x1451f1440 (tail jump to the parent)
void UA2InstancedStaticMeshComponent::SendRenderDynamicData_Concurrent()
{
	Super::SendRenderDynamicData_Concurrent();
}

// 0x1451edf70
void UA2InstancedStaticMeshComponent::DestroyRenderState_Concurrent()
{
	Super::DestroyRenderState_Concurrent();
	if (RenderData)
	{
		RenderData->ReleaseResources();
		BeginCleanup(RenderData);
		RenderData = nullptr;
	}
}
