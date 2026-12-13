// @reconstructed
// NOTE: The vtable is correct for this class (vtcheck OK). Reconstructed: EndPlay, TickComponent, CalcBounds, UpdateBounds, GetMaterial, GetUsedMaterials, GetNumMaterials.
// NOTE: TODO: the ctor 0x1451d1a00 (large native state: 4 sparse sets/maps at +0x590..+0x750, a critical section at +0x7C0, tick flags), CreateSceneProxy (0x1451d7c30, 0x402 bytes),
// NOTE:   and the two render-data pushes in SendRenderDynamicData_Concurrent. CreateRenderState_Concurrent, BeginPlay and GetStreamingRenderAssetInfo are pure engine thunks, so they are not overridden.
// NOTE: Finding: EndPlay calls ConditionalBeginDestroy on every MID and then on the owning actor (+0x98).
#include "UA2WorldBatchingComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/Actor.h"

// 0x1451da1c0
void UA2WorldBatchingComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	for (UMaterialInstanceDynamic* MID : MIDs)
	{
		MID->ConditionalBeginDestroy();
	}
	GetOwner()->ConditionalBeginDestroy();
}

// 0x1451e1590
void UA2WorldBatchingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	MarkRenderDynamicDataDirty();
}

// 0x1451e0a80
void UA2WorldBatchingComponent::SendRenderDynamicData_Concurrent()
{
	Super::SendRenderDynamicData_Concurrent();
	// TODO(ida 0x1451dea30): push batch instance data to the scene proxy.
	// TODO(ida 0x1451e3500): second render-thread update (not identified).
}

// 0x1451d4e20: the batch is unbounded (extent 1e8 on every axis).
FBoxSphereBounds UA2WorldBatchingComponent::CalcBounds(const FTransform& LocalToWorld) const
{
	const FVector Extent(1.0e8);
	return FBoxSphereBounds(FVector::ZeroVector, Extent, Extent.Size());
}

// 0x1451e20e0
void UA2WorldBatchingComponent::UpdateBounds()
{
	Bounds = CalcBounds(FTransform::Identity); // shipping passes a global identity transform
}

// 0x1451dbb40 (shipping does no bounds check)
UMaterialInterface* UA2WorldBatchingComponent::GetMaterial(int32 ElementIndex) const
{
	return MIDs[ElementIndex];
}

// 0x1451dc330
void UA2WorldBatchingComponent::GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials) const
{
	for (UMaterialInstanceDynamic* MID : MIDs)
	{
		OutMaterials.Add(MID);
	}
}

// 0x1451dbb50
int32 UA2WorldBatchingComponent::GetNumMaterials() const
{
	return MIDs.Num();
}

// 0x1451d7c30
FPrimitiveSceneProxy* UA2WorldBatchingComponent::CreateSceneProxy()
{
	// TODO(ida 0x1451d7c30): builds the batching scene proxy (0x402-byte function). Until then this returns no proxy, so nothing is rendered.
	return Super::CreateSceneProxy();
}
