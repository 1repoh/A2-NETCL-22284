// @reconstructed
// NOTE: Done: OnRep_Data, Server_ApplyData, Server_RequestWorldTime, and Client_FailedLock (empty). RPC _Implementation slots are 0x878..0x8C0 in vtable 0x1484647f8.
// NOTE: TODO: the five lock RPCs (shared folded body that touches USandboxEngine +0x2A0), Client_UpdateWorldTime and Server_ExitLevelEditor.
#include "ALevelEditorPawn.h"
#include "Net/UnrealNetwork.h"
#include "Engine/World.h"

void ALevelEditorPawn::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ALevelEditorPawn, RepData);
}

// native thunk 0x1452d63f0
void ALevelEditorPawn::Client_FailedLock_Implementation(const FString& idx)
{
	// Empty in shipping (vtable slot 0x890 -> 0x140f9a450).
}

// native thunk 0x1452d6490
void ALevelEditorPawn::Client_LockedObject_Implementation(const FString& idx)
{
	// TODO(ida 0x1452d72f0): GetWorld()->GetSubsystem<USandboxEngine>() (0x1446b2f20), then a TSet<FString>-style operation by hash on its member +0x2A0 (0x1410023d0) with idx.
	//   The lock RPCs Client_LockedObject/ObjectUnlocked/SuccessfullyLockedObject and Server_AttemptLockObject/UnlockObject all share this one folded body.
}

// native thunk 0x1452d6530
void ALevelEditorPawn::Client_ObjectUnlocked_Implementation(const FString& idx)
{
	// TODO(ida 0x1452d72f0): GetWorld()->GetSubsystem<USandboxEngine>() (0x1446b2f20), then a TSet<FString>-style operation by hash on its member +0x2A0 (0x1410023d0) with idx.
	//   The lock RPCs Client_LockedObject/ObjectUnlocked/SuccessfullyLockedObject and Server_AttemptLockObject/UnlockObject all share this one folded body.
}

// native thunk 0x1452d65d0
void ALevelEditorPawn::Client_SuccessfullyLockedObject_Implementation(const FString& idx)
{
	// TODO(ida 0x1452d72f0): GetWorld()->GetSubsystem<USandboxEngine>() (0x1446b2f20), then a TSet<FString>-style operation by hash on its member +0x2A0 (0x1410023d0) with idx.
	//   The lock RPCs Client_LockedObject/ObjectUnlocked/SuccessfullyLockedObject and Server_AttemptLockObject/UnlockObject all share this one folded body.
}

// native thunk 0x1452d6670
void ALevelEditorPawn::Client_UpdateWorldTime_Implementation(double clientTimestamp, double serverTimestamp)
{
	// TODO(ida 0x1452d7350): walks a global array of 16-byte entries backwards, calling vfunc +0x60(clientTimestamp, serverTimestamp) on each live entry, then continues past 0x1452d73f2. Not identified.
}

// native thunk 0x1452d6750
void ALevelEditorPawn::OnRep_Data()
{
	if (!IsLocallyControlled())
	{
		SetActorLocationAndRotation(RepData.position, RepData.rotation, false, nullptr, ETeleportType::None);
	}
}

// native thunk 0x1452d6770
void ALevelEditorPawn::Server_ApplyData_Implementation(const FReplicatedLevelEditorTransformData& NewData)
{
	SetActorLocationAndRotation(NewData.position, NewData.rotation, false, nullptr, ETeleportType::None);
	RepData = NewData;
}

// native thunk 0x1452d6850
void ALevelEditorPawn::Server_AttemptLockObject_Implementation(const FString& idx)
{
	// TODO(ida 0x1452d72f0): GetWorld()->GetSubsystem<USandboxEngine>() (0x1446b2f20), then a TSet<FString>-style operation by hash on its member +0x2A0 (0x1410023d0) with idx.
	//   The lock RPCs Client_LockedObject/ObjectUnlocked/SuccessfullyLockedObject and Server_AttemptLockObject/UnlockObject all share this one folded body.
}

// native thunk 0x1452d68f0
void ALevelEditorPawn::Server_ExitLevelEditor_Implementation(APlayerController* avrPlayerController)
{
	// TODO(ida 0x1452d7dc0): if avrPlayerController is valid and has a pawn (+0x338) and +0x2D8 set and IsA(0x1452d5b90 class): spawns a replacement pawn (0x1452d6ea0 / 0x1434fb6e0),
	//   possesses it (0x1438303d0) and notifies a world-level manager (0x1452d6ee0 -> 0x1452d6d70). Not reconstructed.
}

// native thunk 0x1452d6980
void ALevelEditorPawn::Server_RequestWorldTime_Implementation(double clientTimestamp)
{
	// TODO(ida 0x1452d7efc): the server time is the double at UWorld+0x6C0, narrowed to float. Which UWorld time field this is (TimeSeconds/RealTimeSeconds/...) is not confirmed; GetTimeSeconds() is assumed.
	Client_UpdateWorldTime(clientTimestamp, (double)(float)GetWorld()->GetTimeSeconds());
}

// native thunk 0x1452d6a10
void ALevelEditorPawn::Server_UnlockObject_Implementation(const FString& idx)
{
	// TODO(ida 0x1452d72f0): GetWorld()->GetSubsystem<USandboxEngine>() (0x1446b2f20), then a TSet<FString>-style operation by hash on its member +0x2A0 (0x1410023d0) with idx.
	//   The lock RPCs Client_LockedObject/ObjectUnlocked/SuccessfullyLockedObject and Server_AttemptLockObject/UnlockObject all share this one folded body.
}

