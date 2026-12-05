// @reconstructed
// NOTE: all UFUNCTIONs done. ctor (0x145495b10) only default-initialises members: native multicast delegates at +0x350 (type/use unknown, TODO) and +0x368.
// NOTE: setters use the COMPARE_ASSIGN pattern (no push-model dirty call in shipping, so push model is compiled out).
// NOTE: the three NotifyReplicated* exec thunks share one folded body: broadcast the static and the per-instance delegate.
#include "AAxPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"

AAxPlayerState::FOnAxPlayerStateUpdated AAxPlayerState::OnAnyPlayerStateUpdated;

void AAxPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AAxPlayerState, TeamIndex);
	DOREPLIFETIME(AAxPlayerState, TeamSlotIndex);
	DOREPLIFETIME(AAxPlayerState, PresenceString);
}

// native thunk 0x1452f5e70
FString AAxPlayerState::GetPresenceString() const
{
	return PresenceString;
}

// native thunk 0x1452f5eb0
int32 AAxPlayerState::GetTeamIndex() const
{
	return TeamIndex;
}

// native thunk 0x1452f5ee0
int32 AAxPlayerState::GetTeamSlotIndex() const
{
	return TeamSlotIndex;
}

// native thunk 0x1452f5f10
void AAxPlayerState::NotifyReplicatedPresenceString()
{
	// impl 0x1454b5fc0 (shared by all three OnRep handlers)
	OnAnyPlayerStateUpdated.Broadcast(this);
	OnPlayerStateUpdated.Broadcast(this);
}

// native thunk 0x1452f5f10
void AAxPlayerState::NotifyReplicatedTeamIndex()
{
	// impl 0x1454b5fc0 (shared by all three OnRep handlers)
	OnAnyPlayerStateUpdated.Broadcast(this);
	OnPlayerStateUpdated.Broadcast(this);
}

// native thunk 0x1452f5f10
void AAxPlayerState::NotifyReplicatedTeamSlotIndex()
{
	// impl 0x1454b5fc0 (shared by all three OnRep handlers)
	OnAnyPlayerStateUpdated.Broadcast(this);
	OnPlayerStateUpdated.Broadcast(this);
}

// native thunk 0x1452f70a0
void AAxPlayerState::SetPresenceString_Implementation(const FString& NewPresenceString)
{
	// impl 0x1454c7e60 (vtable +0x7E0 of AAxPlayerState::vftable 0x14849e580)
	FString NewValue = NewPresenceString;
	if (IsSpectator()) // APlayerState+0x2A2 bit 1
	{
		NewValue = FString("Spectator - ") + NewPresenceString;
	}
	if (PresenceString != NewValue)
	{
		PresenceString = NewValue;
	}
}

// native thunk 0x1452f7140
void AAxPlayerState::SetTeamIndex(int32 NewTeamIndex)
{
	COMPARE_ASSIGN_AND_MARK_PROPERTY_DIRTY(AAxPlayerState, TeamIndex, NewTeamIndex, this);
}

// native thunk 0x1452f71d0
void AAxPlayerState::SetTeamSlotIndex(int32 NewTeamSlotIndex)
{
	COMPARE_ASSIGN_AND_MARK_PROPERTY_DIRTY(AAxPlayerState, TeamSlotIndex, NewTeamSlotIndex, this);
}

