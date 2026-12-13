// @reconstructed (slots 195/198/199/200/202/203, BindLuauClasses and the net events completed)
// NOTE: Done: ctor (0x14538c5c0, default ctor), EndPlay (0x14539eef0), GetTeamSize, OnTeamSizesChanged (0x1453b1610), OnTicketManagerRemoved
// NOTE:   (0x1453b16f0), OnTicketManagerSpawned (0x1453b1760), PopulateVRPawnTeamChangerArray (0x1453b3810), RemoveSelfFromVRPawnTeamChangersArray
// NOTE:   (0x1453b4920), UpdateClientsideComponents (0x1453ca930), UpdateColor (0x1453cad10), the two net-event senders (0x1453a2a40/0x1453a2b10).
// NOTE: Cross-owner (Theo-approved): UModuleState::OnTeamSizesChangedNative (+0x718, broadcast by ATicketManager 0x144728CB0) and
// NOTE:   OnWhitelistChanged (+0x748, broadcast by ATicketManager::OnRep_Whitelist 0x14472C610); ATeamChangeActor::bBlockerActive (+0x2BE)
// NOTE:   and friend access to bInteriorCheckEnabled (+0x2BF). The +0x748 lambda (Execute 0x14539f390) ignores both params.
#include "UTeamChangeComponent.h"
#include "UPrefabComponent.h"
#include "A2LuauClasses.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "NetworkedObjectPrefab.h"
#include "UNetEventsManager.h"
#include "ATeamChangeActor.h"
#include "ATicketManager.h"
#include "AModuleSlot.h"
#include "UModuleState.h"
#include "AVRPawn.h"
#include "UAxTextRenderComponent.h"
#include "UNetEventsManager.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"

// ctor 0x14538c5c0 (ULuauBehavior ctor 0x1446c0250, then the defaults below)
UTeamChangeComponent::UTeamChangeComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // +0x42 &= ~2
	Arena = -1;
	TeamSize = -1;
	TeamMaxSize = -1;
	TicketNumber = -1;
	RequiredTicketNumber = -1;
	TeamIndex = -1;
	// ANSI temporary (0x140fbd9e0, 0x148555728) move-assigned; then TSet initializer_list operator= (inlined Reset, Append 0x1453906c0
	// with the one-element list; FName ANSI 0x148555738 via 0x14113a1b0). (mc #37)
	ComponentName = FString("teamChange");
	DefaultNetVarNames = { FName("bUseTeamSwitcherEntranceDelay") };
}

// slot 119, 0x14539eef0
void UTeamChangeComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	RemoveSelfFromVRPawnTeamChangersArray();
}

// slot 199, 0x145392b40
void UTeamChangeComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	UWorld* World = GetWorld();
	UNetEventsManager* NetEventsManager = World != nullptr ? World->GetSubsystem<UNetEventsManager>() : nullptr; // 0x146712e20
	if (NetEventsManager != nullptr && TeamChangeActor != nullptr && RootRef.Id.Store != nullptr)
	{
		const FString Prefix = GetPrefabNode(RootRef.Id)->GetData()->Idx; // 0x1447236c0, data +0x10
		NetEventsManager->AddListener<int32>(TeamChangeActor.Get(), &ATeamChangeActor::TeamSwitcherOverlappedOnServer, Prefix + FString("_TeamChangeActor_SwitcherOverlap_OnServer"));
		NetEventsManager->AddListener<int32>(TeamChangeActor.Get(), &ATeamChangeActor::TeamClearerOverlappedOnServer, Prefix + FString("_TeamChangeActor_ClearerOverlap_OnServer"));
	}
	UModuleState* State = ModuleSlot != nullptr ? ModuleSlot->ModuleState.Get() : nullptr; // +0x448 -> +0x300
	if (State == nullptr)
	{
		return;
	}
	// AddUFunction by name (0x1453dee30 / 0x146764f10) on the native delegates +0x6E8 / +0x700
	TicketManagerSpawnedHandle = State->OnTicketManagerSpawned.AddUFunction(this, FName("OnTicketManagerSpawned"));
	TicketManagerRemovedHandle = State->OnTicketManagerRemoved.AddUFunction(this, FName("OnTicketManagerRemoved"));
	if (ModuleSlot->TicketManager != nullptr) // slot +0x438
	{
		OnTicketManagerSpawned(ModuleSlot->TicketManager);
	}
	if (TeamChangeActor != nullptr)
	{
		State->OnGameStarted.AddUniqueDynamic(TeamChangeActor.Get(), &ATeamChangeActor::HandleGamemodeBegun);   // +0x680
		State->OnGameStopped.AddUniqueDynamic(TeamChangeActor.Get(), &ATeamChangeActor::HandleGamemodeStopped); // +0x690
	}
}

