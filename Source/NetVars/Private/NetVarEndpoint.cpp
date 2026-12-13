// @reconstructed
// NOTE: gm helper #1 (Theo-approved "NetVars server endpoint"): FNetVarConnection (0xA0), FNetVarEndpoint base (0x70), FNetVarServerEndpoint (0xE0),
// NOTE:   FNetVarClientEndpoint (0x78). Done: AddConnection 0x144652260 (array/map + the six lambda binds), RemoveConnection 0x144675540, endpoint
// NOTE:   dtors 0x1446509a0 / 0x144650700 (explicit parts), connection receive 0x144670150 (byte count, reader, type byte, delete).
// NOTE: (gm helper #1's open list is closed: receive cases, handlers and the +0x10 map by mc helper #52; slots 13/14 by bin0 #14 / mc #48.)
// NOTE:   Type and member names are inferred; delegate parameter types of the message delegates are inferred.
// NOTE: bin0 helper #14: batch/op types (NetVarEndpoint.h) and ApplyBatch (slot 13) for both endpoints: 0x1446710a0 / 0x144671050 ->
// NOTE:   UNetVarSystem::ApplyMessages 0x144654780.
// NOTE: mc helper #48: SendBatch (slot 14) for both endpoints (0x144678870 / 0x1446784e0), the connection send 0x1446782d0 (SendMessage), the
// NOTE:   message types 3/4/5/6 with their serializers (0x14464f660 / f490 / inline / f560) and the op writers 0x144662580 / 0x1446623c0 / kind 2.
// NOTE: (mc helper #52) Receive side: the seven ReceiveData cases, handlers 7..11 (0x144656800 / 0x144663600 / 0x144655360 / 0x1446776b0 /
// NOTE:   0x144672c90; slot 12 and the other defaults are 0x144672d40 = destroy Msg), IncomingBatches (+0x10), the op readers 0x14465ae90 / 0x14465a8d0.
#include "NetVarEndpoint.h"
#include "UNetVarSystem.h" // ApplyBatch -> UNetVarSystem::ApplyMessages
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"

static_assert(STRUCT_OFFSET(FNetVarMessage, Code) == 0x08 && sizeof(FNetVarMessage) == 0x10, "shipping message {vtable, +0x08} (0x144670258)");
static_assert(STRUCT_OFFSET(FNetVarConnection, Unknown00) == 0x00 && STRUCT_OFFSET(FNetVarConnection, PlayerController) == 0x10
	&& STRUCT_OFFSET(FNetVarConnection, OnMessage0) == 0x18, "shipping connection +0x00/+0x10/+0x18 (0x14464d7f0, 0x1453f2281)");
// Non-shipping builds enable the delegate race detector (UE_DETECT_DELEGATES_RACE_CONDITIONS), which makes each TDelegate larger than 0x10.
#if !UE_DETECT_DELEGATES_RACE_CONDITIONS
static_assert(STRUCT_OFFSET(FNetVarConnection, OnMessage1) == 0x28 && STRUCT_OFFSET(FNetVarConnection, OnMessage2) == 0x38
	&& STRUCT_OFFSET(FNetVarConnection, OnMessage3) == 0x48 && STRUCT_OFFSET(FNetVarConnection, OnMessage4) == 0x58
	&& STRUCT_OFFSET(FNetVarConnection, OnMessage5) == 0x68 && STRUCT_OFFSET(FNetVarConnection, OnMessage6) == 0x78
	&& STRUCT_OFFSET(FNetVarConnection, SendData) == 0x88 && STRUCT_OFFSET(FNetVarConnection, BytesReceived) == 0x98,
	"shipping connection delegates (0x144652260, 0x144670150, 0x14464d7f0)");
static_assert(sizeof(FNetVarConnection) == 0xA0, "shipping operator new 0xA0 (0x1453f21e0)");
#endif
static_assert(sizeof(TSetElement<TPair<uint64, TUniquePtr<FNetVarIncomingBatch>>>) == 24 && sizeof(FNetVarIncomingBatch) == 8
	&& sizeof(FNetVarSnapshotOverride) == 32, "shipping strides (0x144663600, Malloc 8 in 0x144656800, 0x144643be0) (mc helper #52)");
