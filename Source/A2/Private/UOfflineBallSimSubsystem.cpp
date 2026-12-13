// @reconstructed
// NOTE: The ctor (inlined into the ictor 0x14532f380) only sets OfflineSimIndex (+0x30) to -2 (member initializer in the header).
// NOTE: RefreshOfflineSimulation 0x14547ad70 is called by ABallSimManager (BeginPlay / Tick), AVRPawn::BeginPlay (after setting
// NOTE:   LocalPlayer, 0x14547b6e0) and UPropMovementComponent (after editing Props, 0x14547b700).
#include "UOfflineBallSimSubsystem.h"
#include "ABallSimManager.h"
#include "AVRPawn.h"
#include "UPropMovementComponent.h"

// shipping 0x14547ad70
void UOfflineBallSimSubsystem::RefreshOfflineSimulation()
{
	ABallSimManager* Manager = BallSimManager.Get();
	if (Manager == nullptr)
	{
		return;
	}
	TArray<uint8> PlayerIndexes;
	uint8 LocalPlayerIndex = 0xFF;
	if (AVRPawn* Pawn = LocalPlayer.Get())
	{
		PlayerIndexes.Add(Pawn->PlayerIndex); // +0x1C22
		LocalPlayerIndex = Pawn->PlayerIndex;
	}
	Manager->CreateOrUpdateSimulation(OfflineSimIndex, 0, PlayerIndexes, nullptr, nullptr, LocalPlayerIndex); // 0x14545ccb0
	FBallSimulation* Sim = Manager->FindSimulation(OfflineSimIndex); // 0x1454689b0
	Sim->bUnknown08 = true;
	Sim->bFixedTimeStep = true;
	Sim->Balls.Reset();
	for (const TWeakObjectPtr<UPropMovementComponent>& PropPtr : Props)
	{
		UPropMovementComponent* Prop = PropPtr.Get();
		if (Prop != nullptr && !Prop->IsInBallSim()) // +0x4D0, the "in ball sim" flag
		{
			Sim->Balls.Add(Prop->UpdatedPrimitive); // +0xB0
		}
	}
}
