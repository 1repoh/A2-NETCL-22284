// NOTE: (mc helper #41) the @reconstructed marker was removed earlier; what is left is described by the NOTEs below. Original source
// NOTE:   A2\Source\SandboxEngine\Private\TicketManager\TicketManager.cpp (logrec 0x148050100).
// NOTE: done: AddTo*/RemoveFrom* ticket holder functions, AlertAllTicketHolders, CheckTicketSuccess, CheckWhitelist, Emit/SetQuest*,
// NOTE:   GetMax/TeamPlayerCount, GiveAndCheckTicket, GiveTicket, HandleClearTeam, OnRep_TeamColors, OnRep_VerifiedTicketHolders,
// NOTE:   UpdateTicketSettings, UpdateTeamSizes (counting part).
// NOTE: (mc helper #41) real: ctor 0x144716a10, BeginPlay 0x14471a5c0, OnRep_ModuleSlot (inlined into its thunk 0x1446ad2d0) + its helper
// NOTE:   InitializeFromModuleSlot 0x144724ee0, OnConfigChanged 0x1447284f0, CompareAndAdjustTeamColors 0x14471b7c0, SetTeamColors 0x1447299a0,
// NOTE:   ShuffleTeams 0x14472a1f0 (except one slot), AlertAllTicketHolders -> GetTicketManagers 0x144723380. Partial: EndPlay 0x14471f060,
// NOTE:   OnModuleStateReady (lambda 0x1447192c0), BroadcastWhitelistChanged 0x14472C610.
// NOTE: (mc helper #45) real: EndPlay and OnModuleStateReady complete (AModuleSlot::CallWhenModuleStateReady 0x1446dd8f0, UModuleState
// NOTE:   +0x80/+0x250/+0x6A0/+0x6E8/+0x700 now declared), ShuffleTeams slot 25, GenerateTeamDisplayStrings 0x144720790 (except the NetVar
// NOTE:   write), ApplyTeamSizes 0x144728CB0, UpdateTeamColorPriority 0x14472BC10, CheckLocalPawnWhitelist 0x144726DB0, SetTicketVisuals,
// NOTE:   RunTicketManagerTests (static TicketManagerTestsDelegate = global 0x149C09EF8), native members placed with asserts.
// NOTE: (mc helper #49) real: CheckOverlappingPawnTickets 0x14471b000 (ITeamChangeActorInterface slot 2), CheckWhitelist's transform
// NOTE:   (0x140FCE8A0 = FString::ToLower() const&), the "" status literal (0x14733bb60).
// NOTE: (mc helper #56) real: the NetVar map writes in UpdateTeamSizes/GenerateTeamDisplayStrings (TNetVarMapView, NetVarMapView.h).
// NOTE: left: the TSet/TMap at +0x428
// NOTE:   (element type unknown, no user outside ctor/dtor). AVRPawn must override the new ITicketHolder slots (see UTicketHolder.h)
// NOTE:   and ATeamChangeActor the ITeamChangeActorInterface slots for them to do anything.
// NOTE: finding: ITicketHolder is a native 37-slot interface; slots used here are declared in UTicketHolder.h (names from behavior,
// NOTE:   slot map derived from AVRPawn's ITicketHolder vtable 0x14854d568).
// NOTE: finding: team switch for an already-verified holder happens inside GiveAndCheckTicket when the target team has room.
// NOTE: (mc helper #35) real: the per-world registry TicketManagersByWorld (global 0x14957EDD0), GetTicketManagers 0x144723380 and the
// NOTE:   inlined key GetWorldRegistryKey. Left for the owner: the writers. Add = `if (!Map.Contains(Key)) Map.Add(Key, {}); Map[Key].Add(this);`
// NOTE:   in OnRep_ModuleSlot's ModuleState-ready lambda 0x1447192c0 (+0x144719382). Remove = `if (Map.Contains(Key)) Map[Key].Remove(this);`
// NOTE:   in EndPlay 0x14471f060 (+0x14471f352; slot 115, not declared yet). BeginPlay is slot 114 0x14471a5c0 (Super; bHasBegunPlay = true;
// NOTE:   ModuleSlot ? OnRep_ModuleSlot() : UE_LOG(LogTemp, Warning, "TicketManager had no ModuleSlot. Registering callback for when
// NOTE:   ModuleSlot is valid...") TicketManager.cpp:99), ctor 0x144716a10. None of these is declared or reconstructed yet.
#include "ATicketManager.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"
#include "AModuleSlot.h"
#include "UModuleState.h"
#include "NetVarMapView.h" // (mc helper #56)
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "ATicketDispenser.h"
#include "UTicketHolder.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"

// shipping global 0x14957EDD0 (TMap<int32, TArray<ATicketManager*>>; destroyed by the atexit stub 0x1472b1200)
TMap<int32, TArray<ATicketManager*>> ATicketManager::TicketManagersByWorld;

// Inlined in every config read of OnConfigChanged 0x1447284f0: the leaf's node through its record, without an IsSet check and without the
// pending-replacement lookup (pool 0 -> StoreData +0x1B0, else +0x198; record +0x08 = node; value at node +0x38). Same expression as
// UBasicButtonComponent's BasicButtonLeafNode (file-local there too).
static FORCEINLINE FNetworkedVariable* TicketManagerLeafNode(const TOptional<FNetVarRef>& Ref)
{
	const FNetVarId& Id = Ref.GetValue().Id;
	return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
}

// inlined at 0x1447192c0, 0x14471f060 and 0x144723380 (World +0x13A WorldType, OwningGameInstance +0x1D8 -> WorldContext +0x30)
int32 ATicketManager::GetWorldRegistryKey(const UWorld* World)
{
	if (World != nullptr && World->WorldType != EWorldType::Editor)
	{
		if (World->WorldType == EWorldType::EditorPreview)
		{
			return -11;
		}
		const FWorldContext* Context = World->GetGameInstance()->GetWorldContext();
		switch (Context->WorldType)
		{
		case EWorldType::Game:
			return -2;
		case EWorldType::Editor:
			return -1;
		case EWorldType::PIE:
			return Context->PIEInstance;
		default:
			break;
		}
	}
	return -10;
}

// 0x144723380
TArray<ATicketManager*> ATicketManager::GetTicketManagers(const UWorld* World)
{
	const int32 Key = GetWorldRegistryKey(World);
	if (TicketManagersByWorld.Contains(Key))
	{
		return TicketManagersByWorld[Key];
	}
	return TArray<ATicketManager*>();
}

