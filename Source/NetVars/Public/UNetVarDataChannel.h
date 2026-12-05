// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/Channel.h"
#include "NetVarsTypes.h"
#include "NetVarEndpoint.h"
#include "UNetVarDataChannel.generated.h"


// shipping size 0x90 (UChannel shipping size 0x68, so +0x68..+0x90 is native)
UCLASS(Blueprintable, BlueprintType, Transient)
class NETVARS_API UNetVarDataChannel : public UChannel
{
	GENERATED_BODY()

public:

	// engine pure virtuals (bodies to reconstruct)
	virtual void ReceivedBunch( FInBunch& Bunch ) override;

	// (gm helper #1) 0x144678060: bound to FNetVarConnection::SendData (BindUObject 0x14463cb20). Splits Data into 5000-byte chunks, each
	// prefixed with an "is last chunk" byte, queues them in PendingSends and deletes Data. Name inferred.
	void SendData(TArray<uint8>* Data);

	// Non-reflected native layout (gm helper #1; offsets asserted in UNetVarDataChannel.cpp).
	TArray<TArray<uint8>*> PendingSends;   // +0x68 chunks queued by SendData 0x144678060 (TODO(ida): the consumer is not identified)
	uint8 Unknown78[0x08] = {};            // +0x78 TODO(ida 0x144678060): not used by the reconstructed code
	FNetVarDataDelegate OnDataReceived;    // +0x80 bound raw to FNetVarConnection::ReceiveData 0x144670150 (0x14463ca90)
};
