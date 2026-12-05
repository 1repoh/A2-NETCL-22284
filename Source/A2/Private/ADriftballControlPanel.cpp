// @reconstructed
// NOTE: Done: ctor (0x145389670), BeginPlay (0x145393e90), Tick (0x1453c6c90), HandScannerOverlapped/HandScannerEndOverlapped
// NOTE: (both thunks share impl 0x1453a2810), PracticeButtonOverlapped (0x1453b3c70), RestartButtonOverlapped (0x1453bbc60).
// NOTE: EndPlay is not overridden (slot 115 is AActor's). (mc helper #44) The button net events are the component's
// NOTE: *EmitNetEvent bodies, inlined in shipping (prefab Idx 0x1447236c0 + suffix, UNetEventsManager::SendEvent 0x1453c9ee0).
// NOTE: Findings: 0x1437ee370 = USceneComponent::SetHiddenInGame(bool, EVisibilityPropagation);
// NOTE: 0x1437a8bb0 = UPrimitiveComponent::SetScalarParameterValueOnMaterials. Non-reflected +0x2B8..+0x2D8 names are guesses.
#include "ADriftballControlPanel.h"
#include "AVRPawn.h"
#include "UDriftballControlPanelComponent.h"
#include "UPrefabComponent.h"
#include "UA2GameInstance.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/World.h"

ADriftballControlPanel::ADriftballControlPanel()
{
	ObjectPrefabComp = CreateDefaultSubobject<UPrefabComponent>(TEXT("objectPrefabComponent"));
	SetRootComponent(ObjectPrefabComp);

	ControlPanelComp = CreateDefaultSubobject<UDriftballControlPanelComponent>(TEXT("DriftballControlPanelComponent"));
	ControlPanelComp->SetupAttachment(RootComponent);

	RestartButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RestartButtonMesh"));
	RestartButtonMesh->SetupAttachment(RootComponent);

	PracticeModeButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrainingModeMesh"));
	PracticeModeButtonMesh->SetupAttachment(RootComponent);

	LoadingBar = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LoadingBar"));
	LoadingBar->SetupAttachment(RootComponent);

	HandPrintIconMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HandPrintIconMesh"));
	HandPrintIconMesh->SetupAttachment(RootComponent);

	HandScannerCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("HandScannerCollider"));
	HandScannerCollider->SetupAttachment(RootComponent);

	ProximityCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("ProximityCollider"));
	ProximityCollider->SetupAttachment(RootComponent);

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
}

void ADriftballControlPanel::BeginPlay()
{
	Super::BeginPlay();
	HandScannerCollider->OnComponentBeginOverlap.AddDynamic(this, &ADriftballControlPanel::HandScannerOverlapped);
	ProximityCollider->OnComponentEndOverlap.AddDynamic(this, &ADriftballControlPanel::HandScannerEndOverlapped);
	RestartButtonMesh->OnComponentBeginOverlap.AddDynamic(this, &ADriftballControlPanel::RestartButtonOverlapped);
	PracticeModeButtonMesh->OnComponentBeginOverlap.AddDynamic(this, &ADriftballControlPanel::PracticeButtonOverlapped);
}

