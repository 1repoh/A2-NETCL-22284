// @reconstructed
// NOTE: Done: ctor (0x145497f00), Activate/Deactivate/BeginPlay/EndPlay, all 5 UFUNCTIONs: ReturnTool (0x1454c1590),
// NOTE:   Server_SpawnTool_Implementation (slot 322, 0x1454c1de0), Server_ToolTaken_Implementation (slot 323, 0x1454c2220),
// NOTE:   SpawnTool, ToolDestroyed. Logs are LogTemp Warning, as in shipping (A2ToolSpawnerKioskComponent.cpp:90/110/170/192).
// NOTE: Left: AA2ToolBase has an undeclared bool at +0x2FA (bin2 header) that ReturnTool tests; see the TODO there.
// NOTE: Findings: Server_SpawnTool builds an FActorSpawnParameters (Owner = GetOwner()) but never uses it: the actual spawn is
// NOTE:   delegated to Blueprint via SpawnToolViaBlueprint (0x145309790 = its Broadcast). 0x14351ac10 = SetActorLocationAndRotation,
// NOTE:   0x14351a6b0 = SetActorEnableCollision.
#include "UA2ToolSpawnerKioskComponent.h"
#include "AA2ToolBase.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

namespace
{
	const TCHAR* NetRoleString(const UActorComponent* Component)
	{
		return Component->GetOwner()->GetLocalRole() == ROLE_Authority ? TEXT("Server") : TEXT("Client");
	}
}

// shipping 0x145497f00
UA2ToolSpawnerKioskComponent::UA2ToolSpawnerKioskComponent()
{
	bUseAttachParentBound = true;
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);
	SetCollisionProfileName(TEXT("NoCollision"), true);
	SpawnReplacementDelay = 4.0f;
	StoredToolsMax = 2;
}

// slot 88, shipping 0x14549d200
void UA2ToolSpawnerKioskComponent::Activate(bool bReset)
{
	Super::Activate(bReset);
	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		SpawnToolTimerHandle.Invalidate();
		Server_SpawnTool();
	}
}

// slot 89, shipping 0x1454a6af0
void UA2ToolSpawnerKioskComponent::Deactivate()
{
	Super::Deactivate();
	for (AA2ToolBase* Tool : StoredTools)
	{
		if (IsValid(Tool))
		{
			Tool->Destroy();
		}
	}
}

// slot 118, shipping 0x1454a21b0
void UA2ToolSpawnerKioskComponent::BeginPlay()
{
	Super::BeginPlay();
	Activate(false);
}

// slot 119, shipping 0x1454aa240
void UA2ToolSpawnerKioskComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	for (AA2ToolBase* Tool : StoredTools)
	{
		if (IsValid(Tool))
		{
			Tool->Destroy();
		}
	}
	GetOwner()->GetWorldTimerManager().ClearAllTimersForObject(this);
}

// native thunk 0x14530a960, impl 0x1454c1590
void UA2ToolSpawnerKioskComponent::ReturnTool(AA2ToolBase* Tool)
{
	if (Tool == nullptr || Tool == CurrentTool)
	{
		return;
	}

	Tool->SetActorHiddenInGame(true);
	Tool->SetActorEnableCollision(false);

	if (GetOwner()->GetLocalRole() != ROLE_Authority)
	{
		return;
	}

	if (StoredTools.Num() >= StoredToolsMax)
	{
		Tool->Destroy();
		return;
	}

	// TODO(bin2): AA2ToolBase +0x2FA is an undeclared bool. Shipping:
	//   if (!Tool->Flag2FA) { if (Tool->ToolKiosk) Tool->ToolKiosk->Server_ToolTaken(Tool); Tool->Flag2FA = false; }
	//   else if (Tool->HoldingPawn) { Tool->Flag2FA = false; }
	// Only the !Flag2FA path can be expressed until the member exists.
	const bool bToolFlag2FA = false;
	if (!bToolFlag2FA)
	{
		if (Tool->ToolKiosk)
		{
			Tool->ToolKiosk->Server_ToolTaken(Tool);
		}
	}

	StoredTools.Add(Tool);
	UE_LOG(LogTemp, Warning, TEXT("%s: Stored tool actor"), NetRoleString(this));
}

// slot 322, shipping 0x1454c1de0
void UA2ToolSpawnerKioskComponent::Server_SpawnTool_Implementation()
{
	if (CurrentTool != nullptr)
	{
		return;
	}

	const FVector Location = GetComponentLocation();
	const FRotator Rotation = GetComponentRotation();

	if (StoredTools.Num() > 0)
	{
		AA2ToolBase* Tool = StoredTools.Pop();
		Tool->SetActorLocationAndRotation(Location, Rotation, false, nullptr, ETeleportType::None);
		UPrimitiveComponent* RootPrimitive = Cast<UPrimitiveComponent>(Tool->GetRootComponent());
		RootPrimitive->SetAllPhysicsLinearVelocity(FVector::ZeroVector, false);
		Tool->SetActorHiddenInGame(false);
		Tool->SetActorEnableCollision(true);
		Tool->ForceNetUpdate();
		CurrentTool = Tool;
		UE_LOG(LogTemp, Warning, TEXT("%s: Reusing tool actor"), NetRoleString(this));
		return;
	}

	UClass* ToolClass = ToolToSpawn.Get();
	if (ToolClass != nullptr && ToolClass->IsChildOf(AA2ToolBase::StaticClass()))
	{
		FActorSpawnParameters SpawnParams; // built but unused in shipping
		SpawnParams.Owner = GetOwner();
		(void)SpawnParams;

		SpawnToolViaBlueprint.Broadcast(ToolToSpawn, Location, Rotation);
		UE_LOG(LogTemp, Warning, TEXT("%s: Spawning actor"), NetRoleString(this));
	}
}

// slot 323, shipping 0x1454c2220
void UA2ToolSpawnerKioskComponent::Server_ToolTaken_Implementation(AA2ToolBase* Tool)
{
	if (Tool != CurrentTool)
	{
		return;
	}
	CurrentTool = nullptr;

	FTimerManager& TimerManager = GetOwner()->GetWorldTimerManager();
	if (!TimerManager.IsTimerActive(SpawnToolTimerHandle))
	{
		TimerManager.SetTimer(SpawnToolTimerHandle, this, &UA2ToolSpawnerKioskComponent::SpawnTool, SpawnReplacementDelay, false);
	}
	UE_LOG(LogTemp, Warning, TEXT("%s: Tool taken"), NetRoleString(this));
}

// native thunk 0x14530aaa0
void UA2ToolSpawnerKioskComponent::SpawnTool()
{
	SpawnToolTimerHandle.Invalidate();
	Server_SpawnTool();
}

// native thunk 0x14530aae0
void UA2ToolSpawnerKioskComponent::ToolDestroyed(AA2ToolBase* Tool)
{
	StoredTools.RemoveSingle(Tool);
	if (Tool == CurrentTool)
	{
		CurrentTool = nullptr;
		SpawnToolTimerHandle.Invalidate();
		Server_SpawnTool();
	}
}