// native thunk 0x14534da40, impl 0x145397780
void UTeamChangeComponent::BindLuauClasses(ULuauVM* LuauVM)
{
	// impl 0x145397780: _G.teamChange, property "currentTeamSize" (member +0x4DC, getter 0x1453cc2d0 / setter 0x1453ccf20)
	if (lua_State* L = A2LuauClasses::StateOf(LuauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "teamChange");
	}
	A2LuauClasses::IntProperty("currentTeamSize", &UTeamChangeComponent::TeamSize);
}

// native thunk 0x145350d60, impl 0x1453a1300
int32 UTeamChangeComponent::GetTeamSize()
{
	return TeamSize;
}

// native thunk 0x145351090, impl 0x1453a2a40
void UTeamChangeComponent::HandleFiringClearerOverlapOnServer(int32 PlayerIndex)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	// <prefab Idx> (+0x260/+0x268 RootRef.Id -> GetData 0x1447236c0, data +0x10) + suffix; SendEvent<int32> 0x145383720
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + FString("_TeamChangeActor_ClearerOverlap_OnServer"), PlayerIndex);
}

// native thunk 0x145351120, impl 0x1453a2b10
void UTeamChangeComponent::HandleFiringSwitcherOverlapOnServer(int32 PlayerIndex)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	// <prefab Idx> (+0x260/+0x268 RootRef.Id -> GetData 0x1447236c0, data +0x10) + suffix; SendEvent<int32> 0x145383720
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + FString("_TeamChangeActor_SwitcherOverlap_OnServer"), PlayerIndex);
}

// native thunk 0x1453529d0, impl 0x1453b1610
void UTeamChangeComponent::OnTeamSizesChanged(int32 TeamName, int32 InTeamSize, int32 MaxSize)
{
	// shipping dereferences TeamChangeActor / TeamChangeComp without a null check
	if (TeamName != TeamChangeActor->TeamChangeComp->TeamIndex)
	{
		return;
	}

	if (TeamSize != -1)
	{
		UWorld* World = GetWorld();
		if (World == nullptr || World->GetNetMode() != NM_Client)
		{
			if (TeamSize < InTeamSize)
			{
				TeamSizeIncreased.Broadcast(InTeamSize, TeamIndex);
			}
			else if (TeamSize > InTeamSize)
			{
				TeamSizeDecreased.Broadcast(InTeamSize, TeamIndex);
			}
		}
	}

	if (TicketManager != nullptr && TeamChangeActor != nullptr)
	{
		// shipping converts through float (cvtsi2ss / cvttss2si)
		TeamSize = (int32)(float)InTeamSize;
		TeamMaxSize = (int32)(float)MaxSize;
		UpdateClientsideComponents();
	}
}

// native thunk 0x145352ae0, impl 0x1453b16f0
void UTeamChangeComponent::OnTicketManagerRemoved()
{
	if (TeamSizesChangedHandle.IsValid())
	{
		ModuleSlot->ModuleState->OnTeamSizesChangedNative.Remove(TeamSizesChangedHandle);
	}
	if (WhitelistChangedHandle.IsValid())
	{
		ModuleSlot->ModuleState->OnWhitelistChanged.Remove(WhitelistChangedHandle);
	}
	TicketManager = nullptr;
}

// native thunk 0x145352b00, impl 0x1453b1760
void UTeamChangeComponent::OnTicketManagerSpawned(ATicketManager* Manager)
{
	TicketManager = Manager;
	TeamSizesChangedHandle = ModuleSlot->ModuleState->OnTeamSizesChangedNative.AddUFunction(this, FName("OnTeamSizesChanged"));
	WhitelistChangedHandle = ModuleSlot->ModuleState->OnWhitelistChanged.AddLambda([this](bool, TArray<FString>)
	{
		UpdateClientsideComponents();
	});
	UpdateClientsideComponents();

	if (ModuleSlot->ModuleState != nullptr)
	{
		int32 Index = 0;
		for (const int32 Size : TicketManager->TeamSizes)
		{
			if (Index >= 0 && Index < TicketManager->MaxTeamSizes.Num())
			{
				OnTeamSizesChanged(Index, Size, TicketManager->MaxTeamSizes[Index]);
				++Index;
			}
		}
	}
}

