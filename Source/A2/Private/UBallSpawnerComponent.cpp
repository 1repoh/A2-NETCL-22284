// @reconstructed
// NOTE: first pass. Done: ctor, EndPlay, TickComponent (non-Iris path), all simple UFUNCTIONs, ResetHeartBall_Server_Implementation (slot 209),
// NOTE: SpawnBall (slot 210), SmoothResetBall (213), AddSmoothOffset (214), KillBall (215), KillPersonalBall, KillPersonalBallUsingDisc, Place*/Reset*.
// NOTE: Left (TODO): SpawnPersonalBall (slot 211, 0x1453c2c30), SpawnSinglePersonalBall (slot 212, 0x1453c3530), SpawnBallWithParameters,
// NOTE: DestroyBall client->server net event, SpawnBallTest (thunk logs + discards), ULuauBehavior game-virtual overrides (slots 193..203:
// NOTE: start/register NetEvents "_BallSpawner_SpawnBallWithParameters_Server"/"_BallSpawner_DestroyBall_Server"/"_BallSpawner_AfterSpawnBall",
// NOTE: "spawnOnStart" Luau property) because ULuauBehavior's virtuals and the UNetEventsManager template API are not reconstructed yet.
// NOTE: Findings: DiscWasHit and ProcessQueuedGrounding share one folded body (bBallWasGrounded = true; OnBallGrounded.Broadcast()).
// NOTE: UFUNCTIONs AddSmoothOffset/KillBall/SmoothResetBall/SpawnBall/SpawnPersonalBall/SpawnSinglePersonalBall are virtual in shipping (slots 214/215/213/210/211/212);
// NOTE: SetCollisionEnabled in SpawnBall = UPrimitiveComponent vtable +0x730 call (args 1 then 3), name assumed.
// NOTE: Original source: A2/Private/GameModeComponents/BallSpawnerComponent.cpp. 0x14536b1f0 = ADiscEntity::DisableSimulation.
// NOTE: `virtual` was added to their declarations (reflection unchanged). IDA was unavailable (DB rebuild) for this pass: several callees are TODO(ida).
#include "UBallSpawnerComponent.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "AModuleSlot.h"
#include "UPrefabComponent.h"
#include "ULoadedGameMode.h"
#include "UPropMovementComponent.h"
#include "UA2GravityComponent.h"
#include "UA2PhysicsSync.h"
#include "UGrabbableComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/World.h"
#include "Engine/NetDriver.h"
#include "Engine/PackageMapClient.h"
#include "Kismet/KismetSystemLibrary.h"

// shipping category global 0x149c5c200 (pedis logcat)
#include "A2Log.h"

UBallSpawnerComponent::UBallSpawnerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	bUseAttachParentBound = true;
	// TODO(ULuauBehavior +0x360 FString, non-reflected, not declared yet) = TEXT("ballSpawner");  (Luau component type name)
}

void UBallSpawnerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (EndPlayReason == EEndPlayReason::Destroyed)
	{
		for (AActor* Ball : SpawnedBalls)
		{
			if (Ball)
			{
				Ball->Destroy();
			}
		}
		SpawnedBalls.Empty();
	}
}

void UBallSpawnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bListeningToBallRolling)
	{
		CheckForDeletedBalls();
		ADiscEntity* Ball = SpawnedBalls.Num() != 0 ? static_cast<ADiscEntity*>(SpawnedBalls[0].Get()) : nullptr;
		if (Ball && Ball->MovementComponent && Ball->MovementComponent->bIsRolling)
		{
			CheckIfBallGroundedUponHit(Ball->MovementComponent->LastRollingHit, Ball->GetVelocity());
		}
		else
		{
			bListeningToBallRolling = false;
		}
		return;
	}

	if (bSmoothlyResetting)
	{
		if (!Disc)
		{
			return;
		}
		if ((float)SmoothResetStartTime + 2.0f <= GetWorld()->TimeSeconds)
		{
			Disc->SetActorLocation(GetComponentLocation());
		}
		else
		{
			const FVector Current = Disc->GetActorLocation();
			const FVector Target = GetComponentLocation();
			if (Current != Target)
			{
				// TODO(ida 0x1410a4350): FVector interp helper (Current, Target, DeltaTime, 400.f); VInterpConstantTo assumed
				Disc->SetActorLocation(FMath::VInterpConstantTo(Current, Target, DeltaTime, 400.f));
				return;
			}
		}
		bSmoothlyResetting = false;
		return;
	}

	if (bSmoothlyOffsetting)
	{
		if (!Disc)
		{
			return;
		}
		if ((float)SmoothOffsetStartTime + 2.0f <= GetWorld()->TimeSeconds)
		{
			Disc->SetActorLocation(SmoothOffsetDestination);
		}
		else
		{
			const FVector Current = Disc->GetActorLocation();
			if (Current != SmoothOffsetDestination)
			{
				// TODO(ida 0x1410a4350): same interp helper as above
				Disc->SetActorLocation(FMath::VInterpConstantTo(Current, SmoothOffsetDestination, DeltaTime, 400.f));
				return;
			}
		}
		bSmoothlyOffsetting = false;
		return;
	}

	if (!bWaitingForBallNetGUID)
	{
		SetComponentTickEnabled(false);
		return;
	}

	if (!Disc)
	{
		return;
	}

	bool bHasNetGUID = false;
	UNetDriver* NetDriver = GetWorld()->GetNetDriver();
	if (NetDriver && NetDriver->IsUsingIrisReplication())
	{
		// TODO(ida 0x141e7dfc0): Iris path: Cast<UActorReplicationBridge>(ReplicationSystem->GetReplicationBridge())->GetReplicatedRefHandle(Disc);
		// ready when the handle is valid (top bits set) and WaitingForBallNetGUIDTime > 0.25f.
		bHasNetGUID = false;
	}
	else if (NetDriver)
	{
		bHasNetGUID = NetDriver->GuidCache->GetNetGUID(Disc).ObjectId > 1;
	}

	if (bHasNetGUID)
	{
		DiscWasSpawned.Broadcast();
		DiscWasSpawnedWithDiscArg.Broadcast(Disc);
		if (Disc->bIsPersonalBall)
		{
			Disc->PlayerWhoSpawnedThisBall->Client_UpdatePersonalBallIndicator(!Disc->bIsFrozen, Disc);
		}
		WaitingForBallNetGUIDTime = 0.f;
		bWaitingForBallNetGUID = false;
	}
	WaitingForBallNetGUIDTime += DeltaTime;
}

// native thunk 0x14530e840 (virtual slot 214, 0x145390550)
void UBallSpawnerComponent::AddSmoothOffset(const FVector& Offset)
{
	if (SpawnedBalls.Num() != 0 && SpawnedBalls[0])
	{
		bSmoothlyOffsetting = true;
		SetComponentTickEnabled(true);
		SmoothOffsetStartTime = (int32)GetWorld()->TimeSeconds;
		SmoothOffsetDestination = Disc->GetActorLocation() + Offset;
		PreOffsetPosition = Disc->GetActorLocation();
	}
}

// native thunk 0x14530ed80
// impl 0x1453934f0
void UBallSpawnerComponent::BeginListeningForBallGrounded()
{
	ListenForBallGrounded = true;
	CheckForDeletedBalls();
	if (SpawnedBalls.Num() != 0)
	{
		if (ADiscEntity* Ball = static_cast<ADiscEntity*>(SpawnedBalls[0].Get()))
		{
			if (Ball->MovementComponent->bIsRolling)
			{
				bListeningToBallRolling = true;
				SetComponentTickEnabled(true);
			}
			Ball->MovementComponent->OnBounce.AddUniqueDynamic(this, &UBallSpawnerComponent::CheckIfBallGroundedUponHit);
			if (!Ball->bIsFrozen)
			{
				Ball->ForceUpdate();
			}
		}
	}
}

// native thunk 0x14530eee0
// impl 0x145397a20
void UBallSpawnerComponent::CheckForDeletedBalls()
{
	for (int32 i = 0; i < SpawnedBalls.Num(); ++i)
	{
		if (!SpawnedBalls[i])
		{
			SpawnedBalls.Remove(nullptr);
		}
	}
}

