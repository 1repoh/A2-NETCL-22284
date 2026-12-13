// @reconstructed
// NOTE: Done: all 11 UFUNCTIONs, ctor 0x145453e60, BeginPlay 0x14545b280, Tick 0x145486350, GetLifetimeReplicatedProps 0x1454670f0
// NOTE:   (push-based ActivePlayers), game virtuals 227-232 (see header), IA2OwningConnectionInterface +0x10 0x145472e00.
// NOTE: Six UFUNCTIONs are virtual in shipping (exec thunks call them through vtable +0x718..+0x738), so they are declared virtual.
// NOTE: Slot 227 0x145470390 is COMDAT-folded with AA2ProgressionButtonActor::OnLocalQuestUpdated; the 0x1446F8F00 prefab call is the
// NOTE:   same UPrefabLODSystem::SetPrefabHidden call as there.
// NOTE: 0x14548f760 / 0x145477600 are non-reflected UA2TimedQuestUserWidget members in shipping (only this class calls them); they are
// NOTE:   file-static helpers here (UpdateWidgetPlayerEntry / RemoveInvalidWidgetEntries) and only use the widget's public UPROPERTYs.
// NOTE: 0x145484a40 = "net mode is Standalone or ListenServer": the server calls OnRep_ActivePlayers itself with the old array.
// NOTE: Slot 84 0x1453034a0 is the UHT push-model rep-index FName init (generated, not reconstructed).
#include "AA2TimedQuestActor.h"
#include "USandboxEngine.h"
#include "UPrefabLODSystem.h"
#include "AAxPlayerState.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UA2GlyphMeshComponent.h"
#include "UA2QuestProgressComponent.h"
#include "UA2TimedQuestUserWidget.h"
#include "UPrefabComponent.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Components/WidgetComponent.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "Misc/ScopeLock.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"

namespace
{
	// 0x145484a40
	bool IsStandaloneOrListenServer(const AActor* Actor)
	{
		if (Actor == nullptr)
		{
			return false;
		}
		const ENetMode NetMode = Actor->GetNetMode();
		return NetMode == NM_Standalone || NetMode == NM_ListenServer;
	}

	// 0x14548f760 (UA2TimedQuestUserWidget member in shipping): create or update the text row of one player.
	void UpdateWidgetPlayerEntry(UA2TimedQuestUserWidget* Widget, const FA2TimedQuestActivePlayer& Player)
	{
		if (!IsValid(Player.VRPawn))
		{
			return;
		}

		TObjectPtr<UTextBlock>* TextBlock = Widget->PlayerData.Find(Player.VRPawn);
		if (TextBlock == nullptr || *TextBlock == nullptr)
		{
			// FStaticConstructObjectParameters flags = 0x40 (RF_Transient)
			UTextBlock* NewTextBlock = NewObject<UTextBlock>(Widget, UTextBlock::StaticClass(), NAME_None, RF_Transient);
			if (NewTextBlock == nullptr)
			{
				if (TextBlock == nullptr)
				{
					return;
				}
			}
			else
			{
				Widget->PlayerData.Add(Player.VRPawn, NewTextBlock);
				Widget->PlayerScrollBox->AddChild(NewTextBlock);
				TextBlock = Widget->PlayerData.Find(Player.VRPawn);
				if (TextBlock == nullptr)
				{
					return;
				}
			}
		}

		if (UTextBlock* Text = *TextBlock)
		{
			Text->SetText(FText::FromString(FString::Printf(TEXT("%s %f"), *Player.Name, Player.Time)));
		}
	}

	// 0x145477600 (UA2TimedQuestUserWidget member in shipping): drop rows whose pawn is gone.
	void RemoveInvalidWidgetEntries(UA2TimedQuestUserWidget* Widget)
	{
		for (auto It = Widget->PlayerData.CreateIterator(); It; ++It)
		{
			if (!IsValid(It->Key))
			{
				if (IsValid(It->Value))
				{
					Widget->PlayerScrollBox->RemoveChild(It->Value);
				}
				It.RemoveCurrent();
			}
		}
	}
}

