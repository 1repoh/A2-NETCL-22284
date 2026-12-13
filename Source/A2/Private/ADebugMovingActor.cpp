// @reconstructed
// NOTE: BeginPlay (slot 114, 0x145362d90), EndPlay (slot 115, 0x14536ed00), Tick (slot 158, 0x14537ac50) and the speed listener 0x1453d4d30.
#include "ADebugMovingActor.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "NetworkedVariable.h"
#include "U_Interface_NetVarSystem.h"
#include "Engine/World.h"

// slot 114, 0x145362d90: Super; the start location is stored and the number config.debugMovingActorSpeed (object / leaf created when
// missing, 0x144640660) is subscribed (0x145358f60; listener = this).
void ADebugMovingActor::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation(); // +0x2C0
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x1446c4960, +0x58
	static const FName NAME_Config(TEXT("config"));
	static const FName NAME_DebugMovingActorSpeed(TEXT("debugMovingActorSpeed"));
	const FNetVarRef Config = FNetVarRef::FindOrAddObject(NetVarSystem->GetRootRef(), NAME_Config);
	const FNetVarRef Speed = FNetVarRef::FindOrAddLeaf<FNetworkedNumber>(Config, NAME_DebugMovingActorSpeed);
	TWeakObjectPtr<ADebugMovingActor> WeakThis(this);
	NetVarSystem->SubscriptionManager->SubscribeValue<FNetworkedNumber, float>(Speed, this, GNetVarTypeId_Number,
		[WeakThis](const float& NewSpeed)
		{
			if (ADebugMovingActor* Self = WeakThis.Get())
			{
				Self->OnSpeedChanged(NewSpeed);
			}
		});
}

// 0x1453d4d30
void ADebugMovingActor::OnSpeedChanged(const float& NewSpeed)
{
	if (speed < 1.0f) // +0x2B8
	{
		speed = -NewSpeed;
	}
	speed = NewSpeed;
}

// slot 115, 0x14536ed00: Super; unless quitting, every NetVars subscription of this actor is dropped (0x14467be90).
void ADebugMovingActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (EndPlayReason != EEndPlayReason::Quit && GetWorld() != nullptr)
	{
		if (UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem)
		{
			NetVarSystem->SubscriptionRegistry->UnregisterAll(this);
		}
	}
}

// slot 158, 0x14537ac50: on the authority the actor ping-pongs along X (speed flips once maxDistance from the start is reached) and
// spins 50 deg/s around Z (AddActorWorldRotation 0x1434f40c0).
void ADebugMovingActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (GetLocalRole() != ROLE_Authority) // +0x158
	{
		return;
	}
	FVector Location = GetActorLocation();
	const float Distance = (float)FVector::Dist(Location, StartLocation);
	if (Distance >= maxDistance) // +0x2BC
	{
		speed = -speed;
	}
	Location.X += (double)(DeltaSeconds * speed);
	SetActorLocation(Location, false, nullptr, ETeleportType::None);
	AddActorWorldRotation(FRotator(0.0, (double)(DeltaSeconds * 50.0f), 0.0), false, nullptr, ETeleportType::None);
}

// ctor 0x14535dc80 (shipping; AActor() first)
ADebugMovingActor::ADebugMovingActor()
{
	PrimaryActorTick.bCanEverTick = true; // byte +0x3A |= 2
	bReplicates = true;                   // byte +0x63 |= 8
	speed = 20.f;                         // +0x2B8
	maxDistance = 500.f;                  // +0x2BC
	SetReplicatingMovement(true);         // 0x14351e480: +0x60 bit 0x10
}
