#include "AVRAIController.h"
#include "AVRPawn.h"
#include "UA2GravityComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"


// 0x14535e780 (+0x8A0.. names below; +0x9F8 = 5.0f unnamed)
AVRAIController::AVRAIController()
{
	bRandomMovement = false;        // word +0x860 = 0
	bPatrolMovement = false;
	bOverrideBeginPlay = false;     // +0x862
	PatrolForwardDistance = 1000.f; // +0x864
	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 2
	root = CreateDefaultSubobject<USceneComponent>(TEXT("Root")); // +0x8A0
	RootComponent = root;
	leftHand = CreateDefaultSubobject<USceneComponent>(TEXT("LeftHand")); // +0x8A8
	leftHand->SetupAttachment(RootComponent);
	rightHand = CreateDefaultSubobject<USceneComponent>(TEXT("RightHand")); // +0x8B0
	rightHand->SetupAttachment(RootComponent);
	head = CreateDefaultSubobject<USceneComponent>(TEXT("Head")); // +0x8B8
	head->SetupAttachment(RootComponent);
}

// slot 114, 0x145363800: APlayerController::BeginPlay (0x143d13920); unless the BeginPlay setup is overridden, random movement starts with
// HomePos cleared (it is taken from the pawn on the first tick).
void AVRAIController::BeginPlay()
{
	Super::BeginPlay();
	if (!bOverrideBeginPlay) // +0x862
	{
		bRandomMovement = true;            // +0x860
		HomePos = FVector::ZeroVector;     // +0x868
	}
}

// slot 249, 0x1453749f0: APlayerController::OnPossess (0x143d2b180); unless overridden, random movement starts at the possessed pawn's
// location (GetPawn() +0x2D8 root component location).
void AVRAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	if (!bOverrideBeginPlay && InPawn != nullptr)
	{
		const FVector PawnLocation = GetPawn()->GetActorLocation();
		bRandomMovement = true;
		HomePos = PawnLocation;
	}
}

// 0x1453722a0 (Direction is passed but unused by shipping's body)
void AVRAIController::SendControllerState(const FVector& Direction)
{
	ControllerState.LeftHandLocation = leftHand->GetRelativeLocation();   // +0x940 <- comp +0x130
	ControllerState.LeftHandRotation = leftHand->GetRelativeRotation();   // comp +0x148
	ControllerState.RightHandLocation = rightHand->GetRelativeLocation(); // +0x970
	ControllerState.RightHandRotation = rightHand->GetRelativeRotation();
	ControllerState.HeadLocation = head->GetRelativeLocation();           // +0x8E0
	ControllerState.HeadRotation = head->GetRelativeRotation();
	if (!bReachedTarget)
	{
		ControllerState.LeftThrusterValue = 1.f;  // +0x9A4
		ControllerState.RightThrusterValue = 1.f; // +0x9B4
		ControllerState.bBrake = false;           // +0x9C0 bit1
	}
	else
	{
		ControllerState.LeftThrusterValue = 0.f;
		ControllerState.RightThrusterValue = 0.f;
		bPatrolMoving = false;
		ControllerState.bBrake = true;
		if (APawn* MyPawn = GetPawn())
		{
			MyPawn->AddActorLocalRotation(FRotator(180.0, 0.0, 180.0)); // 0x143553e20
		}
	}
	if (AVRPawn* VRPawn = Cast<AVRPawn>(GetPawn()))
	{
		VRPawn->SetControllerState(ControllerState, FVector::ZeroVector); // 0x1454dbb40
	}
}

namespace
{
	// the inlined coin flip (rand() & 0x7FFF scaled by 2/32767, clamped to 1): FMath::RandRange(0, 1)
	bool AIRandomBit()
	{
		return FMath::RandRange(0, 1) == 1;
	}

	FVector AIComponentLocation(const AActor* Actor)
	{
		return Actor != nullptr && Actor->GetRootComponent() != nullptr ? Actor->GetRootComponent()->GetComponentLocation() : FVector::ZeroVector;
	}
}

