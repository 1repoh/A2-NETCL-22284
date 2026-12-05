// @reconstructed
// NOTE: done: all 4 UFUNCTIONs. The three CoinEditMode handlers are empty in shipping (shared folded empty thunk).
// NOTE: No virtuals file for this class (ctor/BeginPlay etc. not in the decomp yet).
#include "URedCoinTimedQuestComponent.h"
#include "AVRPawn.h"
#include "UBasicBoostComponent.h"
#include "UClientProgression.h"
#include "Engine/World.h"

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