static_assert(STRUCT_OFFSET(FNetVarEndpoint, System) == 0x08 && STRUCT_OFFSET(FNetVarEndpoint, IncomingBatches) == 0x10
	&& STRUCT_OFFSET(FNetVarEndpoint, PendingBatchIds) == 0x60 && sizeof(FNetVarEndpoint) == 0x70, "shipping endpoint base (0x144668680)");
static_assert(STRUCT_OFFSET(FNetVarServerEndpoint, Connections) == 0x70 && STRUCT_OFFSET(FNetVarServerEndpoint, ConnectionsByController) == 0x80
	&& STRUCT_OFFSET(FNetVarServerEndpoint, Unknown0D0) == 0xD0 && sizeof(FNetVarServerEndpoint) == 0xE0, "shipping server endpoint (Malloc 0xE0, 0x144675540)");
// (bin0 helper #14) batch / op layouts (0x144654780, 0x14467c580, 0x144652890, 0x1446500a0)
static_assert(STRUCT_OFFSET(FNetVarOp, Kind) == 0x08 && STRUCT_OFFSET(FNetVarOp, InstanceId) == 0x0A && sizeof(FNetVarOp) == 0x10, "shipping op header");
static_assert(STRUCT_OFFSET(FNetVarValueUpdateOp, Updates) == 0x18 && STRUCT_OFFSET(FNetVarAddOp, Entries) == 0x10
	&& STRUCT_OFFSET(FNetVarRemoveOp, Indices) == 0x10, "shipping op arrays (0x14467c580: +0x18; 0x144654780: +0x10)");
static_assert(sizeof(FNetVarAddEntry) == 72 && STRUCT_OFFSET(FNetVarAddEntry, Unknown10) == 0x10 && STRUCT_OFFSET(FNetVarAddEntry, ParentIndex) == 0x20
	&& STRUCT_OFFSET(FNetVarAddEntry, Node) == 0x28 && STRUCT_OFFSET(FNetVarAddEntry, bUseParentFactory) == 0x30
	&& STRUCT_OFFSET(FNetVarAddEntry, ParentPath) == 0x38, "shipping add entry stride 72 (0x144652890)");
static_assert(STRUCT_OFFSET(FNetVarBatch, BatchId) == 0x08 && STRUCT_OFFSET(FNetVarBatch, Ops) == 0x10 && STRUCT_OFFSET(FNetVarBatch, Unknown20) == 0x20
	&& STRUCT_OFFSET(FNetVarBatch, TargetConnection) == 0x30 && sizeof(TOptional<FNetVarConnection*>) == 0x10 && sizeof(FNetVarBatch) == 0x40, "shipping batch (sized Free 0x40 in 0x1446500a0)");
// (mc helper #48) op / message layouts (0x1446719e0, 0x144662580, 0x144678870, 0x144670150)
static_assert(STRUCT_OFFSET(FNetVarValueUpdateOp, StoreNextFreeIndex) == 0x10 && sizeof(FNetVarValueUpdateOp) == 0x28, "shipping Malloc 0x28 (0x1446719e0)");
static_assert(sizeof(FNetVarAddOp) == 0x20 && sizeof(FNetVarRemoveOp) == 0x20, "shipping Malloc 0x20 (0x144657620)");
static_assert(STRUCT_OFFSET(FNetVarBatchBeginMessage, Unknown00) == 0x10 && STRUCT_OFFSET(FNetVarBatchBeginMessage, BatchId) == 0x18
	&& sizeof(FNetVarBatchBeginMessage) == 0x20, "shipping Malloc 0x20 (0x144678870)");
static_assert(STRUCT_OFFSET(FNetVarBatchEndMessage, BatchId) == 0x10 && sizeof(FNetVarBatchEndMessage) == 0x18, "shipping Malloc 0x18 (0x144678870)");
static_assert(STRUCT_OFFSET(FNetVarOpMessage, Kind) == 0x10 && STRUCT_OFFSET(FNetVarOpMessage, Data) == 0x18 && STRUCT_OFFSET(FNetVarOpMessage, BatchId) == 0x28
	&& STRUCT_OFFSET(FNetVarOpMessage, InstanceId) == 0x30 && sizeof(FNetVarOpMessage) == 0x38, "shipping Malloc 0x38 (0x144678870, 0x14464f560)");