// slot 158, 0x14537b010
void AVRAIController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x14351f760
	APawn* MyPawn = GetPawn(); // +0x2D8
	if (MyPawn == nullptr)
	{
		return;
	}
	if (bRandomMovement) // +0x860
	{
		if (HomePos == FVector::ZeroVector)
		{
			HomePos = AIComponentLocation(MyPawn);
		}
		DecisionTimer += DeltaSeconds;
		if (FVector::DistSquared(MoveTarget, AIComponentLocation(MyPawn)) < 2500.0)
		{
			bReachedTarget = true;
		}
		if (DecisionTimer >= NextDecisionTime)
		{
			if (bHasGravityTarget) // +0x9FD: the target is mirrored through HomePos
			{
				MoveTarget = HomePos - MoveTarget;
			}
			else
			{
				// first decision: a point 11586.63 units from home, perpendicular to gravity and the pawn's forward
				UA2GravityComponent* Gravity = Cast<UA2GravityComponent>(MyPawn->GetComponentByClass(UA2GravityComponent::StaticClass())); // 0x143505790
				if (Gravity != nullptr)
				{
					const FVector Up = -Gravity->TotalGravity.GravityDir; // +0x170
					const FVector Forward = MyPawn->GetRootComponent() != nullptr ? MyPawn->GetRootComponent()->GetForwardVector() : FVector(1.0, 0.0, 0.0);
					const FVector Side = FVector::CrossProduct(Up, Forward).GetSafeNormal();
					MoveTarget = HomePos + Side * 11586.63022625647;
					bHasGravityTarget = true;
				}
			}
			// new random buttons (the right hand's touches are gated on the LEFT hand's bits, as in shipping)
			ControllerState.bLeftGrip = false;  // +0x9A0 bit0
			ControllerState.bRightGrip = false; // +0x9B0 bit0
			DecisionTimer = 0.f;
			bReachedTarget = false;
			ControllerState.bLeftBrake = AIRandomBit();
			ControllerState.bLeftXTouch = ControllerState.bLeftBrake && AIRandomBit();
			ControllerState.bLeftThruster = AIRandomBit();
			ControllerState.bLeftYTouch = ControllerState.bLeftThruster && AIRandomBit();
			ControllerState.bRightBigBooster = AIRandomBit();
			ControllerState.bRightATouch = ControllerState.bLeftBrake && AIRandomBit();
			ControllerState.bRightThruster = AIRandomBit();
			ControllerState.bRightBTouch = ControllerState.bLeftThruster && AIRandomBit();

			// a random other AVRPawn within 10 m (GetAllActorsOfClass 0x14391cc90)
			TArray<AActor*> Pawns;
			UGameplayStatics::GetAllActorsOfClass(GetWorld(), AVRPawn::StaticClass(), Pawns);
			const FVector MyLocation = AIComponentLocation(MyPawn);
			for (int32 Index = Pawns.Num() - 1; Index >= 0; --Index)
			{
				if (FVector::DistSquared(MyLocation, AIComponentLocation(Pawns[Index])) > 1000000.0)
				{
					Pawns.RemoveAt(Index);
				}
			}
			randomPlayer = nullptr; // +0x9F0
			if (Pawns.Num() > 0)
			{
				randomPlayer = Cast<AVRPawn>(Pawns[FMath::RandRange(0, Pawns.Num() - 1)]);
				if (randomPlayer == MyPawn)
				{
					randomPlayer = nullptr;
				}
			}
			NextDecisionTime = FMath::FRand() * 5.f + 5.f; // +0x9F8
		}

		// grab the chased player when within 1 m
		if (bChaseRandomPlayer && randomPlayer != nullptr && !bReachedTarget)
		{
			if (FVector::DistSquared(AIComponentLocation(MyPawn), AIComponentLocation(randomPlayer)) < 10000.0)
			{
				rightHand->SetWorldLocation(AIComponentLocation(randomPlayer)); // 0x1437f29c0
				ControllerState.bRightGrip = true;
				bReachedTarget = true;
			}
		}
		FVector Direction;
		if (bChaseRandomPlayer && randomPlayer != nullptr)
		{
			Direction = (AIComponentLocation(randomPlayer) - AIComponentLocation(MyPawn)).GetSafeNormal();
		}
		else
		{
			Direction = MoveTarget - AIComponentLocation(MyPawn);
			if (Direction.SizeSquared() > UE_SMALL_NUMBER)
			{
				Direction.Normalize();
			}
		}
		// hands and head turn toward the direction (RInterpTo speed 2 / 2 / 5)
		const FRotator Look = Direction.Rotation(); // 0x1410a23a0
		leftHand->SetWorldRotation(UKismetMathLibrary::RInterpTo(leftHand->GetComponentRotation(), Look, DeltaSeconds, 2.f));   // 0x1437f3360
		rightHand->SetWorldRotation(UKismetMathLibrary::RInterpTo(rightHand->GetComponentRotation(), Look, DeltaSeconds, 2.f));
		head->SetRelativeRotation(UKismetMathLibrary::RInterpTo(head->GetComponentRotation(), Look, DeltaSeconds, 5.f));
		SendControllerState(Direction);
		return;
	}
	if (bPatrolMovement) // +0x861
	{
		DecisionTimer += DeltaSeconds;
		if (FVector::DistSquared(MoveTarget, AIComponentLocation(MyPawn)) < 10000.0)
		{
			bReachedTarget = true;
		}
		// hands held at fixed offsets (relative rotation unchanged; 0x1437ef950)
		leftHand->SetRelativeLocation(FVector(-25.0, 0.0, -50.0));
		rightHand->SetRelativeLocation(FVector(25.0, 0.0, -50.0));
		if (NextDecisionTime <= DecisionTimer)
		{
			MoveTarget = AIComponentLocation(MyPawn) + head->GetForwardVector() * (double)PatrolForwardDistance; // +0x864
			UE_LOG(LogTemp, Error, TEXT("X=%3.3f Y=%3.3f Z=%3.3f"), MoveTarget.X, MoveTarget.Y, MoveTarget.Z); // record 0x14a5b2638 (category 0x1496d89f8)
			ControllerState.bLeftGrip = false;
			ControllerState.bRightGrip = false;
			DecisionTimer = 0.f;
			bReachedTarget = false;
			NextDecisionTime = 5.f;
			bPatrolMoving = true;
		}
		if (bPatrolMoving)
		{
			SendControllerState(MoveTarget - AIComponentLocation(MyPawn));
		}
	}
}
