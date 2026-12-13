// @reconstructed
// NOTE: done: all 4 UFUNCTIONs. The three CoinEditMode handlers are empty in shipping (shared folded empty thunk).
// NOTE: done: ctor 0x145455e90; ULuauBehavior slots 191 (0x145467340, migrations 2 -> 0x1454587b0 / 3 -> 0x145458f90), 192 (0x14546eec0),
// NOTE:   196 (0x145471a10), 197 (0x145483c90), 199 (0x14545a580), 200 (0x14545e470), 203 (0x14546d910), 207 (0x145471e00), 208 (0x14546ff70);
// NOTE:   the quest delegate targets 0x145470c80 / 0x145470720; the coin sync 0x14548ed10 with its decoder 0x145464f80, encoder 0x145450720
// NOTE:   and the coin entry array serializers 0x145451ed0 / 0x1454520d0 (elements 0x145457000 / 0x145457aa0).
#include "URedCoinTimedQuestComponent.h"
#include "AVRPawn.h"
#include "UBasicBoostComponent.h"
#include "UClientProgression.h"
#include "Engine/World.h"
#include "AA2RedCoinActor.h"
#include "AA2RedCoinTimedQuestActor.h"
#include "AVRPlayerController.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "UA2QuestProgressComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"
#include "NetworkedVariable.h"
#include "NetVarRef.h"
#include "NetVarStore.h"

namespace RedCoinTimedQuest
{
	// 0x145457000: format-2 element (transform 0x141a39940, both bools as uint32 0/1, then the coin type name).
	static void SerializeEntryV2(FArchive& Ar, FRedCoinEntry& Entry)
	{
		Ar << Entry.Transform;
		Ar << Entry.bCollectedByDisc;
		Ar << Entry.bUnknown61;
		Ar << Entry.CoinType; // FArchive vtable +0x160
	}

	// 0x145457aa0: format-1 element (no +0x61).
	static void SerializeEntryV1(FArchive& Ar, FRedCoinEntry& Entry)
	{
		Ar << Entry.Transform;
		Ar << Entry.bCollectedByDisc;
		Ar << Entry.CoinType;
	}

	// 0x145451ed0 (format 2) / 0x1454520d0 (format 1): the stock TArray operator<< instantiated for the 112-byte entry (CountBytes, Num,
	// error / net-archive limit 16 MiB / 112 = 149796, loading: Empty(Num) then default-constructed entries serialized in place).
	template<void (*SerializeElement)(FArchive&, FRedCoinEntry&)>
	static FArchive& SerializeEntries(FArchive& Ar, TArray<FRedCoinEntry>& Entries)
	{
		Entries.CountBytes(Ar);
		int32 SerializeNum = Ar.IsLoading() ? 0 : Entries.Num();
		Ar << SerializeNum;
		if (SerializeNum == 0)
		{
			if (Ar.IsLoading())
			{
				Entries.Empty();
			}
			return Ar;
		}
		if (Ar.IsError() || SerializeNum < 0 || (Ar.IsNetArchive() && SerializeNum > (16 * 1024 * 1024) / (int32)sizeof(FRedCoinEntry)))
		{
			Ar.SetError();
			return Ar;
		}
		if (Ar.IsLoading())
		{
			Entries.Empty(SerializeNum);
			for (int32 Index = 0; Index < SerializeNum; ++Index)
			{
				SerializeElement(Ar, Entries.AddDefaulted_GetRef());
			}
		}
		else
		{
			for (int32 Index = 0; Index < Entries.Num(); ++Index)
			{
				SerializeElement(Ar, Entries[Index]);
			}
		}
		return Ar;
	}

	// 0x145450720 (OutBytes, &Entries, Format): FMemoryWriter (persistent), the int32 format, then the format-2 array. Always returns true.
	static bool WriteEntries(TArray<uint8>& OutBytes, TArray<FRedCoinEntry>& Entries, int32 Format)
	{
		FMemoryWriter Writer(OutBytes, true);
		Writer << Format;
		SerializeEntries<&SerializeEntryV2>(Writer, Entries);
		return true;
	}

