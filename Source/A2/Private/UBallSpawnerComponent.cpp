// @reconstructed
// NOTE: first pass. Done: ctor, EndPlay, TickComponent (non-Iris path), all simple UFUNCTIONs, ResetHeartBall_Server_Implementation (slot 209),
// NOTE: SpawnBall (slot 210), SmoothResetBall (213), AddSmoothOffset (214), KillBall (215), KillPersonalBall, KillPersonalBallUsingDisc, Place*/Reset*.
// NOTE: Findings: DiscWasHit and ProcessQueuedGrounding share one folded body (bBallWasGrounded = true; OnBallGrounded.Broadcast()).
// NOTE: UFUNCTIONs AddSmoothOffset/KillBall/SmoothResetBall/SpawnBall/SpawnPersonalBall/SpawnSinglePersonalBall are virtual in shipping (slots 214/215/213/210/211/212);
// NOTE: SetCollisionEnabled in SpawnBall = UPrimitiveComponent vtable +0x730 call (args 1 then 3), name assumed.
// NOTE: Original source: A2/Private/GameModeComponents/BallSpawnerComponent.cpp. 0x14536b1f0 = ADiscEntity::DisableSimulation.
// NOTE: `virtual` was added to their declarations (reflection unchanged).
#include "UBallSpawnerComponent.h"
#if UE_WITH_IRIS
#include "Net/Iris/ReplicationSystem/ReplicationSystemUtil.h"
#endif
FArchive& operator<<(FArchive& Ar, FBallSpawnParameters& Parameters); // net event payload, defined below
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UNetEventsManager.h"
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
	ComponentName = FString("ballSpawner"); // ULuauBehavior +0x360 (the Luau component type name)
}

// vtable slot 119, shipping 0x14539eda0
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

// vtable slot 121, shipping 0x1453c85e0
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
				// 0x1410a4350 = UKismetMathLibrary::VInterpTo_Constant (FMath::VInterpConstantTo); speed 300 (float 0x1494d6a18)
				Disc->SetActorLocation(FMath::VInterpConstantTo(Current, Target, DeltaTime, 300.f));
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
				// 0x1410a4350 = FMath::VInterpConstantTo
				Disc->SetActorLocation(FMath::VInterpConstantTo(Current, SmoothOffsetDestination, DeltaTime, 300.f));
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
#if UE_WITH_IRIS
		// Iris path (0x141e7dfc0): the actor bridge's ref handle; ready once valid and the ball waited more than 0.25 s
		if (UE::Net::FReplicationSystemUtil::GetActorReplicationBridge(Disc) != nullptr)
		{
			const UE::Net::FNetHandle Handle = UE::Net::FReplicationSystemUtil::GetNetHandle(Disc);
			bHasNetGUID = Handle.IsValid() && WaitingForBallNetGUIDTime > 0.25f;
		}