static_assert(STRUCT_OFFSET(FNetVarMessage3, Unknown10) == 0x10 && STRUCT_OFFSET(FNetVarMessage3, Unknown18) == 0x18 && STRUCT_OFFSET(FNetVarMessage3, Unknown20) == 0x20
	&& STRUCT_OFFSET(FNetVarMessage3, Unknown30) == 0x30 && sizeof(FNetVarMessage3) == 0x40 && sizeof(FNetVarMessage3Entry) == 8, "shipping Malloc 0x40 (0x1446702fd, 0x14464f660)");
static_assert(STRUCT_OFFSET(FNetVarClientEndpoint, Connection) == 0x70 && sizeof(FNetVarClientEndpoint) == 0x78, "shipping client endpoint (Malloc 0x78, 0x144650700)");

// 0x144670150
void FNetVarConnection::ReceiveData(TArray<uint8>* Data)
{
	BytesReceived += Data->Num();
	FMemoryReader Reader(*Data); // 0x141121be0, SetIsLoading(true) 0x141125630, SetIsPersistent(false) (vtable +0xF0), LimitSize INT64_MAX
	uint8 MessageType;
	Reader << MessageType;
	// (mc helper #52; decomp scratchpad\mc52\a1.c:1) Each case allocates the message, fills it from Reader and hands it to the case's delegate
	// (instance vslot 11, +0x58, at 0x144670480: no IsBound check = TDelegate::Execute). The handler owns the message from there.
	switch (MessageType) // jump table 0x1446704cc
	{
	case 0:
	{
		FNetVarMessage* Msg = new FNetVarMessage(); // Malloc 0x10, vtable 0x1476BF0C0
		Msg->Code = 4;                              // shipping writes 4 in case 0 (0x144670258)
		OnMessage0.Execute(Msg);
		break;
	}
	case 1:
	{
		FNetVarMessage* Msg = new FNetVarMessage(); // Malloc 0x10, vtable 0x1476BF0C0
		Msg->Code = 1;
		OnMessage1.Execute(Msg);
		break;
	}
	case 2:
	{
		FNetVarMessage* Msg = new FNetVarMessage(); // Malloc 0x10, vtable 0x1476BF0C0
		Msg->Code = 2;
		OnMessage2.Execute(Msg);
		break;
	}
	case 3:
	{
		FNetVarMessage3* Msg = new FNetVarMessage3(); // Malloc 0x40, +0x10..+0x3F zeroed
		Reader << *Msg;                                // 0x14464f660
		OnMessage3.Execute(Msg);
		break;
	}
	case 4:
	{
		FNetVarBatchBeginMessage* Msg = new FNetVarBatchBeginMessage(); // Malloc 0x20
		Reader << *Msg;                                                  // 0x14464f490
		OnMessage4.Execute(Msg);
		break;
	}
	case 5:
	{
		FNetVarBatchEndMessage* Msg = new FNetVarBatchEndMessage(); // Malloc 0x18
		Reader << Msg->BatchId;                                      // inlined uint64 (fast path, byte-swap 0x141124400 or Serialize)
		OnMessage5.Execute(Msg);
		break;
	}
	case 6:
	{
		FNetVarOpMessage* Msg = new FNetVarOpMessage(); // Malloc 0x38
		Reader << *Msg;                                  // 0x14464f560
		OnMessage6.Execute(Msg);
		break;
	}
	default:
		break;
	}
	delete Data; // 0x144670489
}

// slot 7, 0x144656800 (mc helper #52; decomp scratchpad\mc52\a1.c:229): a batch begins (message code 4).
void FNetVarEndpoint::HandleMessage7(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg)
{
	FNetVarBatchBeginMessage* Begin = static_cast<FNetVarBatchBeginMessage*>(Msg.Get());
	FNetVarBatchKey Key;
	Key.Unknown00 = Begin->Unknown00; // +0x10
	Key.BatchId = Begin->BatchId;     // +0x18
	IncomingBatches.Emplace(Begin->BatchId, TUniquePtr<FNetVarIncomingBatch>(new FNetVarIncomingBatch(Key))); // Malloc 8, 0x14464bf80; Emplace 0x14463f970
}

