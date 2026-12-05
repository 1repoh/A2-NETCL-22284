// @reconstructed
// NOTE: Done: ctor defaults (inlined into the ictor), OnWorldBeginPlay 0x1454ba8c0, Tick 0x1454cd820 (FTickableGameObject slot 0 of the
// NOTE:   secondary vtable 0x1484919f0), UpdateLODComponent 0x1454a47a0, the a2.SpectatorForceCodeLODsOff CVar (static init 0x140f0ad90).
// NOTE: Left: UpdateLODComponent's writes into UA2LODComponent (+0xAC distance, +0xB0 in-view flag, and the listener array at +0xC0:
// NOTE:   listener vtable +0x10 (Listener, Component, bInView)) are TODO: those members are protected/undeclared on UA2LODComponent
// NOTE:   (other owner). Original file: A2\Source\A2\Private\Utils\A2LODSubsystem.cpp.
// NOTE: The CVar is also read by UA2LODComponent::BeginPlay (0x1454a215a); it is file-static here (TODO share it if that owner needs it).
// NOTE: 0x1454ce3e0 / 0x1454ce9b0 (listed in the bin2 #4 handoff) are NOT LOD code (they lock a critical section; gravity-related).
#include "UA2LODSubsystem.h"
#include "AVRPawn.h"
#include "UA2GameInstance.h"
#include "UA2LODComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"

static TAutoConsoleVariable<bool> CVarSpectatorForceCodeLODsOff(
	TEXT("a2.SpectatorForceCodeLODsOff"),
	false,
	TEXT("Turns off all code-related lods, for use when recording replays in spectator. \n")
	TEXT("false: (default) LODs are enabled (fastest)\n")
	TEXT("true: LODs are disabled (slowest)\n"));

// slot 91, 0x1454ba8c0
void UA2LODSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	LODEntries.Reserve(100);
	GameInstance = Cast<UA2GameInstance>(InWorld.GetGameInstance());
	bIsListenServer = GetWorld() && GetWorld()->GetNetMode() == NM_ListenServer;
}

TStatId UA2LODSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UA2LODSubsystem, STATGROUP_Tickables);
}

// FTickableGameObject slot 0, 0x1454cd820
void UA2LODSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsListenServer)
	{
		return;
	}

	if (!Pawn.IsValid())
	{
		Pawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	}
	if (!Pawn.IsValid())
	{
		if (GetWorld()->GetFirstPlayerController() && GetWorld()->GetFirstPlayerController()->GetPawn())
		{
			Pawn = GetWorld()->GetFirstPlayerController()->GetPawn();
			UE_LOG(LogTemp, Display, TEXT("Assigned Spectator or LevelEditor Pawn to A2LODSubsystem"));
		}
	}
	if (!Pawn.IsValid())
	{
		return;
	}

	const FVector ViewerLocation = Pawn.Get()->GetActorLocation();
	const bool bForceVisible = CVarSpectatorForceCodeLODsOff.GetValueOnGameThread();

	for (FA2LODSubsystemEntry& Entry : LODEntries)
	{
		Entry.UpdateAccumulator += FMath::Min(DeltaTime * Entry.UpdateRate, 0.99f);
	}

	int32 NumUpdated = 0;
	while (LODEntries.Num() > 0 && NumUpdated < 40)
	{
		if (NextEntryIndex >= LODEntries.Num())
		{
			NextEntryIndex = 0;
			return;
		}
		FA2LODSubsystemEntry& Entry = LODEntries[NextEntryIndex++];
		if (Entry.UpdateAccumulator >= 1.f)
		{
			Entry.UpdateAccumulator = 0.f;
			UpdateLODComponent(Entry, ViewerLocation, bForceVisible);
			++NumUpdated;
		}
	}
}

// 0x1454a47a0
void UA2LODSubsystem::UpdateLODComponent(FA2LODSubsystemEntry& Entry, const FVector& ViewerLocation, bool bForceVisible)
{
	UA2LODComponent* Component = Entry.Component;
	AActor* Owner = Component->GetOwner();
	const FVector OwnerLocation = Owner->GetActorLocation();
	const float Distance = FVector::Distance(ViewerLocation, OwnerLocation);

	bool bInView;
	if (bForceVisible)
	{
		bInView = true;
	}
	else if (Pawn == Owner)
	{
		bInView = true;
	}
	else
	{
		bInView = GameInstance->IsSphereInViewFrustum(OwnerLocation, Component->LODRadius);
	}

	// TODO(ida 0x1454a47a0): Component +0xAC = Distance; Component +0xB0 = bInView; then for each non-null listener in the
	//   component's +0xC0 array: Listener->(vtable +0x10)(Component, bInView). Needs access to UA2LODComponent's members.
	(void)bInView;

	Entry.UpdateRate = FMath::Max(FMath::Min((13800.f - FMath::Min(Distance, 15000.f)) * (1.f / 13800.f), 1.f), 0.f) * 44.f + 2.f;
}