// 0x144716a10. Parent call AActor::AActor() 0x1434ee930 with no initializer argument, so the default ctor (rule 4).
// Header initializers cover the zeroed members; the I-sides (+0x298 ILuauPlugin, +0x2A0 IImGuiDebuggable) are their own inline ctors.
ATicketManager::ATicketManager()
{
	bReplicates = true;     // +0x63 |= 8
	bFirstUpdate = true;    // +0x310 = 1 (the UPROPERTY line keeps its generated initializer)
	CurrentTicket = 1.0f;   // +0x36C = 1.0f (qword write 0x3F800000 also zeroes RequiredTicket)
	DefaultScene = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot")); // 0x1434b5f90 USceneComponent::StaticClass
	RootComponent = DefaultScene;
	DefaultScene->SetMobility(EComponentMobility::Static); // USceneComponent slot 181 (+0x5A8), rdx = 0
	NetCullDistanceSquared = 60000000.0f; // +0x170 = 0x4C64E1C0
	NetUpdateFrequency = 1.0f;            // +0x178
	NetPriority = 5.0f;                   // +0x180
}

// slot 114, 0x14471a5c0
void ATicketManager::BeginPlay()
{
	Super::BeginPlay();
	bHasBegunPlay = true;
	if (ModuleSlot == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("TicketManager had no ModuleSlot. Registering callback for when ModuleSlot is valid...")); // TicketManager.cpp:99
	}
	else
	{
		InitializeFromModuleSlot(); // 0x144724ee0 called directly (no ModuleState check, unlike the OnRep_ModuleSlot thunk)
	}
}

// slot 115, 0x14471f060
void ATicketManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (ModuleSlot != nullptr)
	{
		ModuleSlot->TicketManager = nullptr; // AModuleSlot +0x438
		if (ModuleSlot->ModuleState != nullptr
			&& ModuleSlot->ModuleState->OnMulticastConfigChanged.IsAlreadyBound(this, &ATicketManager::OnConfigChanged))
		{
			ModuleSlot->ModuleState->OnMulticastConfigChanged.RemoveDynamic(this, &ATicketManager::OnConfigChanged); // State +0x80
		}
	}
	if (ModuleSlot != nullptr && ModuleSlot->ModuleState != nullptr && TeamSizesChangedHandle.IsValid())
	{
		ModuleSlot->ModuleState->OnTeamSizesUpdated.Remove(TeamSizesChangedHandle); // State +0x6A0, 0x140FED760
	}
	if (ModuleSlot != nullptr && ModuleSlot->ModuleState != nullptr && TeamColorsChangedHandle.IsValid())
	{
		ModuleSlot->ModuleState->OnTeamColorsChanged.Remove(TeamColorsChangedHandle); // 0x140FED760
	}

	// 0x14471f352: unregister from the per-world registry
	const int32 Key = GetWorldRegistryKey(GetWorld());
	if (TicketManagersByWorld.Contains(Key))
	{
		TicketManagersByWorld[Key].Remove(this);
	}

	TicketHolders.Empty();
	VerifiedTicketHolders.Empty();
	TeamDisplays.Empty();  // +0x3B0 (0x140FB5740)
	TeamChangers.Empty();  // +0x3D0 (0x140FB58D0)
	TeamSizes.Empty();
	MaxTeamSizes.Empty();
	TeamColors.Empty();
	WhitelistStrings.Empty();

	if (ModuleSlot != nullptr && ModuleSlot->ModuleState != nullptr)
	{
		if (ModuleSlot->ModuleState->OnMulticastConfigChanged.IsAlreadyBound(this, &ATicketManager::OnConfigChanged))
		{
			ModuleSlot->ModuleState->OnMulticastConfigChanged.RemoveDynamic(this, &ATicketManager::OnConfigChanged);
		}
		ModuleSlot->ModuleState->OnTicketManagerRemoved.Broadcast(); // State +0x700
	}
}

// 0x144724ee0 (3 callers: BeginPlay, the OnRep_ModuleSlot thunk, OnRep_TeamColors 0x144728b00). Name INFERRED.
void ATicketManager::InitializeFromModuleSlot()
{
	UWorld* World = GetWorld();
	if ((World == nullptr || World->GetNetMode() != NM_Client) && TeamColors.Num() <= 0)
	{
		SetTeamColors(FTeamColor(), FTeamColor(), 0);
	}
	if (ModuleSlot != nullptr)
	{
		SlotID = ModuleSlot->SlotID; // non-const range assign 0x140FC1250
		bHasInitialized = true;
		// 0x1446dd8f0; lambda functor vtable 0x14733D608, invoker 0x14471AF80 -> 0x1447192c0
		ModuleSlot->CallWhenModuleStateReady([this](UModuleState* State) { OnModuleStateReady(State); });
	}
}

// Body of the ModuleState-ready lambda 0x1447192c0 (captures this; State = the lambda argument). Name INFERRED.
void ATicketManager::OnModuleStateReady(UModuleState* State)
{
	// 0x144719382: register in the per-world registry
	const int32 Key = GetWorldRegistryKey(GetWorld());
	if (!TicketManagersByWorld.Contains(Key))
	{
		TicketManagersByWorld.Add(Key, TArray<ATicketManager*>());
	}
	TicketManagersByWorld[Key].Add(this);

	State->OnMulticastConfigChanged.AddUniqueDynamic(this, &ATicketManager::OnConfigChanged); // State +0x80

	UWorld* World = GetWorld();
	if ((World == nullptr || World->GetNetMode() != NM_Client) && State != nullptr)
	{
		OnConfigChanged();
	}
	World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Client)
	{
		BroadcastWhitelistChanged();
	}

	if (ModuleSlot->TicketManager == nullptr)
	{
		ModuleSlot->TicketManager = this;
		State->OnTicketManagerSpawned.Broadcast(this); // State +0x6E8
	}

	// instance vtable 0x148050AE8, Execute 0x14471f770 -> 0x144719140 (the max sizes are passed as a copy)
	TeamSizesChangedHandle = State->OnTeamSizesUpdated.AddLambda([this](const TArray<int32>& Sizes, const TArray<int32>& MaxSizes)
	{
		ApplyTeamSizes(Sizes, TArray<int32>(MaxSizes)); // 0x144728CB0
	});
	if (State->TeamSizesWatcher != nullptr) // State +0x250
	{
		State->RefreshTeamSizes(); // 0x1446F6C80
	}
	GetWorld(); // 0x1447192c0: shipping calls GetWorld here and discards the result

	// instance vtable 0x148050B50, Execute 0x14471f780 -> 0x144719910
	TeamColorsChangedHandle = State->OnTeamColorsChanged.AddLambda([this](const TArray<FTeamColor>& Colors)
	{
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		if (PC != nullptr && PC->GetPawn() != nullptr) // PC +0x2D8
		{
			TScriptInterface<ITicketHolder> Holder(PC->GetPawn()); // interface query 0x1413797C0
			if (Holder.GetInterface() != nullptr && VerifiedTicketHolders.Contains(Holder))
			{
				const int8 Team = Holder->GetTicketTeamIndex();
				if (Team != -1)
				{
					Holder->SetTicketTeamColor(Colors[Team], Team); // slot 15
				}
			}
		}
		if (ModuleSlot != nullptr)
		{
			ModuleSlot->OnTeamColorsChangedModuleSlotEvent(Colors); // UHT event caller 0x14469E000
		}
	});
	OnRep_TeamColors(); // 0x144728b00
}