// native thunk 0x14530ef00
// impl 0x145397b60
void UBallSpawnerComponent::CheckIfBallGroundedUponHit(const FHitResult& Hit, const FVector& OldVelocity)
{
	UWorld* World = GetWorld();
	if (!World || World->GetNetMode() != NM_Standalone || !ListenForBallGrounded || bHasQueuedGrounding)
	{
		return;
	}

	if (Hit.GetActor() && Cast<AVRPawn>(Hit.GetActor()))
	{
		return;
	}

	if (GetOwner())
	{
		if (AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()))
		{
			if (Disc)
			{
				const float UpDot = Slot->GetActorUpVector() | Hit.Normal;
				const FVector LocalDiscLocation = Slot->GetActorTransform().InverseTransformPosition(Disc->GetActorLocation());
				if (FMath::Abs(LocalDiscLocation.Z) <= 350.0 && UpDot > 0.8)
				{
					bBallWasGrounded = true;
					OnBallGrounded.Broadcast();
				}
			}
		}
	}
}

// native thunk 0x14530f050
// impl 0x14539a9e0
void UBallSpawnerComponent::DestroyBall(ADiscEntity* Entity)
{
	if (!Entity)
	{
		return;
	}
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client)
	{
		// TODO(ida 0x145383d80): GetWorld()->GetSubsystem<UNetEventsManager>()->SendEvent(ObjectPrefabComponent->NetworkGUId + TEXT("_BallSpawner_DestroyBall_Server"), FGuid(), Entity)
	}
	else
	{
		// TODO(ida 0x14539ab20): server-side DestroyBall net-event handler (this, FGuid(), Entity)
	}
}

// native thunk 0x14530f0e0 (same folded body as ProcessQueuedGrounding)
void UBallSpawnerComponent::DiscWasHit()
{
	bBallWasGrounded = true;
	OnBallGrounded.Broadcast();
}

// native thunk 0x1434b8c70 (thunk calls USceneComponent::K2_GetComponentLocation directly)
FVector UBallSpawnerComponent::GetActorLocationLuau()
{
	return GetComponentLocation();
}

// native thunk 0x14530f190
// impl 0x1453a0a70
FVector UBallSpawnerComponent::GetForwardVectorLuau()
{
	return GetForwardVector();
}

// native thunk 0x14530f2f0
// impl 0x1453a1250
ADiscEntity* UBallSpawnerComponent::GetSpawnedBall()
{
	CheckForDeletedBalls();
	return SpawnedBalls.Num() != 0 ? static_cast<ADiscEntity*>(SpawnedBalls[0].Get()) : nullptr;
}

// native thunk 0x14530f3d0
// impl 0x1453a2690
void UBallSpawnerComponent::GravitateBall()
{
	if (SpawnedBalls.Num() != 0)
	{
		if (AActor* Ball = SpawnedBalls[0])
		{
			const FVector OwnerLocation = GetOwner()->GetActorLocation();
			const FVector BallLocation = Ball->GetActorLocation();
			Cast<ADiscEntity>(Ball)->SetVelocity(OwnerLocation - BallLocation);
		}
	}
}

// native thunk 0x14530f4b0 (virtual slot 215, 0x1453a36b0)
void UBallSpawnerComponent::KillBall(int32 Index)
{
	if (SpawnedBalls.Num() != 0)
	{
		AActor* Ball = SpawnedBalls[Index];
		if (Ball)
		{
			SpawnedBalls.RemoveAt(Index);
			Ball->Destroy();
			if (ObjectPrefabComponent && ObjectPrefabComponent->Gamemode)
			{
				ObjectPrefabComponent->Gamemode->SpawnedBalls.Remove(Ball);
			}

			const TWeakObjectPtr<AActor> WeakBall(Ball);
			TArray<int32> EmptiedKeys;
			for (TPair<int32, TArray<TWeakObjectPtr<AActor>>>& Pair : PersonalBalls)
			{
				const int32 OldNum = Pair.Value.Num();
				if (OldNum != 0)
				{
					Pair.Value.Remove(WeakBall);
					if (OldNum != Pair.Value.Num())
					{
						EmptiedKeys.Add(Pair.Key);
					}
				}
			}
			for (int32 Key : EmptiedKeys)
			{
				PersonalBalls.Remove(Key);
			}
		}
	}
	if (SpawnedBalls.Num() == 0)
	{
		Disc = nullptr;
	}
}