#endif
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
		if (UNetEventsManager* NetEventsManager = World->GetSubsystem<UNetEventsManager>())
		{
			NetEventsManager->SendEvent(ObjectPrefabComponent->NetworkGUId + TEXT("_BallSpawner_DestroyBall_Server"), FGuid(), Entity); // 0x145383d80
		}
	}
	else
	{
		HandleDestroyBallServer(FGuid(), Entity); // 0x14539ab20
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
	// trace colors 0x14735cb90 = (1,0,0,1) and 0x14735cba0 = (0,1,0,1): FLinearColor::Red / Green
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
	// trace colors 0x14735cb90 = (1,0,0,1) and 0x14735cba0 = (0,1,0,1): FLinearColor::Red / Green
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
		// 0x1453801a0 = FindComponentByClass<UA2PhysicsSync>; a non-heart ball has its ownership cleared (SetOwnershipData 0x1454410f0)
		if (UA2PhysicsSync* Sync = Disc->FindComponentByClass<UA2PhysicsSync>())
		{
			if (!Disc->bIsHeartBall) // disc +0x518
			{
				Sync->SetOwnershipData(nullptr, false, false, GetWorld()->TimeSeconds);
			}
		}
		FHitResult Hit;
		Disc->sphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		if (!Disc->SetActorLocationAndRotation(GetComponentLocation(), GetComponentQuat().Rotator(), true, &Hit, ETeleportType::ResetPhysics))
		{
			UE_LOG(LogA2, Warning, TEXT("UBallSpawnerComponent::SpawnBall: Ball %s failed to teleport."), *GetNameSafe(Disc));
		}
		Disc->sphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		Disc->UnFreeze(true); // 0x1453c23f5: dl = 1 (re-enable simulation)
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
	FBallSpawnParameters Request = Parameters;
	if (Request.TargetPlayerIndex == -1)
	{
		// the first local player's index (0x14403b580); none: the promise resolves to null right away
		if (GetWorld() == nullptr || GetWorld()->GetFirstPlayerController() == nullptr)
		{
			return nullptr;
		}
		Request.TargetPlayerIndex = AVRPawn::GetLocalPlayerIndex(GetWorld());
	}
	const FGuid RequestId = FGuid::NewGuid(); // 0x1453e8ff0 promise stored under it (+0x5F8)
	SpawnRequests.Add(RequestId, nullptr);
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	if (NetEventsManager != nullptr && ObjectPrefabComponent != nullptr)
	{
		NetEventsManager->SendEvent(ObjectPrefabComponent->NetworkGUId + TEXT("_BallSpawner_SpawnBallWithParameters_Server"), RequestId, Request); // 0x1453e40b0
	}
	// the future's value (0x14541bde0)
	TWeakObjectPtr<ADiscEntity> Result;
	SpawnRequests.RemoveAndCopyValue(RequestId, Result);
	return Result.Get();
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
// Reuses the player's existing personal ball (teleported back here and unfrozen) unless bCanSpawnMany; otherwise spawns one (an
// AlternateDiscClasses entry when Parameters.Type is set), registers it as that player's personal ball and hands its ownership to the
// player. With bShouldKillOtherPersonalBalls, another spawner's personal ball of the player is killed first.
ADiscEntity* UBallSpawnerComponent::SpawnPersonalBall(const FBallSpawnParameters& Parameters, bool bShouldKillOtherPersonalBalls, bool bCanSpawnMany)
{
	const int32 PlayerIndex = Parameters.TargetPlayerIndex;
	auto ClaimPlayer = [this, PlayerIndex, bShouldKillOtherPersonalBalls](AVRPawn* Pawn)
	{
		if (bShouldKillOtherPersonalBalls && Pawn->PersonalBallSpawner != nullptr) // pawn +0x1C18
		{
			if (Pawn->PersonalBallSpawner == this)
			{
				return;
			}
			Pawn->PersonalBallSpawner->KillPersonalBall(PlayerIndex);
		}
		Pawn->PersonalBallSpawner = this;
	};

	if (!bCanSpawnMany)
	{
		if (TArray<TWeakObjectPtr<AActor>>* Existing = PersonalBalls.Find(PlayerIndex)) // +0x500
		{
			AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
			if (Pawn == nullptr)
			{
				return nullptr;
			}
			ADiscEntity* Ball = Cast<ADiscEntity>((*Existing)[0].Get());
			Disc = Ball; // +0x580
			if (Ball == nullptr)
			{
				return nullptr;
			}
			Ball->Spawner = this;
			Ball->ModuleSlot = ModuleSlot; // +0x448
			UA2PhysicsSync* Sync = Ball->FindComponentByClass<UA2PhysicsSync>(); // 0x1453801a0
			Ball->bIsPersonalBall = true; // +0x2DA
			Ball->SetPlayerWhoSpawnedThisBall(Pawn);
			ClaimPlayer(Pawn);
			if (Sync != nullptr)
			{
				Sync->SetOwnershipData(nullptr, false, false, GetWorld()->TimeSeconds); // 0x1454410f0
			}
			Ball->SetVelocity(FVector::ZeroVector); // 0x145378b30
			Ball->SetActorLocationAndRotation(GetComponentLocation(), GetComponentQuat(), false, nullptr, ETeleportType::TeleportPhysics);
			Ball->UnFreeze(true);
			return Disc;
		}
	}

	AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
	if (Pawn == nullptr)
	{
		return nullptr;
	}
	UClass* BallClass = DiscClass.Get(); // +0x498
	if (Parameters.Type.Len() > 0) // FString Num > 1
	{
		if (const TSubclassOf<AActor>* Alternate = AlternateDiscClasses.Find(FName(*Parameters.Type))) // +0x4A0
		{
			BallClass = Alternate->Get();
		}
	}
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector SpawnLocation = GetComponentLocation();
	const FRotator SpawnRotation = GetComponentQuat().Rotator();
	AActor* Spawned = GetWorld()->SpawnActor(BallClass, &SpawnLocation, &SpawnRotation, SpawnParams);
	if (Spawned == nullptr)
	{
		return nullptr;
	}
	if (ObjectPrefabComponent && ObjectPrefabComponent->Gamemode) // +0x438 -> +0x440
	{
		ObjectPrefabComponent->Gamemode->SpawnedBalls.Add(Spawned);
	}
	SpawnedBalls.Add(Spawned); // +0x4F0
	PersonalBalls.FindOrAdd(PlayerIndex).Add(Spawned);
	Disc = Cast<ADiscEntity>(Spawned);
	Disc->bIsPersonalBall = true;
	Disc->SetPlayerWhoSpawnedThisBall(Pawn);
	if (UA2PhysicsSync* Sync = Disc->FindComponentByClass<UA2PhysicsSync>())
	{
		Sync->SetOwnershipData(Pawn, false, false, GetWorld()->TimeSeconds); // the new ball starts owned by its player
	}
	ClaimPlayer(Pawn);
	Disc->Spawner = this;
	Disc->SpawnerIndex = SpawnedBalls.Num() - 1; // +0x330
	Disc->SetVelocity(FVector::ZeroVector);
	Disc->ModuleSlot = ModuleSlot;
	Disc->SetVisibilityOfDiscComponents(false); // 0x145316850
	if (ModuleSlot)
	{
		Disc->GetGameSoundManagerEvent(FName(*ModuleSlot->SlotID)); // 0x1453162b0 (SlotID +0x390)
	}
	if (GetWorld() == nullptr || GetWorld()->GetNetMode() != NM_Standalone) // 0x1440a0990
	{
		SetComponentTickEnabled(true);
		bWaitingForBallNetGUID = true; // +0x5A8
	}
	return Disc;
}

// native thunk 0x145310410 (virtual slot 212, 0x1453c3530)
// Same as SpawnPersonalBall with bShouldKillOtherPersonalBalls and without bCanSpawnMany, Type or the ownership hand-over for new balls.
void UBallSpawnerComponent::SpawnSinglePersonalBall(int32 PlayerIndex)
{
	auto ClaimPlayer = [this, PlayerIndex](AVRPawn* Pawn)
	{
		if (Pawn->PersonalBallSpawner != nullptr)
		{
			if (Pawn->PersonalBallSpawner == this)
			{
				return;
			}
			Pawn->PersonalBallSpawner->KillPersonalBall(PlayerIndex);
		}
		Pawn->PersonalBallSpawner = this;
	};

	if (TArray<TWeakObjectPtr<AActor>>* Existing = PersonalBalls.Find(PlayerIndex))
	{
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
		if (Pawn == nullptr)
		{
			return;
		}
		ADiscEntity* Ball = Cast<ADiscEntity>((*Existing)[0].Get());
		Disc = Ball;
		if (Ball == nullptr)
		{
			return;
		}
		Ball->Spawner = this;
		Ball->ModuleSlot = ModuleSlot;
		UA2PhysicsSync* Sync = Ball->FindComponentByClass<UA2PhysicsSync>();
		Ball->bIsPersonalBall = true;
		Ball->SetPlayerWhoSpawnedThisBall(Pawn);
		ClaimPlayer(Pawn);
		if (Sync != nullptr)
		{
			Sync->SetOwnershipData(nullptr, false, false, GetWorld()->TimeSeconds);
		}
		Ball->SetVelocity(FVector::ZeroVector);
		Ball->SetActorLocationAndRotation(GetComponentLocation(), GetComponentQuat(), false, nullptr, ETeleportType::TeleportPhysics);
		Ball->UnFreeze(true);
		return;
	}

	AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
	if (Pawn == nullptr)
	{
		return;
	}
	PersonalBalls.FindOrAdd(PlayerIndex);
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector SpawnLocation = GetComponentLocation();
	const FRotator SpawnRotation = GetComponentQuat().Rotator();
	AActor* Spawned = GetWorld()->SpawnActor(DiscClass.Get(), &SpawnLocation, &SpawnRotation, SpawnParams);
	if (Spawned == nullptr)
	{
		return;
	}
	if (ObjectPrefabComponent && ObjectPrefabComponent->Gamemode)
	{
		ObjectPrefabComponent->Gamemode->SpawnedBalls.Add(Spawned);
	}
	SpawnedBalls.Add(Spawned);
	PersonalBalls.FindOrAdd(PlayerIndex).Add(Spawned);
	Disc = Cast<ADiscEntity>(Spawned);
	Disc->bIsPersonalBall = true;
	Disc->SetPlayerWhoSpawnedThisBall(Pawn);
	ClaimPlayer(Pawn);
	Disc->Spawner = this;
	Disc->SpawnerIndex = SpawnedBalls.Num() - 1;
	Disc->SetVelocity(FVector::ZeroVector);
	Disc->ModuleSlot = ModuleSlot;
	Disc->SetVisibilityOfDiscComponents(false);
	if (ModuleSlot)
	{
		Disc->GetGameSoundManagerEvent(FName(*ModuleSlot->SlotID));
	}
	if (GetWorld() == nullptr || GetWorld()->GetNetMode() != NM_Standalone)
	{
		SetComponentTickEnabled(true);
		bWaitingForBallNetGUID = true;
	}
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

// Registers Ball with this behavior's module slot (AModuleSlot::DiscEntities +0x2A0, unique) and its sound-manager event, as slots 195
// and 199 inline it.
static void RegisterBallWithSlot(AModuleSlot* Slot, AActor* Ball, ADiscEntity* Disc)
{
	Slot->DiscEntities.AddUnique(Ball); // +0x2A0
	if (Disc != nullptr)
	{
		Disc->GetGameSoundManagerEvent(FName(*Slot->SlotID)); // 0x1453162b0, SlotID +0x390
	}
}

// slot 195, 0x1453aa250 (no Super call): every spawned ball is re-announced (DiscWasSpawned) and re-attached to the module slot.
void UBallSpawnerComponent::LuauSlot195_OnGameDataChanged()
{
	for (AActor* Ball : SpawnedBalls) // +0x4F0
	{
		if (Ball == nullptr)
		{
			continue;
		}
		ADiscEntity* BallDisc = Cast<ADiscEntity>(Ball);
		DiscWasSpawned.Broadcast(); // +0x5B8
		BallDisc->ModuleSlot = ModuleSlot; // +0x320 <- +0x448 (no null check in shipping)
		if (ModuleSlot != nullptr)
		{
			RegisterBallWithSlot(ModuleSlot, Ball, BallDisc);
		}
	}
}

// slot 197, 0x1453c0dc0: Super, cache the gamemode's slot ID, then (not on a client) spawn the ball now when "spawnOnStart" is set
// and park it (simulation off) until it is used.
void UBallSpawnerComponent::LuauSlot197_BindServerData()
{
	Super::LuauSlot197_BindServerData(); // 0x1446fa440
	TOptional<FNetVarRef> SpawnOnStartRef = ServerDataRef.FindLeaf(FName("spawnOnStart"), false); // +0x2D0
	if (AttachedSlotID.Len() == 0) // Num <= 1
	{
		AttachedSlotID = ObjectPrefabComponent->Gamemode->AttachedSlot->SlotID; // +0x438 -> +0x440 -> +0x320 -> +0x390
	}
	if (SpawnOnStartRef.IsSet())
	{
		const FNetVarId& Id = SpawnOnStartRef.GetValue().Id;
		const bool bSpawnOnStart = static_cast<FNetworkedBool*>((Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node)->Value;
		UWorld* World = GetWorld();
		if (bSpawnOnStart && (World == nullptr || World->GetNetMode() != NM_Client))
		{
			SpawnBall(false, FVector::ZeroVector); // vtable +0x690 (slot 210)
			Disc->DisableSimulation();             // 0x14536b1f0
		}
	}
}

// slot 199, 0x145391120: Super; off clients the spawn / destroy request listeners; the after-spawn listener; the slot ID cache; then an
// existing ball is re-bound to this spawner and its slot and forced to update.
// The three listeners: SpawnBallWithParameters_Server 0x1453c29b0 (0x145382d60), DestroyBall_Server 0x14539ab20 (0x145382b10), both off
// clients, and AfterSpawnBall 0x1453b3b10 (0x145381c70).
void UBallSpawnerComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	AttachedSlotID = ObjectPrefabComponent->Gamemode->AttachedSlot->SlotID;
	if (UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>())
	{
		const FString Prefix = ObjectPrefabComponent->NetworkGUId; // +0x438 -> +0x248
		if (GetWorld()->GetNetMode() != NM_Client)
		{
			NetEventsManager->AddListener<FGuid, FBallSpawnParameters>(this, &UBallSpawnerComponent::HandleSpawnBallWithParametersServer, Prefix + TEXT("_BallSpawner_SpawnBallWithParameters_Server")); // 0x145382d60
			NetEventsManager->AddListener<FGuid, ADiscEntity*>(this, &UBallSpawnerComponent::HandleDestroyBallServer, Prefix + TEXT("_BallSpawner_DestroyBall_Server")); // 0x145382b10
		}
		NetEventsManager->AddListener<FGuid, ADiscEntity*>(this, &UBallSpawnerComponent::HandleAfterSpawnBall, Prefix + TEXT("_BallSpawner_AfterSpawnBall")); // 0x145381c70
	}
	if (Disc != nullptr) // +0x580
	{
		Disc->Spawner = this; // +0x328
		if (ModuleSlot != nullptr)
		{
			Disc->ModuleSlot = ModuleSlot;
			ModuleSlot->DiscEntities.AddUnique(Disc);
		}
		Disc->ForceUpdate(); // ADiscEntity::ForceUpdate (IDA name at the call)
	}
}

// slot 200, 0x145398150: Super, drop this object's net-event listeners, destroy the current ball (when it is not one of the spawned
// balls) and every spawned ball, then forget them all.
void UBallSpawnerComponent::LuauSlot200_UnbindNetVars()
{
	Super::LuauSlot200_UnbindNetVars(); // 0x1446cd5e0
	GetWorld()->GetSubsystem<UNetEventsManager>()->RemoveObjectListeners(this); // 0x1446dc440
	if (Disc != nullptr && !SpawnedBalls.Contains(Disc))
	{
		Disc->Destroy(false, true); // 0x1434fb6e0
	}
	for (AActor* Ball : SpawnedBalls)
	{
		if (Ball != nullptr)
		{
			Ball->Destroy(false, true);
		}
	}
	SpawnedBalls.Empty();
	PersonalBalls.Empty(); // +0x500 (shrinks to the inline hash when it had more than one bucket)
	Disc = nullptr;
}

// slot 203, 0x1453a66a0 (no Super call): the "spawnOnStart" default (no "default__" prefix in shipping) = true.
void UBallSpawnerComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	FNetworkedBool* SpawnOnStartNode = new FNetworkedBool(FName("spawnOnStart"), true); // Malloc 0x40, type 2
	NetVarTrackBoolAllocation(SpawnOnStartNode);
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(SpawnOnStartNode));
	Defaults->ChildIndices.Add(SpawnOnStartNode->Name, Index);
}