// 0x14472C610 (callers: OnRep_Whitelist impl 0x144728ca0 tail call, lambda 0x1447192c0). Name INFERRED.
void ATicketManager::BroadcastWhitelistChanged()
{
	if (ModuleSlot != nullptr && ModuleSlot->ModuleState != nullptr)
	{
		ModuleSlot->ModuleState->OnWhitelistChanged.Broadcast(bUseWhitelist, WhitelistStrings); // State +0x748
		CheckLocalPawnWhitelist(); // 0x144726DB0
	}
}

// 0x144726DB0 (caller: BroadcastWhitelistChanged). Name INFERRED. Pushes the local pawn out when it holds a ticket for this slot but
// is not on the team whitelist.
void ATicketManager::CheckLocalPawnWhitelist()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC == nullptr || PC->GetPawn() == nullptr) // PC +0x2D8
	{
		return;
	}
	TScriptInterface<ITicketHolder> Holder(PC->GetPawn()); // interface query 0x1413797C0
	if (Holder.GetInterface() == nullptr || (uint8)Holder->GetTicketTeamIndex() == 0xFF)
	{
		return;
	}
	// slot 20 first; case-insensitive compare 0x140FF44F0 (both empty also counts as equal)
	if (Holder->GetTicketSlotID().Equals(SlotID, ESearchCase::IgnoreCase)
		&& !CheckWhitelist(Holder->GetTicketTeamIndex(), Holder->GetTicketHolderName()))
	{
		Holder->SetTicketCollisionType(FName("OverlapAllDynamic")); // slot 32
		Holder->DisableTicketHolderGrabbing(5.0f);                  // slot 33
		Holder->SetTicketHolderVelocity(Holder->GetTicketHolderGravityDirection() * -2000.0, false); // slots 34, 35
	}
}

// slot 62, 0x144723090 (registration order as shipping). Slot 84 0x1446abf40 is the UHT-generated ValidateGeneratedRepEnums.
void ATicketManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ATicketManager, TicketHolders);
	DOREPLIFETIME(ATicketManager, VerifiedTicketHolders);
	DOREPLIFETIME(ATicketManager, CurrentTicket);
	DOREPLIFETIME(ATicketManager, RequiredTicket);
	DOREPLIFETIME(ATicketManager, TeamDisplayStrings);
	DOREPLIFETIME(ATicketManager, bUseWhitelist);
	DOREPLIFETIME(ATicketManager, WhitelistStrings);
	DOREPLIFETIME(ATicketManager, TeamColors);
	DOREPLIFETIME(ATicketManager, ModuleSlot);
}

// native thunk 0x1446ac310
void ATicketManager::AddToTicketHolders(TScriptInterface<ITicketHolder> Pawn)
{
	// impl 0x14471a1a0
	TicketHolders.AddUnique(Pawn);
}

// native thunk 0x1446ac3c0
void ATicketManager::AddToVerifiedTicketHolders(TScriptInterface<ITicketHolder> Pawn)
{
	// impl 0x14471a260
	VerifiedTicketHolders.Add(Pawn);
	UpdateTeamSizes();
}

// native thunk 0x1446ac470
void ATicketManager::AlertAllTicketHolders()
{
	// impl 0x14471a390
	if (!bUsingArenaSignUp)
	{
		return;
	}
	for (const TScriptInterface<ITicketHolder>& Holder : TicketHolders)
	{
		if (Holder->GetArenaSignUpAlertReceived())
		{
			continue;
		}
		if ((float)Holder->GetCurrentTicket() <= RequiredTicket)
		{
			for (ATicketManager* Other : GetTicketManagers(GetWorld())) // 0x144723380 (copy, freed after the loop)
			{
				if (Other != nullptr && Other->ModuleSlot != ModuleSlot)
				{
					Other->HandleClearTeam(Holder, false, false, false, true);
				}
			}
			Holder->SetArenaSignUpAlertReceived(true);
		}
	}
}

// native thunk 0x1446ac490
void ATicketManager::CheckOverlappingPawnTickets(TScriptInterface<ITicketHolder> PawnToIgnore)
{
	// impl 0x14471b000 (PawnToIgnore is not used by the impl). Interface slot 2 is called twice (null test, then the use); the
	// ITicketHolder query (UTicketHolder::StaticClass 0x1446a8bc0 + 0x1413797C0) on each overlapping actor is discarded in shipping.
	for (const TScriptInterface<ITeamChangeActorInterface>& Changer : TeamChangers) // +0x3D0
	{
		if (Changer->GetTeamChangeOverlapComponent() != nullptr) // slot 2
		{
			TArray<AActor*> OverlappingActors;
			Changer->GetTeamChangeOverlapComponent()->GetOverlappingActors(OverlappingActors); // 0x143795850, no class filter
			for (AActor* Actor : OverlappingActors)
			{
				TScriptInterface<ITicketHolder> Holder(Actor); // null actor skipped by the ctor's object check
			}
		}
	}
}

// native thunk 0x1446ac540
void ATicketManager::CheckTicketSuccess(TScriptInterface<ITicketHolder> Pawn, int32 TeamIndex, AModuleSlot* Slot, bool bSilent)
{
	// impl 0x14471b470
	if (VerifiedTicketHolders.Contains(Pawn))
	{
		return;
	}
	Pawn->SetTicketTeamIndex((uint8)TeamIndex);
	Pawn->Client_TicketCheckSuccess((int32)CurrentTicket, TeamColors[TeamIndex], (int8)TeamIndex, Slot, bSilent);
	Pawn->Client_StartVerifiedTimer();
	Pawn->Client_SetQueueTimer(false);
	AddToVerifiedTicketHolders(Pawn);
}