// native thunk 0x14530f540
// impl 0x1453a3af0
void UBallSpawnerComponent::KillPersonalBall(int32 PlayerIndex)
{
	if (TArray<TWeakObjectPtr<AActor>>* Balls = PersonalBalls.Find(PlayerIndex))
	{
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
		if (Pawn && Pawn->PersonalBallSpawner == this)
		{
			Pawn->PersonalBallSpawner = nullptr;
		}
		const TArray<TWeakObjectPtr<AActor>> BallsCopy = *Balls;
		for (const TWeakObjectPtr<AActor>& Ball : BallsCopy)
		{
			if (Ball.IsValid())
			{
				Ball.Get()->Destroy();
			}
		}
		PersonalBalls.Remove(PlayerIndex);
	}
}

// native thunk 0x14530f5d0
// impl 0x1453a3cb0
void UBallSpawnerComponent::KillPersonalBallUsingDisc(ADiscEntity* DiscToDestroy)
{
	if (!SpawnedBalls.Contains(DiscToDestroy))
	{
		return;
	}

	TArray<int32> OwnerKeys;
	for (TPair<int32, TArray<TWeakObjectPtr<AActor>>>& Pair : PersonalBalls)
	{
		const TWeakObjectPtr<AActor> WeakDisc(DiscToDestroy);
		const int32 OldNum = Pair.Value.Num();
		if (OldNum != 0)
		{
			Pair.Value.Remove(WeakDisc);
			if (OldNum != Pair.Value.Num())
			{
				OwnerKeys.Add(Pair.Key);
			}
		}
	}
	for (int32 Key : OwnerKeys)
	{
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), Key);
		if (Pawn && Pawn->PersonalBallSpawner == this)
		{
			Pawn->PersonalBallSpawner = nullptr;
		}
	}
	DiscToDestroy->Destroy();
	SpawnedBalls.Remove(DiscToDestroy);
	if (ObjectPrefabComponent && ObjectPrefabComponent->Gamemode)
	{
		ObjectPrefabComponent->Gamemode->SpawnedBalls.Remove(DiscToDestroy);
	}
	for (int32 Key : OwnerKeys)
	{
		PersonalBalls.Remove(Key);
	}
}

// native thunk 0x14530f810
// impl 0x1453b3400
void UBallSpawnerComponent::PlaceBallOneUnitAboveFloor()
{
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(Disc);
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));

	const FVector End = Disc->GetActorLocation() + Disc->gravityComponent->GetGravityDir() * 5000.0;
	FHitResult Hit;
	// TODO(ida 0x14735cb90/0x14735cba0): trace colors read from constants; engine defaults assumed
	if (UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(), Disc->GetActorLocation(), End, ObjectTypes, true, ActorsToIgnore,
		EDrawDebugTrace::None, Hit, true, FLinearColor::Red, FLinearColor::Green, 5.0f))
	{
		const FVector GravityDir = Disc->gravityComponent->GetGravityDir();
		const float Radius = Disc->sphereComponent->GetScaledSphereRadius();
		Disc->SetActorLocation(Hit.Location - GravityDir * Radius);
		Disc->SetVelocity(FVector::ZeroVector);
		Disc->Freeze(true);
	}
}

// native thunk 0x14530f7f0
// impl 0x1453b2ff0
void UBallSpawnerComponent::PlaceBallOnFloor()
{
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(Disc);
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));

	const FVector End = Disc->GetActorLocation() + Disc->gravityComponent->GetGravityDir() * 5000.0;
	FHitResult Hit;
	// TODO(ida 0x14735cb90/0x14735cba0): trace colors read from constants; engine defaults assumed
	if (UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(), Disc->GetActorLocation(), End, ObjectTypes, true, ActorsToIgnore,
		EDrawDebugTrace::None, Hit, true, FLinearColor::Red, FLinearColor::Green, 5.0f))
	{
		const FVector GravityDir = Disc->gravityComponent->GetGravityDir();
		const float Radius = Disc->sphereComponent->GetScaledSphereRadius();
		Disc->SetActorLocation(Hit.Location - GravityDir * Radius * 0.8);
		Disc->SetVelocity(FVector::ZeroVector);
	}
}

// native thunk 0x14530f0e0 (same folded body as DiscWasHit)
void UBallSpawnerComponent::ProcessQueuedGrounding()
{
	bBallWasGrounded = true;
	OnBallGrounded.Broadcast();
}

