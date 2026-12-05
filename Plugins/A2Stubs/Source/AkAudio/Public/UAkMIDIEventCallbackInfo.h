// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkEventCallbackInfo.h"
#include "UAkMIDIEventCallbackInfo.generated.h"


// shipping size 0x48
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkMIDIEventCallbackInfo : public UAkEventCallbackInfo
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetCc(FAkMidiCc& AsCc); // thunk 0x14524c190
	UFUNCTION(BlueprintCallable, Category="A2")
	uint8 GetChannel(); // thunk 0x14524c240
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetChannelAftertouch(FAkMidiChannelAftertouch& AsChannelAftertouch); // thunk 0x14524c270
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetGeneric(FAkMidiGeneric& AsGeneric); // thunk 0x14524c320
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetNoteAftertouch(FAkMidiNoteAftertouch& AsNoteAftertouch); // thunk 0x14524c3d0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetNoteOff(FAkMidiNoteOnOff& AsNoteOff); // thunk 0x14524c480
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetNoteOn(FAkMidiNoteOnOff& AsNoteOn); // thunk 0x14524c530
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetPitchBend(FAkMidiPitchBend& AsPitchBend); // thunk 0x14524c5e0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetProgramChange(FAkMidiProgramChange& AsProgramChange); // thunk 0x14524c690
	UFUNCTION(BlueprintCallable, Category="A2")
	EAkMidiEventType GetType(); // thunk 0x14524c740

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
