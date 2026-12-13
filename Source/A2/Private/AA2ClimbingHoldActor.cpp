// @reconstructed
// NOTE: done: ctor (0x145452df0), GetCosmeticLoadout, SetBatchedClimbingHoldColor (impl 0x145482f60).
// NOTE: GetCosmeticLoadout's exec thunk calls the IA2CosmeticInterface virtual (interface subobject +0x298, vtable slot 2).
// NOTE: Verified: vtable 0x1484715d0 slot 2 = 0x141019a50 `mov rax,[rcx+8]; ret` -> this+0x298+8 = +0x2A0 = CosmeticLoadout.
#include "AA2ClimbingHoldActor.h"
#include "UA2CosmeticLoadout.h"
#include "Components/StaticMeshComponent.h"

AA2ClimbingHoldActor::AA2ClimbingHoldActor()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	SetRootComponent(StaticMeshComponent);
	CosmeticLoadout = CreateDefaultSubobject<UA2CosmeticLoadout>(TEXT("CosmeticLoadout"));
}

// native thunk 0x1452dec70 (calls the IA2CosmeticInterface virtual)
UA2CosmeticLoadout* AA2ClimbingHoldActor::GetCosmeticLoadout()
{
	return CosmeticLoadout;
}

// native thunk 0x1452df3b0, impl 0x145482f60
void AA2ClimbingHoldActor::SetBatchedClimbingHoldColor(const FLinearColor& Color)
{
	CosmeticLoadout->SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param::BaseColor, Color);
}