// native thunk 0x14530f920
// impl 0x1453ba3a0
void UBallSpawnerComponent::ResetBall()
{
	if (Disc)
	{
		Disc->SetOwnerServer();
		if (bShouldFreezeBallUponReset)
		{
			Disc->Freeze(true);
		}
		Disc->TeleportTo(GetComponentLocation(), GetComponentQuat().Rotator(), false, true);
		Disc->SetVelocity(FVector::ZeroVector);
	}
}

// native thunk 0x14530f940
// impl 0x1453ba490
void UBallSpawnerComponent::ResetBallTo(const FVector& Position)
{
	if (Disc)
	{
		Disc->SetOwnerServer();
		if (bShouldFreezeBallUponReset)
		{
			Disc->Freeze(true);
		}
		USceneComponent* SlotRoot = ObjectPrefabComponent->Gamemode->AttachedSlot->GetRootComponent();
		const FTransform& SlotTransform = SlotRoot ? SlotRoot->GetComponentTransform() : FTransform::Identity;
		Disc->SetActorLocation(SlotTransform.TransformPosition(Position));
	}
}

// native thunk 0x14530f9d0 (virtual slot 209, 0x1453ba850)
void UBallSpawnerComponent::ResetHeartBall_Server_Implementation()
{
	if (Disc)
	{
		Disc->physicsSync->SleepTimer = 0.f;
		Disc->DisableSimulation();
		Disc->SetVelocity(FVector::ZeroVector);
		if (!Disc->TeleportTo(GetComponentLocation(), GetComponentQuat().Rotator(), false, true))
		{
			UE_LOG(LogTemp, Warning, TEXT("Heartball failed to teleport during reset."));
		}
		Disc->Freeze(true);
		if (Disc->NewGrabbableComponent)
		{
			Disc->NewGrabbableComponent->bDisableGrabbing = false;
		}
		if (AVRPawn* Pawn = Cast<AVRPawn>(GetOwner()))
		{
			Pawn->Client_OnHeartBallReset();
		}
	}
}

// native thunk 0x14530fc50
// impl 0x1453bf120
void UBallSpawnerComponent::SetIfShouldFreezeBallUponReset(bool bShould)
{
	bShouldFreezeBallUponReset = bShould;
}

// native thunk 0x14530fe90 (virtual slot 213, 0x1453c1c30)
void UBallSpawnerComponent::SmoothResetBall()
{
	if (SpawnedBalls.Num() != 0 && SpawnedBalls[0])
	{
		bSmoothlyResetting = true;
		SetComponentTickEnabled(true);
		SmoothResetStartTime = (int32)GetWorld()->TimeSeconds;
		PreResetPosition = Disc->GetActorLocation();
	}
}

// native thunk 0x14530feb0 (virtual slot 210, 0x1453c2170)
void UBallSpawnerComponent::SpawnBall(bool CanSpawnMany, const FVector& OverrideSpawnLocation)
{
	if (SpawnedBalls.Num() != 0)
	{
		CheckForDeletedBalls();
	}

	if (SpawnedBalls.Num() == 0 || CanSpawnMany)
	{
		const FVector SpawnLocation = (OverrideSpawnLocation == FVector::ZeroVector) ? GetComponentLocation() : OverrideSpawnLocation;
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		const FRotator SpawnRotation = GetComponentQuat().Rotator();
		AActor* Ball = GetWorld()->SpawnActor(DiscClass.Get(), &SpawnLocation, &SpawnRotation, SpawnParams);
		if (Ball)
		{
			if (ObjectPrefabComponent && ObjectPrefabComponent->Gamemode)
			{
				ObjectPrefabComponent->Gamemode->SpawnedBalls.Add(Ball);
			}
			SpawnedBalls.Add(Ball);
			Disc = Cast<ADiscEntity>(Ball);
			if (bShouldSpawnBallFrozen)
			{
				Disc->DisableSimulation();
			}
			Disc->AttachToActor(GetAttachParentActor(), FAttachmentTransformRules::KeepWorldTransform, NAME_None);
			Disc->Spawner = this;
			Disc->SpawnerIndex = SpawnedBalls.Num() - 1;
			Disc->ModuleSlot = ModuleSlot;
			Disc->SetVelocity(FVector::ZeroVector);
			Disc->SetVisibilityOfDiscComponents(false);
			if (ModuleSlot)
			{
				Disc->GetGameSoundManagerEvent(FName(*ModuleSlot->SlotID));
			}
			DiscWasSpawned.Broadcast();
		}
	}
	else
	{
		ADiscEntity* Ball = Cast<ADiscEntity>(SpawnedBalls[0]);
		if (!Ball)
		{
			Disc = nullptr;
			return;
		}
		Disc = Ball;
		Ball->Spawner = this;
		Disc->ModuleSlot = ModuleSlot;
		// TODO(ida 0x1453801a0 / 0x1454410f0): if the disc is currently held (helper returns grab owner) and !Disc->bIsHeartBall,
		// force a release: sub_1454410F0(Holder, 0, 0, 0, GetWorld()->TimeSeconds)
		FHitResult Hit;
		Disc->sphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		if (!Disc->SetActorLocationAndRotation(GetComponentLocation(), GetComponentQuat().Rotator(), true, &Hit, ETeleportType::ResetPhysics))
		{
			UE_LOG(LogA2, Warning, TEXT("UBallSpawnerComponent::SpawnBall: Ball %s failed to teleport."), *GetNameSafe(Disc));
		}
		Disc->sphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		// TODO(ida 0x14537c910): UnFreeze impl, argument not visible in decomp
		Disc->UnFreeze(false);
	}
}