	// Children.Add + ChildIndices.Add(Node->Name, Index), as inlined after every node allocation here.
	static void AddChildNode(FNetworkedObjectBase* Parent, FNetworkedVariable* Node)
	{
		const int32 NewIndex = Parent->Children.Add(FNetVarNodePtr(Node));
		Parent->ChildIndices.Add(Node->Name, NewIndex);
	}

	// 0x1446bdcc0: ChildIndices probe, then FindChildByName 0x1446fe400.
	static FNetworkedVariable* FindChild(const FNetworkedObjectBase* Parent, const FName& Name)
	{
		return Parent->ChildIndices.Find(Name) != nullptr ? Parent->FindChildByName(Name) : nullptr;
	}

	// 0x1446f4f40 (this, ret, Name): the child's slot is taken (nulled), the child unlinked (RemoveChild 0x144675a70) and returned; the
	// callers here release it right away (0x14465c730). No missing-name check in shipping (every caller found the child first).
	static FNetVarNodePtr TakeChild(FNetworkedObjectBase* Parent, const FName& Name)
	{
		const int32 Index = Parent->ChildIndices.FindChecked(Name);
		FNetVarNodePtr Taken = MoveTemp(Parent->Children[Index]);
		Parent->RemoveChild(Taken.Get());
		return Taken;
	}

	// 0x144719cf0 (ObjectData, Name, &LuauValue): ObjectData's "Properties" object (created when missing: Malloc 0xA0, tracker 0x1446a8020)
	// gets the serialized Luau value under Name. Bytes from its FMemoryWriter: the Luau value format version (byte 0x149580f20, constant 2),
	// 1, the value's type descriptor (vslot 3; 2 bytes when its +2 flag is set, else 1), then the value (vslot 1 with (Ar, 1), name not
	// written). An existing child gets its byte array replaced (0x143d51430, no type check), otherwise a type-6 node is added (Malloc 0x50,
	// tracker 0x1446bc830). ValueBytes = descriptor + value, as the callers below build them.
	static void WriteLuauProperty(FNetworkedObject* ObjectData, const FName& Name, const TArray<uint8>& ValueBytes)
	{
		const FName PropertiesName("Properties");
		FNetworkedObject* Properties = static_cast<FNetworkedObject*>(FindChild(ObjectData, PropertiesName));
		if (Properties == nullptr)
		{
			Properties = new FNetworkedObject(PropertiesName); // Malloc 0xA0 + 0x1446ab970
			NetVarTrackObjectAllocation(Properties);           // 0x1446a8020
			AddChildNode(ObjectData, Properties);
		}
		TArray<uint8> Bytes;
		Bytes.Add(2); // Luau value format version (0x149580f20)
		Bytes.Add(1);
		Bytes.Append(ValueBytes);
		if (FNetworkedVariable* Existing = FindChild(Properties, Name))
		{
			static_cast<FNetworkedBytes*>(Existing)->Value = MoveTemp(Bytes); // node +0x38
			return;
		}
		FNetworkedBytes* Node = new FNetworkedBytes(Name, Bytes);
		NetVarTrackBytesAllocation(Node);
		AddChildNode(Properties, Node);
	}

	// Luau number value (vtable 0x14804FB70): descriptor 0x14471fcc0(tag 1) = FBitWriter bit 0, 3 bits tag 1 -> 0x02 (1 byte); value
	// 0x14471e5d0 = the float (+0x20) as 4 bytes.
	static TArray<uint8> LuauNumber(float Value)
	{
		TArray<uint8> Bytes;
		Bytes.Add(0x02);
		Bytes.Append(reinterpret_cast<const uint8*>(&Value), sizeof(float));
		return Bytes;
	}

	// Luau struct value of type id 3 (vtable 0x148050428, the quest GUID): descriptor 0x14471fd50(6, 3) = bit 1, 3 bits tag 6, 12 bits id 3
	// -> 0x3D 0x00; value 0x14471edc0 = FGuid operator<< (A, B, C, D as uint32).
	static TArray<uint8> LuauGuid(const FGuid& Guid)
	{
		TArray<uint8> Bytes;
		Bytes.Add(0x3D);
		Bytes.Add(0x00);
		const uint32 Parts[4] = { Guid.A, Guid.B, Guid.C, Guid.D };
		Bytes.Append(reinterpret_cast<const uint8*>(Parts), sizeof(Parts));
		return Bytes;
	}

