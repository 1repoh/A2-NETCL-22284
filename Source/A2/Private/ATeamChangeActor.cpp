// @reconstructed
// NOTE: done: CreateDynamicMaterial (0x14539a990), HandleGamemodeBegun (0x1453a2be0), HandleGamemodeStopped (thunk), InteriorColliderEndOverlapped
// NOTE: (0x1453a34a0), InteriorColliderOverlapped (0x1453a3540), SetDynamicMaterialColor (0x1453be8b0).
#include "ATeamChangeActor.h"
#include "UA2GameInstance.h"
#include "UAxTextRenderComponent.h"
#include "UPrefabComponent.h"
#include "AVRPawn.h"
#include "UTeamChangeComponent.h"
#include "UTeamChangeComponentInterface.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/BoxComponent.h"
#include "ATicketManager.h"
#include "AModuleSlot.h"
#include "UNetEventsManager.h"
#include "NetworkedObjectPrefab.h"
#include "Engine/World.h"

bool ATeamChangeActor::IsValidLocalPlayerBody(AActor* OtherActor, UPrimitiveComponent* OtherComp) const
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	return Pawn
		&& Pawn->IsLocallyControlled()
		&& OtherComp == Pawn->rootCollision
		&& (uint8)Pawn->GetPawnTeamIndex() != 0xFF;
}

// native thunk 0x145342680
void ATeamChangeActor::CreateDynamicMaterial()
{
	TeamChangeDynamicMaterial = UMaterialInstanceDynamic::Create(ParentMaterial, this);
	TeamSwitcherMesh->SetMaterial(0, TeamChangeDynamicMaterial);
}

// native thunk 0x145342720
void ATeamChangeActor::HandleGamemodeBegun()
{
	if (bUseTeamChangerEntranceDelay)
	{
		bGamemodeActive = true;
		SetActorTickEnabled(true);
	}
}

// native thunk 0x145342740
void ATeamChangeActor::HandleGamemodeStopped()
{
	if (bUseTeamChangerEntranceDelay)
	{
		bGamemodeActive = false;
		SetActorTickEnabled(true); // shipping passes true here too
	}
}

// native thunk 0x145342760
void ATeamChangeActor::InteriorColliderEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (bUseTeamChangerEntranceDelay && bInteriorCheckEnabled && bGamemodeActive && OtherActor)
	{
		if (IsValidLocalPlayerBody(OtherActor, OtherComp))
		{
			SetActorTickEnabled(true);
		}
	}
}

// native thunk 0x1453428c0
void ATeamChangeActor::InteriorColliderOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bUseTeamChangerEntranceDelay && bInteriorCheckEnabled && bGamemodeActive && OtherActor)
	{
		if (IsValidLocalPlayerBody(OtherActor, OtherComp))
		{
			SavedPawn = Cast<AVRPawn>(OtherActor);
			SetActorTickEnabled(true);
		}
	}
}

// native thunk 0x145343720
void ATeamChangeActor::SetDynamicMaterialColor(const FLinearColor& NewColor) const
{
	if (TeamChangeDynamicMaterial)
	{
		TeamChangeDynamicMaterial->SetVectorParameterValue(FName("Color"), NewColor);
	}
}

