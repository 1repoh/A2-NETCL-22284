// @reconstructed
// NOTE: BeginPlay (slot 114, 0x14545a5a0) from the vtable.
#include "AA2EffectsProfilingActor.h"
#include "AA2GameModeBase.h"
#include "AVRAIController.h"
#include "AVRPawn.h"
#include "APlayerRenderer.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

// slot 114, 0x14545a5a0: on the authority NumberOfBots bots are spawned around the actor (random unit direction, distance in
// RandomDistanceFromCenter): the game mode's AIControllerClass and AIPlayerClass (+0x330 / +0x338) are spawned deferred (owner this,
// always spawn), the pawn gets bSkipNetVarsSubscriptions and the next free PlayerIndex, the controller random movement around the spawn
// point; both finish spawning, the controller possesses the pawn, and the bot's sounds can be switched off.
void AA2EffectsProfilingActor::BeginPlay()
{
	Super::BeginPlay();
	if (GetLocalRole() != ROLE_Authority) // +0x158
	{
		return;
	}
	for (int32 Index = 0; Index < NumberOfBots; ++Index) // +0x29C
	{
		FTransform SpawnTransform = GetActorTransform();
		const FVector Direction = FMath::VRand();
		const double Distance = FMath::FRand() * (RandomDistanceFromCenter.Y - RandomDistanceFromCenter.X) + RandomDistanceFromCenter.X; // +0x2A0
		SpawnTransform.SetTranslation(SpawnTransform.GetTranslation() + Direction * Distance);

		AA2GameModeBase* GameMode = GetWorld() != nullptr ? Cast<AA2GameModeBase>(GetWorld()->GetAuthGameMode()) : nullptr; // 0x1453ea580
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.bDeferConstruction = true;
		UClass* ControllerClass = GameMode->AIControllerClass.Get();
		AVRAIController* Controller = ControllerClass != nullptr ? Cast<AVRAIController>(GetWorld()->SpawnActor(ControllerClass, &SpawnTransform, SpawnParams)) : nullptr;
		UClass* PawnClass = GameMode->AIPlayerClass.Get();
		AVRPawn* Pawn = PawnClass != nullptr ? Cast<AVRPawn>(GetWorld()->SpawnActor(PawnClass, &SpawnTransform, SpawnParams)) : nullptr;

		// shipping dereferences both without null checks
		Pawn->bSkipNetVarsSubscriptions = true;             // +0x1280
		Pawn->PlayerIndex = GameMode->GetNextFreePlayerIndex(); // +0x1C22, 0x1453eb5c0
		Controller->bRandomMovement = true;                  // +0x860 (word store: bPatrolMovement = false)
		Controller->bPatrolMovement = false;
		Controller->HomePos = SpawnTransform.GetTranslation(); // +0x868
		UGameplayStatics::FinishSpawningActor(Controller, SpawnTransform);
		Controller->Possess(Pawn);
		UGameplayStatics::FinishSpawningActor(Pawn, SpawnTransform);
		if (IsValid(Pawn->GetRenderer()) && bDisableBotSound) // +0x298
		{
			Pawn->GetRenderer()->DisableAllSoundComponents();
		}
	}
}

// ctor 0x145452f00 (shipping; AActor() first)
AA2EffectsProfilingActor::AA2EffectsProfilingActor()
{
	PrimaryActorTick.bCanEverTick = false;          // byte +0x3A &= 0xF9
	PrimaryActorTick.bStartWithTickEnabled = false;
	bDisableBotSound = true;                               // +0x298
	NumberOfBots = 20;                                     // +0x29C
	RandomDistanceFromCenter = FVector2D(100.0, 500.0);    // +0x2A0 / +0x2A8
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root")); // +0x1A8
}
