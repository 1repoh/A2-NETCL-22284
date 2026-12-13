// @reconstructed
// NOTE: Done (mc helper #10): ctor 0x145389530 (ictor 0x145307b10, FObjectInitializer forwarded), BeginPlay (slot 114, 0x145393bc0),
// NOTE:   EndPlay (slot 115, 0x144d25600 = COMDAT "Super only" body shared with AA2EOSGameSession), Tick (slot 158, 0x1453c53c0),
// NOTE:   CheckIfPawnGrabbingDrone 0x145397f40, ForcePawnToGrabDrone 0x14539fda0, KillDrone 0x1453a3ab0, OnTargetPawnEndPlay 0x1453b15d0,
// NOTE:   ResetPawnAfterDroneInteraction 0x1453ba9c0, SetupPawnUponGrabbingDrone 0x1453c14c0, StartDroneFlyAway 0x1453c3f50 (thunk tail-jump).
// NOTE:   Every own function is real; nothing left. Dtor 0x145308a10 is compiler-generated (IImGuiDebuggable teardown + AActor dtor).
// NOTE: Layout: AActor ends 0x298; IImGuiDebuggable vptr +0x298 (ImGui vtable 0x1484C3E00: only dtor thunk + UHT _getUObject), then the
// NOTE:   interface's 0x18-byte tail +0x2A0..+0x2B7 (helper vtable 0x14802BD58, +0x2A8 = (IImGuiDebuggable*)this, +0x2B0 = owned 0x98-byte
// NOTE:   object freed in the dtor). It is the IImGuiDebuggable I-side state (modelled in UImGuiDebuggable.h by mc helper #36, which
// NOTE:   replaced the former Pad_02A0). Offsets + sizeof 0x380 asserted below.
// NOTE: Tick inlines CheckIfPawnGrabbingDrone (3x), ForcePawnToGrabDrone and KillDrone; written as calls. BeginPlay binds the pawn's sparse
// NOTE:   OnEndPlay with AddDynamic (0x14134fcf0 = FSparseDelegateStorage::Add: Compact then unconditional add, no uniqueness check).
// NOTE: Findings: 0x143a25980 = FRotationMatrix::MakeFromX, 0x14109d430 = FMatrix::Rotator, 0x1410a4450 = FMath::VInterpTo,
// NOTE:   0x14351a8c0 SetActorLocation, 0x14351b7f0 SetActorRotation, 0x145309960 = UHT caller PlayAudioForRequestingPlayerToGrab (BIE).
// NOTE:   The interp-speed clamps multiply in float (mulss 0.001f) and clamp in double against float-valued constants (minsd/maxsd), then
// NOTE:   narrow to float: written as FMath::Clamp<double>(Dist * 0.001f, Minf, Maxf).
#include "AArenaSignUpDrone.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UA2GravityComponent.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Math/RotationMatrix.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, ImGuiRegistration) == 0x2A0, "AArenaSignUpDrone IImGuiDebuggable +0x298: ImGuiRegistration +0x2A0");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, DroneTargetLocation) == 0x2B8, "AArenaSignUpDrone::DroneTargetLocation +0x2B8");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bWaitingForPawnToGrab) == 0x2D0, "AArenaSignUpDrone::bWaitingForPawnToGrab +0x2D0");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bForcingPawnToGrab) == 0x2D1, "AArenaSignUpDrone::bForcingPawnToGrab +0x2D1");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bPawnHasGrabbed) == 0x2D2, "AArenaSignUpDrone::bPawnHasGrabbed +0x2D2");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bPawnHasBeenForcedToGrab) == 0x2D3, "AArenaSignUpDrone::bPawnHasBeenForcedToGrab +0x2D3");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bShouldAttachToFace) == 0x2D4, "AArenaSignUpDrone::bShouldAttachToFace +0x2D4");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, TimeLastAudioEventWasPlayed) == 0x2D8, "AArenaSignUpDrone::TimeLastAudioEventWasPlayed +0x2D8");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, NumOfAudioEventsPlayed) == 0x2DC, "AArenaSignUpDrone::NumOfAudioEventsPlayed +0x2DC");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, MaxNumOfAudioEventsPlayedBeforeForcingPlayerToGrab) == 0x2E0, "AArenaSignUpDrone::MaxNumOfAudioEventsPlayedBeforeForcingPlayerToGrab +0x2E0");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, RootSceneComponent) == 0x2E8, "AArenaSignUpDrone::RootSceneComponent +0x2E8");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, TargetPawn) == 0x2F0, "AArenaSignUpDrone::TargetPawn +0x2F0");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, DroneMesh) == 0x2F8, "AArenaSignUpDrone::DroneMesh +0x2F8");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bFlyingAwayAfterBringingPawnToArena) == 0x300, "AArenaSignUpDrone::bFlyingAwayAfterBringingPawnToArena +0x300");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, FlyingAwayTargetPosition) == 0x308, "AArenaSignUpDrone::FlyingAwayTargetPosition +0x308");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, HeadAttachTargetPosition) == 0x320, "AArenaSignUpDrone::HeadAttachTargetPosition +0x320");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, TimeOfRecentRelease) == 0x338, "AArenaSignUpDrone::TimeOfRecentRelease +0x338");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, RecentReleaseVelocity) == 0x340, "AArenaSignUpDrone::RecentReleaseVelocity +0x340");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bRecentlyReleased) == 0x358, "AArenaSignUpDrone::bRecentlyReleased +0x358");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, TargetPositionAfterRecentRelease) == 0x360, "AArenaSignUpDrone::TargetPositionAfterRecentRelease +0x360");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, DistanceBetweenDroneAndFlyAwayLocation) == 0x378, "AArenaSignUpDrone::DistanceBetweenDroneAndFlyAwayLocation +0x378");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bIsAttachedToFace) == 0x37C, "AArenaSignUpDrone::bIsAttachedToFace +0x37C");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bIsAttachingToFace) == 0x37D, "AArenaSignUpDrone::bIsAttachingToFace +0x37D");
static_assert(sizeof(AArenaSignUpDrone) == 0x380, "AArenaSignUpDrone size 0x380");
#endif