void ADriftballControlPanel::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	GetWorld();

	bool bInScanner = false;
	bool bLookingAtPanel = false;
	bool bInProximity = false;
	if (SavedPawn)
	{
		const FVector PanelForward = GetActorForwardVector();
		if (SavedPawn->IsCameraAlignedWithVector(-PanelForward, 0.65f))
		{
			bLookingAtPanel = SavedPawn->IsPointNearCenterOfCamera(LoadingBar->GetComponentLocation(), 0.8f);
		}
		bInScanner = HandScannerCollider->IsOverlappingActor(SavedPawn);
		bInProximity = ProximityCollider->IsOverlappingActor(SavedPawn);
	}

	if (SavedPawn && bInProximity && bLookingAtPanel)
	{
		if (bInScanner)
		{
			if (LoadingBar->bHiddenInGame)
			{
				LoadingBar->SetHiddenInGame(false);
			}
			const float OldPercent = LoadingPercent;
			LoadingPercent = OldPercent <= 0.0085f ? 0.f : OldPercent - 0.0085f;
			if (OldPercent != LoadingPercent)
			{
				LoadingBar->SetScalarParameterValueOnMaterials(FName(TEXT("Percent")), LoadingPercent);
			}
			if (LoadingPercent == 0.f)
			{
				LoadingBar->SetHiddenInGame(true);
				HandPrintIconMesh->SetHiddenInGame(true);
				RestartButtonMesh->SetHiddenInGame(false, true);
				PracticeModeButtonMesh->SetHiddenInGame(false, true);
				if (OldPercent != LoadingPercent)
				{
					PlayLockSound();
				}
				bUnlocked = true;
				SetActorTickEnabled(false);
			}
		}
		else if (!LoadingBar->bHiddenInGame)
		{
			LoadingBar->SetHiddenInGame(true);
		}
		return;
	}

	if (!LoadingBar->bHiddenInGame)
	{
		LoadingBar->SetHiddenInGame(true);
	}
	const float OldPercent = LoadingPercent;
	LoadingPercent = OldPercent >= 0.98f ? 1.f : OldPercent + 0.02f;
	if (OldPercent != LoadingPercent)
	{
		LoadingBar->SetScalarParameterValueOnMaterials(FName(TEXT("Percent")), LoadingPercent);
	}
	if (!bInScanner && LoadingPercent == 1.f)
	{
		bUnlocked = false;
		HandPrintIconMesh->SetHiddenInGame(false);
		if (OldPercent != LoadingPercent)
		{
			PlayLockSound();
		}
		RestartButtonMesh->SetHiddenInGame(true, true);
		PracticeModeButtonMesh->SetHiddenInGame(true, true);
		SetActorTickEnabled(false);
	}
}

// native thunk 0x14531eb80
// impl 0x1453a2810 (shared with HandScannerOverlapped)
void ADriftballControlPanel::HandScannerEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (AVRPawn* Pawn = Cast<AVRPawn>(OtherActor))
	{
		if (Pawn->IsLocallyControlled())
		{
			SavedPawn = Pawn;
			SetActorTickEnabled(true);
		}
	}
}

// native thunk 0x14531ece0
// impl 0x1453a2810 (shared with HandScannerEndOverlapped)
void ADriftballControlPanel::HandScannerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (AVRPawn* Pawn = Cast<AVRPawn>(OtherActor))
	{
		if (Pawn->IsLocallyControlled())
		{
			SavedPawn = Pawn;
			SetActorTickEnabled(true);
		}
	}
}

// native thunk 0x14531f170
// impl 0x1453b3c70
void ADriftballControlPanel::PracticeButtonOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bUnlocked)
	{
		return;
	}
	const double Now = GetWorld()->TimeSeconds;
	if ((float)(Now - TimeLastButtonUsed) >= 2.0f && OtherActor)
	{
		AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
		if (Pawn && Pawn->IsLocallyControlled() && OtherComp != Pawn->rootCollision)
		{
			SavedPawn = Pawn;
			// Inlined in shipping (manager of ControlPanelComp's world, <prefab Idx 0x1447236c0> + suffix, SendEvent 0x1453c9ee0).
			ControlPanelComp->PracticeModeButtonEmitNetEvent();
			TimeLastButtonUsed = (float)Now;
			PlayPracticeButtonSound();
		}
	}
}

// native thunk 0x14531f430
// impl 0x1453bbc60
void ADriftballControlPanel::RestartButtonOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bUnlocked)
	{
		return;
	}
	const double Now = GetWorld()->TimeSeconds;
	if ((float)(Now - TimeLastButtonUsed) >= 2.0f && OtherActor)
	{
		AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
		if (Pawn && Pawn->IsLocallyControlled() && OtherComp != Pawn->rootCollision)
		{
			SavedPawn = Pawn;
			// Inlined in shipping (manager of ControlPanelComp's world, <prefab Idx 0x1447236c0> + suffix, SendEvent 0x1453c9ee0).
			ControlPanelComp->RestartButtonEmitNetEvent();
			TimeLastButtonUsed = (float)Now;
			PlayRestartButtonSound();
		}
	}
}
