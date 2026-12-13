// @reconstructed
// NOTE: Done: OnRep_Data, Server_ApplyData, Server_RequestWorldTime, Client_FailedLock (empty), the five lock RPCs (one folded body
// NOTE:   0x1452d72f0), Client_UpdateWorldTime 0x1452d7350 and Server_ExitLevelEditor 0x1452d7dc0. RPC _Implementation slots are
// NOTE:   0x878..0x8C0 in vtable 0x1484647f8 (slot 271 = Server_ApplyData_Implementation 0x1452d7d40).
// NOTE: Done (vtable sweep): Tick (slot 158), Restart (249), PawnClientRestart (250), EnterLevelEditor 0x1452d76c0 and its timer
// NOTE:   callback 0x1452d7b70. Slot 84 0x1452d6370 is the UHT-generated ValidateGeneratedRepEnums (FName "RepData" static init).
// NOTE: finding: the +0x320 base of ALevelEditorPawn is an undeclared native interface (vtable 0x148465118); its slot 16 (0x1452d6090)
// NOTE:   returns AActor::Owner (+0x148), used by Tick. GetOwner() stands in for it.
#include "ALevelEditorPawn.h"
#include "Net/UnrealNetwork.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "USandboxEngine.h"
#include "ULevelEditorMinimalSubsystem.h"
#include "UServerProgression.h"
#include "UClientProgression.h"
#include "AAProgressionTypes.h"
#include "UNetEventsBridge.h"
#include "UNetEventsManager.h"
#include "TimerManager.h"
#include "UNetVarsBridge.h"
#include "UA2PlayerQuestComponent.h"
#include "Components/SphereComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/FloatingPawnMovement.h"

// shipping global 0x1495c7eb0
ALevelEditorPawn::FOnWorldTimeUpdated ALevelEditorPawn::OnWorldTimeUpdated;

// Shared body of the five lock RPCs: the vtable slots 0x880 (Client_LockedObject), 0x888 (Client_ObjectUnlocked),
// 0x898 (Client_SuccessfullyLockedObject), 0x8A0 (Server_AttemptLockObject) and 0x8A8 (Server_UnlockObject) all point at the one
// COMDAT-folded function 0x1452d72f0: GetWorld() (0x143509ab0) -> GetSubsystem<USandboxEngine> (0x1446b2f20) ->
// objectMap (+0x2A0, TMap<FString, UPrefabComponent*>, 32-byte pairs).FindId by GetTypeHash(idx) (0x140fbcf20 / 0x1410023d0),
// and the result is discarded. Whatever the original bodies did with the found component was compiled out of the shipping
// build (it does not even null-check the subsystem); the lookup is kept so the behaviour matches.
static void LevelEditorLockLookup(const ALevelEditorPawn* Pawn, const FString& idx)
{
	USandboxEngine* SandboxEngine = Pawn->GetWorld()->GetSubsystem<USandboxEngine>();
	if (SandboxEngine) // NOTE: shipping has no null check here; added to avoid a null dereference.
	{
		(void)SandboxEngine->objectMap.Find(idx);
	}
}

// slot 62, 0x1452d7600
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

// native thunk 0x1452d6490 (impl 0x1452d72f0, folded)
void ALevelEditorPawn::Client_LockedObject_Implementation(const FString& idx)
{
	LevelEditorLockLookup(this, idx);
}

// native thunk 0x1452d6530 (impl 0x1452d72f0, folded)
void ALevelEditorPawn::Client_ObjectUnlocked_Implementation(const FString& idx)
{
	LevelEditorLockLookup(this, idx);
}

// native thunk 0x1452d65d0 (impl 0x1452d72f0, folded)
void ALevelEditorPawn::Client_SuccessfullyLockedObject_Implementation(const FString& idx)
{
	LevelEditorLockLookup(this, idx);
}

// native thunk 0x1452d6670, impl 0x1452d7350: inlined TMulticastDelegate::Broadcast of the static OnWorldTimeUpdated
// (walks the invocation list backwards calling ExecuteIfSafe (+0x60), then compacts stale entries).
void ALevelEditorPawn::Client_UpdateWorldTime_Implementation(double clientTimestamp, double serverTimestamp)
{
	OnWorldTimeUpdated.Broadcast(clientTimestamp, serverTimestamp);
}

// native thunk 0x1452d6750
void ALevelEditorPawn::OnRep_Data()
{
	if (!IsLocallyControlled())
	{
		SetActorLocationAndRotation(RepData.position, RepData.rotation, false, nullptr, ETeleportType::None);
	}
}

