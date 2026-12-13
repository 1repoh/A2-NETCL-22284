// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "Components/TimelineComponent.h"
#include "UASimpleTimelineComponent.generated.h"


// shipping size 0x148
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UASimpleTimelineComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float duration = 0.f; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bManualTick = false; // 0x00AC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bDebug = false; // 0x00AD

	UFUNCTION(BlueprintPure, Category="A2")
	float GetAlpha() const; // thunk 0x14530f100
	UFUNCTION(BlueprintPure, Category="A2")
	float GetPlaybackPos() const; // thunk 0x14530f200
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayBw(); // thunk 0x14530f830
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayFw(); // thunk 0x14530f850
	UFUNCTION(BlueprintCallable, Category="A2")
	void TickManual(float DeltaTime); // thunk 0x1453104c0

	// ctor 0x1453d7e30 (FObjectInitializer::Get() form = default ctor)
	UASimpleTimelineComponent();

	virtual void BeginPlay() override; // slot 118, 0x1453de870
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1453fc450

	// Non-reflected members (shipping offsets).
	uint8 Pad_00AE[2]; // shipping +0xAE
	FTimeline Timeline; // shipping +0xB0 (0x98 B)
};
