// @reconstructed
// NOTE: Overrides from the vtable: BeginPlay (118), EndPlay (119), FillSamplesBuffer (200), GetChannelConfig (201). Slot 198 is the
// NOTE: parent's (0x145280bd0). The sample ring buffer is only consumed here.
// TODO(vivox): the producer that pushes decoded voice samples into VoipSamples and sets bVoipActive is the Vivox integration.
#include "UVoipInputComponent.h"

// slot 118, 0x1453644d0: the base BeginPlay (0x14526ff60), then PostAssociatedAudioInputEvent (vtable slot 199).
void UVoipInputComponent::BeginPlay()
{
	Super::BeginPlay();
	PostAssociatedAudioInputEvent();
}

// slot 119, 0x14536ef50: the active flag is cleared (interlocked), then the base EndPlay (0x1437d4200).
void UVoipInputComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	bVoipActive.Set(0);
	Super::EndPlay(EndPlayReason);
}

// slot 200, 0x14536f210: frames are filled sample by sample, channel by channel, from the ring buffer (0 once it runs dry). The return
// value keeps the Wwise audio input alive while the active flag is set.
bool UVoipInputComponent::FillSamplesBuffer(uint32 NumChannels, uint32 NumSamples, float** BufferToFill)
{
	for (uint32 Sample = 0; Sample < NumSamples; ++Sample)
	{
		for (uint32 Channel = 0; Channel < NumChannels; ++Channel)
		{
			const uint32 Read = (uint32)VoipReadCounter.GetValue();
			const uint32 Write = (uint32)VoipWriteCounter.GetValue();
			const uint32 Available = Write < Read ? VoipSamplesCapacity - Read + Write : Write - Read;
			if (Available != 0)
			{
				const float Value = VoipSamples.GetData()[VoipReadCounter.GetValue()];
				VoipReadCounter.Set((int32)(((uint32)VoipReadCounter.GetValue() + 1) % VoipSamplesCapacity));
				BufferToFill[Channel][Sample] = Value;
			}
			else
			{
				BufferToFill[Channel][Sample] = 0.f;
			}
		}
	}
	return bVoipActive.GetValue() != 0;
}

// slot 201, 0x14536ffe0: 48 kHz stereo (standard channel config, mask 3).
void UVoipInputComponent::GetChannelConfig(AkAudioFormat& AudioFormat)
{
	AudioFormat.uSampleRate = 48000;
	AudioFormat.channelConfig.SetStandard(AK_SPEAKER_SETUP_STEREO);
}

// ctor 0x145360d40 (shipping; UAkAudioInputComponent() first)
UVoipInputComponent::UVoipInputComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bVoipActive.Set(1); // +0x478 = 1
	// Ring buffer sized twice by an inlined helper (capacity = N, counters reset, Num = 0, then N zeroed samples):
	// first N = 1, then N = 16385.
	VoipSamplesCapacity = 16385; // +0x490
	VoipReadCounter.Reset();     // +0x494
	VoipWriteCounter.Reset();    // +0x498
	VoipSamples.Reset();
	VoipSamples.AddZeroed(VoipSamplesCapacity);
	// NOTE: between the two resizes shipping also stores 0 to +0x24C (inside the Wwise UAkComponent base); no matching member identified.
}