// 0x145389c60
ATeamChangeActor::ATeamChangeActor()
{
	bPadlockLocked = false;              // word +0x2B0 = 0
	bGamemodeActive = false;
	EntranceProgress = 1.f;              // +0x2B8 (+0x2B4 = 0.1f, unnamed)
	bSwitcherEnabled = true;             // dword +0x2BC = 0x100 -> +0x2BD = 1
	bBlockerActive = false;
	bInteriorCheckEnabled = false;
	bUseTeamChangerEntranceDelay = true; // +0x2C0 = 1
	SavedPawn = nullptr;                 // +0x2C8 (+0x2D0 = 3, unnamed)

	ObjectPrefabComp = CreateDefaultSubobject<UPrefabComponent>(TEXT("objectPrefabComponent")); // +0x2D8
	SetRootComponent(ObjectPrefabComp); // 0x14351e670
	TeamChangeComp = CreateDefaultSubobject<UTeamChangeComponent>(TEXT("TeamChangeComponent")); // +0x318
	TeamChangeComp->SetupAttachment(RootComponent);
	TeamSwitcherMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TeamSwitcherMesh")); // +0x310
	TeamSwitcherMesh->SetupAttachment(RootComponent);
	LoadingBar = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LoadingBar")); // +0x320
	LoadingBar->SetupAttachment(RootComponent);
	Padlock = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Padlock")); // +0x328
	Padlock->SetupAttachment(RootComponent);
	PropBlocker = CreateDefaultSubobject<UBoxComponent>(TEXT("PropBlocker")); // +0x2F8
	PropBlocker->SetupAttachment(TeamSwitcherMesh);
	TeamSizeText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("AxTeamSizeText")); // +0x2E0
	TeamSizeText->SetupAttachment(RootComponent);
	WelcomeText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("AxWelcomeText")); // +0x2E8
	WelcomeText->SetupAttachment(RootComponent);
	BlockerCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("BlockerCollider")); // +0x2F0
	BlockerCollider->SetupAttachment(RootComponent);
	TeamClearerCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("TeamClearerCollider")); // +0x300
	TeamClearerCollider->SetupAttachment(TeamSwitcherMesh);
	InteriorOverlapCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("InteriorOverlapCollider")); // +0x308
	InteriorOverlapCollider->SetupAttachment(RootComponent);
	TeamSwitcherMesh->SetGenerateOverlapEvents(true);

	PrimaryActorTick.bCanEverTick = true;           // +0x3A = (+0x3A & 0xF9) | 2
	PrimaryActorTick.bStartWithTickEnabled = false;
}

// slot 114, 0x145394d20
void ATeamChangeActor::BeginPlay()
{
	Super::BeginPlay(); // 0x1434f65a0
	GameInstance = GetWorld() != nullptr ? Cast<UA2GameInstance>(GetWorld()->GetGameInstance()) : nullptr; // +0x2A8, 0x1453ea4e0
	if (TeamClearerCollider != nullptr) // +0x300 and every box below it
	{
		TeamClearerCollider->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATeamChangeActor::TeamClearerOverlapped);
		TArray<USceneComponent*> Children;
		TeamClearerCollider->GetChildrenComponents(true, Children); // 0x1437db1e0
		for (USceneComponent* Child : Children)
		{
			if (UBoxComponent* Box = Cast<UBoxComponent>(Child))
			{
				Box->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATeamChangeActor::TeamClearerOverlapped);
			}
		}
	}
	if (TeamSwitcherMesh != nullptr) // +0x310
	{
		TeamSwitcherMesh->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATeamChangeActor::TeamSwitcherOverlapped);
	}
	if (InteriorOverlapCollider != nullptr) // +0x308
	{
		InteriorOverlapCollider->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATeamChangeActor::InteriorColliderOverlapped);
		InteriorOverlapCollider->OnComponentEndOverlap.AddUniqueDynamic(this, &ATeamChangeActor::InteriorColliderEndOverlapped);
	}
}


namespace
{
	// "<prefab idx><Suffix>" sent with the pawn's player index (TeamChangeComp +0x260/+0x268 -> 0x1447236c0, SendEvent<int32> 0x145383720)
	void SendTeamChangeEvent(UTeamChangeComponent* Component, const TCHAR* Suffix, int32 PlayerIndex)
	{
		UWorld* World = Component != nullptr ? Component->GetWorld() : nullptr;
		UNetEventsManager* NetEventsManager = World != nullptr ? World->GetSubsystem<UNetEventsManager>() : nullptr; // 0x146712e20
		if (NetEventsManager != nullptr && Component->RootRef.Id.Store != nullptr)
		{
			NetEventsManager->SendEvent(GetPrefabNode(Component->RootRef.Id)->GetData()->Idx + FString(Suffix), PlayerIndex);
		}
	}

