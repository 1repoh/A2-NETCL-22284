// @reconstructed
// NOTE: Done: OnRep_Data, GetLifetimeReplicatedProps, Server_ApplyData_Implementation (vtable slot 149 = 0x145482f00:
// NOTE:   RepData = NewData + push-model dirty; OnRep_Data is not called on the server).
#include "UA2SpectatorEntity.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "UA2ReplaySystem.h"
#include "ASpectatorCameraManagerPawn.h"
#include "Engine/World.h"

// vtable slot 62, shipping 0x145467220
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
	// impl 0x145482f00 (vtable slot 149): copy into RepData (+0x108), push-model dirty (rep index 2), then a discarded GetWorld().
	RepData = NewData;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2SpectatorEntity, RepData, this);
}

// slot 118, 0x14545b7d0: UA2Entity::BeginPlay (0x145418550), then this spectator joins the replay system's recorded spectators.
void UA2SpectatorEntity::BeginPlay()
{
	Super::BeginPlay();
	if (UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>()) // 0x145358580
	{
		ReplaySystem->RecordedSpectators.Add(this); // +0x50
	}
}

// slot 119, 0x145461d40: UA2Entity::EndPlay (0x145421eb0), then every occurrence is removed from the recorded spectators.
void UA2SpectatorEntity::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>())
	{
		ReplaySystem->RecordedSpectators.Remove(this);
	}
}

// slot 121, 0x145488880: UA2Entity::TickComponent (0x1454452c0), then the remote pawn update.
void UA2SpectatorEntity::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateRemotePawnTransform(DeltaTime);
}

// 0x14545a2c0: only for a pawn that is not locally controlled (and with a renderer): the pawn location moves toward RepData.position and
// its rotation slerps toward LocalData.rotation, both by clamp(DeltaTime * 10, 0, 1); no sweep, no teleport.
void UA2SpectatorEntity::UpdateRemotePawnTransform(float DeltaTime)
{
	if (Pawn == nullptr || renderer == nullptr || Pawn->IsLocallyControlled()) // +0x100, +0xB8, vtable +0x7D8
	{
		return;
	}
	const double Alpha = FMath::Clamp(DeltaTime * 10.0f, 0.0f, 1.0f);
	const FVector Current = Pawn->GetActorLocation();
	const FVector NewLocation = Current + (RepData.position - Current) * Alpha; // +0x108
	const FQuat NewRotation = FQuat::Slerp(Pawn->GetActorQuat(), LocalData.rotation.Quaternion(), Alpha); // +0xE8
	Pawn->SetActorLocationAndRotation(NewLocation, NewRotation, false, nullptr, ETeleportType::None);
}

// ctor 0x145455410 (shipping; UA2Entity() 0x14540db70 first). LocalData / RepData are copied from zero-vector statics (struct defaults).
UA2SpectatorEntity::UA2SpectatorEntity()
{
	PrimaryComponentTick.bCanEverTick = true; // byte +0x42 |= 2
}
