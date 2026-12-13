// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "UObject/NoExportTypes.h"
#include "UPlatformComponent.generated.h"


// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UPlatformComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector startPos; // 0x0230
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector endPos; // 0x0248
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float speed = 0.f; // 0x0260

	// ---- Non-reflected members (mc helper #31, from ctor 0x1453d8370, BeginPlay 0x1453df280, TickComponent 0x1453fd330). Names INFERRED. ----
	float Alpha = 0.f;            // shipping +0x264 ping-pong position 0..1 between WorldStartPos and WorldEndPos (ctor 0)
	bool bMovingForward = true;   // shipping +0x268 direction of Alpha (ctor 1); +0x269..+0x26F alignment padding
	FVector WorldStartPos;        // shipping +0x270 startPos in world space (BeginPlay)
	FVector WorldEndPos;          // shipping +0x288 endPos in world space (BeginPlay)

	UPlatformComponent(); // 0x1453d8370

	virtual void BeginPlay() override; // slot 118, 0x1453df280
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1453fd330
};
