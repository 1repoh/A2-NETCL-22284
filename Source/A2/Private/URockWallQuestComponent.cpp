// @reconstructed
// NOTE: Done: ctor (0x145456120, default ctor; ULuauBehavior() 0x1446c0250 without an initializer) and the five ULuauBehavior slot
// NOTE:   overrides: 191 0x145467bb0, 196 0x145471ba0, 200 0x14545e530, 207 0x145471e70, 208 0x14546ffe0, plus the two quest delegate
// NOTE:   targets 0x145470ee0 / 0x145470990.
// NOTE: Slots 196/200 use ISharedProgression::RegisterQuestListener 0x1454684e0 / UnregisterQuestListener 0x14548d9b0 (listener and count
// NOTE:   maps at interface +0xC0 / +0x1E0).
// NOTE: Slot 191: Version 2 with one migration (key 2 -> thunk 0x14545e090 -> 0x145458c10), reconstructed as RockWallMigrateToV2.
#include "URockWallQuestComponent.h"
#include "UClientProgression.h"
#include "Engine/World.h"
#include "NetworkedVariable.h"

// 0x145456120. The UPROPERTY arrays/struct/delegates are zeroed (+0x450..+0x4F8); ThrusterResponseType byte +0x490 = 0.
// ComponentName is move-assigned from an ANSI-built temporary (0x140fbd9e0, "rockWallQuest" 0x14856a550); DefaultNetVarNames = {} is
// TSet's initializer_list operator= (inlined Reset, then Append 0x1453906c0 with an empty list). Each registration calls
// URockWallQuestComponent::StaticClass (0x1453362b0) again; property name == net var name for all five (ANSI 0x1485162c0, 0x1485162a8,
// 0x148516290, 0x14851abc8, 0x14849adc8).
URockWallQuestComponent::URockWallQuestComponent()
{
	ThrusterResponseType = EA2RockWallThrusterResponseType::FailOnThrusters; // +0x490 = 0
	ComponentName = FString("rockWallQuest");
	DefaultNetVarNames = {};
	AddNetworkedProperty(PropertyOwner, StaticClass(), "DisabledHandholds", "DisabledHandholds");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "FailureHandholds", "FailureHandholds");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "RequiredHandholds", "RequiredHandholds");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "TargetQuest", "TargetQuest");
	AddNetworkedProperty(PropertyOwner, StaticClass(), "ThrusterResponseType", "ThrusterResponseType");
}

// 0x145458c10 (via the TFunction thunk 0x14545e090): ObjectData.Properties["ThrusterResponseType"] = the serialized Luau enum value
// (vtable 0x148050468: name "ThrusterResponseType", enum type id 3, value 0) through 0x144719cf0. The serialized bytes, from the
// FMemoryWriter in 0x144719cf0: the Luau value format version (byte 0x149580f20, constant 2: no writer), 1, the type descriptor
// (0x14471fd50: FBitWriter 1 bit 1, 3 bits tag 7, 12 bits type id 3 -> 0x3F 0x00; 2 bytes since its +2 flag is set), then the value
// (slot 1 0x14471e560 without the name: the byte at +0x28 = 0). An existing Properties child gets its byte array replaced (0x143d51430),
// otherwise a type-6 node is added (Malloc 0x50, tracker 0x1446bc830); "Properties" itself is created when missing.
static void RockWallMigrateToV2(FNetworkedObject* ObjectData)
{
	const FName PropertiesName("Properties");
	FNetworkedObject* Properties = nullptr;
	if (const int32* Index = ObjectData->ChildIndices.Find(PropertiesName)) // 0x1446bdcc0
	{
		Properties = static_cast<FNetworkedObject*>(ObjectData->Children[*Index].Get());
	}
	if (Properties == nullptr)
	{
		Properties = new FNetworkedObject(PropertiesName); // Malloc 0xA0 + 0x1446ab970
		NetVarTrackObjectAllocation(Properties);           // 0x1446a8020
		const int32 NewIndex = ObjectData->Children.Add(FNetVarNodePtr(Properties));
		ObjectData->ChildIndices.Add(PropertiesName, NewIndex);
	}
	TArray<uint8> Bytes;
	Bytes.Add(2);    // Luau value format version (0x149580f20)
	Bytes.Add(1);
	Bytes.Add(0x3F); // type descriptor: 1 | (7 << 1) | (3 << 4)
	Bytes.Add(0x00);
	Bytes.Add(0);    // EA2RockWallThrusterResponseType value 0
	const FName Name("ThrusterResponseType");
	if (Properties->ChildIndices.Find(Name) != nullptr)
	{
		if (FNetworkedVariable* Existing = Properties->FindChildByName(Name)) // 0x1446fe400
		{
			static_cast<FNetworkedBytes*>(Existing)->Value = MoveTemp(Bytes); // node +0x38, no type check in shipping
			return;
		}
	}
	FNetworkedBytes* Node = new FNetworkedBytes(Name, Bytes);
	NetVarTrackBytesAllocation(Node);
	const int32 NewIndex = Properties->Children.Add(FNetVarNodePtr(Node));
	Properties->ChildIndices.Add(Name, NewIndex);
}

