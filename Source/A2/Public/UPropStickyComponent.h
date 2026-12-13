// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "Engine/EngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UPropStickyComponent.generated.h"

class AActor;
class UPropMovementComponent;

// shipping size 0x370
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UPropStickyComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPropStickyComponent(); // ctor 0x14540e160
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool stickOnRelease = false; // 0x0230
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool stickOnCollision = false; // 0x0231
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool directionalStickOnCollision = false; // 0x0232
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool snapRotation = false; // 0x0233
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FTransform stickyAnchorPoint; // 0x0240
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FTransform stickyRayStartPoint; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FTransform stickyRayEndPoint; // 0x0300
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<ECollisionChannel> stickyTraceChannel; // 0x0360

	UFUNCTION()
	void MoveSafely(AActor* actor, UPropMovementComponent* movement, const FVector& position, const FRotator& rotation); // thunk 0x145339810
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReceiveCollision(); // thunk 0x145339e80
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReceiveRelease(); // thunk 0x145339ec0
	UFUNCTION()
	void StopMotion(AActor* actor, UPropMovementComponent* movement); // thunk 0x14533a970
};
