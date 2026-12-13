// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/Channel.h"
#include "NetVarsTypes.h"
#include "NetVarEndpoint.h"
#include "UNetVarDataChannel.generated.h"


// shipping size 0x90 (UChannel shipping size 0x68, so +0x68..+0x90 is native). vtable 0x1480215D8: overrides slot 0 (dtor 0x144650e30),
// slot 91 ReceivedBunch 0x144672310, slot 94 Tick 0x144679a80 (slot 95 is 0x140f9a580, `return false`).
UCLASS(Blueprintable, BlueprintType, Transient)
class NETVARS_API UNetVarDataChannel : public UChannel
{
	GENERATED_BODY()

public:
	// InternalConstructor 0x1446a1e00: UChannel ctor 0x1434a7a00, PendingSends empty, IncomingData = new empty TArray (Malloc 0x10),
	// OnDataReceived unbound, ChName (+0x40) = FName("NetVarData").
	UNetVarDataChannel(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	// 0x144650e30: unbinds OnDataReceived, deletes IncomingData, frees the PendingSends storage (the queued chunks themselves are not deleted).
	virtual ~UNetVarDataChannel() override;

	// 0x144672310: one received chunk: [bIsLastChunk byte][payload]. The payload is appended to IncomingData; on the last chunk the
	// assembled message is handed to OnDataReceived (no IsBound check) and a new buffer is started.
	virtual void ReceivedBunch( FInBunch& Bunch ) override;
	// 0x144679a80: UChannel::Tick, then sends the queued chunks as reliable bunches while the connection is ready.
	virtual void Tick() override;

	// (gm helper #1) 0x144678060: bound to FNetVarConnection::SendData (BindUObject 0x14463cb20). Splits Data into 5000-byte chunks, each
	// prefixed with an "is last chunk" byte, queues them in PendingSends and deletes Data. Name inferred.
	void SendData(TArray<uint8>* Data);

	// Non-reflected native layout (gm helper #1; offsets asserted in UNetVarDataChannel.cpp).
	TArray<TArray<uint8>*> PendingSends;   // +0x68 chunks queued by SendData 0x144678060, sent and dropped by Tick 0x144679a80
	TArray<uint8>* IncomingData = nullptr; // +0x78 the message being reassembled by ReceivedBunch (heap TArray, Malloc 0x10)
	FNetVarDataDelegate OnDataReceived;    // +0x80 bound raw to FNetVarConnection::ReceiveData 0x144670150 (0x14463ca90)
};