// native thunk 0x1446ac6e0
bool ATicketManager::CheckWhitelist(int32 TeamIndex, const FString& PlayerName)
{
	// impl 0x14471b5c0
	bool bFound = false;
	if (!bUseWhitelist)
	{
		return true;
	}
	if (TeamIndex >= 0 && TeamIndex < WhitelistStrings.Num())
	{
		TArray<FString> Names;
		WhitelistStrings[TeamIndex].ParseIntoArray(Names, TEXT(","), true);
		for (FString Name : Names) // each entry is copied (inline FString copy) before the compare
		{
			// 0x140FCE8A0 = FString::ToLower() const& (copy 0x140fbd730 + ToLowerInline 0x140fce920: 'A'..'Z' += 32), on both sides
			if (Name.ToLower().Equals(PlayerName.ToLower(), ESearchCase::CaseSensitive))
			{
				bFound = true;
			}
		}
	}
	return bFound;
}

// native thunk 0x1446ac7d0
void ATicketManager::CompareAndAdjustTeamColors(const FTeamColor& CompareColor, FTeamColor& AdjustColor)
{
	// impl 0x14471b7c0. Hues via FColor::ReinterpretAsLinear (x 1/255) + FLinearColor::LinearRGBToHSV 0x141091000 (.R = hue in degrees).
	if (FMath::Abs(CompareColor.Primary.ReinterpretAsLinear().LinearRGBToHSV().R - AdjustColor.Primary.ReinterpretAsLinear().LinearRGBToHSV().R) <= 45.0f)
	{
		if (FMath::Abs(CompareColor.Primary.ReinterpretAsLinear().LinearRGBToHSV().R - AdjustColor.Secondary.ReinterpretAsLinear().LinearRGBToHSV().R) <= 45.0f)
		{
			// double-precision Rec.709 weights on the raw bytes, narrowed to float
			const float Luminance = static_cast<float>(CompareColor.Primary.R * 0.2126 + CompareColor.Primary.G * 0.7152 + CompareColor.Primary.B * 0.0722);
			AdjustColor.Primary = Luminance <= 127.0f ? FColor(0xFFC8C8C8) : FColor(0xFF1E1E1E);
		}
		else
		{
			const FColor Secondary = AdjustColor.Secondary;
			AdjustColor.Secondary = AdjustColor.Primary;
			AdjustColor.Primary = Secondary;
		}
	}
}

// native thunk 0x1446ac990
void ATicketManager::EmitStatEventForAllPlayers(const FString& String, int32 I)
{
	// impl 0x14471d020
	for (const TScriptInterface<ITicketHolder>& Holder : VerifiedTicketHolders)
	{
		Holder->Client_EmitStatEvent(String, I);
	}
}

// native thunk 0x1446aca70
void ATicketManager::EmitStatEventForAllPlayersOnTeam(int32 TeamIndex, const FString& String, int32 I)
{
	// impl 0x14471d0c0
	for (const TScriptInterface<ITicketHolder>& Holder : VerifiedTicketHolders)
	{
		if (Holder->GetTicketTeamIndex() == TeamIndex)
		{
			Holder->Client_EmitStatEvent(String, I);
		}
	}
}

// native thunk 0x1446acbd0
void ATicketManager::GenerateTeamDisplayStrings()
{
	// impl 0x144720790. FText::GetEmpty 0x1410525C0, FromString 0x1410501E0, Format 0x14104F020, AsNumber 0x141045810, ToString 0x1410521A0.
	TeamDisplayStrings.Empty();
	TArray<TScriptInterface<ITicketHolder>> TeamHolders;
	for (int32 TeamIndex = 0; TeamIndex < TeamSizes.Num(); ++TeamIndex)
	{
		TeamHolders.Empty();
		FText TeamText = FText::GetEmpty();
		for (const TScriptInterface<ITicketHolder>& Holder : VerifiedTicketHolders)
		{
			if (Holder.GetInterface() != nullptr && Holder->GetTicketTeamIndex() == TeamIndex)
			{
				TeamHolders.Add(Holder);
			}
		}
		if (TeamHolders.Num() == 0)
		{
			TeamText = FText::FromString(FString("empty"));
			TeamDisplayStrings.Add(TeamText);
			continue;
		}

		FText PlayersText = FText::GetEmpty();
		TeamText = PlayersText;
		for (const TScriptInterface<ITicketHolder>& Holder : TeamHolders)
		{
			if (Holder.GetInterface() == nullptr)
			{
				continue;
			}
			FText Line = FText::GetEmpty();
			FText Status = FText::GetEmpty(); // computed but unused in shipping
			if ((float)Holder->GetCurrentTicket() <= RequiredTicket && (uint8)Holder->GetTicketTeamIndex() == 0xFF)
			{
				Status = FText::FromString(FString("(Ready)"));
				if (Holder->GetTicketWasWaiting()) // slot 21
				{
					Holder->SetTicketWasWaiting(false); // slot 16
				}
			}
			else if ((uint8)Holder->GetTicketTeamIndex() == 0xFF)
			{
				Status = FText::FromString(FString("(Waiting)"));
				Holder->SetTicketWasWaiting(true);
			}
			else
			{
				Status = FText::FromString(FString("")); // ANSI "" 0x14733bb60 (lea at 0x144720bb2) via FString(const ANSICHAR*)
				Holder->SetTicketWasWaiting(false);
			}
			Line = FText::Format(FText::FromString(FString(TEXT("{0}{1}\n"))), PlayersText, FText::FromString(Holder->GetTicketHolderName()));
			PlayersText = Line;
		}
		TeamText = FText::Format(FText::FromString(FString(TEXT("{0}[{1}: ({2} / {3})]"))), PlayersText, FText::FromString(FString("Total")),
			FText::AsNumber(TeamHolders.Num()),
			(TeamIndex < 0 || TeamIndex >= MaxTeamSizes.Num()) ? FText::FromString(FString("?")) : FText::AsNumber(MaxTeamSizes[TeamIndex]));
		TeamDisplayStrings.Add(TeamText);
	}

	TMap<FName, FString> DisplayValues;
	for (int32 Index = 0; Index < TeamDisplayStrings.Num(); ++Index)
	{
		DisplayValues.Add(FName(FString::FromInt(Index)), TeamDisplayStrings[Index].ToString()); // FName(len, chars) 0x141139F60
	}
	// (mc helper #56) ModuleState (no null check) +0x28 root ref FindChild 0x1446401D0, moved into a string map view (0x1446C2950; the
	// optional is not tested, as shipping), then the inlined set: record node, Values = DisplayValues (0x140FD65E0), MakeNode 0x1446D8F40,
	// store replace 0x14467D010 (bRemoveMissing true, empty exclude set).
	TNetVarMapView<FString> View;
	{ TOptional<FNetVarRef> Child = ModuleSlot->ModuleState->RootRef.FindChild(FName("TeamDisplayStrings")); View.Ref = Child.IsSet() ? FNetVarRef(Child.GetValue()) : FNetVarRef(); }
	View.SetValues(DisplayValues);
}