	// Luau enum value of type id 3 (vtable 0x148050468): descriptor 0x14471fd50(7, 3) -> 0x3F 0x00; value 0x14471e560 = the byte (+0x28).
	static TArray<uint8> LuauEnum(uint8 Value)
	{
		TArray<uint8> Bytes;
		Bytes.Add(0x3F);
		Bytes.Add(0x00);
		Bytes.Add(Value);
		return Bytes;
	}

	// 0x1454587b0 (via the TFunction thunk 0x14545e080): version 1 kept TargetQuest (string), DoubleTickSoundDuration and Duration (numbers)
	// directly in the object data; they are taken out (0x1446f4f40, released) and written as Luau properties. The string goes through
	// FGuid::Parse (0x1410eb9a0); missing values write a zero GUID / 0. No node type checks in shipping.
	static void MigrateToV2(FNetworkedObject* ObjectData)
	{
		FGuid TargetQuestGuid;
		float DoubleTickSoundDuration = 0.f;
		float Duration = 0.f;
		const FName TargetQuestName("TargetQuest");
		if (FNetworkedVariable* Node = FindChild(ObjectData, TargetQuestName))
		{
			const FString GuidString = static_cast<FNetworkedString*>(Node)->Value; // +0x38
			FGuid::Parse(GuidString, TargetQuestGuid);
			TakeChild(ObjectData, TargetQuestName);
		}
		const FName DoubleTickName("DoubleTickSoundDuration");
		if (FNetworkedVariable* Node = FindChild(ObjectData, DoubleTickName))
		{
			DoubleTickSoundDuration = static_cast<FNetworkedNumber*>(Node)->Value;
			TakeChild(ObjectData, DoubleTickName);
		}
		const FName DurationName("Duration");
		if (FNetworkedVariable* Node = FindChild(ObjectData, DurationName))
		{
			Duration = static_cast<FNetworkedNumber*>(Node)->Value;
			TakeChild(ObjectData, DurationName);
		}
		WriteLuauProperty(ObjectData, TargetQuestName, LuauGuid(TargetQuestGuid));
		WriteLuauProperty(ObjectData, DoubleTickName, LuauNumber(DoubleTickSoundDuration));
		WriteLuauProperty(ObjectData, DurationName, LuauNumber(Duration));
	}

	// 0x145458f90 (via the TFunction thunk 0x14545e0a0): Properties["ThrusterResponseType"] = enum value 1.
	static void MigrateToV3(FNetworkedObject* ObjectData)
	{
		WriteLuauProperty(ObjectData, FName("ThrusterResponseType"), LuauEnum(1));
	}

	// 0x1453802b0 (leaf ref, ret): copy of a bytes leaf's array. The node is the pending replacement when one is queued (0x144668320, then
	// the +0x310 map -> pool-0 record), else the record of the ref's pool; no type check.
	static TArray<uint8> LeafBytes(const FNetVarRef& Ref)
	{
		const FNetVarId& Id = Ref.Id;
		FNetVarStoreData* Data = Id.StoreData;
		const FNetworkedVariable* Node = Data->HasPendingReplacement(Id.Local.Index)
			? Data->Records0.GetData()[Data->GetPendingReplacement(Id.Local.Index).Value]->Node
			: (Id.Local.PoolSelect == 0 ? Data->Records0 : Data->Records1).GetData()[Id.Local.Index]->Node;
		return static_cast<const FNetworkedBytes*>(Node)->Value;
	}
}

// 0x145455e90. ULuauBehavior() 0x1446c0250; PrimaryComponentTick byte +0x42 &= 0xF9 (bCanEverTick / bStartWithTickEnabled off);
// +0x450..+0x467 zeroed, ThrusterResponseType (+0x468) = 1, the remaining members are their initializers (header). ComponentName is
// move-assigned from an ANSI-built temporary ("redCoinTimedQuest" 0x14856a490); DefaultNetVarNames = {} (Reset + Append 0x1453906c0);
// property name == net var name for all four.
URedCoinTimedQuestComponent::URedCoinTimedQuestComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ThrusterResponseType = (EA2RedCoinThrusterResponseType)1;
	ComponentName = FString("redCoinTimedQuest");
	DefaultNetVarNames = {};
	AddNetworkedProperty(PropertyOwner, StaticClass(), "Duration", "Duration");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "DoubleTickSoundDuration", "DoubleTickSoundDuration");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "TargetQuest", "TargetQuest");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "ThrusterResponseType", "ThrusterResponseType");
}

