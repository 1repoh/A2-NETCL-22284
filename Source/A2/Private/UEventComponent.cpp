// @reconstructed
// NOTE: Done: control flow of TriggerEventWithInt (0x1453ca2c0) and EventCompleteWithDiscArgument (0x14539ef70).
// NOTE: (mc helper #44) the event-name source is the prefab node's Idx (NetworkedObjectPrefab.h: GetPrefabNode(RootRef.Id)->GetData()
// NOTE:   0x1447236C0, data +0x10) + "_EventComponent_OnServer" / "_EventComponent_Multicast"; TriggerEventWithInt is real (SendEvent<int32>).
// NOTE: Slot 199 0x145392290 registers the four listeners; *_Data payloads are Lua values serialized by LuauBinding::SerializeValue.
#include "UEventComponent.h"
#include "UNetEventsManager.h"
#include "NetworkedObjectPrefab.h"
#include "Engine/World.h"
#include "Engine/NetDriver.h"
#include "GameFramework/Actor.h"
#include "ADiscEntity.h"
#include "LuauBinding.h"
#include "ULuauVM.h"
#include "EngineUtils.h"
#include "UPrefabComponent.h"
#include "ULoadedGameMode.h"
#include "AModuleSlot.h"
#include "Engine/PackageMapClient.h"
#include "Net/Iris/ReplicationSystem/ActorReplicationBridge.h"
#include "Net/Iris/ReplicationSystem/ReplicationSystemUtil.h"
#include "Iris/ReplicationSystem/ObjectReplicationBridge.h"
#include "Iris/ReplicationSystem/ReplicationSystem.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
THIRD_PARTY_INCLUDES_END

// native thunk 0x14531e080, impl 0x14539ef70
void UEventComponent::EventCompleteWithDiscArgument(ADiscEntity* Disc)
{
	UWorld* World = GetWorld();
	UNetEventsManager* NetEventsManager = World->GetSubsystem<UNetEventsManager>();
	UNetDriver* NetDriver = World->GetNetDriver();
	if (NetDriver != nullptr && NetDriver->IsUsingIrisReplication()) // NetDriver +0x841
	{
#if UE_WITH_IRIS
		// the disc's replicated handle (ReplicationBridge +0x4B0, 0x143eddfc0), masked to 60 bits, to "<idx>_EventComponent_Multicast"
		UActorReplicationBridge* Bridge = UE::Net::FReplicationSystemUtil::GetActorReplicationBridge(Disc);
		const uint64 Handle = Bridge != nullptr ? Bridge->GetReplicatedRefHandle(Disc).GetId() & 0x0FFFFFFFFFFFFFFFull : 0;
		NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + FString("_EventComponent_Multicast"), Handle); // 0x145384750
#endif
	}
	else if (NetDriver != nullptr && NetDriver->GuidCache.IsValid())
	{
		NetDriver->GuidCache->GetOrAssignNetGUID(Disc); // 0x143c1b0f0 on NetDriver +0x190 (shipping sends nothing on this path)
	}
}

// native thunk 0x14531e4f0 (inline)
FVector UEventComponent::GetLocalPosition()
{
	// ObjectPrefabComponent's ISelectableTransform (+0x230) slot 9: the prefab's position relative to its slot
	if (ObjectPrefabComponent == nullptr || ObjectPrefabComponent->actor == nullptr || ObjectPrefabComponent->actor->GetRootComponent() == nullptr)
	{
		return FVector::ZeroVector;
	}
	return ObjectPrefabComponent->actor->GetRootComponent()->GetRelativeLocation();
}

// native thunk 0x14531fbf0
void UEventComponent::TriggerEventWithData(const FLuaRef& Ref)
{
	// impl 0x1453ca0e0: the value is serialized (0x14460cd40) and sent to "<idx>_EventComponent_OnServer_Data"
	SendLuaData(Ref, TEXT("_EventComponent_OnServer_Data"));
}

// native thunk 0x14531fd00, impl 0x1453ca2c0
void UEventComponent::TriggerEventWithInt(int32 IntegerArg)
{
	AActor* Owner = GetOwner();
	if (Owner != nullptr && Owner->GetLocalRole() == ROLE_Authority)
	{
		UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
		const FString EventSuffix = FString("_EventComponent_OnServer"); // FString_Ansi
		// <prefab Idx> (GetData 0x1447236c0, data +0x10) + suffix (operator+ 0x140fc2c10); SendEvent<int32> 0x145383720.
		NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + EventSuffix, IntegerArg);
	}
}

// native thunk 0x14531fd90
void UEventComponent::TriggerMulticastEventWithData(const FLuaRef& Ref)
{
	// impl 0x1453ca3c0: as TriggerEventWithData, to "<idx>_EventComponent_Multicast_Data"
	SendLuaData(Ref, TEXT("_EventComponent_Multicast_Data"));
}

