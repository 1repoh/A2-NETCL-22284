// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AkAudioInputComponent.h"
#include "UVoipInputComponent.generated.h"

class UAkAudioEvent;
class UAkRtpc;

// shipping size 0x4A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UVoipInputComponent : public UAkAudioInputComponent
{
	GENERATED_BODY()

public:
	UVoipInputComponent(const FObjectInitializer& ObjectInitializer); // ctor 0x145360d40
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> VoipVolumeRTPC; // 0x0468
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopVoipEvent; // 0x0470

	// UAkComponent / UAkAudioInputComponent overrides (plain virtuals)
	virtual void BeginPlay() override;                                                        // slot 118, 0x1453644d0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;                  // slot 119, 0x14536ef50
	virtual bool FillSamplesBuffer(uint32 NumChannels, uint32 NumSamples, float** BufferToFill) override; // slot 200, 0x14536f210
	virtual void GetChannelConfig(AkAudioFormat& AudioFormat) override;                       // slot 201, 0x14536ffe0

	// Native state (plain members, shipping offsets). The ring buffer has the layout of Audio::TCircularAudioBuffer<float>
	// (InternalBuffer, Capacity, ReadCounter, WriteCounter); its producer (the voice chat capture) is not part of this class.
	FThreadSafeCounter bVoipActive;      // +0x478 (read / cleared with interlocked ops; non-zero = keep the Wwise input alive)
	TArray<float> VoipSamples;           // +0x480
	uint32 VoipSamplesCapacity = 0;      // +0x490
	FThreadSafeCounter VoipReadCounter;  // +0x494
	FThreadSafeCounter VoipWriteCounter; // +0x498
};