// native thunk 0x1452d6770, impl 0x1452d7d40 (vtable slot 271)
void ALevelEditorPawn::Server_ApplyData_Implementation(const FReplicatedLevelEditorTransformData& NewData)
{
	SetActorLocationAndRotation(NewData.position, NewData.rotation, false, nullptr, ETeleportType::None);
	RepData = NewData;
}

// native thunk 0x1452d6850 (impl 0x1452d72f0, folded)
void ALevelEditorPawn::Server_AttemptLockObject_Implementation(const FString& idx)
{
	LevelEditorLockLookup(this, idx);
}

// native thunk 0x1452d68f0, impl 0x1452d7dc0
void ALevelEditorPawn::Server_ExitLevelEditor_Implementation(APlayerController* avrPlayerController)
{
	// Player (+0x338) and the possessed pawn (AController::Pawn +0x2D8) must be set and the pawn must be an ALevelEditorPawn.
	if (avrPlayerController == nullptr || avrPlayerController->Player == nullptr)
	{
		return;
	}
	ALevelEditorPawn* EditorPawn = Cast<ALevelEditorPawn>(avrPlayerController->GetPawn()); // 0x1452d6ea0
	if (EditorPawn == nullptr)
	{
		return;
	}

	// Shipping builds an FActorSpawnParameters (0x1440299f0) and sets its Instigator from avrPlayerController (+0x190), but never
	// spawns anything with it (dead store, kept for fidelity).
	FActorSpawnParameters SpawnParams;
	SpawnParams.Instigator = avrPlayerController->GetInstigator();

	EditorPawn->Destroy(false, true);                    // 0x1434fb6e0
	avrPlayerController->Possess(EditorPawn->VRPawn);    // 0x1438303d0, VRPawn +0x3C8
	GetWorld()->GetSubsystem<ULevelEditorMinimalSubsystem>()->UnregisterLevelEditorPawn(EditorPawn); // 0x1452d6ee0 -> 0x1452d6d70
}

// native thunk 0x1452d6980, impl 0x1452d7ee0: World +0x6C0 is UWorld::TimeSeconds (RealTimeSeconds is +0x6D0, see
// UGameplayStatics::GetRealTimeSeconds); shipping narrows it to float and widens it back.
void ALevelEditorPawn::Server_RequestWorldTime_Implementation(double clientTimestamp)
{
	Client_UpdateWorldTime(clientTimestamp, (double)(float)GetWorld()->TimeSeconds);
}

// native thunk 0x1452d6a10 (impl 0x1452d72f0, folded)
void ALevelEditorPawn::Server_UnlockObject_Implementation(const FString& idx)
{
	LevelEditorLockLookup(this, idx);
}

// slot 158, 0x1452d81b0: the locally controlled pawn streams its owner's root transform to the server every frame.
void ALevelEditorPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // AActor::Tick 0x14351f760
	if (IsLocallyControlled()) // vtable +0x7D8
	{
		// Shipping reads the owner through the +0x320 interface (slot 16 -> AActor::Owner) with no null check on the owner, and falls
		// back to FTransform::Identity (0x1496ad0d0) when the owner has no RootComponent (+0x1A8).
		USceneComponent* OwnerRoot = GetOwner()->GetRootComponent();
		const FTransform& Transform = OwnerRoot ? OwnerRoot->GetComponentTransform() : FTransform::Identity;
		FReplicatedLevelEditorTransformData Data;
		Data.position = Transform.GetLocation();
		Data.rotation = Transform.GetRotation().Rotator(); // 0x1410fd8d0
		Server_ApplyData(Data);                            // RPC stub 0x1452d6130
	}
}

// slot 249, 0x1452d7ba0
void ALevelEditorPawn::Restart()
{
	Super::Restart(); // APawn::Restart 0x143ca9d40
	if (GetLocalRole() == ROLE_Authority) // AActor +0x158
	{
		if (UServerProgression* ServerProgression = GetWorld()->GetSubsystem<UServerProgression>())
		{
			ServerProgression->PawnMapping.Add(this, PlayerQuestComponent); // +0x260, Emplace 0x14123cad0
		}
		else
		{
			// log record 0x1484653d0 (LogA2Progression, Error)
			UE_LOG(LogA2Progression, Error, TEXT("ALevelEditorPawn::PawnClientRestart unable to get server progression to add itself to the pawn mapping."));
		}
	}
	if (IsLocallyControlled())
	{
		if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
		{
			ClientProgression->SetPlayerQuestComponent(PlayerQuestComponent); // 0x144690ff0
		}
		else
		{
			// log record 0x148465510 (LogA2Progression, Error)
			UE_LOG(LogA2Progression, Error, TEXT("ALevelEditorPawn::PawnClientRestart unable to get ClientProgression, can't set player quest component."));
		}
	}
}