// ctor 0x145389530. Subobject names are ANSI literals (FName ctor 0x14113a1b0).
AArenaSignUpDrone::AArenaSignUpDrone(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer) // AActor 0x1434ee930
{
	MaxNumOfAudioEventsPlayedBeforeForcingPlayerToGrab = 4;
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>("RootScene");
	RootSceneComponent->SetMobility(EComponentMobility::Movable); // vslot 181 (+0x5A8), edx = 2
	SetRootComponent(RootSceneComponent); // 0x14351e670
	DroneMesh = CreateDefaultSubobject<UStaticMeshComponent>("DroneMesh");
	DroneMesh->SetMobility(EComponentMobility::Movable);
	DroneMesh->SetupAttachment(RootComponent); // 0x1437f3690, reads AActor::RootComponent (+0x1A8)
	PrimaryActorTick.bCanEverTick = true; // or byte [this+0x3A], 2
}

// vslot 114, 0x145393bc0
void AArenaSignUpDrone::BeginPlay()
{
	Super::BeginPlay(); // AActor 0x1434f65a0
	if (AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner()))
	{
		TargetPawn = OwnerPawn;
	}
	else
	{
		// No null check on the first player controller (shipping reads +0x2D8 = AController::Pawn directly).
		TargetPawn = Cast<AVRPawn>(GetWorld()->GetFirstPlayerController()->GetPawn());
		DroneTargetLocation = GetActorLocation() + GetActorUpVector() * 100.0;
	}
	bWaitingForPawnToGrab = true;
	TargetPawn->OnEndPlay.AddDynamic(this, &AArenaSignUpDrone::OnTargetPawnEndPlay);
}

