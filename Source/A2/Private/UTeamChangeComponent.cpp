// @wip NOT COMPLETE: NetEvents send 0x145383720 (UNetEventsManager template cluster), Luau class binding 0x145397780 + slot overrides (Luau cluster)
// NOTE: Done: ctor (0x14538c5c0, default ctor), EndPlay (0x14539eef0), GetTeamSize, OnTeamSizesChanged (0x1453b1610), OnTicketManagerRemoved
// NOTE:   (0x1453b16f0), OnTicketManagerSpawned (0x1453b1760), PopulateVRPawnTeamChangerArray (0x1453b3810), RemoveSelfFromVRPawnTeamChangersArray
// NOTE:   (0x1453b4920), UpdateClientsideComponents (0x1453ca930), UpdateColor (0x1453cad10), the two net-event senders (0x1453a2a40/0x1453a2b10).
// NOTE: Cross-owner (Theo-approved): UModuleState::OnTeamSizesChangedNative (+0x718, broadcast by ATicketManager 0x144728CB0) and
// NOTE:   OnWhitelistChanged (+0x748, broadcast by ATicketManager::OnRep_Whitelist 0x14472C610); ATeamChangeActor::bBlockerActive (+0x2BE)
// NOTE:   and friend access to bInteriorCheckEnabled (+0x2BF). The +0x748 lambda (Execute 0x14539f390) ignores both params.
// NOTE: Left:
// NOTE:   - The net-event name (+0x260/+0x268 handle -> 0x1447236C0 -> FString at +0xB8) and UNetEventsManager send 0x145383720 (same TODO
// NOTE:     as UEventComponent).
// NOTE:   - ULuauBehavior game-virtual overrides (ULuauBehavior doesn't declare them yet): slot 195 0x1453adea0, 198 0x1453b3fa0,
// NOTE:     199 0x145392b40, 200 0x145398540, 202 0x1453a5830, 203 0x1453a8220 (not analysed; queued for IDA).
// NOTE:   - BindLuauClasses (impl 0x145397780): registers global "teamChange" with property "currentTeamSize" (getter 0x1453cc2d0,
// NOTE:     setter 0x1453ccf20): TODO(luau).
#include "UTeamChangeComponent.h"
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

// native thunk 0x14534da40, impl 0x145397780
void UTeamChangeComponent::BindLuauClasses(ULuauVM* LuauVM)
{
	// TODO(luau, ida 0x145397780): register the global Luau class "teamChange" with the property "currentTeamSize"
	// (getter sub_1453cc2d0 / setter sub_1453ccf20).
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
	// TODO(ida 0x145383720): NetEventsManager-><send int>(<EventName> + "_TeamChangeActor_ClearerOverlap_OnServer", PlayerIndex);
	// <EventName> = the FString at +0xB8 of the entry resolved by 0x1447236C0 from the +0x260/+0x268 handle (see UEventComponent).
	(void)NetEventsManager;
	(void)PlayerIndex;
}

// native thunk 0x145351120, impl 0x1453a2b10
void UTeamChangeComponent::HandleFiringSwitcherOverlapOnServer(int32 PlayerIndex)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	// TODO(ida 0x145383720): NetEventsManager-><send int>(<EventName> + "_TeamChangeActor_SwitcherOverlap_OnServer", PlayerIndex);
	(void)NetEventsManager;
	(void)PlayerIndex;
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
