// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Components/SceneComponent.h"
#include "Engine/EngineTypes.h"
#include "UAkPortalComponent.generated.h"

class UPrimitiveComponent;

// shipping size 0x420
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API UAkPortalComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bDynamic = false; // 0x0230
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	AkAcousticPortalState InitialState; // 0x0231
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float InitialOcclusion = 0.f; // 0x0234
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ObstructionRefreshInterval = 0.f; // 0x0238
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<ECollisionChannel> ObstructionCollisionChannel; // 0x023C

	UFUNCTION(BlueprintCallable, Category="A2")
	void DisablePortal(); // thunk 0x145240600
	UFUNCTION(BlueprintCallable, Category="A2")
	void EnablePortal(); // thunk 0x145240640
	UFUNCTION(BlueprintPure, Category="A2")
	AkAcousticPortalState GetCurrentState() const; // thunk 0x145240930
	UFUNCTION(BlueprintPure, Category="A2")
	float GetPortalOcclusion() const; // thunk 0x145240990
	UFUNCTION(BlueprintPure, Category="A2")
	UPrimitiveComponent* GetPrimitiveParent() const; // thunk 0x1452409c0
	UFUNCTION(BlueprintPure, Category="A2")
	bool PortalPlacementValid() const; // thunk 0x145240ae0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetDynamic(bool bInDynamic); // thunk 0x145241af0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPortalOcclusion(float InPortalOcclusion); // thunk 0x145241fc0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
