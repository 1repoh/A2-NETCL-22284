// @reconstructed
// NOTE: Done: GetMinDesiredSkeletalMeshLODLevel (0x1454af0b0), ...WithGameInstance (0x1454af110), IsRunningSimulate
// NOTE:   (impl folded to the shared "return false" stub 0x140f9a580; editor-only in shipping).
// NOTE: FindCanvasEdgeLocationForWorldLocation 0x1454ab860: on-screen points map into canvasRect; off-screen / behind points (mirrored
// NOTE:   across the forward plane) clamp to the edge box scaled by edgePercent along atan2, with the angle in degrees.
// NOTE: Findings: sub_1453EA4E0(World) = Cast<UA2GameInstance>(World->GetGameInstance()) with a null-world check.
#include "UGameplayUtilityStatics.h"
#include "UnrealClient.h"
#include "Engine/GameViewportClient.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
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
	if (worldContextObject == nullptr)
	{
		return;
	}
	APlayerController* PC = UGameplayStatics::GetPlayerController(worldContextObject, 0); // 0x14391f0e0
	if (PC == nullptr || PC->Player == nullptr || GEngine == nullptr || GEngine->GameViewport == nullptr || GEngine->GameViewport->Viewport == nullptr) // PC +0x2D8
	{
		return;
	}
	const FIntPoint ViewportSize = GEngine->GameViewport->Viewport->GetSizeXY(); // vtable +0x28
	const double CanvasW = canvasRect.Max.X - canvasRect.Min.X;
	const double CanvasH = canvasRect.Max.Y - canvasRect.Min.Y;
	const double HalfX = (double)ViewportSize.X * 0.5;
	const double HalfY = (double)ViewportSize.Y * 0.5;
	const float Aspect = (float)((double)ViewportSize.X / (double)ViewportSize.Y);
	const double EdgeX = (double)edgePercent * CanvasW;
	const double EdgeY = (double)edgePercent * CanvasH;
	const float Facing = (float)FVector::DotProduct(inLocation - mainActorPos, mainActorForward);
	const bool bBehind = Facing < 0.f;
	FVector2D Screen;
	if (!bBehind)
	{
		PC->ProjectWorldLocationToScreen(inLocation, Screen, false); // 0x143d30150
		Screen -= FVector2D(HalfX, HalfY);
		if (Screen.X >= canvasRect.Min.X - canvasRect.Max.X && Screen.X <= CanvasW && Screen.Y >= canvasRect.Min.Y - canvasRect.Max.Y && Screen.Y <= CanvasH)
		{
			// on screen: the centred position mapped into the canvas rect
			outScreenPosition.X = Screen.X / HalfX * CanvasW + canvasRect.Min.X;
			outScreenPosition.Y = Screen.Y / HalfY * (1.f / Aspect) * CanvasH + canvasRect.Min.Y;
			isOnCanvas = true;
			return;
		}
	}
	else
	{
		// behind: the point mirrored across the forward plane
		const double Mirror = (double)Facing + (double)Facing;
		PC->ProjectWorldLocationToScreen(inLocation - mainActorForward * Mirror, Screen, false);
		Screen -= FVector2D(HalfX, HalfY);
	}
	// off screen: clamp the direction to the edge box (EdgeX, EdgeY)
	const float Angle = FMath::Atan2((float)Screen.Y, (float)Screen.X); // 0x14303a3f0
	outRotationAngleDegrees = Angle * 57.295776f;
	const float Sin = FMath::Sin(Angle);
	const float Cos = FMath::Cos(Angle);
	const double Slope = (double)(Sin / Cos);
	FVector2D Edge = Sin > 0.f ? FVector2D(EdgeY / Slope, EdgeY) : FVector2D(-(EdgeY / Slope), -EdgeY);
	if (Edge.X > EdgeX)
	{
		Edge = FVector2D(EdgeX, Slope * EdgeX);
	}
	else if (Edge.X < -EdgeX)
	{
		Edge = FVector2D(-EdgeX, -(Slope * EdgeX));
	}
	else if (bBehind)
	{
		Edge.X = Cos > 0.f ? EdgeX : (Cos < 0.f ? -EdgeX : 0.0);
	}
	outRotationAngleDegrees = FMath::Atan2((float)Edge.Y, (float)Edge.X) * 57.29577951308232f;
	const double U = (CanvasW + Edge.X) / HalfX;
	const double V = (CanvasH + Edge.Y) / HalfY * (double)(1.f / Aspect);
	outScreenPosition.X = CanvasW * U;
	outScreenPosition.Y = CanvasH * V;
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
