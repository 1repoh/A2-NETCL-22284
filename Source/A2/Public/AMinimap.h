// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AMinimap.generated.h"

class AActor;
class UMaterialInstanceDynamic;
class UPrimitiveComponent;

// shipping size 0x390
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AMinimap : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	bool bShowBalls = false; // 0x0298
	UPROPERTY(EditAnywhere, Category="A2")
	bool bRegionOnly = false; // 0x0299
	UPROPERTY(EditAnywhere, Category="A2")
	FVector RegionCenter; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	FQuat RegionOrientation; // 0x02C0
	UPROPERTY(EditAnywhere, Category="A2")
	FVector RegionSize; // 0x02E0
	UPROPERTY()
	TArray<TObjectPtr<AActor>> PlayerRenderers; // 0x02F8
	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> PlayerMaterials; // 0x0308
	UPROPERTY()
	TArray<TObjectPtr<AActor>> BallRenderers; // 0x0318
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> PlayerRendererBP; // 0x0328
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> BallRendererBP; // 0x0330
	UPROPERTY(EditAnywhere, Category="A2")
	float EntityScale = 0.f; // 0x0338
	UPROPERTY(EditAnywhere, Category="A2")
	bool bShowReplays = false; // 0x033C

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14532c680
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14532cb10
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayersHidden(bool bHidePlayers); // thunk 0x14532d310

	AMinimap(const FObjectInitializer& ObjectInitializer); // 0x1453d6fa0

	// 0x1453f67a0: places the pooled player / ball renderers from the replay frames (live, or every playback with bShowReplays)
	void UpdateMinimap();
	FReplayFrame LiveFrame; // shipping +0x340 (non-reflected; GetLiveFrame target)
	virtual void BeginPlay() override;               // slot 114, 0x1453de180
	virtual void Tick(float DeltaSeconds) override;  // slot 158, 0x1453f9150
};
