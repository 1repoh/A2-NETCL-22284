// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "GameFramework/Actor.h"
#include "AAkSpotReflector.generated.h"

class AActor;
class UAkAcousticTexture;
class UAkAuxBus;

// shipping size 0x2D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API AAkSpotReflector : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UAkAuxBus> EarlyReflectionAuxBus; // 0x0298
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString EarlyReflectionAuxBusName; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UAkAcousticTexture> AcousticTexture; // 0x02B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float DistanceScalingFactor = 0.f; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Level = 0.f; // 0x02BC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool SameRoomOnly = false; // 0x02C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool EnableRoomOverride = false; // 0x02C1
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<AActor> RoomOverride; // 0x02C8

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
