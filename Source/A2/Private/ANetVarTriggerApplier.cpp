// @reconstructed
// NOTE: Overlap handlers 0x1453b07e0 / 0x1453b0910, BeginPlay 0x145394440 (the config layer store), EndPlay 0x14539e7b0,
// NOTE:   PostInitializeComponents 0x1453b3970 (overlap bindings) and the apply helper 0x145390780. The "ctor" 0x143faba60 is only the
// NOTE:   inlined ATriggerVolume ctor (Trigger profile, BrushColor 100/255/100), so the game class uses the implicit default ctor.
#include "ANetVarTriggerApplier.h"
#include "A2NetVarConfigLayer.h"
#include "AVRPawn.h"
#include "UNetVarsManager.h"
#include "Misc/Paths.h"

// slot 164, 0x1453b3970
void ANetVarTriggerApplier::PostInitializeComponents()
{
	OnActorBeginOverlap.AddDynamic(this, &ANetVarTriggerApplier::OnOverlapBegin); // +0x1E3
	OnActorEndOverlap.AddDynamic(this, &ANetVarTriggerApplier::OnOverlapEnd);     // +0x1E4
	Super::PostInitializeComponents(); // 0x14350ef00
}

// slot 114, 0x145394440
void ANetVarTriggerApplier::BeginPlay()
{
	Super::BeginPlay(); // 0x1434f65a0
	AppliedNetVarConfig = new FNetVarStore(); // Malloc 0x670 + 0x14464aa00
	AppliedNetVarConfig->Data.Name = GetName(); // store +0x5A8
	AppliedNetVarConfig->Data.Unknown5C0 = 1;   // store +0x5C8
	AppliedNetVarConfig->Unknown00 = priority;  // store +0x00 (+0x2F0): the layer priority
	AppliedNetVarConfig->Data.bUnknown5C2 = 1;  // store +0x5CA

	const FString ConfigFilePath = FPaths::Combine(FPaths::ProjectContentDir(), configPath); // +0x2F8
	bool bSuccess = false;
	FString InfoMessage;
	UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x144664960, +0x58
	{
		const FNetVarRef Root = System->MakeStoreRootRef(AppliedNetVarConfig); // 0x144667030
		System->LoadJsonFileIntoRef(ConfigFilePath, bSuccess, InfoMessage, Root); // 0x14466a540
		System->InstanceStores.Add(AppliedNetVarConfig); // +0x140
		if (bPendingApply) // +0x311: a pawn overlapped before the layer existed
		{
			ApplyConfig();
		}
	}
}

// slot 115, 0x14539e7b0
void ANetVarTriggerApplier::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem)
	{
		System->InstanceStores.Remove(AppliedNetVarConfig); // 0x143257970
	}
	delete AppliedNetVarConfig; // 0x1446ada30 + Free
	AppliedNetVarConfig = nullptr;
	Super::EndPlay(EndPlayReason); // 0x14355e890
}

// 0x145390780
void ANetVarTriggerApplier::ApplyConfig()
{
	if (AppliedNetVarConfig == nullptr)
	{
		bPendingApply = true; // +0x311
		return;
	}
	UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem;
	if (System->bIsReady) // +0x41
	{
		A2NetVarConfigLayer::Apply(System, AppliedNetVarConfig);
		bConfigApplied = true; // +0x310
	}
	else
	{
		// retried from the system's ready event (+0x60, 0x141fc0530 AddUObject)
		System->Unknown60.AddUObject(this, &ANetVarTriggerApplier::ApplyConfig);
	}
}

// native thunk 0x145331690, impl 0x1453b07e0
void ANetVarTriggerApplier::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor != nullptr && OtherActor->IsA<AVRPawn>())
	{
		const ENetRole OtherRole = OtherActor->GetLocalRole();
		if (OtherRole == ROLE_AutonomousProxy || OtherRole == ROLE_Authority)
		{
			ApplyConfig(); // 0x145390780
		}
	}
}

// native thunk 0x145331830, impl 0x1453b0910
void ANetVarTriggerApplier::OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor)
{
	const ENetRole OtherRole = OtherActor->GetLocalRole();
	if (OtherRole == ROLE_AutonomousProxy || OtherRole == ROLE_Authority)
	{
		if (OtherActor->IsA<AVRPawn>())
		{
			if (AppliedNetVarConfig != nullptr)
			{
				UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x144664960
				if (System != nullptr && System->bIsReady) // +0x41
				{
					A2NetVarConfigLayer::Remove(System, AppliedNetVarConfig); // 0x144674670 per root child
				}
				bConfigApplied = false;
			}
			else
			{
				bPendingApply = false;
			}
		}
	}
}