// slot 8, 0x144663600 (mc helper #52; decomp scratchpad\mc52\a1.c:266): a batch ends (message code 5): it is taken out and applied (vslot 13).
void FNetVarEndpoint::HandleMessage8(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg)
{
	FNetVarBatchEndMessage* End = static_cast<FNetVarBatchEndMessage*>(Msg.Get());
	TUniquePtr<FNetVarIncomingBatch> Incoming = MoveTemp(IncomingBatches.FindChecked(End->BatchId)); // inlined probe, unchecked
	IncomingBatches.Remove(End->BatchId); // 0x144674410
	ApplyBatch(MoveTemp(Incoming->Batch)); // vslot 13 (+0x68)
} // Incoming (now empty) freed (sized Free 8), then Msg

// slot 9, 0x144655360 (mc helper #52; decomp scratchpad\mc52\a1.c:361): one op of a batch (message code 6), read back into an op object and
// appended to the batch being received. Unknown kinds are dropped.
void FNetVarEndpoint::HandleMessage9(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg)
{
	FNetVarOpMessage* OpMsg = static_cast<FNetVarOpMessage*>(Msg.Get());
	FMemoryReader Reader(OpMsg->Data); // +0x18
	TUniquePtr<FNetVarIncomingBatch>& Incoming = IncomingBatches.FindChecked(OpMsg->BatchId); // +0x28, inlined probe, unchecked
	FNetVarOp* Op;
	if (OpMsg->Kind == 0) // +0x10
	{
		FNetVarValueUpdateOp* ValueOp = new FNetVarValueUpdateOp(); // Malloc 0x28, vtable 0x148021048
		ValueOp->Deserialize(Reader);                                // 0x14465ae90
		Op = ValueOp;
	}
	else if (OpMsg->Kind == 1)
	{
		FNetVarAddOp* AddOp = new FNetVarAddOp(); // Malloc 0x20, vtable 0x148021038
		AddOp->Kind = 1;
		AddOp->Deserialize(Reader);               // 0x14465a8d0
		Op = AddOp;
	}
	else if (OpMsg->Kind == 2)
	{
		FNetVarRemoveOp* RemoveOp = new FNetVarRemoveOp(); // Malloc 0x20, vtable 0x148021040
		RemoveOp->Serialize(Reader);                       // inlined: Kind = 2, InstanceId, Indices (0x142f56370)
		Op = RemoveOp;
	}
	else
	{
		return;
	}
	Incoming->Batch->Ops.Add(TUniquePtr<FNetVarOp>(Op)); // batch +0x10 (TArray8_ResizeGrow)
}

// 0x1446509a0 (scalar deleting dtor; the explicit part is the loop + Empty, the rest is member teardown)
FNetVarServerEndpoint::~FNetVarServerEndpoint()
{
	for (FNetVarConnection* Connection : Connections)
	{
		delete Connection; // dtor 0x14464d7f0, Free 0xA0
	}
	Connections.Empty();
}

// slot 10, 0x1446776b0 (mc helper #52; decomp scratchpad\mc52\a1.c:529): a client asks for the state (message code 1): the instances are
// sorted by store priority, one snapshot message each is sent, and the connection joins the batch targets.
void FNetVarServerEndpoint::HandleMessage10(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg)
{
	UNetVarSystem* const NetVarSystem = System; // +0x08
	// 0x1446420a0: Algo introsort (depth 2 * logf(Num)); predicate from the partition compares: ascending FNetVarStore::Unknown00.
	NetVarSystem->Instances.Sort([](const FNetVarStoreInstance& A, const FNetVarStoreInstance& B)
	{
		return A.Store->Unknown00 < B.Store->Unknown00;
	});
	{
		TArray<TUniquePtr<FNetVarMessage>> Snapshots;
		for (FNetVarStoreInstance* Instance : NetVarSystem->Instances) // +0x90
		{
			Snapshots.Add(Instance->MakeSnapshotMessage()); // 0x144666b70
		}
		for (TUniquePtr<FNetVarMessage>& Snapshot : Snapshots)
		{
			Connection->SendMessage(MoveTemp(Snapshot)); // 0x1446782d0
		}
	} // the array is destroyed before the Add below
	Unknown0D0.Add(Connection); // +0xD0
}