// slot 191, 0x145467340: {Version 3, { 2 -> MigrateToV2, 3 -> MigrateToV3 }} (SandboxMigrations.json: redCoinTimedQuest latestVersion 3)
FLuauBehaviorMigrations URedCoinTimedQuestComponent::LuauSlot191_GetMigrations()
{
	FLuauBehaviorMigrations Migrations;
	Migrations.Version = 3;
	Migrations.Migrations.Add(2, [](FNetworkedObject* ObjectData) { RedCoinTimedQuest::MigrateToV2(ObjectData); });
	Migrations.Migrations.Add(3, [](FNetworkedObject* ObjectData) { RedCoinTimedQuest::MigrateToV3(ObjectData); });
	return Migrations;
}

// slot 192, 0x14546eec0: project file version 6 replaced "CoinTransforms_v1" (a TArray<FTransform>, read with 0x141ed8370) by the format-2
// "CoinTransforms_v2" entries (bools false, NAME_None type). The v1 node stays; the v2 node is added without an existing-name check.
bool URedCoinTimedQuestComponent::LuauSlot192_UpgradeObjectData(int32 NewVersion, FNetworkedObject* ObjectData)
{
	if (NewVersion == 6)
	{
		if (FNetworkedVariable* V1Node = ObjectData->FindChildByName(FName("CoinTransforms_v1"))) // 0x1446fe400
		{
			TArray<FTransform> Transforms;
			FMemoryReader Reader(static_cast<FNetworkedBytes*>(V1Node)->Value, true);
			Reader << Transforms;
			TArray<FRedCoinEntry> Entries;
			for (const FTransform& Transform : Transforms)
			{
				FRedCoinEntry& Entry = Entries.AddDefaulted_GetRef();
				Entry.Transform = Transform;
				Entry.bCollectedByDisc = false;
				Entry.bUnknown61 = false;
				Entry.CoinType = NAME_None;
			}
			TArray<uint8> Bytes;
			RedCoinTimedQuest::WriteEntries(Bytes, Entries, 2);
			FNetworkedBytes* V2Node = new FNetworkedBytes(FName("CoinTransforms_v2"), Bytes); // Malloc 0x50, type 6
			NetVarTrackBytesAllocation(V2Node);                                                // 0x1446bc830
			RedCoinTimedQuest::AddChildNode(ObjectData, V2Node);
		}
	}
	return Super::LuauSlot192_UpgradeObjectData(NewVersion, ObjectData); // 0x1446eb170
}

// slot 197, 0x145483c90
void URedCoinTimedQuestComponent::LuauSlot197_BindServerData()
{
	Super::LuauSlot197_BindServerData(); // 0x1446fa440
	SyncCoins();
}

// slot 199, 0x14545a580
void URedCoinTimedQuestComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	SyncCoins();
}

// slot 203, 0x14546d910: "CoinTransforms_v2" (empty format-2 array: 8 bytes), TargetQuest "" (string node), Duration 10, DoubleTickSoundDuration 7,
// then the base defaults.
void URedCoinTimedQuestComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	TArray<uint8> Bytes;
	TArray<FRedCoinEntry> NoEntries;
	RedCoinTimedQuest::WriteEntries(Bytes, NoEntries, 2);
	FNetworkedBytes* CoinsNode = new FNetworkedBytes(FName("CoinTransforms_v2"), Bytes); // Malloc 0x50, type 6
	NetVarTrackBytesAllocation(CoinsNode);
	RedCoinTimedQuest::AddChildNode(Defaults, CoinsNode);
	FNetworkedString* QuestNode = new FNetworkedString(FName("TargetQuest"), FString(TEXT(""))); // Malloc 0x50, type 4
	NetVarTrackStringAllocation(QuestNode);                                                   // 0x144647e40
	RedCoinTimedQuest::AddChildNode(Defaults, QuestNode);
	FNetworkedNumber* DurationNode = new FNetworkedNumber(FName("Duration"), 10.f); // Malloc 0x48, type 3
	NetVarTrackNumberAllocation(DurationNode);                                      // 0x144647db0
	RedCoinTimedQuest::AddChildNode(Defaults, DurationNode);
	FNetworkedNumber* DoubleTickNode = new FNetworkedNumber(FName("DoubleTickSoundDuration"), 7.f);
	NetVarTrackNumberAllocation(DoubleTickNode);
	RedCoinTimedQuest::AddChildNode(Defaults, DoubleTickNode);
	Super::LuauSlot203_BuildDefaults(Defaults); // 0x1446e56d0
}