// native thunk 0x1446acbf0
uint8 ATicketManager::GetMaxPlayerCount(int32 TeamIndex)
{
	return (uint8)MaxTeamSizes[TeamIndex];
}

// native thunk 0x1446acd60
uint8 ATicketManager::GetTeamPlayerCount(int32 TeamIndex)
{
	return (uint8)TeamSizes[TeamIndex];
}

// native thunk 0x1446ace00
bool ATicketManager::GiveAndCheckTicket(TScriptInterface<ITicketHolder> Pawn, int32 TeamIndex, bool bIsSilent, bool bCheckOverlapping)
{
	// impl 0x144723aa0
	bool bResult = false;
	if (bOverrideTicketManagerLimits)
	{
		if (AModuleSlot* OwnerSlot = Cast<AModuleSlot>(GetOwner()))
		{
			CheckTicketSuccess(Pawn, TeamIndex, OwnerSlot, bIsSilent);
			if (bCheckOverlapping)
			{
				CheckOverlappingPawnTickets(Pawn);
			}
			return true;
		}
	}

	if (!CheckWhitelist(TeamIndex, Pawn->GetTicketHolderName()))
	{
		return false;
	}
	const int32 Ticket = (int32)CurrentTicket;
	if (TeamIndex < 0 || TeamIndex >= TeamSizes.Num() || TeamIndex >= MaxTeamSizes.Num())
	{
		return false;
	}

	if (VerifiedTicketHolders.Contains(Pawn) || TeamSizes[TeamIndex] >= MaxTeamSizes[TeamIndex] || (float)Ticket > RequiredTicket)
	{
		// Already verified: switch team if the target team has room.
		if (VerifiedTicketHolders.Contains(Pawn) && TeamSizes[TeamIndex] < MaxTeamSizes[TeamIndex] && Pawn->GetTicketTeamIndex() != TeamIndex)
		{
			if (AModuleSlot* OwnerSlot = Cast<AModuleSlot>(GetOwner()))
			{
				VerifiedTicketHolders.Remove(Pawn);
				Pawn->SetTicketTeamIndex((uint8)TeamIndex);
				Pawn->SetTicketModuleSlot(OwnerSlot);
				Pawn->Client_TicketCheckSuccess((int32)CurrentTicket, TeamColors[TeamIndex], (int8)TeamIndex, OwnerSlot, bIsSilent);
				AddToVerifiedTicketHolders(Pawn);
				bResult = true;
			}
		}
	}
	else
	{
		bTicketGiven = true;
		if (AModuleSlot* OwnerSlot = Cast<AModuleSlot>(GetOwner()))
		{
			AddToTicketHolders(Pawn);
			Pawn->SetTicketModuleSlot(OwnerSlot);
			Pawn->SetCurrentTicket((int32)CurrentTicket);
			Pawn->SetTicketTeamIndex((uint8)TeamIndex);
			Pawn->Client_TicketCheckSuccess((int32)CurrentTicket, TeamColors[TeamIndex], (int8)TeamIndex, OwnerSlot, bIsSilent);
			AddToVerifiedTicketHolders(Pawn);
			CurrentTicket = CurrentTicket + 1.0f;
			bResult = true;
		}
	}

	if (bCheckOverlapping)
	{
		CheckOverlappingPawnTickets(Pawn);
	}
	return bResult;
}

// (mc #55) 0x14471B130, not a UFUNCTION. Holder interface slots: 12 GetCurrentTicket (called twice), 10 GetTicketTeamIndex,
// 14 SetTicketTeamIndex, 27 SetTicketModuleSlot, 5 Client_TicketCheckSuccess. Contains 0x144708100, Remove 0x143D0A380, the
// AddToVerifiedTicketHolders / UpdateTeamSizes / CheckOverlappingPawnTickets impls are called directly. Name INFERRED.
bool ATicketManager::CheckTicket(TScriptInterface<ITicketHolder> Pawn, int32 TeamIndex, bool bCheckOverlapping, bool bSilent)
{
	bool bResult = false;
	if (TeamIndex < 0 || TeamIndex >= TeamSizes.Num() || TeamIndex >= MaxTeamSizes.Num())
	{
		return false;
	}

	if (VerifiedTicketHolders.Contains(Pawn) || TeamSizes[TeamIndex] >= MaxTeamSizes[TeamIndex]
		|| (float)Pawn->GetCurrentTicket() > RequiredTicket || Pawn->GetCurrentTicket() == -1)
	{
		// Already verified: switch team if the target team has room.
		if (VerifiedTicketHolders.Contains(Pawn) && TeamSizes[TeamIndex] < MaxTeamSizes[TeamIndex] && Pawn->GetTicketTeamIndex() != TeamIndex)
		{
			if (AModuleSlot* OwnerSlot = Cast<AModuleSlot>(GetOwner()))
			{
				VerifiedTicketHolders.Remove(Pawn);
				Pawn->SetTicketTeamIndex((uint8)TeamIndex);
				Pawn->SetTicketModuleSlot(OwnerSlot);
				Pawn->Client_TicketCheckSuccess((int32)CurrentTicket, TeamColors[TeamIndex], (int8)TeamIndex, OwnerSlot, bSilent);
				AddToVerifiedTicketHolders(Pawn); // impl 0x14471A260
				UpdateTeamSizes();                // impl 0x14472BF60
				bResult = true;
			}
		}
	}
	else
	{
		bTicketGiven = true; // +0x400, stored before the owner cast
		if (AModuleSlot* OwnerSlot = Cast<AModuleSlot>(GetOwner()))
		{
			Pawn->SetTicketTeamIndex((uint8)TeamIndex);
			Pawn->SetTicketModuleSlot(OwnerSlot);
			Pawn->Client_TicketCheckSuccess((int32)CurrentTicket, TeamColors[TeamIndex], (int8)TeamIndex, OwnerSlot, bSilent);
			AddToVerifiedTicketHolders(Pawn); // impl 0x14471A260
			bResult = true;
		}
	}

	if (bCheckOverlapping)
	{
		CheckOverlappingPawnTickets(Pawn); // impl 0x14471B000 (copy of Pawn passed, unused by the impl)
	}
	return bResult;
}

