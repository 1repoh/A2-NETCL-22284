// @reconstructed
// Shared render-side pieces of the two instanced components (cluster F, Theo from Maya's decode + IDA 0x1451f2b70 / 0x1451f2fe0 /
// 0x1451ec1d0). Not a shipping header: shipping inlines these into the two component .cpp files.
#pragma once

#include "CoreMinimal.h"
#include "GPUSkinVertexFactory.h"   // FVertexBufferAndSRV, FSharedPoolPolicyData
#include "Matrix3x4.h"
#include "ResourcePool.h"
#include "HAL/CriticalSection.h"
#include "RHITypes.h"

// 0x28-byte upload block: allocated by Init / the render data, freed by the UpdateTextureRegions cleanup callback.
struct FA2InstancedTextureUpload
{
	FUpdateTextureRegion2D Region; // +0x00
	TArray<uint8> Data;            // +0x18
};

// DEVIATION D-CODE-1 (see C:\RE\A2Project\CODE_DEVIATIONS.md): FSharedPoolPolicyData::GetPoolBucketIndex/GetPoolBucketSize are
// not ENGINE_API-exported, so a modular (editor) build cannot link them from this module. Shipping is monolithic and calls the engine's
// functions (inlined binary search over the table 0x1495C1AD0, identical to FSharedPoolPolicyData::BucketSizes). Monolithic builds use
// the engine's functions; modular builds hide them with a module-local copy. Planned: export them in UE_A2 in Maya's next
// engine-header window, then delete the copy.
#if IS_MONOLITHIC
class FA2PoolPolicyBase : public FSharedPoolPolicyData
{
};
#else
class FA2PoolPolicyBase : public FSharedPoolPolicyData
{
public:
	uint32 GetPoolBucketIndex(uint32 Size)
	{
		uint32 Lower = 0;
		uint32 Upper = NumPoolBucketSizes;
		do
		{
			const uint32 Middle = (Upper + Lower) >> 1;
			if (Size <= BucketSizesA2[Middle - 1])
			{
				Upper = Middle;
			}
			else
			{
				Lower = Middle;
			}
		}
		while (Upper - Lower > 1);
		return Lower;
	}

	uint32 GetPoolBucketSize(uint32 Bucket)
	{
		return BucketSizesA2[Bucket];
	}

private:
	static constexpr uint32 BucketSizesA2[NumPoolBucketSizes] = {
		16, 48, 96, 192, 384, 768, 1536, 3072, 4608, 6144, 7680, 9216, 12288, 65536, 131072, 262144, 786432, 1572864 };
};
#endif

// Clones of the stock FBoneBufferPoolPolicy (same FSharedPoolPolicyData buckets, table 0x1495C1AD0, 18 sizes).
class FA2MatrixBufferPoolPolicy : public FA2PoolPolicyBase
{
public:
	enum
	{
		NumSafeFrames = FSharedPoolPolicyData::NumSafeFrames,
		NumPoolBuckets = FSharedPoolPolicyData::NumPoolBucketSizes,
		NumToDrainPerFrame = FSharedPoolPolicyData::NumToDrainPerFrame,
		CullAfterFramesNum = FSharedPoolPolicyData::CullAfterFramesNum
	};
	// CreateVertexBuffer(BucketSize, BUF_Dynamic | BUF_ShaderResource) (+BUF_VertexBuffer = 0x4102), SRV stride 16, PF_A32B32G32R32F.
	FVertexBufferAndSRV CreateResource(FRHICommandListBase& RHICmdList, FSharedPoolPolicyData::CreationArguments Args);
	FSharedPoolPolicyData::CreationArguments GetCreationArguments(const FVertexBufferAndSRV& Resource);
	void FreeResource(FVertexBufferAndSRV Resource);
};

class FA2BoneMapPoolPolicy : public FA2PoolPolicyBase
{
public:
	enum
	{
		NumSafeFrames = FSharedPoolPolicyData::NumSafeFrames,
		NumPoolBuckets = FSharedPoolPolicyData::NumPoolBucketSizes,
		NumToDrainPerFrame = FSharedPoolPolicyData::NumToDrainPerFrame,
		CullAfterFramesNum = FSharedPoolPolicyData::CullAfterFramesNum
	};
	// Same buffer as the matrix pool, SRV stride 2, PF_R16_UINT.
	FVertexBufferAndSRV CreateResource(FRHICommandListBase& RHICmdList, FSharedPoolPolicyData::CreationArguments Args);
	FSharedPoolPolicyData::CreationArguments GetCreationArguments(const FVertexBufferAndSRV& Resource);
	void FreeResource(FVertexBufferAndSRV Resource);
};

class FA2MatrixBufferPool : public TRenderResourcePool<FVertexBufferAndSRV, FA2MatrixBufferPoolPolicy, FSharedPoolPolicyData::CreationArguments>
{
public:
	virtual TStatId GetStatId() const override;
};

class FA2BoneMapPool : public TRenderResourcePool<FVertexBufferAndSRV, FA2BoneMapPoolPolicy, FSharedPoolPolicyData::CreationArguments>
{
public:
	virtual TStatId GetStatId() const override;
};

// Global pools: static matrix pool 0x149C4E160, skinning matrix pool 0x149C4D770, bone-map pool 0x1495C1B50
// (FRenderResource::ListIndex at pool +0x4D0, e.g. 0x149C4E630, is the IsInitialized() test inside Create/ReleasePooledResource).
extern TGlobalResource<FA2MatrixBufferPool> GA2MatrixBufferPool;
extern TGlobalResource<FA2MatrixBufferPool> GA2SkinningMatrixBufferPool;
extern TGlobalResource<FA2BoneMapPool> GA2BoneMapPool;