// slot 207, 0x145471e00: every coin is shown (scene manager registration or unhidden mesh).
void URedCoinTimedQuestComponent::LuauSlot207_ShowQuestObjects()
{
	for (AA2RedCoinActor* Coin : SpawnedCoins) // +0x478, no null check in shipping
	{
		Coin->bShownInScene = true; // +0x2A1
		if (Coin->bUsesSceneManager) // +0x2A2
		{
			UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(Coin->StaticMeshComponent, true);
		}
		else
		{
			Coin->StaticMeshComponent->SetHiddenInGame(false);
		}
	}
}

// slot 208, 0x14546ff70: every coin is hidden.
void URedCoinTimedQuestComponent::LuauSlot208_HideQuestObjects()
{
	for (AA2RedCoinActor* Coin : SpawnedCoins)
	{
		Coin->bShownInScene = false;
		if (Coin->bUsesSceneManager)
		{
			UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(Coin->StaticMeshComponent);
		}
		else
		{
			Coin->StaticMeshComponent->SetHiddenInGame(true);
		}
	}
}

// 0x145464f80: ServerDataRef (+0x2D0) leaf "CoinTransforms_v2" (FindLeaf 0x1446b1ee0) -> bytes (0x1453802b0) -> int32 format. Format 1 is read
// again from the start with 0x1454520d0 and converted (+0x61 = true, the rest copied); any other format is read with 0x145451ed0.
TArray<FRedCoinEntry> URedCoinTimedQuestComponent::ReadCoinEntries() const
{
	TOptional<FNetVarRef> Leaf = ServerDataRef.FindLeaf(FName("CoinTransforms_v2"), false);
	if (!Leaf.IsSet())
	{
		return TArray<FRedCoinEntry>();
	}
	int32 Format = 0;
	{
		const TArray<uint8> FormatBytes = RedCoinTimedQuest::LeafBytes(Leaf.GetValue());
		FMemoryReader FormatReader(FormatBytes, true);
		FormatReader << Format;
	}
	TArray<FRedCoinEntry> Entries;
	const TArray<uint8> Bytes = RedCoinTimedQuest::LeafBytes(Leaf.GetValue());
	FMemoryReader Reader(Bytes, true);
	Reader << Format;
	if (Format == 1)
	{
		TArray<FRedCoinEntry> V1Entries;
		RedCoinTimedQuest::SerializeEntries<&RedCoinTimedQuest::SerializeEntryV1>(Reader, V1Entries);
		for (const FRedCoinEntry& V1Entry : V1Entries)
		{
			FRedCoinEntry& Entry = Entries.Add_GetRef(V1Entry);
			Entry.bUnknown61 = true;
		}
	}
	else
	{
		RedCoinTimedQuest::SerializeEntries<&RedCoinTimedQuest::SerializeEntryV2>(Reader, Entries);
	}
	return Entries;
}

