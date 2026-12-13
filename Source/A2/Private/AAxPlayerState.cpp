// @reconstructed
// NOTE: all UFUNCTIONs done. ctor (0x145495b10) only default-initialises members: TeamIndex/TeamSlotIndex = -1 (in-class), native
// NOTE:   multicast delegates at +0x350 (OnPlayerNameChanged, broadcast by OnRep_PlayerName) and +0x368 (OnPlayerStateUpdated).
// NOTE: setters use the COMPARE_ASSIGN pattern (no push-model dirty call in shipping, so push model is compiled out).
// NOTE: the three NotifyReplicated* exec thunks share one folded body: broadcast the static and the per-instance delegate.
#include "AAxPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"

AAxPlayerState::FOnAxPlayerStateUpdated AAxPlayerState::OnAnyPlayerStateUpdated;

// vtable slot 62, shipping 0x1454aee00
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


// slot 214, 0x1454c0d80: APlayerState::Reset (0x143d8b250), then TeamIndex / TeamSlotIndex = -1 (one qword store).
void AAxPlayerState::Reset()
{
	Super::Reset();
	TeamIndex = -1;
	TeamSlotIndex = -1;
}

// slot 228, 0x1454ba1e0: APlayerState::OnRep_PlayerName (0x143d860a0), then the name listeners (+0x350) get GetPlayerName(), then the
// static and per-instance update notifications.
void AAxPlayerState::OnRep_PlayerName()
{
	Super::OnRep_PlayerName();
	OnPlayerNameChanged.Broadcast(GetPlayerName());
	OnAnyPlayerStateUpdated.Broadcast(this);
	OnPlayerStateUpdated.Broadcast(this);
}

// slot 248, 0x1454badb0: APlayerState::OverrideWith (0x143d861b0); from another AAxPlayerState the team indices and the presence
// string are taken over.
void AAxPlayerState::OverrideWith(APlayerState* PlayerState)
{
	Super::OverrideWith(PlayerState);
	if (AAxPlayerState* Other = Cast<AAxPlayerState>(PlayerState))
	{
		TeamIndex = Other->TeamIndex;
		TeamSlotIndex = Other->TeamSlotIndex;
		PresenceString = Other->PresenceString;
	}
}

// slot 249, 0x1454a5130: APlayerState::CopyProperties (0x143d69830); the team indices are copied into another AAxPlayerState.
void AAxPlayerState::CopyProperties(APlayerState* PlayerState)
{
	Super::CopyProperties(PlayerState);
	if (AAxPlayerState* Other = Cast<AAxPlayerState>(PlayerState))
	{
		Other->TeamIndex = TeamIndex;
		Other->TeamSlotIndex = TeamSlotIndex;
	}
}
