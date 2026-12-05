// @reconstructed
// NOTE: complete. The real vtable is 0x1484e8bc0 (decomp/virtuals showed ADiscEntity's, because the ctor was inlined).
// NOTE: GetLifetimeReplicatedProps override 0x1453eaa80 = Super (0x145370710) + DOREPLIFETIME(AGolfBall, StrokeCount) (no condition).
// NOTE: The ctor (ictor 0x145321710) only sets StrokeCount = 0 after the ADiscEntity ctor. Slot 84 (0x145322450) is UHT-generated.
// NOTE: OnStrokeCountChanged is empty in shipping (thunk calls the folded empty function).
#include "AGolfBall.h"
#include "Net/UnrealNetwork.h"

void AGolfBall::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AGolfBall, StrokeCount);
}

// native thunk 0x1452e3e80
void AGolfBall::OnStrokeCountChanged()
{
}
