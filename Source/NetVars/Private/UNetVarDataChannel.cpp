// @reconstructed
// NOTE: gm helper #1: SendData 0x144678060 done; native members +0x68 PendingSends, +0x80 OnDataReceived. Left: ReceivedBunch (stub), the
// NOTE:   PendingSends consumer, +0x78.
#include "UNetVarDataChannel.h"
#include "Serialization/MemoryWriter.h"

// UChannel's FName (ChName) changes size with WITH_CASE_PRESERVING_NAME, and the delegate grows with the race detector.
#if !WITH_CASE_PRESERVING_NAME && !UE_DETECT_DELEGATES_RACE_CONDITIONS
static_assert(STRUCT_OFFSET(UNetVarDataChannel, PendingSends) == 0x68 && STRUCT_OFFSET(UNetVarDataChannel, OnDataReceived) == 0x80
	&& sizeof(UNetVarDataChannel) == 0x90, "shipping +0x68 (0x144678060) / +0x80 (0x14463ca90) / size 0x90 (reflection.json)");
#endif

// engine pure virtual
void UNetVarDataChannel::ReceivedBunch( FInBunch& Bunch )
{
	// TODO: reconstruct from IDA
}

// 0x144678060
void UNetVarDataChannel::SendData(TArray<uint8>* Data)
{
	uint8 bIsLastChunk = 0; // set once before the loop; never reset (0x144678088)
	for (int32 Offset = 0; Offset < Data->Num(); Offset += 5000)
	{
		if (Offset + 5000 >= Data->Num())
		{
			bIsLastChunk = 1;
		}
		// Destruction order in shipping: the writer (0x141121ef0) before the chunk is freed on the failure path, i.e. a TUniquePtr declared
		// before the writer and released on success.
		TUniquePtr<TArray<uint8>> Chunk(new TArray<uint8>()); // operator new 0x10, zeroed
		FMemoryWriter Writer(*Chunk); // 0x141121be0, SetIsSaving(true) 0x141125660, SetIsPersistent(false) (vtable +0xF0)
		Writer << bIsLastChunk;
		const int32 ChunkSize = FMath::Min(Data->Num() - Offset, 5000);
		Chunk->Append(Data->GetData() + Offset, ChunkSize);
		if (this) // shipping tests the object pointer itself (0x1446781d6)
		{
			PendingSends.Add(Chunk.Release());
		}
		else
		{
			// verbosity 2 (Error), record 0x148024060: NetVars\Private\Networking\NetVarDataChannel.cpp:155
			UE_LOG(LogTemp, Error, TEXT("We would have crashed here, but we didn't. This should be fixed at the root."));
		}
	}
	delete Data; // 0x14467828c
}
