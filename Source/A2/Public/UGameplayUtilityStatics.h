// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UObject/NoExportTypes.h"
#include "UGameplayUtilityStatics.generated.h"

class APlayerRenderer;
class UA2GameInstance;
class UObject;
class UWorld;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class A2_API UGameplayUtilityStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static void FindCanvasEdgeLocationForWorldLocation(UObject* worldContextObject, const FVector& mainActorPos, const FVector& mainActorForward, const FVector& inLocation, const FBox2D& canvasRect, const float edgePercent, FVector2D& outScreenPosition, float& outRotationAngleDegrees, bool& isOnCanvas); // thunk 0x14531e110
	UFUNCTION(BlueprintPure, Category="A2")
	static int32 GetMinDesiredSkeletalMeshLODLevel(APlayerRenderer* PlayerRenderer, const FVector& BoundsOrigin, const float BoundsRadius); // thunk 0x14531e540
	UFUNCTION(BlueprintPure, Category="A2")
	static int32 GetMinDesiredSkeletalMeshLODLevelWithGameInstance(UA2GameInstance* GameInstance, APlayerRenderer* PlayerRenderer, const FVector& BoundsOrigin, const float BoundsRadius); // thunk 0x14531e660
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsRunningSimulate(UWorld* World); // thunk 0x14531ef40
};
