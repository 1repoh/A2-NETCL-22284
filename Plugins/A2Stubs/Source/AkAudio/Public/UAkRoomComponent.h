// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkGameObject.h"
#include "UAkRoomComponent.generated.h"

class AActor;
class UAkAcousticTextureSetComponent;
class UPrimitiveComponent;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API UAkRoomComponent : public UAkGameObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnable = false; // 0x0240
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bDynamic = false; // 0x0241
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Priority = 0.f; // 0x0244
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float WallOcclusion = 0.f; // 0x0248
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AuxSendLevel = 0.f; // 0x024C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool AutoPost = false; // 0x0250
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableReverbZone = false; // 0x0251
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<AActor> ParentRoomActor; // 0x0258
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FString ParentRoomName; // 0x0260
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TransitionRegionWidth = 0.f; // 0x0270
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UAkAcousticTextureSetComponent> GeometryComponent; // 0x0280
	UPROPERTY()
	TWeakObjectPtr<UAkRoomComponent> ParentRoom; // 0x02E0

	UFUNCTION(BlueprintPure, Category="A2")
	UPrimitiveComponent* GetPrimitiveParent() const; // thunk 0x1452507e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveReverbZone(); // thunk 0x145250990
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAuxSendLevel(float InAuxSendLevel); // thunk 0x145250a40
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetDynamic(bool bInDynamic); // thunk 0x145250ac0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnable(bool bInEnable); // thunk 0x145250b50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnableReverbZone(bool bInEnableReverbZone); // thunk 0x145250be0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGeometryComponent(UAkAcousticTextureSetComponent* textureSetComponent); // thunk 0x145250c70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetReverbZone(const UAkRoomComponent* InParentRoom, float InTransitionRegionWidth); // thunk 0x145250d00
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTransmissionLoss(float InTransmissionLoss); // thunk 0x145250e70
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateParentRoomActor(AActor* InParentRoomActor); // thunk 0x145250ef0
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateTransitionRegionWidth(float InTransitionRegionWidth); // thunk 0x145250f80

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