// vslot 115, 0x144d25600 (tail-jumps to AActor::EndPlay 0x1434fe890)
void AArenaSignUpDrone::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// vslot 158, 0x1453c53c0
void AArenaSignUpDrone::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // AActor 0x14351f760
	if (TargetPawn == nullptr)
	{
		return;
	}

	if (bWaitingForPawnToGrab)
	{
		// 562500.0 = 750^2 (double compare, 0x1485575D0)
		if (FVector::DistSquared(DroneTargetLocation, TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds) < 562500.0)
		{
			bFlyingAwayAfterBringingPawnToArena = true;
			bWaitingForPawnToGrab = false;
		}
		if (CheckIfPawnGrabbingDrone()) // called here (0x145397f40)
		{
			SetupPawnUponGrabbingDrone();
			return;
		}
		const float Now = GetWorld()->TimeSeconds; // cvtpd2ps
		SetActorRotation(FRotationMatrix::MakeFromX(TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds - GetActorLocation()).Rotator());
		const FVector HoverLocation = TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds + TargetPawn->GetActorForwardVector() * 150.0;
		const float DistToHover = FVector::Dist(GetActorLocation(), HoverLocation);
		if (DistToHover > 250.f)
		{
			SetActorLocation(FMath::VInterpTo(GetActorLocation(), HoverLocation, DeltaSeconds, FMath::Clamp<double>(DistToHover * 0.001f, 0.2f, 0.5f)));
		}
		if (DistToHover < 1000.f && Now - TimeLastAudioEventWasPlayed > 5.f)
		{
			TimeLastAudioEventWasPlayed = Now;
			++NumOfAudioEventsPlayed;
			if (NumOfAudioEventsPlayed <= MaxNumOfAudioEventsPlayedBeforeForcingPlayerToGrab)
			{
				PlayAudioForRequestingPlayerToGrab(); // UHT caller 0x145309960
			}
			else
			{
				bWaitingForPawnToGrab = false;
				bForcingPawnToGrab = true;
				NumOfAudioEventsPlayed = 0;
			}
		}
	}
	else if (bForcingPawnToGrab)
	{
		if (!bPawnHasBeenForcedToGrab)
		{
			ForcePawnToGrabDrone(); // inlined in shipping (0x1453c62d7..)
		}
		else
		{
			if (CheckIfPawnGrabbingDrone()) // inlined in shipping
			{
				SetupPawnUponGrabbingDrone();
			}
			if (bShouldAttachToFace && !bIsAttachedToFace)
			{
				bIsAttachingToFace = true;
			}
			if (bIsAttachingToFace)
			{
				if (HeadAttachTargetPosition == FVector::ZeroVector)
				{
					// Same body as AVRPawn::GetCameraForward (inline thunk 0x14534fbd0): direct reads, no vrCamera null check.
					const FVector CameraForward = TargetPawn->vrController != nullptr ? TargetPawn->vrController->vrCamera->GetForwardVector() : FVector::ZeroVector;
					HeadAttachTargetPosition = TargetPawn->HeadLocation + CameraForward * 50.0;
				}
				const float DistToHead = FVector::Dist(GetActorLocation(), HeadAttachTargetPosition);
				if (DistToHead <= 50.f)
				{
					bIsAttachedToFace = true;
					bIsAttachingToFace = false;
					HeadAttachTargetPosition = FVector::ZeroVector;
				}
				else
				{
					SetActorLocation(FMath::VInterpTo(GetActorLocation(), HeadAttachTargetPosition, DeltaSeconds, 1.5f));
					SetActorRotation(FRotationMatrix::MakeFromX(TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds - GetActorLocation()).Rotator());
				}
			}
			if (bIsAttachedToFace || !bShouldAttachToFace)
			{
				const float DistToTarget = FVector::Dist(GetActorLocation(), DroneTargetLocation);
				const float DistToPawn = FVector::Dist(GetActorLocation(), TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds);
				const FVector ToPawn = (TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds - GetActorLocation()).GetSafeNormal();
				if (DistToTarget > 500.f)
				{
					SetActorLocation(FMath::VInterpTo(GetActorLocation(), DroneTargetLocation, DeltaSeconds, FMath::Clamp<double>(DistToTarget * 0.001f, 0.1f, 0.3f)));
					TargetPawn->SetActorLocation(GetActorLocation() + ToPawn * DistToPawn);
				}
				else
				{
					ResetPawnAfterDroneInteraction();
					// Shared tail with the "grabbed again" case below (0x1453c62a6): skips the fly-away update.
					bRecentlyReleased = false;
					bWaitingForPawnToGrab = true;
					TargetPositionAfterRecentRelease = FVector::ZeroVector;
					return;
				}
			}
		}
	}
	else if (bPawnHasGrabbed)
	{
		bRecentlyReleased = false;
		const bool bGrabbingDrone = CheckIfPawnGrabbingDrone(); // inlined in shipping
		const float DistToTarget = FVector::Dist(GetActorLocation(), DroneTargetLocation);
		if (bGrabbingDrone)
		{
			if (DistToTarget >= 500.f)
			{
				SetActorLocation(FMath::VInterpTo(GetActorLocation(), DroneTargetLocation, DeltaSeconds, FMath::Clamp<double>(DistToTarget * 0.001f, 0.25f, 0.5f)));
			}
		}
		else if (DistToTarget > 500.f)
		{
			TargetPawn->ChangeCollisionType(FName("Pawn")); // impl 0x1454e08c0
			bPawnHasGrabbed = false;
			bRecentlyReleased = true;
			TimeOfRecentRelease = static_cast<int32>(GetWorld()->TimeSeconds); // cvttsd2si
			RecentReleaseVelocity = TargetPawn->PawnVelocity;
			TargetPawn->GravityComponent->SetGravityEnabled(true); // impl 0x145378df0
		}
		else
		{
			ResetPawnAfterDroneInteraction();
		}
	}
	else if (bRecentlyReleased)
	{
		const int32 SecondsSinceRelease = static_cast<int32>(GetWorld()->TimeSeconds - TimeOfRecentRelease); // cvtdq2pd, subsd, cvttsd2si
		if (SecondsSinceRelease > 5)
		{
			bRecentlyReleased = false;
			bWaitingForPawnToGrab = true;
			TargetPositionAfterRecentRelease = FVector::ZeroVector;
		}
		else
		{
			const float DistToTarget = FVector::Dist(GetActorLocation(), DroneTargetLocation);
			if (DistToTarget < 500.f)
			{
				bRecentlyReleased = false;
				bWaitingForPawnToGrab = true;
				TargetPositionAfterRecentRelease = FVector::ZeroVector;
			}
			if (CheckIfPawnGrabbingDrone()) // inlined in shipping
			{
				bRecentlyReleased = false;
				bWaitingForPawnToGrab = true;
				TargetPositionAfterRecentRelease = FVector::ZeroVector;
				return;
			}
			if (SecondsSinceRelease < 1)
			{
				if (DistToTarget > 500.f)
				{
					SetActorLocation(GetActorLocation() + RecentReleaseVelocity * DeltaSeconds * 0.8);
				}
			}
			else if (DistToTarget > 1250.f)
			{
				TargetPositionAfterRecentRelease = TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds * 118.75;
				SetActorLocation(FMath::VInterpTo(GetActorLocation(), TargetPositionAfterRecentRelease, DeltaSeconds, 1.25f));
			}
			else
			{
				bRecentlyReleased = false;
				bWaitingForPawnToGrab = true;
			}
		}
	}

	if (bFlyingAwayAfterBringingPawnToArena)
	{
		DistanceBetweenDroneAndFlyAwayLocation = FVector::Dist(GetActorLocation(), FlyingAwayTargetPosition);
		AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner());
		if (OwnerPawn != nullptr && !OwnerPawn->bQueueTimerActive)
		{
			OwnerPawn->bQueueTimerActive = true;
			OwnerPawn->QueueTimerStartTime = GetWorld()->TimeSeconds;
			OwnerPawn->QueueTimerEndTime = OwnerPawn->QueueTimerStartTime + 20.f;
		}
		if (DistanceBetweenDroneAndFlyAwayLocation > 500.f)
		{
			SetActorLocation(FMath::VInterpTo(GetActorLocation(), FlyingAwayTargetPosition, DeltaSeconds, FMath::Clamp<double>(DistanceBetweenDroneAndFlyAwayLocation * 0.001f, 0.155f, 0.2f)));
		}
		else
		{
			KillDrone(); // inlined in shipping (0x1453c6bd4..)
		}
	}
}

