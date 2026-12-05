// @reconstructed
// NOTE: Done: OnRep_Data, GetLifetimeReplicatedProps. Server_ApplyData_Implementation is a virtual (slot +0x4A8 of the exec
// NOTE:   thunk) without a virtuals decomp file; body left TODO (most likely `RepData = NewData;` plus OnRep_Data()).
#include "UA2SpectatorEntity.h"
#include "Net/UnrealNetwork.h"

void UA2SpectatorEntity::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2SpectatorEntity, RepData);
}

// native thunk 0x1452fff60, impl 0x145471350
void UA2SpectatorEntity::OnRep_Data()
{
	LocalData = RepData;
}

// native thunk 0x1453000f0 (vtable +0x4A8)
void UA2SpectatorEntity::Server_ApplyData_Implementation(const FReplicatedTransformData& NewData)
{
	// TODO(ida UA2SpectatorEntity vtable slot 149): body not decompiled yet.
}