// Upload scheme shared by every pooled buffer (0x1451f2b70, 0x1451f2230): bucket = smallest pool bucket >= Bytes; keep the current
// buffer when both RHI refs are valid and its size equals the bucket, otherwise release it to the pool (only when both refs are
// valid) and create a new one. Then lock (write-only, offset 0, Bytes), memcpy, unlock. With bAlwaysUpload false (the skinning
// ref-bases and bone-map buffers) a kept buffer is not rewritten.
template<typename PoolType>
void A2UploadPooledBuffer(PoolType& Pool, FRHICommandListBase& RHICmdList, FVertexBufferAndSRV& Buffer, const void* Src, uint32 Bytes, bool bAlwaysUpload = true)
{
	const uint32 BucketSize = Pool.PooledSizeForCreationArguments(Bytes);
	if (!Buffer.VertexBufferRHI.IsValid() || !Buffer.VertexBufferSRV.IsValid() || BucketSize != Buffer.VertexBufferRHI->GetSize())
	{
		if (Buffer.VertexBufferRHI.IsValid() && Buffer.VertexBufferSRV.IsValid())
		{
			Pool.ReleasePooledResource(Buffer);
		}
		Buffer = Pool.CreatePooledResource(RHICmdList, BucketSize);
	}
	else if (!bAlwaysUpload)
	{
		return;
	}
	void* Dest = RHICmdList.LockBuffer(Buffer.VertexBufferRHI, 0, Bytes, RLM_WriteOnly);
	FMemory::Memcpy(Dest, Src, Bytes);
	RHICmdList.UnlockBuffer(Buffer.VertexBufferRHI);
}

// Global free list of count blocks, one instance per block type (static: data 0x149C4E128 / Num 0x149C4E130, critical section
// 0x149C4E138, low water 0x149C4D658, pops 0x149C4D65C; skinning: 0x149C4D738 / 0x149C4D740 / 0x149C4D748 / 0x149C4EBB4 / 0x149C4EBB8).
// Pop: ++PopsSinceTrim, LowWater = Min(LowWater, Num), take [0] with RemoveAtSwap, or allocate (only the arrays zeroed, so the
// block types have no initializers on their pointer tails). Push (render thread): Add; when PopsSinceTrim > 1000,
// PopsSinceTrim = 0, delete LowWater blocks from the front (RemoveAtSwap(0) each), LowWater = Num.
template<typename BlockType>
struct TA2CountBlockPool
{
	FCriticalSection CriticalSection;
	TArray<BlockType*> FreeBlocks;
	int32 LowWater = 0;
	int32 PopsSinceTrim = 0;

	BlockType* Pop()
	{
		FScopeLock Lock(&CriticalSection);
		++PopsSinceTrim;
		LowWater = FMath::Min(LowWater, FreeBlocks.Num());
		BlockType* Block;
		if (FreeBlocks.Num() <= 0)
		{
			Block = new BlockType;
		}
		else
		{
			Block = FreeBlocks[0];
			FreeBlocks.RemoveAtSwap(0);
		}
		return Block;
	}

	void Push(BlockType* Block)
	{
		FScopeLock Lock(&CriticalSection);
		FreeBlocks.Add(Block);
		if (PopsSinceTrim > 1000)
		{
			PopsSinceTrim = 0;
			for (int32 Index = 0; Index < LowWater; ++Index)
			{
				delete FreeBlocks[0];
				FreeBlocks.RemoveAtSwap(0);
			}
			LowWater = FreeBlocks.Num();
		}
	}
};

// Transposed 3x4 store of a float 4x4 matrix: row r = (M[0][r], M[1][r], M[2][r], M[3][r]) for r = 0..2 (ref bases 0x1451e9890,
// bone worker 0x1451ea820).
inline void A2TransposeTo3x4(FMatrix3x4& Dest, const FMatrix44f& M)
{
	for (int32 Row = 0; Row < 3; ++Row)
	{
		Dest.M[Row][0] = M.M[0][Row];
		Dest.M[Row][1] = M.M[1][Row];
		Dest.M[Row][2] = M.M[2][Row];
		Dest.M[Row][3] = M.M[3][Row];
	}
}

// Per-LOD entry of the static count block (8 bytes).
struct FA2InstanceLODCount
{
	int32 NumInstances;        // +0x00
	int32 InstanceBaseOffset;  // +0x04 running sum of the previous LODs' counts
};

// Static count block (0x30 bytes). Handed from the game thread (render data +0x38) to the render thread (+0x40), then returned
// to a global free list. Allocated with only the two arrays zeroed (Malloc 0x30 + 4 qword stores), so the tail has no initializer.
struct FA2InstanceCountBlock
{
	TArray<FA2InstanceLODCount> Counts;  // +0x00
	TArray<FMatrix3x4> Matrices;         // +0x10 CPU instance transforms (3 x float4 each), uploaded to the matrix pool
	uint8* CustomData;                   // +0x20 = the pending FA2InstancedTextureUpload's data (80 bytes per instance), or null
	float LightingScale;                 // +0x28 = component +0x584, copied by UpdateDynamicData 0x1451f2080
};

extern TA2CountBlockPool<FA2InstanceCountBlock> GA2InstanceCountBlockPool;
