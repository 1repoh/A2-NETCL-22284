// @reconstructed
// NOTE: Done: ctor, BeginPlay, the 3 Test* UFUNCTIONs (shared body 0x144693d10), SetupEndOfDayTimer 0x144693340, UpdateQuestsEndOfDay 0x144694320,
// NOTE:   file-static IsSameWeek 0x14468c420. Original source: A2\Source\AAProgression\Private\Core\A2QuestMasterActor.cpp.
// NOTE: The per-player reset itself is UServerProgression::UpdateQuests (0x144694270).
#include "AA2QuestMasterActor.h"
#include "AAProgressionTypes.h"
#include "UServerProgression.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "TimerManager.h"

namespace
{
	// 0x14468c420: both dates moved back to the start of their week (GetDayOfWeek days), then same year and same day of year.
	bool IsSameWeek(const FDateTime& A, const FDateTime& B)
	{
		const FDateTime WeekStartA = A - FTimespan(static_cast<int32>(A.GetDayOfWeek()), 0, 0, 0, 0);
		const FDateTime WeekStartB = B - FTimespan(static_cast<int32>(B.GetDayOfWeek()), 0, 0, 0, 0);
		return WeekStartB.GetYear() == WeekStartA.GetYear() && WeekStartB.GetDayOfYear() == WeekStartA.GetDayOfYear();
	}
}

// 0x144684d00
AA2QuestMasterActor::AA2QuestMasterActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
}

// slot 114 0x144688250
void AA2QuestMasterActor::BeginPlay()
{
	Super::BeginPlay();

	if (IsNetMode(NM_ListenServer) || IsNetMode(NM_Standalone))
	{
		SetupEndOfDayTimer();
	}
}

// native thunk 0x1446971d0
void AA2QuestMasterActor::TestUpdateQuestsDayRepetition()
{
	TestUpdateQuests(EA2QuestRepetition::Daily);
}

// native thunk 0x1446971f0
void AA2QuestMasterActor::TestUpdateQuestsMonthRepetition()
{
	TestUpdateQuests(EA2QuestRepetition::Monthly);
}

// native thunk 0x144697210
void AA2QuestMasterActor::TestUpdateQuestsWeekRepetition()
{
	TestUpdateQuests(EA2QuestRepetition::Weekly);
}

// 0x144693d10
void AA2QuestMasterActor::TestUpdateQuests(EA2QuestRepetition Repetition)
{
	FTimerManager& TimerManager = GetWorldTimerManager();
	if (TimerManager.TimerExists(EndOfDayTimerHandle))
	{
		TimerManager.ClearTimer(EndOfDayTimerHandle);
	}
	EndOfDayTimerHandle.Invalidate();

	const FDateTime Now = FDateTime::UtcNow();
	if (Repetition == EA2QuestRepetition::Once)
	{
		return;
	}

	int32 DaysBack;
	switch (Repetition)
	{
	case EA2QuestRepetition::Daily:   DaysBack = 1;  break;
	case EA2QuestRepetition::Weekly:  DaysBack = 7;  break;
	case EA2QuestRepetition::Monthly: DaysBack = 32; break;
	default:
		UpdateQuestsEndOfDay();
		return;
	}
	LastUpdate = Now - FTimespan(DaysBack, 0, 0, 0, 0);
	UpdateQuestsEndOfDay();
}

// 0x144693340
void AA2QuestMasterActor::SetupEndOfDayTimer()
{
	LastUpdate = FDateTime::UtcNow();
	const FDateTime StartOfToday(LastUpdate.GetYear(), LastUpdate.GetMonth(), LastUpdate.GetDay(), 0, 0, 0, 0);
	const FDateTime EndOfDay = StartOfToday + FTimespan(1, 0, 0, 1, 0);
	const double SecondsUntilTrigger = (EndOfDay - LastUpdate).GetTotalSeconds();

	GetWorldTimerManager().SetTimer(EndOfDayTimerHandle,
		FTimerDelegate::CreateUObject(this, &AA2QuestMasterActor::UpdateQuestsEndOfDay),
		static_cast<float>(SecondsUntilTrigger), false);

	UE_LOG(LogA2Progression, Display, TEXT("%s setting up next end of day timer. Now is %s, end of day today is %s, and seconds until the trigger is %f"),
		*GetName(), *LastUpdate.ToString(), *EndOfDay.ToString(), SecondsUntilTrigger);
}

// 0x144694320
void AA2QuestMasterActor::UpdateQuestsEndOfDay()
{
	UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		UE_LOG(LogA2Progression, Error, TEXT("%s unable to get world to UpdateQuestsEndOfDay()."), *GetNameSafe(this));
		return;
	}

	const FDateTime Now = FDateTime::UtcNow();
	const bool bNewDay = !(LastUpdate.GetYear() == Now.GetYear() && LastUpdate.GetDayOfYear() == Now.GetDayOfYear());
	const bool bSameWeek = IsSameWeek(LastUpdate, Now);
	const bool bNewMonth = !(LastUpdate.GetYear() == Now.GetYear() && LastUpdate.GetMonth() == Now.GetMonth());

	if (AGameStateBase* GameState = GetWorld()->GetGameState())
	{
		for (APlayerState* PlayerState : GameState->PlayerArray)
		{
			APawn* Pawn = PlayerState->GetPawn();
			UServerProgression* ServerProgression = GetWorld()->GetSubsystem<UServerProgression>();
			if (ServerProgression && Pawn)
			{
				if (bNewDay)
				{
					ServerProgression->UpdateQuests(Pawn, EA2QuestRepetition::Daily);
				}
				if (!bSameWeek)
				{
					ServerProgression->UpdateQuests(Pawn, EA2QuestRepetition::Weekly);
				}
				if (bNewMonth)
				{
					ServerProgression->UpdateQuests(Pawn, EA2QuestRepetition::Monthly);
				}
			}
		}
	}

	SetupEndOfDayTimer();
}