// native thunk 0x1446acfc0
bool ATicketManager::GiveTicket(TScriptInterface<ITicketHolder> Pawn, bool bSilent)
{
	// impl 0x144723ef0
	if (!bUsingArenaSignUp)
	{
		return false;
	}
	if (TicketHolders.Contains(Pawn))
	{
		return false;
	}
	bTicketGiven = true;
	if (Cast<AModuleSlot>(GetOwner()) == nullptr)
	{
		return false;
	}
	Pawn->SetCurrentTicket((int32)CurrentTicket);
	Pawn->Client_TicketGiveSuccess((int32)CurrentTicket, bSilent);
	AddToTicketHolders(Pawn);
	CurrentTicket = CurrentTicket + 1.0f;
	if ((float)Pawn->GetCurrentTicket() == RequiredTicket)
	{
		AlertAllTicketHolders();
	}
	UpdateTeamSizes();
	return true;
}

// native thunk 0x1446ad0d0
bool ATicketManager::HandleClearTeam(TScriptInterface<ITicketHolder> Pawn, bool bResetCurrentTicket, bool bSilent, bool bPawnBeingDestroyed, bool bResetPawnCollision)
{
	// impl 0x1447240b0
	if (bResetCurrentTicket)
	{
		Pawn->SetCurrentTicket(-1);
	}

	bool bRemoved = false;
	if (Pawn.GetInterface() != nullptr)
	{
		if (TicketHolders.Remove(Pawn) <= 0)
		{
			if (VerifiedTicketHolders.Remove(Pawn) != 0)
			{
				bRemoved = true;
				RequiredTicket = RequiredTicket + 1.0f;
			}
		}
		else
		{
			bRemoved = true;
			RequiredTicket = RequiredTicket + 1.0f;
			VerifiedTicketHolders.Remove(Pawn);
		}
		CheckOverlappingPawnTickets(Pawn);
		if (bRemoved)
		{
			UpdateTeamSizes();
		}
	}

	Pawn->SetTicketTeamIndex(0xFF);
	if (!bPawnBeingDestroyed)
	{
		Pawn->Client_TeamClearSuccess(bResetCurrentTicket, bRemoved && !bSilent, bResetPawnCollision);
	}
	return bRemoved;
}

// native thunk 0x1446ad2b0
void ATicketManager::OnConfigChanged()
{
	// impl 0x1447284f0. Each config leaf is looked up twice (IsSet, then the read); each optional dies at the end of its statement.
	UWorld* World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Client)
	{
		return;
	}
	FString Team0Whitelist;
	FString Team1Whitelist;
	bool bNewUseWhitelist = false;
	if (ModuleSlot->ModuleState->ConfigRef.FindLeaf(FName("bUseWhitelist")).IsSet()) // 0x14463FE20 on State +0xE8
	{
		bNewUseWhitelist = static_cast<const FNetworkedBool*>(TicketManagerLeafNode(ModuleSlot->ModuleState->ConfigRef.FindLeaf(FName("bUseWhitelist"))))->Value;
	}
	if (ModuleSlot->ModuleState->ConfigRef.FindLeaf(FName("Team0Whitelist")).IsSet())
	{
		Team0Whitelist = static_cast<const FNetworkedString*>(TicketManagerLeafNode(ModuleSlot->ModuleState->ConfigRef.FindLeaf(FName("Team0Whitelist"))))->Value;
	}
	if (ModuleSlot->ModuleState->ConfigRef.FindLeaf(FName("Team1Whitelist")).IsSet())
	{
		Team1Whitelist = static_cast<const FNetworkedString*>(TicketManagerLeafNode(ModuleSlot->ModuleState->ConfigRef.FindLeaf(FName("Team1Whitelist"))))->Value;
	}
	Team0Whitelist.RemoveSpacesInline(); // 0x140FCAB90
	Team1Whitelist.RemoveSpacesInline();
	if (bNewUseWhitelist != bUseWhitelist)
	{
		bUseWhitelist = bNewUseWhitelist;
	}
	if (WhitelistStrings.Num() <= 0)
	{
		WhitelistStrings.Add(Team0Whitelist);
	}
	else if (!WhitelistStrings[0].Equals(Team0Whitelist, ESearchCase::CaseSensitive))
	{
		WhitelistStrings[0] = Team0Whitelist; // non-const range assign 0x140FC1250
	}
	if (WhitelistStrings.Num() <= 1)
	{
		WhitelistStrings.Add(Team1Whitelist);
	}
	else if (!WhitelistStrings[1].Equals(Team1Whitelist, ESearchCase::CaseSensitive))
	{
		WhitelistStrings[1] = Team1Whitelist;
	}
}

// native thunk 0x1446ad2d0 (this body is inlined into the thunk; it calls 0x144724ee0)
void ATicketManager::OnRep_ModuleSlot()
{
	if (ModuleSlot != nullptr && ModuleSlot->ModuleState != nullptr && !bHasInitialized && bHasBegunPlay)
	{
		InitializeFromModuleSlot();
	}
}

// native thunk 0x1446ad2f0
void ATicketManager::OnRep_TeamColors()
{
	// impl 0x144728b00
	if (ModuleSlot != nullptr && !bHasInitialized && bHasBegunPlay)
	{
		InitializeFromModuleSlot(); // 0x144724ee0 called directly (no ModuleState check)
	}
	if (ModuleSlot != nullptr && ModuleSlot->ModuleState != nullptr)
	{
		ModuleSlot->ModuleState->OnTeamColorsChanged.Broadcast(TeamColors);
	}
}

// native thunk 0x1446ad310
void ATicketManager::OnRep_VerifiedTicketHolders()
{
	// impl 0x144728be0
	ModuleSlot->ModuleState->OnVerifiedTicketHoldersChanged.Broadcast(VerifiedTicketHolders);
}

// native thunk 0x1446ad330
void ATicketManager::OnRep_Whitelist()
{
	// impl 0x144728ca0: tail call
	BroadcastWhitelistChanged(); // 0x14472C610
}

// native thunk 0x1446ad4c0
bool ATicketManager::RemoveFromTicketHolders(TScriptInterface<ITicketHolder> Pawn)
{
	// impl 0x144729510
	if (Pawn.GetObject() == nullptr || Pawn.GetInterface() == nullptr)
	{
		return false;
	}
	bool bRemoved;
	if (TicketHolders.Remove(Pawn) <= 0)
	{
		if (VerifiedTicketHolders.Remove(Pawn) != 0)
		{
			bRemoved = true;
			RequiredTicket = RequiredTicket + 1.0f;
		}
		else
		{
			bRemoved = false;
		}
	}
	else
	{
		bRemoved = true;
		RequiredTicket = RequiredTicket + 1.0f;
		if (VerifiedTicketHolders.Remove(Pawn) != 0)
		{
			RequiredTicket = RequiredTicket; // shipping writes the value back unchanged
		}
	}
	CheckOverlappingPawnTickets(Pawn);
	if (bRemoved)
	{
		UpdateTeamSizes();
	}
	return bRemoved;
}

