// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.generated.h"

class UMaterialInstanceDynamic;

UENUM(BlueprintType)
enum EA2WorldBatchingCompabitility : int
{
	Compatible = 0,
	BatchingDisabled = 1,
	NotStatic = 2,
	NoMesh = 3,
	NotInGlobalBuffer = 4,
	TooManyVertices = 5,
	HasOverriddenVertexColors = 6,
	WrongLightmapUVIndex = 7,
	NotOpaque = 8,
	TwoSided = 9,
	UsesCustomData = 10,
	MaterialUsesLightmapDirectionality = 11,
	NotSurfaceMaterial = 12,
	MaterialRenderPipelineSettings = 13,
	MissingLightmapLODs = 14,
	NullMaterial = 15,
};

// size 0x18
USTRUCT(BlueprintType)
struct A2RENDERING_API FA2WorldBatchingMaterialMapping
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> MID; // 0x0008
};

