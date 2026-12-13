// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AHeartBallExclusionVolume.generated.h"

class AActor;
class UShapeComponent;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AHeartBallExclusionVolume : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UShapeComponent> defaultVolume; // 0x0298

	UFUNCTION()
	void OnVolumeBeginOverlap(AActor* ThisActor, AActor* OtherActor); // thunk 0x14532cc70
	UFUNCTION()
	void OnVolumeEndOverlap(AActor* ThisActor, AActor* OtherActor); // thunk 0x14532cd40

	virtual void BeginPlay() override; // slot 114, 0x1453ddf20

	AHeartBallExclusionVolume(); // 0x1453d6eb0
};