// slot 13, 0x1446710a0 (bin0 helper #14, pedis)
void FNetVarServerEndpoint::ApplyBatch(TUniquePtr<FNetVarBatch> Batch)
{
	PendingBatchIds.Remove(Batch->BatchId); // 0x1411f7970 (no null check on Batch)
	System->ApplyMessages(Batch);           // 0x144654780
	SendBatch(MoveTemp(Batch));             // vslot 14 (+0x70); Batch is then destroyed empty
}

// slot 14, 0x144678870 (mc helper #48; decomp scratchpad\mc39\j1.c:410)
void FNetVarServerEndpoint::SendBatch(TUniquePtr<FNetVarBatch> Batch)
{
	if (Batch->Ops.Num() == 0)
	{
		return; // the batch teardown 0x1446500a0 (parameter dtor)
	}
	TArray<FNetVarConnection*> Targets;
	if (Batch->TargetConnection.IsSet()) // +0x38
	{
		Targets = { Batch->TargetConnection.GetValue() }; // ResizeForCopy 0x1411c9c50 (1), element = +0x30
	}
	else
	{
		Targets = Unknown0D0; // TArray operator= (self check, ResizeForCopy + memcpy)
	}
	for (FNetVarConnection* Connection : Targets)
	{
		Connection->SendMessage(TUniquePtr<FNetVarMessage>(new FNetVarBatchBeginMessage(Batch->Unknown00, Batch->BatchId))); // Malloc 0x20
		for (const TUniquePtr<FNetVarOp>& Op : Batch->Ops)
		{
			TArray<uint8> Bytes;
			FMemoryWriter Writer(Bytes); // vtable 0x147357EA8, SetIsSaving(true), SetIsPersistent(false) (vslot 30)
			const uint8 Kind = Op->Kind;
			if (Kind == 0)
			{
				static_cast<FNetVarValueUpdateOp*>(Op.Get())->Serialize(Writer); // 0x144662580
			}
			else if (Kind == 1)
			{
				static_cast<FNetVarAddOp*>(Op.Get())->Serialize(Writer); // 0x1446623c0
			}
			else if (Kind == 2)
			{
				static_cast<FNetVarRemoveOp*>(Op.Get())->Serialize(Writer); // inlined
			}
			// Kind is re-read after the serialize (it can rewrite it); Malloc 0x38, the bytes are moved into the message.
			Connection->SendMessage(TUniquePtr<FNetVarMessage>(new FNetVarOpMessage(Op->Kind, MoveTemp(Bytes), Batch->BatchId, Op->InstanceId)));
		}
		Connection->SendMessage(TUniquePtr<FNetVarMessage>(new FNetVarBatchEndMessage(Batch->BatchId))); // Malloc 0x18
	}
}