// native thunk 0x145352bb0, impl 0x1453b3810
void UTeamChangeComponent::PopulateVRPawnTeamChangerArray()
{
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		if (PC == nullptr)
		{
			continue;
		}
		AVRPawn* Pawn = Cast<AVRPawn>(PC->GetPawn());
		if (Pawn == nullptr || TeamChangeActor == nullptr)
		{
			continue;
		}

		Pawn->TeamChangeComponents.AddUnique(TeamChangeActor);
		if (TeamSize == TeamMaxSize && (uint8)Pawn->GetPawnTeamIndex() == 0xFF)
		{
			Pawn->SetIgnoreComponentWhileMoving(TeamChangeActor->BlockerCollider, false);
			TeamChangeActor->bBlockerActive = false;
		}
		else if (TeamSize < TeamMaxSize)
		{
			Pawn->SetIgnoreComponentWhileMoving(TeamChangeActor->BlockerCollider, true);
			TeamChangeActor->bBlockerActive = true;
		}
	}
}

// native thunk 0x145352ed0, impl 0x1453b4920
void UTeamChangeComponent::RemoveSelfFromVRPawnTeamChangersArray()
{
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		if (PC == nullptr)
		{
			continue;
		}
		AVRPawn* Pawn = Cast<AVRPawn>(PC->GetPawn());
		if (Pawn != nullptr && TeamChangeActor != nullptr && Pawn->TeamChangeComponents.Num() != 0)
		{
			Pawn->TeamChangeComponents.Remove(TeamChangeActor);
		}
	}
}

// native thunk 0x1453562b0, body 0x1453ca930 (also called from the +0x748 lambda)
void UTeamChangeComponent::UpdateClientsideComponents()
{
	if (TicketManager == nullptr)
	{
		return;
	}
	if (TeamChangeActor == nullptr || TeamChangeActor->BlockerCollider == nullptr)
	{
		return;
	}
	AVRPawn* Pawn = AVRPawn::GetLocalPlayer(GetWorld());
	if (Pawn == nullptr || Pawn->bSkipNetVarsSubscriptions) // AVRPawn +0x1280
	{
		return;
	}

	bool bArmBlocker = false;
	if (TeamSize == TeamMaxSize)
	{
		if (!TeamChangeActor->bInteriorCheckEnabled)
		{
			Pawn->SetIgnoreComponentWhileMoving(TeamChangeActor->BlockerCollider, false);
		}
		bArmBlocker = true;
	}
	else if (TeamSize < TeamMaxSize && !Pawn->rootCollision->IsOverlappingComponent(TeamChangeActor->TeamSwitcherMesh))
	{
		Pawn->SetIgnoreComponentWhileMoving(TeamChangeActor->BlockerCollider, true);
		bArmBlocker = true;
	}
	if (bArmBlocker)
	{
		TeamChangeActor->SavedPawn = Pawn;
		TeamChangeActor->SetActorTickEnabled(true);
	}

	if (TeamChangeActor->TeamSizeText != nullptr && TicketManager != nullptr)
	{
		if (TicketManager->bUseWhitelist)
		{
			const FString Open = TEXT("Open");
			const FString Locked = TEXT("Locked");
			const bool bWhitelisted = TicketManager->CheckWhitelist(TeamIndex, Pawn->storedName);
			TeamChangeActor->TeamSizeText->SetText(FText::FromString(bWhitelisted ? Open : Locked));
		}
		else
		{
			TArray<FText> Parts;
			Parts.Add(FText::AsNumber(TeamSize));
			Parts.Add(FText::AsNumber(TeamMaxSize));
			TeamChangeActor->TeamSizeText->SetText(FText::Join(FText::FromString(TEXT(" / ")), Parts));
		}
	}
}

