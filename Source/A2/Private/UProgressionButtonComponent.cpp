// @reconstructed
// NOTE: Done: OnPressed (impl 0x145470530).
#include "UProgressionButtonComponent.h"
#include "A2PropertyBag.h"
#include "UClientProgression.h"
#include "Engine/World.h"
#include "NetVarRef.h"
#include "NetworkedVariable.h"

// native thunk 0x145335350, impl 0x145470530
void UProgressionButtonComponent::OnPressed()
{
	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x1446849a0 (not null-checked in shipping)
	// 0x14469fe20: the "TargetQuest" leaf of the Luau property bag (+0x2D0); its string is parsed as a GUID (FGuid::Parse 0x1410eb9a0).
	TOptional<FNetVarRef> Field = A2PropertyBag::Field(this, FName(TEXT("TargetQuest")));
	if (!Field.IsSet())
	{
		return;
	}
	const FString QuestString = A2PropertyBag::GetString(this, FName(TEXT("TargetQuest")));
	FGuid QuestID;
	if (!FGuid::Parse(QuestString, QuestID))
	{
		return;
	}
	// 0x14468b0d0: the client's GetQuestState on its QuestInstance. Inactive / Active / Completed quests toggle between running and stopped.
	const FAARuntimeQuestState State = ClientProgression->GetQuestState(ClientProgression->QuestInstance, QuestID);
	if ((uint8)State.State - 1 <= 2)
	{
		if (ClientProgression->IsQuestRunning(QuestID)) // RunningQuests (+0x3E0) scan, inlined
		{
			ClientProgression->StopQuest(QuestID, EQuestDelegateEndReason::Canceled); // 0x144693ad0
		}
		else
		{
			ClientProgression->StartQuest(QuestID); // 0x144693840
		}
	}
}

// slot 203, 0x14546d7b0: the string default "TargetQuest" = "", then the base defaults (0x1446e56d0).
void UProgressionButtonComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	FNetworkedString* Node = new FNetworkedString(FName("TargetQuest"), FString(TEXT(""))); // Malloc 0x50, type 4
	NetVarTrackStringAllocation(Node);
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node));
	Defaults->ChildIndices.Add(Node->Name, Index);
	Super::LuauSlot203_BuildDefaults(Defaults);
}

// ctor 0x145455be0 (shipping; ULuauBehavior() 0x1446c0250 first)
UProgressionButtonComponent::UProgressionButtonComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ComponentName = FString("progressionButton"); // +0x360
	DefaultNetVarNames = { FName("TargetQuest") }; // +0x370
}
