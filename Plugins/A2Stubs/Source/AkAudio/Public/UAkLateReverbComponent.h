// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Components/SceneComponent.h"
#include "UAkLateReverbComponent.generated.h"

class UAkAcousticTextureSetComponent;
class UAkAuxBus;

// shipping size 0x2C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API UAkLateReverbComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnable = false; // 0x0230
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SendLevel = 0.f; // 0x0234
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float FadeRate = 0.f; // 0x0238
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Priority = 0.f; // 0x023C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool AutoAssignAuxBus = false; // 0x0240
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UAkAuxBus> AuxBus; // 0x0248
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString AuxBusName; // 0x0250
	UPROPERTY()
	TObjectPtr<UAkAuxBus> AuxBusManual; // 0x0268

	UFUNCTION(BlueprintCallable, Category="A2")
	void AssociateAkTextureSetComponent(UAkAcousticTextureSetComponent* textureSetComponent); // thunk 0x145250590
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAutoAssignAuxBus(bool bInEnable); // thunk 0x1452509b0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