// slot 191, 0x145467bb0: {Version 2, { 2 -> RockWallMigrateToV2 }}
FLuauBehaviorMigrations URockWallQuestComponent::LuauSlot191_GetMigrations()
{
	FLuauBehaviorMigrations Migrations;
	Migrations.Version = 2;
	Migrations.Migrations.Add(2, [](FNetworkedObject* ObjectData) { RockWallMigrateToV2(ObjectData); });
	return Migrations;
}

// slot 196, 0x145471ba0
void URockWallQuestComponent::LuauSlot196_OnServerDataChanged()
{
	Super::LuauSlot196_OnServerDataChanged(); // 0x1446f05e0
	if (!TargetQuest.Guid.IsValid()) // the four dwords of +0x480 OR-ed
	{
		return;
	}
	UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x1446849a0
	if (Progression == nullptr)
	{
		return;
	}
	Progression->UnregisterQuestListener(this); // 0x14548d9b0(subobject +0x30, this)
	FA2QuestDelegateSet& Delegates = Progression->RegisterQuestListener(TargetQuest.Guid, this); // 0x1454684e0(+0x30, &TargetQuest, this)
	Delegates.OnQuestStarted.AddUObject(this, &URockWallQuestComponent::HandleQuestStarted); // 0x143fc0530
	Delegates.OnQuestEnded.AddUObject(this, &URockWallQuestComponent::HandleQuestEnded);    // 0x143281240 on +0x20
	OnServerDataChangedEvent.Broadcast(); // +0x4D8
}

// slot 200, 0x14545e530
void URockWallQuestComponent::LuauSlot200_UnbindNetVars()
{
	Super::LuauSlot200_UnbindNetVars(); // 0x1446cd5e0
	if (UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		Progression->UnregisterQuestListener(this);
	}
	OnCleanupEvent.Broadcast(); // +0x498
}

// slot 207, 0x145471e70
void URockWallQuestComponent::LuauSlot207_ShowQuestObjects()
{
	OnStartInspectionEvent.Broadcast(); // +0x4E8
}

// slot 208, 0x14546ffe0
void URockWallQuestComponent::LuauSlot208_HideQuestObjects()
{
	OnEndInspectionEvent.Broadcast(); // +0x4A8
}

// 0x145470ee0
void URockWallQuestComponent::HandleQuestStarted()
{
	OnQuestStartEvent.Broadcast(); // +0x4C8
}

// 0x145470990
void URockWallQuestComponent::HandleQuestEnded(EQuestDelegateEndReason EndReason)
{
	OnQuestEndEvent.Broadcast(EndReason); // +0x4B8
}