	bool IsLocalBodyOverlap(AActor* OtherActor, UPrimitiveComponent* OtherComp, bool bRequireTeam)
	{
		AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
		return Pawn != nullptr && Pawn->IsLocallyControlled() // vtable +0x7D8
			&& (!bRequireTeam || (uint8)Pawn->GetPawnTeamIndex() != 0xFF)
			&& OtherComp == Pawn->rootCollision; // +0x5D8
	}
}

// 0x1453c7bc0
void ATeamChangeActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bUseTeamChangerEntranceDelay && bInteriorCheckEnabled && (SavedPawn == nullptr || (uint8)SavedPawn->GetPawnTeamIndex() != 0xFF) && bGamemodeActive)
	{
		bool bInside = false;
		if (SavedPawn != nullptr)
		{
			bInside = InteriorOverlapCollider->IsOverlappingComponent(SavedPawn->rootCollision);
			const FVector Forward = RootComponent != nullptr ? RootComponent->GetForwardVector() : FVector::ForwardVector;
			const bool bLooking = SavedPawn->IsCameraAlignedWithVector(Forward, 0.75f) && SavedPawn->IsPointNearCenterOfCamera(LoadingBar->GetComponentLocation(), 0.9f); // DesiredDot 0.75 / 0.9 (xmm2)
			if (bInside && bLooking)
			{
				LoadingBar->SetHiddenInGame(false);
				const float Old = EntranceProgress;
				EntranceProgress = Old <= 0.0085f ? 0.f : Old - 0.0085f;
				if (Old != EntranceProgress)
				{
					LoadingBar->SetScalarParameterValueOnMaterials(FName("Percent"), EntranceProgress);
				}
				if (EntranceProgress == 0.f)
				{
					LoadingBar->SetHiddenInGame(true);
					TeamSwitcherMesh->SetCollisionProfileName(FName("OverlapAll"), true); // vtable +0x738
					Padlock->SetStaticMesh(PadlockUnlocked); // vtable +0xA68
					bSwitcherEnabled = true;
					bPadlockLocked = false;
					bSwitcherEnabled = true;
					SetActorTickEnabled(false); // vtable +0x480
				}
				return;
			}
		}
		LoadingBar->SetHiddenInGame(true);
		const float Old = EntranceProgress;
		EntranceProgress = Old >= 0.98f ? 1.f : Old + 0.02f;
		if (Old != EntranceProgress)
		{
			LoadingBar->SetScalarParameterValueOnMaterials(FName("Percent"), EntranceProgress);
		}
		if (!bInside && EntranceProgress == 1.f)
		{
			bPadlockLocked = true;
			TeamSwitcherMesh->SetCollisionProfileName(FName("BlockAll"), true);
			bSwitcherEnabled = false;
			Padlock->SetStaticMesh(PadlockLocked);
			SetActorTickEnabled(false);
		}
		return;
	}
	// no entrance delay (or the gamemode is not running): the switcher is open
	bPadlockLocked = false;
	TeamSwitcherMesh->SetCollisionProfileName(FName("OverlapAll"), true);
	Padlock->SetStaticMesh(PadlockUnlocked);
	EntranceProgress = 0.f;
	LoadingBar->SetScalarParameterValueOnMaterials(FName("Percent"), 0.f);
	LoadingBar->SetHiddenInGame(true);
	bSwitcherEnabled = true;
	SetActorTickEnabled(false);
}

// native thunk 0x145344200, impl 0x1453c45a0
void ATeamChangeActor::TeamClearerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!IsLocalBodyOverlap(OtherActor, OtherComp, true))
	{
		return;
	}
	if (TeamChangeDynamicMaterial != nullptr)
	{
		TeamChangeDynamicMaterial->SetScalarParameterValue(FName("OpacityMul"), 0.f); // 0x145b87c70
	}
	TeamSwitcherMesh->SetCollisionProfileName(FName("OverlapAll"), true);
	SetActorTickEnabled(false);
	SendTeamChangeEvent(TeamChangeComp, TEXT("_TeamChangeActor_ClearerOverlap_OnServer"), Cast<AVRPawn>(OtherActor)->PlayerIndex); // pawn +0x1C22
}

