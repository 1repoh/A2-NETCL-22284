// @reconstructed
// NOTE: done (first pass): ctor, GetLifetimeReplicatedProps, BeginPlay, EndPlay, OnRep_Stats (empty in shipping).
// NOTE: left: Tick (0x1454863c0, 0x1195 bytes: client-side reconciliation of simulations with the local pawn via
// NOTE:   sub_14545cca0/sub_1454619f0/sub_14548fc40/sub_145464630 fixed-step 0.011112s loop, AVRPawn::Client_SendServerSimResults on server),
// NOTE:   OnListenServerTimer (0x14545bd80, timer rate not visible), ctor's 12 UA2Config value pointers (+0x418..+0x470,
// NOTE:   GetWorldSubsystem_UA2Config(this) + dword_149C54Exx + 1) and the +0x300..+0x3B8 containers. IDA was offline.
// NOTE: finding: ctor uses ConstructorHelpers::FObjectFinder for /Game/Config/C_PropHitHandSpeedRestitutionCurve and
// NOTE:   creates ReplayManager with NewObject in the transient package.
#include "ABallSimManager.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"
#include "UObject/Package.h"
#include "Curves/CurveFloat.h"
#include "Components/SceneComponent.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"
#include "UBallSimReplayManager.h"
#include "UOfflineBallSimSubsystem.h"

UCurveFloat* ABallSimManager::GPropHitHandSpeedRestitutionCurve = nullptr;

ABallSimManager::ABallSimManager()
{
	// TODO(ida 0x145454120): +0x418..+0x470 hold 12 pointers into the UA2Config object (config value handles).

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	bReplicates = true;
	bAlwaysRelevant = true;
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UCurveFloat> RestitutionCurve(TEXT("UCurveFloat '/Game/Config/C_PropHitHandSpeedRestitutionCurve'"));
	if (RestitutionCurve.Succeeded())
	{
		PropHitHandSpeedRestitutionCurve = RestitutionCurve.Object;
	}

	ReplayManager = NewObject<UBallSimReplayManager>(GetTransientPackage(), UBallSimReplayManager::StaticClass());
}

void ABallSimManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABallSimManager, SimulationsOutline);
	DOREPLIFETIME(ABallSimManager, Stats);
}

void ABallSimManager::BeginPlay()
{
	Super::BeginPlay();

	if (GPropHitHandSpeedRestitutionCurve == nullptr)
	{
		GPropHitHandSpeedRestitutionCurve = PropHitHandSpeedRestitutionCurve;
	}

	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_ListenServer)
	{
		FTimerHandle TimerHandle;
		// TODO(ida 0x14545b3e0): the timer rate (xmm arg) is not visible in the decompilation.
		GetWorldTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateUObject(this, &ABallSimManager::OnListenServerTimer), 0.f, true, -1.0f);
	}

	OfflineBallSimSubsystem = GetGameInstance()->GetSubsystem<UOfflineBallSimSubsystem>();
	if (OfflineBallSimSubsystem)
	{
		OfflineBallSimSubsystem->BallSimManager = this;
		// TODO(ida 0x14547ad70): call on the subsystem after registering the manager
	}
}

void ABallSimManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void ABallSimManager::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// TODO(ida 0x1454863c0): simulation stepping/reconciliation not reconstructed yet (see NOTE).
}

void ABallSimManager::OnListenServerTimer()
{
	// TODO(ida 0x14545bd80)
}

// native thunk 0x1452e3e80 (body is empty in shipping)
void ABallSimManager::OnRep_Stats()
{
}
