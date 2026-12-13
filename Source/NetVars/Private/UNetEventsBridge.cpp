// @reconstructed
// NOTE: Done: ctor (0x144641ba0), BeginPlay (0x144656580), EndPlay (0x144662e70), all 7 RPC _Implementation virtuals (slots 149-155), TriggerEventOnServer_Param_API (0x14467a230).
// NOTE: Slot map (from the exec thunks): 149 TriggerServerPromise, 150 TriggerEventOnServer_Param, 151 _Param_Fractured, 152 TriggerEventOnServer,
// NOTE:   153 RecieveServerPromise, 154 InvokeEventOnClient_Param, 155 InvokeEventOnClient. vtables.json lists slots 156-163 too; those are past the end of this vtable.
// NOTE: RecieveServerPromise takes UNetEventsManager::PendingPromisesLock with AcquireSRWLockShared (a READ lock) although it removes from the map. Kept as in the binary.
// NOTE: TriggerServerPromise: the lambda body 0x14464f730 calls FromBridge->RecieveServerPromise(EventID, Data) via ProcessEvent. Its capture block reads
// NOTE:   [rcx]->ptr, [rcx+8] FString*, [rcx+0x10] TArray*, which doesn't match the heap closure layout built in 0x14467a6d0 (this, FString, TArray, FromBridge). Verify.
// NOTE: BeginPlay calls AddUnique(this) on otherBridges twice in the binary (once out of line 0x1410f61e0, once inlined). Kept.
// NOTE: bClientEventsEnabled (+0xB0) writer not found yet.
#include "UNetEventsBridge.h"
#include "UNetEventsManager.h"
#include "Async/Async.h"
#include "Engine/World.h"
#include "Serialization/MemoryReader.h"

// 0x144641ba0 (FObjectInitializer::Get() -> default ctor)
UNetEventsBridge::UNetEventsBridge()
{
	bClientEventsEnabled = false;
	PrimaryComponentTick.bCanEverTick = false;
}

// slot 118 0x144656580
void UNetEventsBridge::BeginPlay()
{
	Super::BeginPlay();

	myManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	myManager->otherBridges.AddUnique(this);
	myManager->otherBridges.AddUnique(this);
}

// slot 119 0x144662e70
void UNetEventsBridge::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (myManager)
	{
		myManager->otherBridges.Remove(this);
	}
}

// slot 155 0x14466a200 (native thunk 0x14467ea50)
void UNetEventsBridge::InvokeEventOnClient_Implementation(const FString& eventID)
{
	if (bClientEventsEnabled)
	{
		myManager->TriggerEvent(eventID);
	}
}

// slot 154 0x14466a220 (native thunk 0x14467eaf0)
void UNetEventsBridge::InvokeEventOnClient_Param_Implementation(const FString& eventID, const TArray<uint8>& Data)
{
	if (bClientEventsEnabled)
	{
		myManager->TriggerEvent(eventID, Data);
	}
}

// slot 153 0x1446724b0 (native thunk 0x14467f460)
void UNetEventsBridge::RecieveServerPromise_Implementation(const FString& eventID, const TArray<uint8>& Data)
{
	TArray<uint8> Payload = Data;
	FMemoryReader Reader(Payload);
	FGuid PromiseID;
	Reader << PromiseID;

	myManager->PendingPromisesLock.ReadLock();
	if (myManager->PendingPromises.Contains(PromiseID))
	{
		TPromise<TArray<uint8>> Promise = MoveTemp(myManager->PendingPromises[PromiseID]);
		myManager->PendingPromises.Remove(PromiseID);
		myManager->PendingPromisesLock.ReadUnlock();
		Promise.SetValue(Payload);
	}
	else
	{
		myManager->PendingPromisesLock.ReadUnlock();
	}
}

// slot 152 0x14467a210 (native thunk 0x14467fc60)
void UNetEventsBridge::TriggerEventOnServer_Implementation(const FString& eventID)
{
	if (myManager)
	{
		myManager->TriggerEvent(eventID);
	}
}

// slot 150 0x14467a6b0 (native thunk 0x14467fd00)
void UNetEventsBridge::TriggerEventOnServer_Param_Implementation(const FString& eventID, const TArray<uint8>& Data)
{
	if (myManager)
	{
		myManager->TriggerEvent(eventID, Data);
	}
}

// native thunk 0x14467fe00, body 0x14467a230
void UNetEventsBridge::TriggerEventOnServer_Param_API(const FString& eventID, const TArray<uint8>& Data)
{
	TArray<uint8> Payload = Data;

	if (Payload.Num() <= 5000)
	{
		FNetEventFracturedPacket Packet;
		Packet.EventID = eventID;
		Packet.Data = Payload;
		Packet.bIsLastPacket = true;
		FracturedPacketQueue.Enqueue(MoveTemp(Packet));
	}
	else
	{
		bool bIsLastPacket = false;
		int32 Offset = 0;
		do
		{
			const int32 NextOffset = Offset + 5000;
			if (NextOffset >= Payload.Num())
			{
				bIsLastPacket = true;
			}

			FNetEventFracturedPacket Packet;
			Packet.EventID = eventID;
			Packet.bIsLastPacket = bIsLastPacket;
			const int32 ChunkSize = FMath::Min(Payload.Num() - Offset, 5000);
			Packet.Data.Append(Payload.GetData() + Offset, ChunkSize);

			if (this != nullptr)
			{
				FracturedPacketQueue.Enqueue(MoveTemp(Packet));
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("We would have crashed here, but we didn't. This should be fixed at the root."));
			}

			Offset = NextOffset;
		}
		while (Offset < Payload.Num());
	}

	SendQueuedFracturedPackets();
}

// slot 151 0x14467a5e0 (native thunk 0x14467ff00)
void UNetEventsBridge::TriggerEventOnServer_Param_Fractured_Implementation(const FString& eventID, const TArray<uint8>& Data, bool IsLastPacket)
{
	FracturedReceiveBuffer.Append(Data);

	if (IsLastPacket && myManager)
	{
		myManager->TriggerEvent(eventID, FracturedReceiveBuffer);
		FracturedReceiveBuffer.Empty();
	}
}

// slot 149 0x14467a6d0 (native thunk 0x144680040)
void UNetEventsBridge::TriggerServerPromise_Implementation(UNetEventsBridge* FromBridge, const FString& eventID, const TArray<uint8>& Data)
{
	FString EventIDCopy = eventID;
	TArray<uint8> DataCopy = Data;

	// 0x140fa1a10 = AsyncTask(ENamedThreads::Type(255) = AnyThread, TUniqueFunction<void()>)
	AsyncTask(ENamedThreads::AnyThread, [this, EventIDCopy, DataCopy, FromBridge]()
	{
		FromBridge->RecieveServerPromise(EventIDCopy, DataCopy);
	});
}

// 0x144655140
void UNetEventsBridge::SendQueuedFracturedPackets()
{
	// Reconstructed offline from the disassembly (IDA was down).
	while (!FracturedPacketQueue.IsEmpty())
	{
		const FNetEventFracturedPacket* Packet = FracturedPacketQueue.Peek();
		TriggerEventOnServer_Param_Fractured(Packet->EventID, Packet->Data, Packet->bIsLastPacket);
		FracturedPacketQueue.Pop();
	}
}