// Net event payload of the spawn request (fields in declaration order).
FArchive& operator<<(FArchive& Ar, FBallSpawnParameters& Parameters)
{
	Ar << Parameters.IsPersonalBall << Parameters.TargetPlayerIndex << Parameters.Position << Parameters.Type;
	return Ar;
}

// 0x1453c29b0: off clients the ball is spawned (personal: slot 211 with kill-others; else slot 210 and the spawner's current ball), then
// "<prefab GUID>_BallSpawner_AfterSpawnBall" carries (RequestId, ball) back to every instance.
void UBallSpawnerComponent::HandleSpawnBallWithParametersServer(FGuid RequestId, FBallSpawnParameters Parameters)
{
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() == NM_Client)
	{
		return;
	}
	ADiscEntity* Ball = nullptr;
	if (Parameters.IsPersonalBall)
	{
		Ball = SpawnPersonalBall(Parameters, true, false); // vtable +0x698
	}
	else
	{
		SpawnBall(false, FVector::ZeroVector); // vtable +0x690
		Ball = Disc; // +0x580
	}
	if (UNetEventsManager* NetEventsManager = World->GetSubsystem<UNetEventsManager>())
	{
		NetEventsManager->SendEvent(ObjectPrefabComponent->NetworkGUId + TEXT("_BallSpawner_AfterSpawnBall"), RequestId, Ball); // 0x1453e3d80
	}
}