// native thunk 0x14530a010 -> 0x145397f40 (no TargetPawn null check)
bool AArenaSignUpDrone::CheckIfPawnGrabbingDrone()
{
	UGrabComponent* LeftGrabber = TargetPawn->LeftGrabber;
	UGrabComponent* RightGrabber = TargetPawn->RightGrabber;
	if (LeftGrabber != nullptr && RightGrabber != nullptr)
	{
		if (LeftGrabber->currentGrabbable != nullptr && LeftGrabber->currentGrabbable->GetAttachParent() == DroneMesh)
		{
			return true;
		}
		if (RightGrabber->currentGrabbable != nullptr && RightGrabber->currentGrabbable->GetAttachParent() == DroneMesh)
		{
			return true;
		}
	}
	return false;
}

// native thunk 0x14530a080 -> 0x14539fda0
void AArenaSignUpDrone::ForcePawnToGrabDrone()
{
	UGrabComponent* LeftGrabber = TargetPawn->LeftGrabber;
	if (LeftGrabber != nullptr)
	{
		UGrabComponent* RightGrabber = TargetPawn->RightGrabber;
		if (RightGrabber != nullptr)
		{
			if (LeftGrabber->IsHolding()) // 0x1454b31a0
			{
				LeftGrabber->ForceRelease(false, false); // impl 0x1454abeb0
			}
			if (RightGrabber->IsHolding())
			{
				RightGrabber->ForceRelease(false, false);
			}
			TargetPawn->ReleaseMagnetHands(true, true, true); // impl 0x1454fe730 (r9b = 1)
			TargetPawn->ChangeCollisionType(FName("NoCollision"));
			TargetPawn->GravityComponent->SetGravityEnabled(false);
			TargetPawn->SetVelocity(FVector::ZeroVector, false); // impl 0x145504240
			bPawnHasBeenForcedToGrab = true;
			bWaitingForPawnToGrab = false;
		}
	}
}

