#include "UAkMIDIEventCallbackInfo.h"

// native thunk 0x14524c190
bool UAkMIDIEventCallbackInfo::GetCc(FAkMidiCc& AsCc)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14524c240
uint8 UAkMIDIEventCallbackInfo::GetChannel()
{
	// TODO: reconstruct from IDA
	return uint8();
}

// native thunk 0x14524c270
bool UAkMIDIEventCallbackInfo::GetChannelAftertouch(FAkMidiChannelAftertouch& AsChannelAftertouch)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14524c320
bool UAkMIDIEventCallbackInfo::GetGeneric(FAkMidiGeneric& AsGeneric)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14524c3d0
bool UAkMIDIEventCallbackInfo::GetNoteAftertouch(FAkMidiNoteAftertouch& AsNoteAftertouch)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14524c480
bool UAkMIDIEventCallbackInfo::GetNoteOff(FAkMidiNoteOnOff& AsNoteOff)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14524c530
bool UAkMIDIEventCallbackInfo::GetNoteOn(FAkMidiNoteOnOff& AsNoteOn)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14524c5e0
bool UAkMIDIEventCallbackInfo::GetPitchBend(FAkMidiPitchBend& AsPitchBend)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14524c690
bool UAkMIDIEventCallbackInfo::GetProgramChange(FAkMidiProgramChange& AsProgramChange)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14524c740
EAkMidiEventType UAkMIDIEventCallbackInfo::GetType()
{
	// TODO: reconstruct from IDA
	return EAkMidiEventType();
}


#include "UObject/LinkerLoad.h"
void UAkMIDIEventCallbackInfo::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}