// native thunk 0x145344460, impl 0x1453c4770
void ATeamChangeActor::TeamClearerOverlappedOnServer(int32 PlayerIndex)
{
	if (GetWorld() != nullptr && GetWorld()->GetNetMode() == NM_Client)
	{
		return;
	}
	AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
	if (Pawn == nullptr || (uint8)Pawn->GetPawnTeamIndex() == 0xFF || Pawn->GameModeSlot == nullptr)
	{
		return;
	}
	ATicketManager* Manager = Pawn->GameModeSlot->TicketManager; // slot +0x438
	if (Manager != nullptr && Manager->HandleClearTeam(TScriptInterface<ITicketHolder>(Pawn), true, false, false, true))
	{
		Pawn->SlotID = FString();     // +0x1D80
		Pawn->GameModeSlot = nullptr; // +0x1D18
	}
}

// native thunk 0x1453444f0, impl 0x1453c48b0
void ATeamChangeActor::TeamSwitcherOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bSwitcherEnabled || !IsLocalBodyOverlap(OtherActor, OtherComp, false))
	{
		return;
	}
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	SavedPawn = Pawn; // +0x2C8
	SendTeamChangeEvent(TeamChangeComp, TEXT("_TeamChangeActor_SwitcherOverlap_OnServer"), Pawn->PlayerIndex);
}

// native thunk 0x145344750, impl 0x1453c4a00
void ATeamChangeActor::TeamSwitcherOverlappedOnServer(int32 PlayerIndex)
{
	if (GetWorld() != nullptr && GetWorld()->GetNetMode() == NM_Client)
	{
		return;
	}
	AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
	if (Pawn == nullptr || TeamChangeComp == nullptr)
	{
		return;
	}
	const int32 Team = TeamChangeComp->TeamIndex; // +0x524
	if ((int32)(int8)Pawn->GetPawnTeamIndex() == Team)
	{
		return;
	}
	ATicketManager* Manager = TeamChangeComp->TicketManager; // +0x508
	if (Manager == nullptr)
	{
		return;
	}
	const TScriptInterface<ITicketHolder> Holder(Pawn);
	const bool bGiven = (Manager->bUsingArenaSignUp || Pawn->bArenaSignUpAlertReceived) // TM +0x300, pawn +0x1C86
		? Manager->CheckTicket(Holder, Team, false, false) // 0x14471b130
		: Manager->GiveAndCheckTicket(Holder, Team, false, false);
	AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()); // +0x148
	if (Slot == nullptr)
	{
		return;
	}
	if (bGiven)
	{
		Pawn->SlotID = Slot->SlotID;  // +0x1D80 = slot +0x390
		Pawn->GameModeSlot = Slot;    // +0x1D18
	}
	// else: 0x1453aaa00(Pawn, Team, Slot->SlotID, Slot), the refusal feedback; its body was not isolated by IDA (mid-function address).
}

// ITeamChangeActorInterface slot 2: 0x14125a960 (COMDAT-folded `mov rax,[rcx+0x70]`; the I-side sits at +0x2A0, so +0x310)
UPrimitiveComponent* ATeamChangeActor::GetTeamChangeOverlapComponent()
{
	return TeamSwitcherMesh;
}

// ITeamChangeActorInterface slot 3: 0x1453421e0 (TeamChangeComp +0x318; null -> null, else GetInterfaceAddress 0x1413797C0 with
// UTeamChangeComponentInterface::StaticClass 0x1446a8370). Cast<> UObject->interface is exactly that runtime GetInterfaceAddress call.
ITeamChangeComponentInterface* ATeamChangeActor::GetTeamChangeComponentInterface()
{
	return Cast<ITeamChangeComponentInterface>(TeamChangeComp);
}
