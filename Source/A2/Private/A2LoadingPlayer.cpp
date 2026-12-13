// @reconstructed
// NOTE: done: GetLifetimeReplicatedProps (0x145370690, TargetPlayer) and PossessedBy (0x145376300, a tail call to APawn::PossessedBy).
// NOTE: The InternalConstructor (0x1452ec250) only zeroes the non-reflected bool at +0x328 (bUnknown328).
// NOTE: OnTick/WantAddLoadingStage are BlueprintImplementableEvents, called from elsewhere (not from this class's vtable).
#include "A2LoadingPlayer.h"
#include "Net/UnrealNetwork.h"

void A2LoadingPlayer::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(A2LoadingPlayer, TargetPlayer);
}

void A2LoadingPlayer::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}
