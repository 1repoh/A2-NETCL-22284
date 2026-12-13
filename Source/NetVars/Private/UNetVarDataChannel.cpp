// @reconstructed
// NOTE: gm helper #1: SendData 0x144678060; this pass: ctor 0x1446a1e00, dtor 0x144650e30, ReceivedBunch 0x144672310, Tick 0x144679a80
// NOTE:   (the PendingSends consumer) and +0x78 IncomingData.
#include "UNetVarDataChannel.h"
#include "Serialization/MemoryWriter.h"
#include "Net/DataBunch.h"
#include "Engine/NetConnection.h"
#include "Engine/NetDriver.h"
#include "EngineLogs.h"

// UChannel's FName (ChName) changes size with WITH_CASE_PRESERVING_NAME, and the delegate grows with the race detector.
#if !WITH_CASE_PRESERVING_NAME && !UE_DETECT_DELEGATES_RACE_CONDITIONS
static_assert(STRUCT_OFFSET(UNetVarDataChannel, PendingSends) == 0x68 && STRUCT_OFFSET(UNetVarDataChannel, IncomingData) == 0x78
	&& STRUCT_OFFSET(UNetVarDataChannel, OnDataReceived) == 0x80 && sizeof(UNetVarDataChannel) == 0x90,
	"shipping +0x68 (0x144678060) / +0x78 (0x144672310) / +0x80 (0x14463ca90) / size 0x90 (reflection.json)");
#endif

// 0x1446a1e00 (InternalConstructor body)
UNetVarDataChannel::UNetVarDataChannel(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	IncomingData = new TArray<uint8>(); // Malloc 0x10, zeroed
	ChName = FName(TEXT("NetVarData"));  // +0x40 (FName ANSI ctor 0x14113a1b0, FNAME_Add)
}

// 0x144650e30 (the deleting variant also frees the object)
UNetVarDataChannel::~UNetVarDataChannel()
{
	OnDataReceived.Unbind();
	delete IncomingData; // frees the data, then the 0x10-byte TArray
	IncomingData = nullptr;
	// PendingSends' storage is freed by its own dtor (0x143d7e120); the chunk pointers left in it are not deleted (as in shipping).
}

// 0x144672310 (vtable slot 91)
void UNetVarDataChannel::ReceivedBunch( FInBunch& Bunch )
{
	// Connection (+0x28) -> Driver (+0x58) -> World (+0x180); nothing is read without a world.
	if (!Connection->Driver || !Connection->Driver->GetWorld())
	{
		return;
	}
	uint8 bIsLastChunk = 0;
	Bunch << bIsLastChunk; // FArchive fast path / Serialize(&b, 1) (vtable +0x170)
	// Append 0x1417c2370 (Buffer data + 1 = past the flag byte, (Num - Pos + 7) >> 3 bytes), then Pos = Num.
	IncomingData->Append(Bunch.GetData() + 1, (int32)Bunch.GetBytesLeft());
	Bunch.SetAtEnd();
	if (!bIsLastChunk)
	{
		return;
	}
	TArray<uint8>* Message = IncomingData; // ownership passes to the delegate target (FNetVarConnection::ReceiveData deletes it)
	IncomingData = new TArray<uint8>();    // Malloc 0x10, zeroed
	OnDataReceived.Execute(Message);       // instance vtable +0x58, no IsBound check
}

// 0x144679a80 (vtable slot 94)
void UNetVarDataChannel::Tick()
{
	Super::Tick(); // UChannel::Tick 0x143880280
	int32 NumSent = 0;
	if (PendingSends.Num() > 0)
	{
		while (Connection->IsNetReady(false)) // vtable +0x320
		{
			FOutBunch Bunch(this, false); // 0x1438584e0
			Bunch.bReliable = 1;          // byte +0x10C |= 0x10
			if (!Connection)
			{
				break;
			}
			TArray<uint8>* Chunk = PendingSends[NumSent];
			// (8 * MaxPacket (+0xA0) - MaxPacketHandlerBits (+0x130) - 565) / 8 bytes per bunch; the reliable budget is NumOutRec (+0x4C) + 2 +
			// the bunches this chunk needs, at most 409.
			const int32 MaxBunchBytes = (8 * Connection->MaxPacket - Connection->MaxPacketHandlerBits - 565) / 8;
			if (NumOutRec + 2 + Chunk->Num() / MaxBunchBytes > 409)
			{
				break;
			}
			Bunch.Serialize(Chunk->GetData(), Chunk->Num()); // 0x1411308b0
			if (Bunch.IsError())
			{
				// record 0x148023FF0 (NetVarDataChannel.cpp), verbosity 3 (Warning); category byte 0x149A05208 (engine-side, taken as LogNet).
				UE_LOG(LogNet, Warning, TEXT("Bunch error"));
				break;
			}
			SendBunch(&Bunch, false); // vtable +0x310
			++NumSent;
			if (NumSent >= PendingSends.Num())
			{
				break;
			}
		}
	}
	if (NumSent < PendingSends.Num())
	{
		if (NumSent > 0)
		{
			// RemoveAt 0x143d93f30 (the sent chunks are dropped from the queue without being deleted, as in shipping), then Shrink 0x140fb56b0.
			PendingSends.RemoveAt(0, NumSent, EAllowShrinking::No);
			PendingSends.Shrink();
		}
	}
	else
	{
		for (TArray<uint8>* Sent : PendingSends)
		{
			delete Sent;
		}
		PendingSends.Empty();
	}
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