// 0x145453e60
AA2TimedQuestActor::AA2TimedQuestActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Widget = nullptr;
	UniqueClient.Name = TEXT("Unknown Name");
	UniqueClient.Time = 0.f;
	UniqueClient.VRPawn = nullptr;

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = RootSceneComponent;
	RootSceneComponent->SetMobility(EComponentMobility::Movable);

	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));
	WidgetComponent->SetupAttachment(RootComponent);
	WidgetComponent->LDMaxDrawDistance = 2000.f;
	WidgetComponent->SetTickMode(ETickMode::Automatic); // 0x1432c54a0

	QuestProgressComponent = CreateDefaultSubobject<UA2QuestProgressComponent>(TEXT("QuestProgress"));

	GlyphMeshComponent = CreateDefaultSubobject<UA2GlyphMeshComponent>(TEXT("GlyphMesh"));
	GlyphMeshComponent->SetMobility(EComponentMobility::Movable);
	GlyphMeshComponent->SetupAttachment(RootComponent);
	GlyphMeshComponent->QuestProgressComponent = QuestProgressComponent;

	bReplicates = true;
}

// 0x1454670f0
void AA2TimedQuestActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(AA2TimedQuestActor, ActivePlayers, Params);
}

// slot 114, 0x14545b280
void AA2TimedQuestActor::BeginPlay()
{
	Super::BeginPlay();

	Widget = Cast<UA2TimedQuestUserWidget>(WidgetComponent->GetWidget());
	QuestProgressComponent->OnLocalQuestUpdated.AddDynamic(this, &AA2TimedQuestActor::OnLocalQuestUpdated);
}

// slot 158, 0x145486350
void AA2TimedQuestActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bUniqueClientTimerRunning)
	{
		TickUniqueClientTimer(DeltaSeconds);
	}
	if (bServerTimerRunning)
	{
		TickServerTimers(DeltaSeconds);
	}
	if (!bUniqueClientTimerRunning && !bServerTimerRunning)
	{
		SetActorTickEnabled(false);
	}
}

// 0x14548a8a0
void AA2TimedQuestActor::TickServerTimers(float DeltaSeconds)
{
	FScopeLock Lock(&ActivePlayersLock);

	TArray<FA2TimedQuestActivePlayer> OldActivePlayers;
	if (IsStandaloneOrListenServer(this))
	{
		OldActivePlayers = ActivePlayers;
	}

	bool bRemovedAny = false;
	for (int32 Index = ActivePlayers.Num() - 1; Index >= 0; --Index)
	{
		if (!IsValid(ActivePlayers[Index].VRPawn))
		{
			ActivePlayers.RemoveAt(Index);
			bRemovedAny = true;
			MARK_PROPERTY_DIRTY_FROM_NAME(AA2TimedQuestActor, ActivePlayers, this);
		}
	}

	if (ActivePlayers.Num() != 0)
	{
		for (FA2TimedQuestActivePlayer& Player : ActivePlayers)
		{
			Player.Time += DeltaSeconds;
		}
		if (IsStandaloneOrListenServer(this))
		{
			OnRep_ActivePlayers(OldActivePlayers);
		}
	}
	else
	{
		if (bRemovedAny && IsStandaloneOrListenServer(this))
		{
			OnRep_ActivePlayers(OldActivePlayers);
		}
		bServerTimerRunning = false;
	}
}

// slot 232, 0x14548aee0
void AA2TimedQuestActor::TickUniqueClientTimer(float DeltaSeconds)
{
	UniqueClient.Time += DeltaSeconds;
	if (IsValid(Widget))
	{
		UpdateWidgetPlayerEntry(Widget, UniqueClient);
		RefreshWidgetComponent();
	}
}

// 0x14547b210
void AA2TimedQuestActor::RefreshWidgetComponent()
{
	if (WidgetComponent != nullptr)
	{
		WidgetComponent->RequestRedraw();
		WidgetComponent->TickComponent(GetWorld()->GetDeltaSeconds(), LEVELTICK_All, &WidgetComponent->PrimaryComponentTick);
	}
}

// 0x145468420
FString AA2TimedQuestActor::GetPlayerNameForPawn(AVRPawn* Pawn) const
{
	if (GetWorld() != nullptr)
	{
		if (AGameStateBase* GameState = GetWorld()->GetGameState())
		{
			for (APlayerState* PlayerState : GameState->PlayerArray)
			{
				if (PlayerState->GetPawn() == Pawn && Cast<AAxPlayerState>(PlayerState) != nullptr)
				{
					return PlayerState->GetPlayerName();
				}
			}
		}
	}
	return TEXT("Unknown");
}