// native thunk 0x14530ffa0
// impl 0x14530cd10
void UBallSpawnerComponent::SpawnBallTest(const TArray<FBallSpawnParameters>& Parameters)
{
	// Inline in BallSpawnerComponent.h:196 in shipping: copies the parameters and logs.
	TArray<FBallSpawnParameters> Copy = Parameters;
	UE_LOG(LogTemp, Error, TEXT("SpawnedMany"));
}

// native thunk 0x1453100c0
// impl 0x1453c2710
ADiscEntity* UBallSpawnerComponent::SpawnBallWithParameters(const FBallSpawnParameters& Parameters)
{
	// TODO(ida 0x1453c2710): if Parameters.TargetPlayerIndex == -1 it is filled from the first local player controller (sub_14403B580);
	// then a FGuid request id is created, a pending promise is stored in the +0x5F8 map, and the request is sent through
	// UNetEventsManager as ObjectPrefabComponent->NetworkGUId + "_BallSpawner_SpawnBallWithParameters_Server". Returns the future's value.
	return nullptr;
}

// native thunk 0x1453101d0
// impl 0x1453c2b60
ADiscEntity* UBallSpawnerComponent::SpawnHeartBall(const FVector& HandLocation)
{
	SpawnBall(false, HandLocation);
	if (Disc)
	{
		Disc->bIsHeartBall = true;
		Disc->SetPlayerWhoSpawnedThisBall(Cast<AVRPawn>(GetOwner()));
		Disc->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		return Disc;
	}
	return nullptr;
}

// native thunk 0x145310270 (virtual slot 211, 0x1453c2c30)
ADiscEntity* UBallSpawnerComponent::SpawnPersonalBall(const FBallSpawnParameters& PlayerIndex, bool bShouldKillOtherPersonalBalls, bool bCanSpawnMany)
{
	// TODO(vtable slot 211, 0x1453c2c30): not reconstructed in first pass
	return nullptr;
}

// native thunk 0x145310410 (virtual slot 212, 0x1453c3530)
void UBallSpawnerComponent::SpawnSinglePersonalBall(int32 PlayerIndex)
{
	// TODO(vtable slot 212, 0x1453c3530): not reconstructed in first pass
}

// native thunk 0x1453104a0
// impl 0x1453c43c0
void UBallSpawnerComponent::StopListeningForBallGrounded()
{
	ListenForBallGrounded = false;
	bBallWasGrounded = false;
	bListeningToBallRolling = false;
	CheckForDeletedBalls();
	ADiscEntity* Ball = SpawnedBalls.Num() != 0 ? static_cast<ADiscEntity*>(SpawnedBalls[0].Get()) : nullptr;
	if (Ball->MovementComponent->OnBounce.IsAlreadyBound(this, &UBallSpawnerComponent::CheckIfBallGroundedUponHit))
	{
		Ball->MovementComponent->OnBounce.RemoveDynamic(this, &UBallSpawnerComponent::CheckIfBallGroundedUponHit);
	}
}