// 0x14548ed10 (end of slots 196 / 197 / 199): only with a "CoinTransforms_v2" leaf. The decoded entries are cached (+0x488), +0x4A0 is copied
// into +0x4F0, SpawnedCoins is grown (spawned with the entry's coin type OverrideBlueprint, else RedcoinBlueprint; attached to the owner) or
// shrunk (Destroy; with ULuauBehavior +0x359 set the removed coin is shown first), then every coin gets its entry's relative transform and,
// when its coin type exists and the coin has a static mesh component: the type's mesh / material (only without an override blueprint), the
// collision profile and channel responses. Finally the owner's RedCoins (+0x4B8) = SpawnedCoins.
void URedCoinTimedQuestComponent::SyncCoins()
{
	TOptional<FNetVarRef> Leaf = ServerDataRef.FindLeaf(FName("CoinTransforms_v2"), false); // +0x2D0, 0x1446b1ee0
	if (!Leaf.IsSet())
	{
		return;
	}
	const TArray<FRedCoinEntry> Entries = ReadCoinEntries();
	CoinEntries = Entries;     // +0x488
	Unknown4F0 = Unknown4A0;   // 0x1440c3380
	const int32 NumEntries = Entries.Num();
	if (NumEntries != SpawnedCoins.Num())
	{
		if (NumEntries >= SpawnedCoins.Num())
		{
			for (int32 ToSpawn = NumEntries - SpawnedCoins.Num(); ToSpawn > 0; --ToSpawn)
			{
				UClass* CoinClass = RedcoinBlueprint.Get(); // +0x470
				const FName CoinType = CoinEntries[SpawnedCoins.Num()].CoinType;
				if (!CoinType.IsNone())
				{
					if (const FCoinType* Type = CoinTypes.Find(CoinType)) // +0x548
					{
						if (Type->OverrideBlueprint.Get() != nullptr)
						{
							CoinClass = Type->OverrideBlueprint.Get();
						}
					}
				}
				const FActorSpawnParameters SpawnParameters; // 0x1440299f0
				// UWorld::SpawnActor 0x143abc570 (class re-checked as an AA2RedCoinActor subclass, else null); AttachToActor 0x1434f6070 with
				// the static rules 0x149543bb8 {2, 2, 2, false}; no null check on the spawned actor in shipping.
				AActor* Spawned = GetWorld()->SpawnActor(CoinClass, nullptr, nullptr, SpawnParameters);
				Spawned->AttachToActor(GetOwner(), FAttachmentTransformRules::SnapToTargetIncludingScale, NAME_None);
				SpawnedCoins.Add(static_cast<AA2RedCoinActor*>(Spawned));
			}
		}
		else
		{
			for (int32 ToRemove = SpawnedCoins.Num() - NumEntries; ToRemove > 0; --ToRemove)
			{
				AA2RedCoinActor* Coin = SpawnedCoins.Pop(); // shrinks (0x140fb56b0)
				Coin->Destroy(false, true);                 // 0x1434fb6e0
				if (Unknown359 != 0)                        // ULuauBehavior +0x359
				{
					Coin->bShownInScene = true;
					if (Coin->bUsesSceneManager)
					{
						UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(Coin->StaticMeshComponent, true);
					}
					else
					{
						Coin->StaticMeshComponent->SetHiddenInGame(false);
					}
				}
				--Unknown498;
			}
		}
	}
	for (int32 Index = 0; Index < NumEntries; ++Index)
	{
		const FRedCoinEntry& Entry = Entries[Index];
		AA2RedCoinActor* Coin = SpawnedCoins.GetData()[Index]; // indexed like the entries, no bounds check in shipping
		if (Coin == nullptr)
		{
			continue;
		}
		Coin->SetActorRelativeTransform(Entry.Transform, false, nullptr, ETeleportType::None); // 0x14351b670
		const FCoinType* Type = CoinTypes.Find(Entry.CoinType);
		if (Type == nullptr)
		{
			continue;
		}
		UStaticMeshComponent* Mesh = Coin->FindComponentByClass<UStaticMeshComponent>(); // vtable +0x6F0
		if (Mesh == nullptr)
		{
			continue;
		}
		if (Type->OverrideBlueprint.Get() == nullptr)
		{
			UMaterialInterface* TypeMaterial = Type->Material; // FCoinType +0x10
			UStaticMesh* TypeMesh = Type->StaticMeshes;        // FCoinType +0x08
			UStaticMeshComponent* MaterialMesh = Coin->FindComponentByClass<UStaticMeshComponent>();
			UStaticMesh* CurrentMesh = Coin->StaticMeshComponent->GetStaticMesh(); // +0x2C0 -> +0x560
			UMaterialInterface* CurrentMaterial = MaterialMesh->GetMaterial(0);    // 0x143823820
			if (CurrentMesh != TypeMesh || CurrentMaterial != TypeMaterial)
			{
				if (Coin->bShownInScene && Coin->bUsesSceneManager)
				{
					UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(Coin->StaticMeshComponent);
				}
				Coin->StaticMeshComponent->SetStaticMesh(TypeMesh);      // vtable +0xA68
				Coin->StaticMeshComponent->SetMaterial(0, TypeMaterial); // vtable +0x668
				if (Coin->bShownInScene && Coin->bUsesSceneManager)
				{
					UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(Coin->StaticMeshComponent, true);
				}
			}
		}
		Mesh->SetCollisionProfileName(FName(Entry.bCollectedByDisc ? "OverlapOnlyProp" : "OverlapOnlyPawn"), true); // vtable +0x738
		Coin->bCollectedByDisc = Entry.bCollectedByDisc;                         // +0x2A0
		Mesh->SetCollisionResponseToChannel(ECC_GameTraceChannel6, ECR_Overlap); // vtable +0x970 (19, 1)
		Mesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);          // (3, 2)
		Mesh->SetCollisionObjectType(ECC_GameTraceChannel4);                     // vtable +0x740 (17)
	}
	// owner cast without a null check in shipping
	Cast<AA2RedCoinTimedQuestActor>(GetOwner())->RedCoins = SpawnedCoins; // +0x4B8
}

