// @reconstructed
// NOTE: Done: ctor (0x145497e40), GLRP (push-based, 0x1454aefa0), Activate/Deactivate/EndPlay/TickComponent, OnRep_SpawnedTool,
// NOTE:   ClientResetTool_Implementation (slot 322, 0x1454a41c0), ServerResetTool_Implementation/_Validate (slots 324/323),
// NOTE:   IsPointInside (slot 325), ResetTool (slot 326, 0x1454c0ea0), SpawnTool (0x1454ca690), tick helper (0x1454a3730).
// NOTE: Left: AA2ToolBase virtual slot 229 (0x1454a02e0, the tool's own reset: logs + hides) isn't declared on AA2ToolBase
// NOTE:   (bin2 header), so its call sites are TODOs. The tick helper's per-hand checks read AVRPlayerController +0xBC8 / +0xBD8
// NOTE:   bit 0 (non-reflected) and hand transforms from 0x1454ea890 / 0x1454ec050: TODO.
// NOTE: Uncertain: exact FActorSpawnParameters fields in SpawnTool (Owner = GetOwner(), one flag byte = 1 -> AlwaysSpawn assumed),
// NOTE:   and that the post-spawn timer (0x143fcc4a0, lambda 0x1454a2910) is SetTimerForNextTick.
#include "UA2ToolSpawnerComponent.h"
#include "AA2ToolBase.h"
#include "AVRPawn.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "Engine/World.h"
#include "TimerManager.h"

namespace
{
	const TCHAR* NetRoleString(const UActorComponent* Component)
	{
		const AActor* Owner = Component->GetOwner();
		return (Owner && Owner->GetLocalRole() == ROLE_Authority) ? TEXT("Server") : TEXT("Client");
	}
}

// shipping 0x145497e40
UA2ToolSpawnerComponent::UA2ToolSpawnerComponent()
{
	bUseAttachParentBound = true;
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);
	SetCollisionProfileName(TEXT("NoCollision"));
	ToolToSpawn = nullptr;
	bPendingReset = false;
}

// slot 62, shipping 0x1454aefa0
void UA2ToolSpawnerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2ToolSpawnerComponent, SpawnedTool, Params);
}

// slot 88, shipping 0x14549d1a0
void UA2ToolSpawnerComponent::Activate(bool bReset)
{
	Super::Activate(bReset);
	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		if (!IsValid(SpawnedTool))
		{
			SpawnTool();
		}
		else
		{
			ResetTool();
		}
	}
}

// slot 89, shipping 0x1454a6a90
void UA2ToolSpawnerComponent::Deactivate()
{
	Super::Deactivate();
	if (IsValid(SpawnedTool))
	{
		SpawnedTool->Destroy();
		SpawnedTool = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, SpawnedTool, this);
	}
}

// slot 119, shipping 0x1454aa1e0
void UA2ToolSpawnerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (IsValid(SpawnedTool))
	{
		SpawnedTool->Destroy();
		SpawnedTool = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, SpawnedTool, this);
	}
}

// slot 121, shipping 0x1454cde50
void UA2ToolSpawnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	CheckToolLeftSpawner();
}

// shipping 0x1454a3730
void UA2ToolSpawnerComponent::CheckToolLeftSpawner()
{
	AVRPawn* Pawn = Cast<AVRPawn>(GetOwner());
	if (Pawn == nullptr || !IsValid(SpawnedTool) || !Pawn->IsLocallyControlled())
	{
		return;
	}
	if (SpawnedTool->GrabbableComponent->bIsGrabbed || bPendingReset)
	{
		return;
	}
	if (IsPointInside(SpawnedTool->GetRootComponent()->GetComponentLocation()))
	{
		return;
	}
	// The tool has left the spawner volume while not held. Shipping then checks each free hand:
	//   if Cast<AVRPlayerController>(Pawn->Controller) && LeftGrabber->currentGrabbable == nullptr && (PC +0xBC8 & 1)
	//   && IsPointInside(<left hand transform from 0x1454ea890>.Location) -> ResetTool(); same for the right hand
	//   (RightGrabber, PC +0xBD8, 0x1454ec050).
	// TODO(ida 0x1454a3730): the controller bits and hand-transform getters are not declared yet.
}

// native thunk 0x145303620, slot 322 impl 0x1454a41c0
void UA2ToolSpawnerComponent::ClientResetTool_Implementation()
{
	bPendingReset = false;
	if (IsValid(SpawnedTool))
	{
		// TODO(ida 0x1454a02e0): SpawnedTool->(AA2ToolBase virtual slot 229)() - not declared on AA2ToolBase yet.
	}
}

// native thunk 0x145304110
void UA2ToolSpawnerComponent::OnRep_SpawnedTool()
{
	if (IsValid(SpawnedTool))
	{
		// TODO(ida 0x1454a02e0): SpawnedTool->(AA2ToolBase virtual slot 229)() - not declared on AA2ToolBase yet.
	}
}

// native thunk 0x145304580, slot 324 impl 0x1454c1d80
void UA2ToolSpawnerComponent::ServerResetTool_Implementation()
{
	ResetTool();
}

// slot 323
bool UA2ToolSpawnerComponent::ServerResetTool_Validate()
{
	return true;
}

// slot 325, shipping 0x1454b3d20
bool UA2ToolSpawnerComponent::IsPointInside(const FVector& Point) const
{
	const float Radius = GetScaledSphereRadius();
	return FVector::DistSquared(GetComponentLocation(), Point) < static_cast<double>(Radius * Radius);
}

// slot 326, shipping 0x1454c0ea0
void UA2ToolSpawnerComponent::ResetTool()
{
	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		if (IsValid(SpawnedTool))
		{
			// TODO(ida 0x1454a02e0): SpawnedTool->(AA2ToolBase virtual slot 229)().
		}
		ClientResetTool();
	}
	else
	{
		bPendingReset = true;
		ServerResetTool();
	}
}

// shipping 0x1454ca690
void UA2ToolSpawnerComponent::SpawnTool()
{
	UClass* ToolClass = ToolToSpawn.Get();
	if (ToolClass == nullptr || !ToolClass->IsChildOf(AA2ToolBase::StaticClass()))
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector Location = GetComponentLocation();
	const FRotator Rotation = GetComponentRotation();

	AA2ToolBase* NewTool = Cast<AA2ToolBase>(GetWorld()->SpawnActor(ToolClass, &Location, &Rotation, SpawnParams));
	if (NewTool != nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: Spawning actor"), NetRoleString(this));
		GetWorld()->GetTimerManager().SetTimerForNextTick([NewTool]()
		{
			if (IsValid(NewTool))
			{
				// TODO(ida 0x1454a2910): NewTool->(AA2ToolBase virtual slot 229)() (vtable +0x728).
			}
		});
	}

	if (IsValid(SpawnedTool))
	{
		SpawnedTool->Destroy();
		SpawnedTool = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, SpawnedTool, this);
		UE_LOG(LogTemp, Warning, TEXT("%s: Destroying old spawned actor"), NetRoleString(this));
	}

	SpawnedTool = NewTool;
	SpawnedTool->ForceNetUpdate();
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, SpawnedTool, this);
}