// native thunk 0x1453562d0, impl 0x1453cad10
void UTeamChangeComponent::UpdateColor(const TArray<FTeamColor>& TeamColors)
{
	if (ModuleSlot == nullptr || ModuleSlot->TicketManager == nullptr || TeamChangeActor == nullptr)
	{
		return;
	}

	// shipping: team 0 uses Primary, every other team its Secondary colour (FLinearColor(FColor) via the sRGB table 0x1494BBDE0)
	const FTeamColor& Entry = TeamColors[TeamIndex];
	if (UMaterialInstanceDynamic* MID = TeamChangeActor->TeamChangeDynamicMaterial)
	{
		const FLinearColor Color(TeamIndex != 0 ? Entry.Secondary : Entry.Primary);
		MID->SetVectorParameterValue(FName("Color"), Color);
	}
	else
	{
		TeamChangeActor->TeamChangeDynamicMaterial = UMaterialInstanceDynamic::Create(TeamChangeActor->ParentMaterial, TeamChangeActor);
		TeamChangeActor->TeamSwitcherMesh->SetMaterial(0, TeamChangeActor->TeamChangeDynamicMaterial);
		const FTeamColor& Entry2 = TeamColors[TeamIndex];
		const FLinearColor Color(TeamIndex != 0 ? Entry2.Secondary : Entry2.Primary);
		if (TeamChangeActor->TeamChangeDynamicMaterial != nullptr)
		{
			TeamChangeActor->TeamChangeDynamicMaterial->SetVectorParameterValue(FName("Color"), Color);
		}
	}
}

// slot 195, 0x1453adea0: gameData "teamIndex" (number) and "bUseTeamSwitcherEntranceDelay" (bool), both read unchecked in shipping
void UTeamChangeComponent::LuauSlot195_OnGameDataChanged()
{
	auto Leaf = [this](const TCHAR* Name) -> FNetworkedVariable*
	{
		TOptional<FNetVarRef> Ref = GameDataRef.Holder != nullptr ? GameDataRef.FindLeaf(FName(Name), false) : TOptional<FNetVarRef>();
		if (!Ref.IsSet())
		{
			return nullptr;
		}
		const FNetVarRef& R = Ref.GetValue();
		return (R.Id.Local.PoolSelect == 0 ? R.Id.StoreData->Records0 : R.Id.StoreData->Records1).GetData()[R.Id.Local.Index]->Node;
	};
	const FNetworkedVariable* TeamNode = Leaf(TEXT("teamIndex"));
	const FNetworkedVariable* DelayNode = Leaf(TEXT("bUseTeamSwitcherEntranceDelay"));
	const float NewTeam = TeamNode != nullptr && TeamNode->Type == GNetVarTypeId_Number ? static_cast<const FNetworkedNumber*>(TeamNode)->Value : (float)TeamIndex;
	const bool bDelay = DelayNode != nullptr && DelayNode->Type == GNetVarTypeId_Bool && static_cast<const FNetworkedBool*>(DelayNode)->Value;
	if (TeamChangeActor != nullptr && TeamChangeActor->bUseTeamChangerEntranceDelay != bDelay) // actor +0x2C0
	{
		TeamChangeActor->bUseTeamChangerEntranceDelay = bDelay;
		TeamChangeActor->Padlock->SetHiddenInGame(!bDelay);    // +0x328
		TeamChangeActor->LoadingBar->SetHiddenInGame(!bDelay); // +0x320
		TeamChangeActor->SetActorTickEnabled(true);            // vtable +0x480
	}
	if (NewTeam != (float)TeamIndex) // +0x524
	{
		TeamIndex = (int32)NewTeam;
		if (TicketManager != nullptr && TeamIndex >= 0 && TeamIndex < TicketManager->TeamSizes.Num() && TeamIndex < TicketManager->MaxTeamSizes.Num())
		{
			OnTeamSizesChanged(TeamIndex, TicketManager->TeamSizes[TeamIndex], TicketManager->MaxTeamSizes[TeamIndex]);
		}
	}
}

// slot 198, 0x1453b3fa0: the actor is the prefab's actor (or the outer when that is a team change actor, with this slot), then every
// player's pawn learns about it (the same body as PopulateVRPawnTeamChangerArray 0x1453b3810)
void UTeamChangeComponent::LuauSlot198_OnPrefabEvent()
{
	TeamChangeActor = ObjectPrefabComponent != nullptr ? Cast<ATeamChangeActor>(ObjectPrefabComponent->actor) : nullptr; // +0x438 -> +0x3E8
	if (ATeamChangeActor* Outer = Cast<ATeamChangeActor>(GetOuter()))
	{
		TeamChangeSlot = ModuleSlot; // +0x4D0 = +0x448
		TeamChangeActor = Outer;
	}
	PopulateVRPawnTeamChangerArray();
}

