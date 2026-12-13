// @reconstructed
// NOTE: Done: ctor (0x145453da0), BeginPlay (slot 114, 0x14545aff0), all 3 UFUNCTIONs (OnButtonPressedLocally 0x14546f410,
// NOTE:   OnRedCoinTimedQuestEndedLocally 0x145470ef0, OnThrustersStateChanged 0x145471f10), helpers FailActiveQuest 0x145463b70
// NOTE:   and RemoveThrusterResponse 0x14548d320 (private, non-reflected).
// NOTE: BeginPlay also binds OnRedCoinTimedQuestEndedLocally to the NON-reflected FA2OnRedCoinTimedQuestEndedLocally member at
// NOTE:   AA2RedCoinTimedQuestActor +0x330 (0x14545b161).
// NOTE: Findings: FailActiveQuest calls AA2TimedQuestActor vtable slot 230 (+0x730) = FailQuestFromUniqueClient (a virtual UFUNCTION,
// NOTE:   see its exec thunk 0x1434ab080). The quest's IA2OwningConnectionInterface I-vtable +0x10 is called with the group's
// NOTE:   progress bit. 0x14468ad20 = UA2QuestProgressComponent::GetProgressOnLocalClient impl.
#include "AA2RedCoinTimedQuestManagerActor.h"
#include "AA2RedCoinTimedQuestActor.h"
#include "AA2ProgressionButtonActor.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UBasicBoostComponent.h"
#include "UA2QuestProgressComponent.h"
#include "Components/SceneComponent.h"

// shipping 0x145453da0 (default ctor: AActor::AActor() fetches the initializer itself)
AA2RedCoinTimedQuestManagerActor::AA2RedCoinTimedQuestManagerActor()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	ActiveGroupIndex = -1;
	ActivePairIndex = -1;
	NumberOfGroupCompletionsToComplete = 3;
	ThrusterResponseType = EA2RedCoinTimedQuestManagerThrusterResponseType::FailOnThrusters;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

// slot 114, shipping 0x14545aff0
void AA2RedCoinTimedQuestManagerActor::BeginPlay()
{
	Super::BeginPlay();

	for (FA2RedCoinTimedQuestArray& Group : Groups)
	{
		for (FA2RedCoinTimedQuestManagerPair& Pair : Group.Pairs)
		{
			if (Pair.Button && Pair.RedCoinTimedQuest)
			{
				Pair.Button->OnButtonPressedLocally.AddDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnButtonPressedLocally);
				// 0x14545b161: non-reflected delegate at quest +0x330
				Pair.RedCoinTimedQuest->OnRedCoinTimedQuestEndedLocally.AddDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnRedCoinTimedQuestEndedLocally);
				Pair.RedCoinTimedQuest->Button = Pair.Button;
			}
		}
	}
}

// shipping 0x145463b70
bool AA2RedCoinTimedQuestManagerActor::FailActiveQuest()
{
	if (Groups.IsValidIndex(ActiveGroupIndex) && ActivePairIndex >= 0 && ActivePairIndex < Groups[ActiveGroupIndex].Pairs.Num())
	{
		// vtable slot 230 (+0x730)
		Groups[ActiveGroupIndex].Pairs[ActivePairIndex].RedCoinTimedQuest->FailQuestFromUniqueClient();
		ActiveGroupIndex = -1;
		ActivePairIndex = -1;
		return true;
	}
	return false;
}

// shipping 0x14548d320
void AA2RedCoinTimedQuestManagerActor::RemoveThrusterResponse(const AVRPawn* Pawn)
{
	if (Pawn->bDoDebugMovement)
	{
		return;
	}

	if (ThrusterResponseType == EA2RedCoinTimedQuestManagerThrusterResponseType::FailOnThrusters)
	{
		if (IsValid(Pawn) && Pawn->vrController)
		{
			Pawn->vrController->OnThrustersStateChanged.RemoveDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnThrustersStateChanged);
		}
	}
	else if (ThrusterResponseType == EA2RedCoinTimedQuestManagerThrusterResponseType::PreventThrusters)
	{
		if (IsValid(Pawn) && Pawn->vrController)
		{
			Pawn->BoostComponent->RemoveThrusterDisablingComponent(RootComponent);
		}
	}
}

// native thunk 0x1452f5f30, impl 0x14546f410
void AA2RedCoinTimedQuestManagerActor::OnButtonPressedLocally(AA2ProgressionButtonActor* Button, AVRPawn* VRPawn)
{
	if (FailActiveQuest())
	{
		// Pressing a button while a quest is running cancels it.
		RemoveThrusterResponse(VRPawn);
		return;
	}

	if (!VRPawn->bDoDebugMovement)
	{
		if (ThrusterResponseType == EA2RedCoinTimedQuestManagerThrusterResponseType::FailOnThrusters)
		{
			if (IsValid(VRPawn))
			{
				if (AVRPlayerController* Controller = VRPawn->vrController)
				{
					if (Controller->bThrustersOn)
					{
						return;
					}
					Controller->OnThrustersStateChanged.AddDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnThrustersStateChanged);
				}
			}
		}
		else if (ThrusterResponseType == EA2RedCoinTimedQuestManagerThrusterResponseType::PreventThrusters)
		{
			if (IsValid(VRPawn) && VRPawn->vrController)
			{
				VRPawn->BoostComponent->AddThrusterDisablingComponent(RootComponent);
			}
		}
	}

	for (int32 GroupIndex = 0; GroupIndex < Groups.Num(); ++GroupIndex)
	{
		const TArray<FA2RedCoinTimedQuestManagerPair>& Pairs = Groups[GroupIndex].Pairs;
		for (int32 PairIndex = 0; PairIndex < Pairs.Num(); ++PairIndex)
		{
			if (Pairs[PairIndex].Button == Button)
			{
				AA2RedCoinTimedQuestActor* Quest = Groups[GroupIndex].Pairs[PairIndex].RedCoinTimedQuest;
				const bool bGroupAlreadyCompleted = (Quest->QuestProgressComponent->GetProgressOnLocalClient() & (1 << GroupIndex)) != 0;
				// IA2OwningConnectionInterface I-vtable +0x10
				Quest->OnClientOwningConnectionInteraction(VRPawn, bGroupAlreadyCompleted);
				ActiveGroupIndex = GroupIndex;
				ActivePairIndex = PairIndex;
				return;
			}
		}
	}
}

// native thunk 0x1452f6ac0, impl 0x145470ef0
void AA2RedCoinTimedQuestManagerActor::OnRedCoinTimedQuestEndedLocally(AA2RedCoinTimedQuestActor* RedCoinTimedQuestActor, const bool bCompleteNotFail, const AVRPawn* Pawn)
{
	if (Groups.IsValidIndex(ActiveGroupIndex) && ActivePairIndex >= 0 && ActivePairIndex < Groups[ActiveGroupIndex].Pairs.Num()
		&& Groups[ActiveGroupIndex].Pairs[ActivePairIndex].RedCoinTimedQuest == RedCoinTimedQuestActor)
	{
		ActiveGroupIndex = -1;
		ActivePairIndex = -1;
	}
	RemoveThrusterResponse(Pawn);
}

// native thunk 0x1452f6e30, impl 0x145471f10
void AA2RedCoinTimedQuestManagerActor::OnThrustersStateChanged(const AVRPawn* Pawn, const bool bOn)
{
	if (bOn)
	{
		FailActiveQuest();
		RemoveThrusterResponse(Pawn);
	}
}