// native thunk 0x1452e3e80 (empty)
void URedCoinTimedQuestComponent::OnBeforeEnterCoinEditMode()
{
}

// native thunk 0x1452e3e80 (empty)
void URedCoinTimedQuestComponent::OnEnterCoinEditMode()
{
}

// native thunk 0x1452e3e80 (empty)
void URedCoinTimedQuestComponent::OnExitCoinEditMode()
{
}

// native thunk 0x145339db0, impl 0x145471f40
void URedCoinTimedQuestComponent::OnThrustersStateChanged(const AVRPawn* Pawn, const bool IsOn)
{
	if (!IsOn)
	{
		return;
	}

	if (ThrusterResponseType == EA2RedCoinThrusterResponseType::PreventThrusters)
	{
		Pawn->BoostComponent->AddThrusterDisablingComponent(this);
	}
	else if (ThrusterResponseType == EA2RedCoinThrusterResponseType::FailOnThrusters)
	{
		UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>();
		Progression->StopQuest(TargetQuest.Guid, EQuestDelegateEndReason::Failed); // impl 0x144693ad0
	}
}

// slot 196, 0x145471a10
void URedCoinTimedQuestComponent::LuauSlot196_OnServerDataChanged()
{
	Super::LuauSlot196_OnServerDataChanged(); // 0x1446f05e0
	AA2RedCoinTimedQuestActor* QuestActor = Cast<AA2RedCoinTimedQuestActor>(GetOwner()); // owner +0x98, not null-checked in shipping
	QuestActor->DoubleTickSoundDuration = DoubleTickSoundDuration; // +0x340 <- +0x450
	QuestActor->Duration = Duration;                               // +0x344 <- +0x454
	if (TargetQuest.Guid.IsValid()) // the four dwords of +0x458 OR-ed
	{
		if (UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>()) // 0x1446849a0
		{
			Progression->UnregisterQuestListener(this); // 0x14548d9b0(subobject +0x30, this)
			FA2QuestDelegateSet& Delegates = Progression->RegisterQuestListener(TargetQuest.Guid, this); // 0x1454684e0(+0x30, &TargetQuest, this)
			Delegates.OnQuestStarted.AddUObject(this, &URedCoinTimedQuestComponent::HandleQuestStarted); // 0x143fc0530
			Delegates.OnQuestEnded.AddUObject(this, &URedCoinTimedQuestComponent::HandleQuestEnded);    // 0x1432e1240 on +0x20
		}
		// owner vtable +0x6F0 (FindComponentByClass), then the SetQuestID body 0x144692b80; no null check in shipping
		QuestActor->FindComponentByClass<UA2QuestProgressComponent>()->SetQuestID(TargetQuest.Guid);
	}
	SyncCoins(); // 0x14548ed10
}