// slot 200, 0x145398540: the module state hooks and the actor's gamemode bindings go, then this object's net event listeners, Super, and
// the pawns forget the actor
void UTeamChangeComponent::LuauSlot200_UnbindNetVars()
{
	if (ModuleSlot != nullptr && ModuleSlot->ModuleState != nullptr) // +0x448 -> +0x300
	{
		UModuleState* State = ModuleSlot->ModuleState;
		State->OnTeamSizesChangedNative.Remove(TeamSizesChangedHandle);  // +0x718
		State->OnWhitelistChanged.Remove(WhitelistChangedHandle);       // +0x748
		State->OnTicketManagerSpawned.Remove(TicketManagerSpawnedHandle); // +0x6E8
		State->OnTicketManagerRemoved.Remove(TicketManagerRemovedHandle); // +0x700
		if (TeamChangeActor != nullptr)
		{
			State->OnGameStarted.RemoveDynamic(TeamChangeActor.Get(), &ATeamChangeActor::HandleGamemodeBegun);
			State->OnGameStopped.RemoveDynamic(TeamChangeActor.Get(), &ATeamChangeActor::HandleGamemodeStopped);
		}
	}
	if (UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>())
	{
		NetEventsManager->RemoveObjectListeners(this); // 0x1446dc440
		if (TeamChangeActor != nullptr)
		{
			NetEventsManager->RemoveObjectListeners(TeamChangeActor.Get()); // the slot 199 listeners are registered on the actor here
		}
	}
	Super::LuauSlot200_UnbindNetVars(); // 0x1446cd5e0
	RemoveSelfFromVRPawnTeamChangersArray();
}

namespace
{
	template<typename TNode, typename TValue>
	void AddTeamChangeValue(FNetworkedObject* Target, const TCHAR* Name, TValue Value, void (*Track)(FNetworkedVariable*))
	{
		TNode* Node = new TNode(FName(Name), Value);
		Track(Node);
		const int32 Index = Target->Children.Add(FNetVarNodePtr(Node));
		Target->ChildIndices.Add(Node->Name, Index);
	}

	const FNetworkedVariable* TeamChangeChild(const FNetworkedObject* Object, const TCHAR* Name)
	{
		const int32* Index = Object->ChildIndices.Find(FName(Name));
		return Index != nullptr && Object->Children.IsValidIndex(*Index) ? Object->Children[*Index].Get() : nullptr;
	}
}

// slot 202, 0x1453a5830 (no Super call): "teamIndex" and "bUseTeamSwitcherEntranceDelay" copied from the defaults (read unchecked there)
void UTeamChangeComponent::LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	const FNetworkedVariable* Team = TeamChangeChild(Defaults, TEXT("teamIndex"));
	const FNetworkedVariable* Delay = TeamChangeChild(Defaults, TEXT("bUseTeamSwitcherEntranceDelay"));
	if (!Properties->ChildIndices.Contains(FName("teamIndex")))
	{
		AddTeamChangeValue<FNetworkedNumber>(Properties, TEXT("teamIndex"), Team != nullptr && Team->Type == GNetVarTypeId_Number ? static_cast<const FNetworkedNumber*>(Team)->Value : 0.f, &NetVarTrackNumberAllocation);
	}
	if (!Properties->ChildIndices.Contains(FName("bUseTeamSwitcherEntranceDelay")))
	{
		AddTeamChangeValue<FNetworkedBool>(Properties, TEXT("bUseTeamSwitcherEntranceDelay"), Delay != nullptr && Delay->Type == GNetVarTypeId_Bool && static_cast<const FNetworkedBool*>(Delay)->Value, &NetVarTrackBoolAllocation);
	}
}

// slot 203, 0x1453a8220 (no Super call): "teamIndex" = 0, "bUseTeamSwitcherEntranceDelay" = false
void UTeamChangeComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	AddTeamChangeValue<FNetworkedNumber>(Defaults, TEXT("teamIndex"), 0.f, &NetVarTrackNumberAllocation);
	AddTeamChangeValue<FNetworkedBool>(Defaults, TEXT("bUseTeamSwitcherEntranceDelay"), false, &NetVarTrackBoolAllocation);
}