// native thunk 0x1446ad580
bool ATicketManager::RemovePawnFromVerifiedTicketHolders(TScriptInterface<ITicketHolder> Pawn)
{
	// impl 0x144729680
	if (VerifiedTicketHolders.Remove(Pawn) == 0)
	{
		return false;
	}
	RequiredTicket = RequiredTicket + 1.0f;
	return true;
}

// native thunk 0x1446ad640
bool ATicketManager::RunTicketManagerTests()
{
	// impl 0x144729810: IsBound (instance vtable +0x30 IsSafeToExecute), then Execute (+0x58)
	if (!TicketManagerTestsDelegate.IsBound())
	{
		return false;
	}
	return TicketManagerTestsDelegate.Execute(this);
}

// shipping global 0x149C09EF8 (atexit 0x1472B17D0). Bound by the A2 module (UTicketManagerSpawnerComponent ctor 0x14538C7C0, captureless
// lambda: instance vtable 0x148556C78, Execute 0x14539f410 -> 0x1453BBE90(Manager)).
TDelegate<bool(ATicketManager*)> ATicketManager::TicketManagerTestsDelegate;

// native thunk 0x1446ad670
void ATicketManager::SetQuestCompletedForAllPlayers(const FString& String)
{
	// impl 0x144729860
	for (const TScriptInterface<ITicketHolder>& Holder : VerifiedTicketHolders)
	{
		Holder->Client_SetQuestCompleted(String);
	}
}

// native thunk 0x1446ad710
void ATicketManager::SetQuestCompletedForAllPlayersOnTeam(int32 TeamIndex, const FString& String)
{
	// impl 0x1447298f0
	for (const TScriptInterface<ITicketHolder>& Holder : VerifiedTicketHolders)
	{
		if (Holder->GetTicketTeamIndex() == TeamIndex)
		{
			Holder->Client_SetQuestCompleted(String);
		}
	}
}

// native thunk 0x1446ad7f0
void ATicketManager::SetTeamColors(const FTeamColor& HomeTeam, const FTeamColor& AwayTeam, uint8 TeamColorToPrioritize)
{
	// impl 0x1447299a0. The adjusted copy's colors go through ReinterpretAsLinear + ToFColor(false) (QuantizeRound: (uint8)(0.5f + Clamp01 * 255.f)).
	TeamColors.Empty();
	if (TeamColorToPrioritize == 1)
	{
		FTeamColor AdjustedHome = HomeTeam;
		AdjustedHome.Primary = HomeTeam.Primary.ReinterpretAsLinear().ToFColor(false);
		AdjustedHome.Secondary = HomeTeam.Secondary.ReinterpretAsLinear().ToFColor(false);
		CompareAndAdjustTeamColors(AwayTeam, AdjustedHome);
		TeamColors.Add(AdjustedHome);
		TeamColors.Add(AwayTeam);
	}
	else
	{
		TeamColors.Add(HomeTeam);
		FTeamColor AdjustedAway = AwayTeam;
		AdjustedAway.Primary = AwayTeam.Primary.ReinterpretAsLinear().ToFColor(false);
		AdjustedAway.Secondary = AwayTeam.Secondary.ReinterpretAsLinear().ToFColor(false);
		CompareAndAdjustTeamColors(HomeTeam, AdjustedAway);
		TeamColors.Add(AdjustedAway);
	}
	OnRep_TeamColors(); // 0x144728b00
}

// native thunk 0x1446ada00
void ATicketManager::SetTicketVisuals(bool bNewBool)
{
	// impl 0x144729e60
	for (ATicketDispenser* Dispenser : TicketDispensers) // +0x3C0
	{
		if (Dispenser != nullptr)
		{
			Dispenser->TicketVisual->SetHiddenInGame(!bNewBool, true); // +0x2D0, 0x1437ee370 with propagation 2 (Propagate; the enum overload is private)
		}
	}
}

// native thunk 0x1446ada90
void ATicketManager::ShuffleTeams()
{
	// impl 0x14472a1f0. RandRange = Min + RandHelper (FRand = (rand() & 0x7FFF) / 32767.f); Swap skips equal indices.
	if (VerifiedTicketHolders.Num() > 0)
	{
		const int32 LastIndex = VerifiedTicketHolders.Num() - 1;
		for (int32 Index = 0; Index <= LastIndex; ++Index)
		{
			const int32 SwapIndex = FMath::RandRange(Index, LastIndex);
			if (Index != SwapIndex)
			{
				VerifiedTicketHolders.Swap(Index, SwapIndex);
			}
		}
	}
	for (int32 Index = 0; Index < VerifiedTicketHolders.Num(); ++Index)
	{
		const TScriptInterface<ITicketHolder>& Holder = VerifiedTicketHolders[Index];
		if ((float)Index >= (float)VerifiedTicketHolders.Num() * 0.5f)
		{
			Holder->Client_TicketCheckSuccess(Holder->GetCurrentTicket(), TeamColors[1], 1, Holder->GetTicketModuleSlot(), false); // slot 25
			Holder->SetTicketTeamIndex(1);
		}
		else
		{
			Holder->Client_TicketCheckSuccess(Holder->GetCurrentTicket(), TeamColors[0], 0, Holder->GetTicketModuleSlot(), false);
			Holder->SetTicketTeamIndex(0);
		}
	}
	UpdateTeamSizes(); // 0x14472bf60
}

// native thunk 0x1446adb80
void ATicketManager::UpdateTeamSizes()
{
	// impl 0x14472bf60
	UWorld* World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Client)
	{
		return;
	}

	TArray<int32> Counts;
	for (int32 Index = 0; Index < MaxTeamSizes.Num(); ++Index)
	{
		Counts.Add(0);
	}
	for (const TScriptInterface<ITicketHolder>& Holder : VerifiedTicketHolders)
	{
		if (Holder.GetInterface() != nullptr && (uint8)Holder->GetTicketTeamIndex() != 0xFF)
		{
			const int32 Team = Holder->GetTicketTeamIndex();
			if (Team >= 0 && Team < Counts.Num())
			{
				++Counts[Team];
			}
		}
	}

	TMap<FName, float> TeamSizeValues;
	for (int32 Index = 0; Index < Counts.Num(); ++Index)
	{
		TeamSizeValues.Add(FName(FString::FromInt(Index)), (float)Counts[Index]); // FName(len, chars) 0x141139F60
	}
	// (mc helper #56) ModuleState +0x28 root ref FindChild("TeamSizes") 0x1446401D0, moved into a number map view (no IsSet test, as
	// shipping), then the inlined set: record node, Values = TeamSizeValues (0x142FB3590), MakeNode 0x1446D8C20, store replace 0x14467D010.
	TNetVarMapView<float> View; // lives to the end of the function (freed after GenerateTeamDisplayStrings, as shipping)
	{ TOptional<FNetVarRef> Child = ModuleSlot->ModuleState->RootRef.FindChild(FName("TeamSizes")); View.Ref = Child.IsSet() ? FNetVarRef(Child.GetValue()) : FNetVarRef(); }
	View.SetValues(TeamSizeValues);

	ApplyTeamSizes(Counts, TArray<int32>(MaxTeamSizes)); // 0x144728CB0
	GenerateTeamDisplayStrings();
	bBallSimulationNeedsRebuild = true;
}