// native thunk 0x145303640, impl 0x14545ed40
void AA2TimedQuestActor::CompleteQuestFromServerInteraction(AVRPawn* Pawn)
{
	FScopeLock Lock(&ActivePlayersLock);

	TArray<FA2TimedQuestActivePlayer> OldActivePlayers;
	if (IsStandaloneOrListenServer(this))
	{
		OldActivePlayers = ActivePlayers;
	}

	const int32 Index = ActivePlayers.IndexOfByPredicate([Pawn](const FA2TimedQuestActivePlayer& Player) { return Player.VRPawn == Pawn; });
	if (Index != INDEX_NONE)
	{
		QuestProgressComponent->SetProgressFromServer(Pawn, 0); // out-of-line copy 0x144691710
		ActivePlayers.RemoveAt(Index);
		MARK_PROPERTY_DIRTY_FROM_NAME(AA2TimedQuestActor, ActivePlayers, this);
	}

	if (IsStandaloneOrListenServer(this))
	{
		OnRep_ActivePlayers(OldActivePlayers);
	}
}

// native thunk 0x1434ab060 -> vtable +0x728 (slot 229), 0x14545f0c0
void AA2TimedQuestActor::CompleteQuestFromUniqueClientInteraction()
{
	if (UniqueClient.VRPawn != nullptr)
	{
		bUniqueClientTimerRunning = false;
		QuestProgressComponent->SetProgressFromLocalClient(UniqueClient.VRPawn, 0); // out-of-line copy 0x1446915a0
		UniqueClient.VRPawn = nullptr;
	}
}

// native thunk 0x1453036d0 -> vtable +0x720 (slot 228), 0x145463be0
void AA2TimedQuestActor::FailQuestFromServer(AVRPawn* Pawn)
{
	FScopeLock Lock(&ActivePlayersLock);

	TArray<FA2TimedQuestActivePlayer> OldActivePlayers;
	if (IsStandaloneOrListenServer(this))
	{
		OldActivePlayers = ActivePlayers;
	}

	const int32 Index = ActivePlayers.IndexOfByPredicate([Pawn](const FA2TimedQuestActivePlayer& Player) { return Player.VRPawn == Pawn; });
	if (Index != INDEX_NONE)
	{
		ActivePlayers.RemoveAt(Index);
		MARK_PROPERTY_DIRTY_FROM_NAME(AA2TimedQuestActor, ActivePlayers, this);
	}

	if (IsStandaloneOrListenServer(this))
	{
		OnRep_ActivePlayers(OldActivePlayers);
	}
}

// native thunk 0x1434ab080 -> vtable +0x730 (slot 230), 0x145464060 (same body as StopTimerFromUniqueClient)
void AA2TimedQuestActor::FailQuestFromUniqueClient()
{
	bUniqueClientTimerRunning = false;
	UniqueClient.VRPawn = nullptr;
}

// native thunk 0x145303df0 -> vtable +0x718 (slot 227), 0x145470390
void AA2TimedQuestActor::OnLocalQuestUpdated(const FAARuntimeQuestState& Quest)
{
	const bool bQuestActive = Quest.State != EA2QuestState(0);
	if (UPrefabComponent* PrefabComponent = FindComponentByClass<UPrefabComponent>())
	{
		// 0x1446b2f20 = World->GetSubsystem<USandboxEngine>(); LODSystem (+0xD8)->SetPrefabHidden (0x1446f8f00); no null checks in shipping
		GetWorld()->GetSubsystem<USandboxEngine>()->LODSystem->SetPrefabHidden(PrefabComponent, !bQuestActive);
	}
	else
	{
		SetActorHiddenInGame(!bQuestActive);
	}
	SetActorEnableCollision(bQuestActive);
}