void UEventComponent::SendLuaData(const FLuaRef& Ref, const TCHAR* Suffix)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	if (NetEventsManager == nullptr || Ref.L == nullptr || RootRef.Id.Store == nullptr)
	{
		return;
	}
	TArray<uint8> Data;
	Ref.Push();
	LuauBinding::SerializeValue(Ref.L, -1, Data); // 0x14460cd40 into a memory writer
	lua_pop(Ref.L, 1);
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + FString(Suffix), Data); // 0x1453e4400
}

namespace
{
	// the payload becomes a Lua value in the world's VM (ULuauVM +0x458), referenced by an FLuaRef
	FLuaRef EventDataToLuaRef(UWorld* World, const TArray<uint8>& Data)
	{
		ULuauVM* VM = World != nullptr ? World->GetSubsystem<ULuauVM>() : nullptr;
		lua_State* L = VM != nullptr ? VM->GetLuaState() : nullptr;
		if (L == nullptr)
		{
			return FLuaRef();
		}
		LuauBinding::DeserializeValue(L, Data);
		FLuaRef Ref = FLuaRef::FromStack(L, -1);
		lua_pop(L, 1);
		return Ref;
	}
}

void UEventComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	if (NetEventsManager == nullptr || RootRef.Id.Store == nullptr)
	{
		return;
	}
	const FString Prefix = GetPrefabNode(RootRef.Id)->GetData()->Idx;
	NetEventsManager->AddServerListener<TArray<uint8>>(this, &UEventComponent::HandleServerData, Prefix + TEXT("_EventComponent_OnServer_Data")); // 0x1453e3070
	NetEventsManager->AddListener<TArray<uint8>>(this, &UEventComponent::HandleMulticastData, Prefix + TEXT("_EventComponent_Multicast_Data")); // 0x1453e2110
	NetEventsManager->AddServerListener<int32>(this, &UEventComponent::HandleServerEvent, Prefix + TEXT("_EventComponent_OnServer")); // 0x1453e28c0
	NetEventsManager->AddListener<uint64>(this, &UEventComponent::HandleMulticast, Prefix + TEXT("_EventComponent_Multicast")); // 0x1453e1ec0
}

void UEventComponent::HandleServerData(TArray<uint8> Data)
{
	ServerEventData.Broadcast(EventDataToLuaRef(GetWorld(), Data)); // +0x460
}

void UEventComponent::HandleMulticastData(TArray<uint8> Data)
{
	On_MulticastEventData.Broadcast(EventDataToLuaRef(GetWorld(), Data)); // +0x470
}

void UEventComponent::HandleServerEvent(int32 IntegerArg)
{
	ServerEvent.Broadcast(IntegerArg); // +0x450
}

// the disc from its replicated handle (Iris) or net GUID, then EventCompleted (+0x480)
void UEventComponent::HandleMulticast(uint64 Handle)
{
	UNetDriver* NetDriver = GetWorld()->GetNetDriver();
	if (NetDriver == nullptr)
	{
		return;
	}
	UObject* Object = nullptr;
	if (NetDriver->IsUsingIrisReplication())
	{
#if UE_WITH_IRIS
		// shipping resolves the handle id through the bridge (0x143f02a70 / 0x143eddf80); the id has no public constructor here, so the
		// world's discs are matched by their handle id
		for (TActorIterator<ADiscEntity> It(GetWorld()); It; ++It)
		{
			UActorReplicationBridge* Bridge = UE::Net::FReplicationSystemUtil::GetActorReplicationBridge(*It);
			if (Bridge != nullptr && (Bridge->GetReplicatedRefHandle(*It).GetId() & 0x0FFFFFFFFFFFFFFFull) == Handle)
			{
				Object = *It;
				break;
			}
		}
#endif
	}
	else if (NetDriver->GuidCache.IsValid())
	{
		Object = NetDriver->GuidCache->GetObjectFromNetGUID(FNetworkGUID((uint32)Handle), true); // 0x143c1b5e0
	}
	EventCompleted.Broadcast(Cast<ADiscEntity>(Object));
}

// slot 118, 0x1453956a0: the base BeginPlay (0x1446cc040); with an Iris net driver (+0x841) its replication system (+0x838) and that
// system's actor replication bridge (0x141e9f370, cast checked) are cached (+0x4A8 / +0x4B0).
void UEventComponent::BeginPlay()
{
	Super::BeginPlay();
	UNetDriver* NetDriver = GetWorld()->GetNetDriver(); // world +0x38
	if (NetDriver != nullptr && NetDriver->IsUsingIrisReplication())
	{
#if UE_WITH_IRIS
		ReplicationSystem = NetDriver->GetReplicationSystem();
		ReplicationBridge = ReplicationSystem != nullptr ? Cast<UActorReplicationBridge>(ReplicationSystem->GetReplicationBridge()) : nullptr;
#endif
	}
}

// ctor 0x14538b440 (shipping; ULuauBehavior() 0x1446c0250 first)
UEventComponent::UEventComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("event"); // +0x360
}