// slot 200, 0x14545e470
void URedCoinTimedQuestComponent::LuauSlot200_UnbindNetVars()
{
	Super::LuauSlot200_UnbindNetVars(); // 0x1446cd5e0
	for (AA2RedCoinActor* Coin : SpawnedCoins) // +0x478
	{
		if (Coin != nullptr)
		{
			Coin->Destroy(false, true); // 0x1434fb6e0
		}
	}
	SpawnedCoins.Empty();
	if (UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		Progression->UnregisterQuestListener(this); // 0x14548d9b0(subobject +0x30, this)
	}
}

// 0x145470c80: the target quest started on this client: the coins are shown, the quest actor starts its unique-client timer for the local
// pawn, and the thruster response is armed.
void URedCoinTimedQuestComponent::HandleQuestStarted()
{
	AA2RedCoinTimedQuestActor* QuestActor = Cast<AA2RedCoinTimedQuestActor>(GetOwner());
	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()); // 0x145350490 body
	if (LocalPawn == nullptr)
	{
		return;
	}
	for (AA2RedCoinActor* Coin : SpawnedCoins) // +0x478, no null check in shipping
	{
		Coin->bShownInScene = true; // +0x2A1
		if (Coin->bUsesSceneManager) // +0x2A2
		{
			UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(Coin->StaticMeshComponent, true); // +0x2C0
		}
		else
		{
			Coin->StaticMeshComponent->SetHiddenInGame(false);
		}
	}
	QuestActor->OnClientOwningConnectionInteraction(LocalPawn, 0); // IA2OwningConnectionInterface (+0x298) slot 2
	if (LocalPawn->bDoDebugMovement) // pawn +0xC40
	{
		return;
	}
	if (ThrusterResponseType == EA2RedCoinThrusterResponseType::PreventThrusters) // +0x468
	{
		LocalPawn->BoostComponent->AddThrusterDisablingComponent(this); // pawn +0x1BE0
	}
	else if (ThrusterResponseType == EA2RedCoinThrusterResponseType::FailOnThrusters)
	{
		AVRPlayerController* Controller = LocalPawn->vrController; // pawn +0x1C30
		if (Controller != nullptr && Controller->bThrustersOn) // +0xC40
		{
			GetWorld()->GetSubsystem<UClientProgression>()->StopQuest(TargetQuest.Guid, EQuestDelegateEndReason::Failed); // 0x144693ad0
		}
		else if (Controller != nullptr) // shipping adds to the null controller's +0xC30 list without a check
		{
			Controller->OnThrustersStateChanged.AddDynamic(this, &URedCoinTimedQuestComponent::OnThrustersStateChanged); // +0xC30
		}
	}
}

// 0x145470720: the target quest ended on this client: the thruster response is released, the coins are hidden and collected, and the
// quest actor's unique-client timer stops (canceled / succeeded) or fails (failed).
void URedCoinTimedQuestComponent::HandleQuestEnded(EQuestDelegateEndReason EndReason)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()->GetWorld()); // world vtable +0x188 (GetWorld)
	if (LocalPawn != nullptr && !LocalPawn->bDoDebugMovement)
	{
		if (ThrusterResponseType == EA2RedCoinThrusterResponseType::PreventThrusters)
		{
			LocalPawn->BoostComponent->RemoveThrusterDisablingComponent(this);
		}
		else if (ThrusterResponseType == EA2RedCoinThrusterResponseType::FailOnThrusters && LocalPawn->vrController != nullptr)
		{
			LocalPawn->vrController->OnThrustersStateChanged.RemoveDynamic(this, &URedCoinTimedQuestComponent::OnThrustersStateChanged);
		}
	}
	for (AA2RedCoinActor* Coin : SpawnedCoins)
	{
		Coin->bShownInScene = false;
		if (Coin->bUsesSceneManager)
		{
			UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(Coin->StaticMeshComponent);
		}
		else
		{
			Coin->StaticMeshComponent->SetHiddenInGame(true);
		}
		Coin->Collect(); // 0x145485e80
	}
	AA2RedCoinTimedQuestActor* QuestActor = Cast<AA2RedCoinTimedQuestActor>(GetOwner());
	if ((uint8)EndReason < 2)
	{
		QuestActor->StopTimerFromUniqueClient(); // vtable +0x738 (slot 231)
	}
	else if (EndReason == EQuestDelegateEndReason::Failed)
	{
		QuestActor->FailQuestFromUniqueClient(); // vtable +0x730 (slot 230)
	}
}
