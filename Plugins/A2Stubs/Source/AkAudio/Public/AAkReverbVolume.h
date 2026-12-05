// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "GameFramework/Volume.h"
#include "AAkReverbVolume.generated.h"

class UAkAuxBus;
class UAkLateReverbComponent;

// shipping size 0x308
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API AAkReverbVolume : public AVolume
{
	GENERATED_BODY()

public:
	UPROPERTY()
	bool bEnabled = false; // 0x02D0
	UPROPERTY()
	TObjectPtr<UAkAuxBus> AuxBus; // 0x02D8
	UPROPERTY()
	FString AuxBusName; // 0x02E0
	UPROPERTY()
	float SendLevel = 0.f; // 0x02F0
	UPROPERTY()
	float FadeRate = 0.f; // 0x02F4
	UPROPERTY()
	float Priority = 0.f; // 0x02F8
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAkLateReverbComponent> LateReverbComponent; // 0x0300

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
