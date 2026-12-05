// @reconstructed
// NOTE: Done: GetMinDesiredSkeletalMeshLODLevel (0x1454af0b0), ...WithGameInstance (0x1454af110), IsRunningSimulate
// NOTE:   (impl folded to the shared "return false" stub 0x140f9a580; editor-only in shipping).
// NOTE: Left: FindCanvasEdgeLocationForWorldLocation (0x1454ab860, 0x5be bytes; the decomp has broken locals). Known so far:
// NOTE:   clears isOnCanvas/outRotationAngleDegrees; PC = 0x14391F0E0(worldContextObject, 0) (likely
// NOTE:   UGameplayStatics::GetPlayerController), needs PC+0x2D8 (Player) set; viewport size from GEngine->GameViewport->Viewport
// NOTE:   (vfunc +40); in front (dot(inLocation-mainActorPos, mainActorForward) >= 0) it projects inLocation with
// NOTE:   0x143D30150 (ProjectWorldLocationToScreen, bPlayerViewportRelative=false) and, if inside the canvas, maps the
// NOTE:   centred screen position into canvasRect and sets isOnCanvas; otherwise (or behind, using the point mirrored across the
// NOTE:   forward plane) it clamps to the canvas edge scaled by edgePercent along atan2 (0x140FDA3F0) and returns the angle in degrees.
// NOTE: Findings: sub_1453EA4E0(World) = Cast<UA2GameInstance>(World->GetGameInstance()) with a null-world check.
#include "UGameplayUtilityStatics.h"
#include "APlayerRenderer.h"
#include "UA2GameInstance.h"
#include "Engine/World.h"
#include "Engine/SkinnedAsset.h"
#include "Engine/SkinnedAssetCommon.h"
#include "Engine/SkeletalMesh.h"
#include "Rendering/SkeletalMeshRenderData.h"
#include "HAL/IConsoleManager.h"

// native thunk 0x14531e110, impl 0x1454ab860
void UGameplayUtilityStatics::FindCanvasEdgeLocationForWorldLocation(UObject* worldContextObject, const FVector& mainActorPos, const FVector& mainActorForward, const FVector& inLocation, const FBox2D& canvasRect, const float edgePercent, FVector2D& outScreenPosition, float& outRotationAngleDegrees, bool& isOnCanvas)
{
	isOnCanvas = false;
	outRotationAngleDegrees = 0.0f;
	// TODO(ida 0x1454ab860): projection / edge clamping (see NOTE).
}

// native thunk 0x14531e540, impl 0x1454af0b0
int32 UGameplayUtilityStatics::GetMinDesiredSkeletalMeshLODLevel(APlayerRenderer* PlayerRenderer, const FVector& BoundsOrigin, const float BoundsRadius)
{
	UWorld* World = PlayerRenderer->GetWorld();
	if (UA2GameInstance* GameInstance = World ? Cast<UA2GameInstance>(World->GetGameInstance()) : nullptr)
	{
		return GetMinDesiredSkeletalMeshLODLevelWithGameInstance(GameInstance, PlayerRenderer, BoundsOrigin, BoundsRadius);
	}
	return 0;
}

// native thunk 0x14531e660, impl 0x1454af110
int32 UGameplayUtilityStatics::GetMinDesiredSkeletalMeshLODLevelWithGameInstance(UA2GameInstance* GameInstance, APlayerRenderer* PlayerRenderer, const FVector& BoundsOrigin, const float BoundsRadius)
{
	static const TConsoleVariableData<float>* CVarSkeletalMeshLODRadiusScale =
		IConsoleManager::Get().FindTConsoleVariableDataFloat(TEXT("r.SkeletalMeshLODRadiusScale"));
	float LODScale = CVarSkeletalMeshLODRadiusScale->GetValueOnGameThread(); // shipping dereferences it unchecked

	static const TConsoleVariableData<float>* CVarInstancedSkinningLODRadiusScale =
		IConsoleManager::Get().FindTConsoleVariableDataFloat(TEXT("a2.rendering.InstancedSkinningLODRadiusScale"));
	if (CVarInstancedSkinningLODRadiusScale != nullptr)
	{
		LODScale *= CVarInstancedSkinningLODRadiusScale->GetValueOnGameThread();
	}

	USkinnedAsset* SkinnedAsset = PlayerRenderer->CurrentSkinnedMesh;
	LODScale = FMath::Max(FMath::Min(LODScale, 1.0f), 0.25f);
	const float ScreenRadiusSquared = GameInstance->ComputeSphereScreenRadiusSquared(BoundsOrigin, BoundsRadius) * LODScale * LODScale;

	for (int32 LODIndex = SkinnedAsset->GetResourceForRendering()->LODRenderData.Num() - 1; LODIndex > 0; --LODIndex)
	{
		const float ScreenSize = SkinnedAsset->GetLODInfo(LODIndex)->ScreenSize.Default;
		if (ScreenSize * ScreenSize * 0.25f > ScreenRadiusSquared)
		{
			return LODIndex;
		}
	}
	return 0;
}

// native thunk 0x14531ef40 (impl = shared "return false" stub 0x140f9a580)
bool UGameplayUtilityStatics::IsRunningSimulate(UWorld* World)
{
	return false;
}