// 0x1453b3b10: resolves a pending request with the spawned ball (registered with the module slot, owned by this spawner)
void UBallSpawnerComponent::HandleAfterSpawnBall(FGuid RequestId, ADiscEntity* Entity)
{
	TWeakObjectPtr<ADiscEntity>* Pending = SpawnRequests.Find(RequestId); // +0x5F8
	if (Pending == nullptr)
	{
		return;
	}
	if (ModuleSlot != nullptr && Entity != nullptr) // +0x448
	{
		ModuleSlot->DiscEntities.AddUnique(Entity); // slot +0x2A0
	}
	if (Entity != nullptr)
	{
		Entity->Spawner = this; // +0x328
	}
	*Pending = Entity; // the promise is set and removed by the requester
}

// 0x14539ab20: off clients, the ball leaves this spawner (DiscBeingDestroyed, spawned list, module slot, personal ball lists) and is destroyed
void UBallSpawnerComponent::HandleDestroyBallServer(FGuid RequestId, ADiscEntity* Entity)
{
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() == NM_Client)
	{
		return;
	}
	DiscBeingDestroyed.Broadcast(Entity); // +0x5C8
	if (!SpawnedBalls.Contains(Entity)) // +0x4F0
	{
		return;
	}
	SpawnedBalls.Remove(Entity);
	if (ObjectPrefabComponent != nullptr && ObjectPrefabComponent->Gamemode != nullptr && ObjectPrefabComponent->Gamemode->AttachedSlot != nullptr)
	{
		ObjectPrefabComponent->Gamemode->AttachedSlot->DiscEntities.Remove(Entity); // +0x438 -> +0x440 -> slot +0x2A0
	}
	if (Entity != nullptr)
	{
		Entity->Destroy(false, true); // 0x14355b6e0
	}
	TArray<int32> EmptiedPlayers;
	for (TPair<int32, TArray<TWeakObjectPtr<AActor>>>& Pair : PersonalBalls) // +0x500
	{
		const int32 Before = Pair.Value.Num();
		Pair.Value.RemoveAll([Entity](const TWeakObjectPtr<AActor>& Ball) { return Ball.Get() == Entity; });
		if (Pair.Value.Num() != Before)
		{
			EmptiedPlayers.Add(Pair.Key);
		}
	}
	for (const int32 Player : EmptiedPlayers)
	{
		PersonalBalls.Remove(Player); // 0x1453aba10
	}
}