// native thunk 0x14530a540 -> 0x1453a3ab0
void AArenaSignUpDrone::KillDrone()
{
	bFlyingAwayAfterBringingPawnToArena = false;
	DistanceBetweenDroneAndFlyAwayLocation = 0.f;
	TargetPawn = nullptr;
	Destroy(); // 0x1434fb6e0 (false, true)
	EndPlay(EEndPlayReason::Destroyed); // vslot 115 (+0x398), edx = 0
}

// native thunk 0x14530a7e0 -> 0x1453b15d0 (parameters unused)
void AArenaSignUpDrone::OnTargetPawnEndPlay(AActor* Pawn, EEndPlayReason::Type EndPlayReason)
{
	TargetPawn = nullptr;
	Destroy();
	EndPlay(EEndPlayReason::Destroyed);
}

// native thunk 0x14530a940 -> 0x1453ba9c0
void AArenaSignUpDrone::ResetPawnAfterDroneInteraction()
{
	bWaitingForPawnToGrab = false;
	bForcingPawnToGrab = false;
	bPawnHasGrabbed = false;
	bPawnHasBeenForcedToGrab = false;
	bIsAttachedToFace = false;
	bIsAttachingToFace = false;
	SetActorEnableCollision(false); // 0x14351a6b0
	TargetPawn->ChangeCollisionType(FName("Pawn"));
	TargetPawn->GravityComponent->SetGravityEnabled(true);
	// 15500.0 (double, 0x1485575C0); GetGravityDir impl 0x145370480
	FlyingAwayTargetPosition = GetActorLocation() - TargetPawn->GravityComponent->GetGravityDir() * 15500.0;
	bFlyingAwayAfterBringingPawnToArena = true;
}

// native thunk 0x14530aa80 -> 0x1453c14c0
void AArenaSignUpDrone::SetupPawnUponGrabbingDrone()
{
	bWaitingForPawnToGrab = false;
	bForcingPawnToGrab = false;
	bPawnHasGrabbed = true;
	bPawnHasBeenForcedToGrab = false;
	bIsAttachedToFace = false;
	bIsAttachingToFace = false;
	bRecentlyReleased = false;
	HeadAttachTargetPosition = FVector::ZeroVector;
	TargetPawn->ChangeCollisionType(FName("NoCollision"));
	TargetPawn->GravityComponent->SetGravityEnabled(true);
	TargetPawn->SetVelocity(FVector::ZeroVector, false);
}

// native thunk 0x14530aac0 -> tail-jump 0x1453c3f50
void AArenaSignUpDrone::StartDroneFlyAway()
{
	bRecentlyReleased = false;
	bWaitingForPawnToGrab = true;
	TargetPositionAfterRecentRelease = FVector::ZeroVector;
}