// 0x144728CB0 (callers: UpdateTeamSizes, the State +0x6A0 handler 0x144719140). Name INFERRED.
void ATicketManager::ApplyTeamSizes(const TArray<int32>& NewTeamSizes, TArray<int32> NewMaxTeamSizes)
{
	TArray<int32> OldTeamSizes = TeamSizes;
	TeamSizes = NewTeamSizes;
	MaxTeamSizes = NewMaxTeamSizes;
	if (ModuleSlot->ModuleState != nullptr)
	{
		int32 Index = 0;
		for (int32 Size : TeamSizes)
		{
			if (Index >= 0 && Index < NewMaxTeamSizes.Num())
			{
				ModuleSlot->ModuleState->OnTeamSizesChangedNative.Broadcast(Index, Size, NewMaxTeamSizes[Index]); // State +0x718
				ModuleSlot->OnTeamSizesChangedBlueprint.Broadcast(Index, Size, NewMaxTeamSizes[Index]);
			}
			++Index;
		}
		UWorld* World = GetWorld();
		if ((World == nullptr || World->GetNetMode() != NM_Client) && OldTeamSizes.Num() > 1)
		{
			UpdateTeamColorPriority(OldTeamSizes); // 0x14472BC10
		}
	}
}

// 0x14472BC10 (caller: ApplyTeamSizes). Name INFERRED. When a team goes from empty to occupied (or the other team empties), the
// first verified holder of that team with a preferred team row decides its team's colors.
void ATicketManager::UpdateTeamColorPriority(const TArray<int32>& OldTeamSizes)
{
	if (OldTeamSizes.Num() <= 1 || TeamSizes.Num() <= 1 || TeamColors.Num() <= 1)
	{
		return;
	}
	const int32 Old0 = OldTeamSizes[0];
	const int32 Old1 = OldTeamSizes[1];
	const int32 New0 = TeamSizes[0];
	const int32 New1 = TeamSizes[1];
	bool bHome = false;
	bool bAway = false;
	if (New0 != Old0)
	{
		if (New0 > 0)
		{
			bHome = (New1 == 0);
		}
		if (New0 == 1)
		{
			if (Old0 == 0)
			{
				bHome = true;
			}
		}
		else if (New0 == 0 && New1 != 0)
		{
			bAway = (Old1 != 0);
		}
	}
	uint8 Prioritize = bAway;
	if (New1 != Old1)
	{
		if (New1 > 0 && New0 == 0)
		{
			bAway = true;
		}
		Prioritize = bAway;
		if (New1 == 1 && Old1 == 0)
		{
			bAway = true;
		}
		else if (New1 == 0 && New0 != 0 && Old0 != 0)
		{
			bHome = true;
			Prioritize = 0;
		}
	}
	if (!bHome && !bAway)
	{
		return;
	}

	FTeamColor Home = TeamColors[0];
	FTeamColor Away = TeamColors[1];
	for (const TScriptInterface<ITicketHolder>& Holder : VerifiedTicketHolders)
	{
		if (Holder.GetObject() == nullptr || Holder.GetInterface() == nullptr || (uint8)Holder->GetTicketTeamIndex() == 0xFF)
		{
			continue;
		}
		if (bHome && Holder->GetTicketTeamIndex() == 0)
		{
			const FTeamColor Preferred = Holder->GetTicketPreferredTeam(); // slot 11
			if (!Preferred.TeamRowId.IsNone())
			{
				Home = Preferred;
				bHome = false;
			}
			continue;
		}
		if (bAway && Holder->GetTicketTeamIndex() == 1)
		{
			const FTeamColor Preferred = Holder->GetTicketPreferredTeam();
			if (!Preferred.TeamRowId.IsNone())
			{
				Away = Preferred;
				bAway = false;
			}
		}
	}
	SetTeamColors(Home, Away, Prioritize);
}

// native thunk 0x1446adba0
void ATicketManager::UpdateTicketSettings(const TArray<int32>& NewMaxTeamSizes)
{
	// impl 0x14472c450
	int32 OldTotal = 0;
	for (int32 Size : MaxTeamSizes)
	{
		OldTotal += Size;
	}
	if (!bFirstUpdate)
	{
		RequiredTicket = RequiredTicket - (float)OldTotal;
	}
	MaxTeamSizes = NewMaxTeamSizes;
	int32 NewTotal = 0;
	for (int32 Size : MaxTeamSizes)
	{
		NewTotal += Size;
	}
	const bool bNotFirstUpdate = !bFirstUpdate;
	RequiredTicket = (float)NewTotal + RequiredTicket;
	if (bNotFirstUpdate)
	{
		CurrentTicket = (float)(NewTotal - OldTotal) + CurrentTicket;
	}
	UpdateTeamSizes();
	GenerateTeamDisplayStrings();
	if (bFirstUpdate)
	{
		bFirstUpdate = false;
	}
}


// (mc helper #45) non-reflected members at their shipping offsets (ctor 0x144716a10, dtor 0x1446AA490)
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ATicketManager, TeamSizesChangedHandle) == 0x2C0 && STRUCT_OFFSET(ATicketManager, TeamColorsChangedHandle) == 0x2C8
	&& STRUCT_OFFSET(ATicketManager, LuauClassName) == 0x2F8 && STRUCT_OFFSET(ATicketManager, TeamDisplays) == 0x3B0
	&& STRUCT_OFFSET(ATicketManager, TicketDispensers) == 0x3C0 && STRUCT_OFFSET(ATicketManager, TeamChangers) == 0x3D0
	&& STRUCT_OFFSET(ATicketManager, bTicketGiven) == 0x400 && STRUCT_OFFSET(ATicketManager, Pad_0428) == 0x428
	&& STRUCT_OFFSET(ATicketManager, Unknown478) == 0x478 && STRUCT_OFFSET(ATicketManager, LuauComp) == 0x480
	&& sizeof(ATicketManager) == 0x490, "ATicketManager native layout (0x144716a10 / 0x1446AA490)");
#endif