// native thunk 0x145303f50, impl 0x145470f70 (the thunk passes a copy of the old array)
void AA2TimedQuestActor::OnRep_ActivePlayers(const TArray<FA2TimedQuestActivePlayer>& OldActivePlayers)
{
	if (!IsValid(Widget))
	{
		return;
	}

	// Pawns that were active before but are no longer in the list.
	TArray<AVRPawn*> RemovedPawns;
	for (const FA2TimedQuestActivePlayer& Old : OldActivePlayers)
	{
		if (IsValid(Old.VRPawn))
		{
			RemovedPawns.Add(Old.VRPawn);
		}
	}
	for (const FA2TimedQuestActivePlayer& Player : ActivePlayers)
	{
		if (IsValid(Player.VRPawn) && RemovedPawns.Num() != 0)
		{
			RemovedPawns.Remove(Player.VRPawn);
		}
	}
	for (AVRPawn* RemovedPawn : RemovedPawns)
	{
		if (TObjectPtr<UTextBlock>* TextBlock = Widget->PlayerData.Find(RemovedPawn))
		{
			if (*TextBlock != nullptr)
			{
				Widget->PlayerScrollBox->RemoveChild(*TextBlock);
				Widget->PlayerData.Remove(RemovedPawn);
			}
		}
	}

	bool bAnyInvalid = false;
	for (const FA2TimedQuestActivePlayer& Player : ActivePlayers)
	{
		if (!IsValid(Player.VRPawn))
		{
			bAnyInvalid = true;
		}
		else
		{
			UpdateWidgetPlayerEntry(Widget, Player);
		}
	}
	if (bAnyInvalid)
	{
		RemoveInvalidWidgetEntries(Widget);
	}

	RefreshWidgetComponent(); // inlined in shipping
}

// native thunk 0x145304b40, impl 0x1454851b0
void AA2TimedQuestActor::StartTimerFromServerForUniqueClientInteraction(AVRPawn* Pawn)
{
	if (IsValid(Pawn))
	{
		// 0x1454851fd: IsValid(PlayerController) after the Cast (RF_MirroredGarbage test)
		AVRPlayerController* PlayerController = Cast<AVRPlayerController>(Pawn->GetController());
		if (IsValid(PlayerController))
		{
			PlayerController->Client_OwningConnectionInteraction(this, 0); // via 0x145511b80
		}
	}
}

// native thunk 0x145304bd0, impl 0x145485230
void AA2TimedQuestActor::StartTimerFromServerInteraction(AVRPawn* Pawn)
{
	if (!IsValid(Pawn))
	{
		return;
	}

	FScopeLock Lock(&ActivePlayersLock);

	TArray<FA2TimedQuestActivePlayer> OldActivePlayers;
	if (IsStandaloneOrListenServer(this))
	{
		OldActivePlayers = ActivePlayers;
	}

	FA2TimedQuestActivePlayer NewPlayer;
	NewPlayer.Name = GetPlayerNameForPawn(Pawn);
	NewPlayer.Time = 0.f;
	NewPlayer.VRPawn = Pawn;
	ActivePlayers.Add(MoveTemp(NewPlayer));
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2TimedQuestActor, ActivePlayers, this);

	if (IsStandaloneOrListenServer(this))
	{
		OnRep_ActivePlayers(OldActivePlayers);
	}

	bServerTimerRunning = true;
	SetActorTickEnabled(true);
}

// native thunk 0x145304c60, impl 0x1454855c0 (jumps to the interface I-vtable +0x10 with the same arguments)
void AA2TimedQuestActor::StartTimerLocallyForUniqueClient(AVRPawn* Pawn, uint8 Argument)
{
	OnClientOwningConnectionInteraction(Pawn, Argument);
}

// I-vtable +0x10, 0x145472e00
void AA2TimedQuestActor::OnClientOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument)
{
	FA2TimedQuestActivePlayer NewClient;
	NewClient.Name = GetPlayerNameForPawn(InstigatorPawn);
	NewClient.Time = 0.f;
	NewClient.VRPawn = InstigatorPawn;
	UniqueClient = MoveTemp(NewClient);

	bUniqueClientTimerRunning = true;
	SetActorTickEnabled(true);

	if (IsValid(Widget))
	{
		UpdateWidgetPlayerEntry(Widget, UniqueClient);
		RefreshWidgetComponent();
	}
}

// native thunk 0x143d94bf0 -> vtable +0x738 (slot 231), 0x145464060
void AA2TimedQuestActor::StopTimerFromUniqueClient()
{
	bUniqueClientTimerRunning = false;
	UniqueClient.VRPawn = nullptr;
}

// native thunk 0x1453056b0, impl 0x145485fa0
void AA2TimedQuestActor::TestUniqueClientInteraction()
{
	if (GetWorld() != nullptr)
	{
		if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
		{
			// 0x145485ffc: IsValid(PlayerController) after the Cast (RF_MirroredGarbage test)
			AVRPlayerController* PlayerController = Cast<AVRPlayerController>(LocalPawn->GetController());
			if (IsValid(PlayerController))
			{
				PlayerController->Client_OwningConnectionInteraction(this, 0);
			}
		}
	}
}