// 0x144652260
void FNetVarServerEndpoint::AddConnection(FNetVarConnection* Connection)
{
	Connections.Add(Connection);
	if (Connection->PlayerController)
	{
		ConnectionsByController.Add(Connection->PlayerController, Connection); // Emplace 0x14123cad0
	}
	// Six lambdas capturing {this, Connection}; each Execute calls this endpoint's vtable slot with (Connection, &Arg).
	Connection->OnMessage4.BindLambda([this, Connection](FNetVarMessage* Msg) // instance vtable 0x1480246D0, Execute 0x144663820 -> slot 7 (+0x38)
	{
		HandleMessage7(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
	Connection->OnMessage5.BindLambda([this, Connection](FNetVarMessage* Msg) // 0x148024738, Execute 0x144663880 -> slot 8 (+0x40)
	{
		HandleMessage8(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
	Connection->OnMessage6.BindLambda([this, Connection](FNetVarMessage* Msg) // 0x1480247A0, Execute 0x1446638e0 -> slot 9 (+0x48)
	{
		HandleMessage9(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
	Connection->OnMessage2.BindLambda([this, Connection](FNetVarMessage* Msg) // 0x148024808, Execute 0x144663a00 -> slot 12 (+0x60)
	{
		HandleMessage12(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
	Connection->OnMessage1.BindLambda([this, Connection](FNetVarMessage* Msg) // 0x148024870, Execute 0x1446639a0 -> slot 10 (+0x50)
	{
		HandleMessage10(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
	Connection->OnMessage3.BindLambda([this, Connection](FNetVarMessage* Msg) // 0x1480248D8, Execute 0x144663940 -> slot 11 (+0x58)
	{
		HandleMessage11(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
}

// 0x144675540
void FNetVarServerEndpoint::RemoveConnection(APlayerController* PlayerController)
{
	// Contains, then the unchecked lookup (FindChecked in shipping = a plain deref); the map entry itself is NOT removed (pedis 0x144675540..0x144675669).
	if (ConnectionsByController.Contains(PlayerController))
	{
		FNetVarConnection* Connection = ConnectionsByController[PlayerController];
		Connections.Remove(Connection);  // 0x1411f7970
		Unknown0D0.Remove(Connection);   // 0x1411f7970
		delete Connection;               // dtor 0x14464d7f0, Free 0xA0 (0x140fc7aa0)
	}
}

// 0x144650700 (scalar deleting dtor; the explicit part is the connection delete, the rest is member teardown)
FNetVarClientEndpoint::~FNetVarClientEndpoint()
{
	if (Connection)
	{
		delete Connection;
		Connection = nullptr;
	}
}

// 0x144678ca0 (decomp of this pass): the client's link to the server. Shipping re-binds each delegate in place (Unbind, then a 0x20-byte
// lambda instance {vtable, handle, this}).
void FNetVarClientEndpoint::SetConnection(FNetVarConnection* InConnection)
{
	Connection = InConnection; // +0x70
	Connection->OnMessage4.BindLambda([this](FNetVarMessage* Msg) // 0x148024460, Execute 0x144663850 -> slot 7 (+0x38)
	{
		HandleMessage7(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
	Connection->OnMessage5.BindLambda([this](FNetVarMessage* Msg) // 0x1480244C8, Execute 0x1446638b0 -> slot 8 (+0x40)
	{
		HandleMessage8(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
	Connection->OnMessage6.BindLambda([this](FNetVarMessage* Msg) // 0x148024530, Execute 0x144663910 -> slot 9 (+0x48)
	{
		HandleMessage9(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
	Connection->OnMessage2.BindLambda([this](FNetVarMessage* Msg) // 0x148024598, Execute 0x144663a30 -> slot 12 (+0x60)
	{
		HandleMessage12(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
	Connection->OnMessage1.BindLambda([this](FNetVarMessage* Msg) // 0x148024600, Execute 0x1446639d0 -> slot 10 (+0x50)
	{
		HandleMessage10(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
	Connection->OnMessage3.BindLambda([this](FNetVarMessage* Msg) // 0x148024668, Execute 0x144663970 -> slot 11 (+0x58)
	{
		HandleMessage11(Connection, TUniquePtr<FNetVarMessage>(Msg));
	});
}


// slot 11, 0x144672c90 (mc helper #52; decomp scratchpad\mc52\a1.c:618): an instance snapshot (message code 3) arrived: applied to the
// instance with its Id (InstancesById +0xF0, unchecked lookup), then the system becomes ready (SetReady 0x144654500, once per snapshot).
void FNetVarClientEndpoint::HandleMessage11(FNetVarConnection* InConnection, TUniquePtr<FNetVarMessage> Msg)
{
	const uint16 InstanceId = static_cast<FNetVarMessage3*>(Msg.Get())->Unknown10; // +0x10
	System->InstancesById.FindChecked(InstanceId)->ApplySnapshot(Msg); // 0x144672820
	System->SetReady();                                                 // 0x144654500
}

// slot 13, 0x144671050 (bin0 helper #14, pedis)
void FNetVarClientEndpoint::ApplyBatch(TUniquePtr<FNetVarBatch> Batch)
{
	PendingBatchIds.Remove(Batch->BatchId); // 0x1411f7970 (no null check on Batch)
	System->ApplyMessages(Batch);           // 0x144654780; then the batch teardown 0x1446500a0 (parameter dtor)
}

// slot 14, 0x1446784e0 (mc helper #48; decomp scratchpad\mc39\j1.c:653)
void FNetVarClientEndpoint::SendBatch(TUniquePtr<FNetVarBatch> Batch)
{
	if (Batch->Ops.Num() != 0)
	{
		PendingBatchIds.Add(Batch->BatchId); // +0x60 (TArray8_ResizeGrow)
		Connection->SendMessage(TUniquePtr<FNetVarMessage>(new FNetVarBatchBeginMessage(Batch->Unknown00, Batch->BatchId))); // +0x70, Malloc 0x20
		for (const TUniquePtr<FNetVarOp>& Op : Batch->Ops)
		{
			TArray<uint8> Bytes;
			FMemoryWriter Writer(Bytes);
			switch (Op->Kind)
			{
			case 0:
			case 3:
				static_cast<FNetVarValueUpdateOp*>(Op.Get())->Serialize(Writer); // 0x144662580 (kind 3 shares it; no kind-3 op type is modelled)
				break;
			case 1:
				static_cast<FNetVarAddOp*>(Op.Get())->Serialize(Writer); // 0x1446623c0
				break;
			case 2:
				static_cast<FNetVarRemoveOp*>(Op.Get())->Serialize(Writer); // inlined
				break;
			default:
				break;
			}
			Connection->SendMessage(TUniquePtr<FNetVarMessage>(new FNetVarOpMessage(Op->Kind, MoveTemp(Bytes), Batch->BatchId, Op->InstanceId)));
		}
		Connection->SendMessage(TUniquePtr<FNetVarMessage>(new FNetVarBatchEndMessage(Batch->BatchId)));
	}
} // the batch teardown 0x1446500a0 (parameter dtor)

// 0x1446782d0 (mc helper #48; decomp scratchpad\mc39\j4.c:1)
void FNetVarConnection::SendMessage(TUniquePtr<FNetVarMessage> Msg)
{
	TArray<uint8>* Data = new TArray<uint8>(); // Malloc 0x10 (null-checked), owned by the receiver of SendData
	FMemoryWriter Writer(*Data);
	Writer << Msg->Code;
	switch (Msg->Code)
	{
	case 3:
		Writer << *static_cast<FNetVarMessage3*>(Msg.Get()); // 0x14464f660
		break;
	case 4:
		Writer << *static_cast<FNetVarBatchBeginMessage*>(Msg.Get()); // 0x14464f490
		break;
	case 5:
		Writer << static_cast<FNetVarBatchEndMessage*>(Msg.Get())->BatchId; // inlined uint64
		break;
	case 6:
		Writer << *static_cast<FNetVarOpMessage*>(Msg.Get()); // 0x14464f560
		break;
	default:
		break;
	}
	SendData.Execute(Data); // +0x88: delegate instance vslot 11 (+0x58), no IsBound check
} // Writer dtor 0x141121ef0, then Msg deleted (vslot 0, flag 1)

// 0x144662580 (mc helper #48; decomp scratchpad\mc39\j4.c:94)
void FNetVarValueUpdateOp::Serialize(FArchive& Ar)
{
	Ar << InstanceId;         // +0x0A
	Ar << StoreNextFreeIndex; // +0x10
	int32 NumUpdates = Updates.Num();
	bool bSmallCount = NumUpdates < 7;
	Ar << bSmallCount;
	Ar.SerializeBits(&NumUpdates, bSmallCount ? 4 : 16); // vslot 47 (+0x178)
	for (FNetVarValueUpdate& Update : Updates)
	{
		Ar << Update.Index; // +0x10
		Ar << Update.Name;  // +0x00, 0x140fbec70
		int32 DataNum = Update.Data.Num();
		bool bLen3Bits = DataNum < 8;
		Ar << bLen3Bits;
		if (bLen3Bits)
		{
			Ar.SerializeBits(&DataNum, 3);
		}
		else
		{
			bool bLen6Bits = DataNum < 64;
			Ar << bLen6Bits;
			if (bLen6Bits)
			{
				Ar.SerializeBits(&DataNum, 6);
			}
			else
			{
				Ar << DataNum;
			}
		}
		for (uint8 Byte : Update.Data) // by-value copies (writes only)
		{
			Ar << Byte;
		}
	}
}

// 0x1446623c0 (mc helper #48; decomp scratchpad\mc39\j4.c:300)
void FNetVarAddOp::Serialize(FArchive& Ar)
{
	Ar << InstanceId; // +0x0A
	int32 NumEntries = Entries.Num();
	Ar << NumEntries;
	for (FNetVarAddEntry& Entry : Entries)
	{
		uint16 EntryParentIndex = Entry.ParentIndex; // copied first (+0x20)
		Ar << Entry.InstanceName;         // 0x140fbec70
		Ar << Entry.Unknown10;            // 0x140fd3c30
		Ar << EntryParentIndex;
		Ar << Entry.bUseParentFactory;    // +0x30, bool by reference
		NetVarSerializeNode(Ar, Entry.Node.Get()); // 0x1446628d0 (+0x28)
	}
}

// 0x14465ae90 (mc helper #52; decomp scratchpad\mc52\c1.c:119)
void FNetVarValueUpdateOp::Deserialize(FArchive& Ar)
{
	Kind = 0;
	Ar << InstanceId;         // +0x0A
	Ar << StoreNextFreeIndex; // +0x10
	int32 NumUpdates = 0;
	bool bSmallCount;
	Ar << bSmallCount;        // uint32 read, SetError when > 1
	Ar.SerializeBits(&NumUpdates, bSmallCount ? 4 : 16); // vslot 47
	for (int32 UpdateNum = 0; UpdateNum < NumUpdates; ++UpdateNum)
	{
		uint16 Index;
		Ar << Index;
		FString Name;
		Ar << Name; // 0x140fbec70
		FNetVarValueUpdate Update;
		Update.Name = Name; // copy (the read string is freed after the Add)
		Update.Index = Index;
		int32 DataNum = 0;
		bool bLen3Bits;
		Ar << bLen3Bits;
		if (bLen3Bits)
		{
			Ar.SerializeBits(&DataNum, 3);
		}
		else
		{
			bool bLen6Bits;
			Ar << bLen6Bits;
			if (bLen6Bits)
			{
				Ar.SerializeBits(&DataNum, 6);
			}
			else
			{
				Ar << DataNum;
			}
		}
		Update.Data.SetNumUninitialized(DataNum); // grow 0x140fcc3c0 / shrink 0x140fccb90 (negative: 0x140fc7290)
		for (int32 ByteNum = 0; ByteNum < DataNum; ++ByteNum)
		{
			Ar << Update.Data.GetData()[ByteNum]; // one byte at a time (vslot 46)
		}
		Updates.Add(MoveTemp(Update)); // +0x18, stride 40 (0x140feded0)
	}
}

// 0x14465a8d0 (mc helper #52; decomp scratchpad\mc52\c1.c:403)
void FNetVarAddOp::Deserialize(FArchive& Ar)
{
	Kind = 1;
	Ar << InstanceId; // +0x0A
	int32 NumEntries = 0;
	Ar << NumEntries;
	for (int32 EntryNum = 0; EntryNum < NumEntries; ++EntryNum)
	{
		FString InstanceName;
		TArray<FString> Unknown10;
		Ar << InstanceName; // 0x140fbec70
		Ar << Unknown10;    // 0x140fd3c30
		uint16 ParentIndex;
		Ar << ParentIndex;
		bool bUseParentFactory;
		Ar << bUseParentFactory;
		FNetVarAddEntry Entry;
		Entry.InstanceName = InstanceName; // copies (the read values are freed after the Add)
		Entry.Unknown10 = Unknown10;
		Entry.ParentIndex = ParentIndex;
		{
			FNetVarReadContext Context; // name-table context on Ar (0x1410204b0 is part of its map init)
			Context.Ar = &Ar;
			Ar << Context.Names; // 0x140fd3c30
			uint8 Type;
			*Context.Ar << Type;
			if (Type < GNetVarDeserializeFns.Num() && Type != 0) // 0x14957D5E8
			{
				Entry.Node = GNetVarDeserializeFns[Type](&Context);
			}
			else
			{
				Context.Ar->SetError(); // 0x141125570
			}
		}
		Entry.bUseParentFactory = bUseParentFactory;
		Entries.Add(MoveTemp(Entry)); // +0x10, stride 72 (0x141065aa0); ParentPath stays empty
	}
}