// slot 250, 0x1452d7ad0
void ALevelEditorPawn::PawnClientRestart()
{
	Super::PawnClientRestart(); // APawn::PawnClientRestart 0x143ca1b40
	if (IsLocallyControlled())
	{
		EnterLevelEditor();
	}
}

// 0x1452d76c0
void ALevelEditorPawn::EnterLevelEditor()
{
	if (!bEnteredLevelEditor)
	{
		bEnteredLevelEditor = true;

		// 0x14466b600 (UNetEventsBridge helper, same body as 0x1446568c0 that AVRPawn writes out): a non-authority manager adopts this
		// bridge as its local bridge and moves the client-events flag over to it. No null check on the bridge in shipping.
		if (UNetEventsManager* NetEventsManager = MyNetEventBridge->myManager)
		{
			if (!NetEventsManager->bHasAuthority)
			{
				if (NetEventsManager->myBridge != nullptr)
				{
					NetEventsManager->myBridge->bClientEventsEnabled = false;
				}
				NetEventsManager->myBridge = MyNetEventBridge;
				MyNetEventBridge->bClientEventsEnabled = true;
			}
		}

		// 0x1452d6ee0 = GetWorld()->GetSubsystem<ULevelEditorMinimalSubsystem>(), called twice, no null checks in shipping.
		GetWorld()->GetSubsystem<ULevelEditorMinimalSubsystem>()->MainConfiguration = MainConfiguration; // +0x90 <- +0x3B0
		// Shipping passes the +0x320 interface base; see the note on ULevelEditorMinimalSubsystem::OnLevelEditorPawnStarted.
		GetWorld()->GetSubsystem<ULevelEditorMinimalSubsystem>()->OnLevelEditorPawnStarted.Broadcast(this);
	}

	Server_RequestWorldTime(GetWorld()->TimeSeconds); // RPC stub 0x1452d61d0, UWorld +0x6C0

	// SetTimer 0x143fcc4a0(Handle, delegate, Rate 1.0, bLoop true, FirstDelay -1.0). The handle is a local in shipping (discarded).
	FTimerHandle Handle;
	GetWorld()->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateUObject(this, &ALevelEditorPawn::RequestWorldTimeTick), 1.0f, true, -1.0f);
}

// 0x1452d7b70
void ALevelEditorPawn::RequestWorldTimeTick()
{
	Server_RequestWorldTime(GetWorld()->TimeSeconds);
}

// ctor 0x1452d6f60 (shipping; APawn(FObjectInitializer::Get()) first). RepData copies the zero-vector statics (struct defaults).
// MainConfiguration (Instanced) is not created here.
ALevelEditorPawn::ALevelEditorPawn()
{
	PrimaryActorTick.bCanEverTick = true; // byte +0x3A |= 2
	MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("Floating Pawn Movement")); // +0x3C0
	RootCollision = CreateDefaultSubobject<USphereComponent>(TEXT("RootSphereComponent"));            // +0x3A8
	SetRootComponent(RootCollision);
	RootCollision->SetCollisionProfileName(FName(TEXT("Pawn")), true); // vtable +0x738
	RootCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);   // vtable +0x730, 1
	MyNetVarBridge = CreateDefaultSubobject<UNetVarsBridge>(TEXT("Net Var Bridge"));        // +0x3D0
	MyNetEventBridge = CreateDefaultSubobject<UNetEventsBridge>(TEXT("Net Events Bridge")); // +0x3D8
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Follow Camera"));        // +0x3F8
	FollowCamera->SetupAttachment(RootComponent);
	bUseControllerRotationPitch = true; // APawn +0x2A0 |= 7
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = true;
	bReplicates = true;                 // byte +0x63 |= 8
	SetReplicatingMovement(true);       // 0x14351e480
	PlayerQuestComponent = CreateDefaultSubobject<UA2PlayerQuestComponent>(TEXT("PlayerQuestComponent")); // +0x430
}
