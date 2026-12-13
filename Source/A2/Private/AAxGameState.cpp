// @reconstructed
// NOTE: AAxGameState. Done: all UFUNCTIONs, ctor, BeginPlay (partial), EndPlay (partial), PostInitializeComponents, FAxTickFunction.
// NOTE: Also done: HandleBeginPlay, OnRep_ReplicatedHasBegunPlay (FeatureFlag world hook done; the inlined transition call has no remaining effect).
// NOTE: Tick (0x1453f8eb0) is reconstructed, including the replay tick 0x145487560 (bin1 #7).
// NOTE: The "Visibility Room Manager Component" subobject is created but the result is NOT stored in shipping (VisibilityRoomManagerComponent stays null here).
#include "AAxGameState.h"
#include "A2NetVarUtils.h"
#include "UPropMovementManagerComponent.h"
#include "Net/UnrealNetwork.h"
#include "AAxPlayerState.h"
#include "UA2AnnouncementManagerComponent.h"
#include "UA2CharacterSceneManagerComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "UA2MusicManagerComponent.h"
#include "UA2SoundComponent.h"
#include "UA2SpeakerManagerComponent.h"
#include "UAxBatchRenderingManagerComponent.h"
#include "UExclusionVolumeManagerComponent.h"
#include "UHUDIndicatorManagerComponent.h"
#include "UPropMovementManagerComponent.h"
#include "UReactiveHitManagerComponent.h"
#include "UVoipInputComponent.h"
#include "UA2PhysicsSyncProcessor.h"
#include "UAAMassEntitySystem.h"
#include "UA2VisibilityRoomManagerComponent.h"
#include "UNetVarsManager.h"
#include "UA2AudioSubsystem.h"
#include "UA2FeatureFlagSubsystem.h"
#include "UA2TransitionSubsystem.h"
#include "AVRPawn.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Algo/Sort.h"
#include "UA2ReplaySystem.h"

// 0x1453d5f10. Parent ctor called without an incoming initializer -> default constructor.
AAxGameState::AAxGameState()
{
	AxTickFunction.TickGroup = TG_PrePhysics;
	AxTickFunction.bCanEverTick = true;
	AxTickFunction.Target = this;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
	PrimaryActorTick.bCanEverTick = true;

	BatchRenderingManagerComponent = CreateDefaultSubobject<UAxBatchRenderingManagerComponent>(TEXT("Batch Renderer Manager Component"));
	CharacterSceneManagerComponent = CreateDefaultSubobject<UA2CharacterSceneManagerComponent>(TEXT("Character Scene Manager Component"));
	GameObjectSceneManagerComponent = CreateDefaultSubobject<UA2GameObjectSceneManagerComponent>(TEXT("Game Object Scene Manager Component"));
	PropMovementManagerComponent = CreateDefaultSubobject<UPropMovementManagerComponent>(TEXT("Prop Movement Manager Component"));
	HUDIndicatorManagerComponent = CreateDefaultSubobject<UHUDIndicatorManagerComponent>(TEXT("HUD Indicator Manager Component"));
	ExclusionVolumeManagerComponent = CreateDefaultSubobject<UExclusionVolumeManagerComponent>(TEXT("Exclusion Volume Manager Component"));
	ExclusionVolumeManagerComponent->GameStateRef = this;
	ReactiveHitManagerComponent = CreateDefaultSubobject<UReactiveHitManagerComponent>(TEXT("Reactive Hit Manager Component"));
	VoipInputComponent = CreateDefaultSubobject<UVoipInputComponent>(TEXT("Voip Input Component"));
	// 0x1451d34c0 (out-of-line CreateDefaultSubobject<UA2VisibilityRoomManagerComponent> instance): the result is NOT assigned in shipping.
	CreateDefaultSubobject<UA2VisibilityRoomManagerComponent>(TEXT("Visibility Room Manager Component"));

	SpeakerManagerComponent = CreateDefaultSubobject<UA2SpeakerManagerComponent>(TEXT("SpeakerManagerComponent"));
	AnnouncementManagerComponent = CreateDefaultSubobject<UA2AnnouncementManagerComponent>(TEXT("AnnouncementManagerComponent"));
	SpeakerManagerComponent->AnnouncementManager = AnnouncementManagerComponent;
	GaiaAnnouncerSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("GaiaAnnouncerSoundComponent"));
	AnnouncementManagerComponent->GaiaAnnouncerSoundComponent = GaiaAnnouncerSoundComponent;
	MusicManagerComponent = CreateDefaultSubobject<UA2MusicManagerComponent>(TEXT("MusicManagerComponent"));
	SpeakerManagerComponent->MusicManager = MusicManagerComponent;
	GeneralStationMusicComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("GeneralStationMusicComponent"));
	SpeakerManagerComponent->MusicManager->GeneralStationMusicComponent = GeneralStationMusicComponent;
	DriftballDistrictMusicComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("DriftballDistrictMusicComponent"));
	SpeakerManagerComponent->MusicManager->DriftballDistrictMusicComponent = DriftballDistrictMusicComponent;
	ParkourDistrictMusicComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("ParkourDistrictMusicComponent"));
	SpeakerManagerComponent->MusicManager->ParkourDistrictMusicComponent = ParkourDistrictMusicComponent;
	ClubDistrictMusicComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("ClubDistrictMusicComponent"));
	SpeakerManagerComponent->MusicManager->ClubDistrictMusicComponent = ClubDistrictMusicComponent;
	DelayedMusicSource = CreateDefaultSubobject<UA2SoundComponent>(TEXT("DelayedMusicSource"));
	SpeakerManagerComponent->MusicManager->DelayedMusicSource = DelayedMusicSource;

	ServerWorldTimeSecondsUpdateFrequency = 2.0f;
}

// 0x1453dd560
void AAxGameState::BeginPlay()
{
	Super::BeginPlay();
	AxTickFunction.RegisterTickFunction(GetLevel());
	if (UAAMassEntitySystem* MassSystem = GetWorld()->GetSubsystem<UAAMassEntitySystem>())
	{
		MassSystem->PostPhysicsProcessors.Add(NewObject<UA2PhysicsSyncProcessor>(this));
	}
	// 0x1453d3640: config.gameStateSettings.visualizePriorityProps (FNames 0x149C545F0 / 0x149C54B18 / 0x149C54B20), bool value subscription whose
	// callback (functor vtable 0x14855e000, invoker 0x1453e8b50) writes the value into PropMovementManagerComponent (+0x350) -> +0xF8, unchecked.
	VisualizePriorityPropsSubscription = A2SubscribeConfigValue<FNetworkedBool, bool>(this, FName(TEXT("gameStateSettings")), FName(TEXT("visualizePriorityProps")),
		GNetVarTypeId_Bool, [this](const bool& bValue)
		{
			PropMovementManagerComponent->bVisualizePriorityProps = bValue;
		});
}

// 0x1453e8270
void AAxGameState::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	AxTickFunction.UnRegisterTickFunction();
	Super::EndPlay(EndPlayReason);
	if (EndPlayReason != EEndPlayReason::Quit)
	{
		A2UnsubscribeNetVar(this, VisualizePriorityPropsSubscription); // 0x145404b90 (copy of +0x3D0)
	}
}

// 0x1453f1f80: tail call to the parent implementation only.
void AAxGameState::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

// 0x1453e9570
void AAxGameState::FAxTickFunction::ExecuteTick(float DeltaTime, ELevelTick TickType, ENamedThreads::Type CurrentThread, const FGraphEventRef& MyCompletionGraphEvent)
{
	// shipping tests the byte at +0x8 of the tick function (TickGroup) against 0
	if (Target && TickGroup == TG_PrePhysics)
	{
		if (UAAMassEntitySystem* MassSystem = Target->GetWorld()->GetSubsystem<UAAMassEntitySystem>())
		{
			MassSystem->ExecutePrePhysicsProcessors(DeltaTime); // 0x144e5dcf0
		}
	}
}

// 0x1453eb700
void AAxGameState::HandleBeginPlay()
{
	UWorld* World = GetWorld();
	if (World->GetNetMode() != NM_Client || World->IsPlayingReplay())
	{
		UNetVarsManager* NetVarsManager = GetGameInstance()->GetSubsystem<UNetVarsManager>();
		NetVarsManager->InitNetVarSystem(GetWorld(), true);
		UA2FeatureFlagSubsystem* FeatureFlags = GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>();
		FeatureFlags->BindToWorld(GetWorld()); // 0x145379f90
		// 0x140f9a580: shipping tests a bool query on GetWorld() that is folded to `return false` in this build, so the block always runs.
		{
			UA2TransitionSubsystem* Transition = GEngine->GetEngineSubsystem<UA2TransitionSubsystem>();
			AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld());
			// 0x1453eb7be: a Transition call is inlined here whose only remaining instruction is a virtual GetWorld() (UObject slot 49); no effect.
			(void)Transition;
			if (LocalPawn)
			{
				LocalPawn->Server_RequestExitLoadingScreen();
			}
		}
	}
	Super::HandleBeginPlay();
}

// 0x1453f1070
void AAxGameState::OnRep_ReplicatedHasBegunPlay()
{
	UNetVarsManager* NetVarsManager = GetGameInstance()->GetSubsystem<UNetVarsManager>();
	UWorld* World = GetWorld();
	bool bAuthority = true;
	if (World->GetNetMode() == NM_Client && !GetWorld()->IsPlayingReplay())
	{
		bAuthority = false;
	}
	NetVarsManager->InitNetVarSystem(GetWorld(), bAuthority);
	if (NetVarsManager->IsNetVarSystemReady())
	{
		Super::OnRep_ReplicatedHasBegunPlay();
		GEngine->GetEngineSubsystem<UA2TransitionSubsystem>()->FadeFromBlack(); // inlined body of 0x1453e9810 ("FadeFromBlack", A2TransitionSubsystem.cpp:189)
		UA2TransitionSubsystem* Transition = GEngine->GetEngineSubsystem<UA2TransitionSubsystem>();
		AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld());
		// 0x1453f1070: the same inlined Transition call (only a virtual GetWorld() remains); no effect.
		(void)Transition;
		if (LocalPawn)
		{
			LocalPawn->Server_RequestExitLoadingScreen();
		}
	}
	else
	{
		bWorldReadyPending = true;
	}
}

// 0x1453f8eb0
void AAxGameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x14351f760

	UNetVarsManager* NetVarsManager = GetGameInstance()->GetSubsystem<UNetVarsManager>(); // 0x143506b50 / 0x14470dc80
	if (bWorldReadyPending && NetVarsManager->IsNetVarSystemReady())
	{
		// Deferred path of OnRep_ReplicatedHasBegunPlay: NetVars became ready after the replicated begin-play.
		bWorldReadyPending = false;
		AGameStateBase::OnRep_ReplicatedHasBegunPlay(); // 0x14392a0d0
		UA2FeatureFlagSubsystem* FeatureFlags = GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>(); // 0x1453cf6c0
		FeatureFlags->BindToWorld(GetWorld()); // 0x145379f90
		UA2TransitionSubsystem* Transition = GEngine->GetEngineSubsystem<UA2TransitionSubsystem>(); // 0x1453cf740
		AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()); // 0x1454ead60
		// 0x1453f8eb0: Transition->vtable +0x188 (GetWorld), the same no-effect residue as in OnRep_ReplicatedHasBegunPlay.
		(void)Transition;
		if (LocalPawn)
		{
			LocalPawn->Server_RequestExitLoadingScreen(); // UHT caller 0x14534c5a0
		}
	}

	NetVarsManager->TickDataChannel(); // 0x144679c40 (shipping leaves DeltaSeconds in xmm1; the callee doesn't read it)
	if (UAAMassEntitySystem* Mass = GetWorld()->GetSubsystem<UAAMassEntitySystem>()) // 0x144e5d860
	{
		Mass->ExecutePostPhysicsProcessors(DeltaSeconds); // 0x144e5dc60
	}

	// Speaker update budget (UA2AudioSubsystem state is driven from here).
	if (UA2AudioSubsystem* Audio = GetWorld()->GetSubsystem<UA2AudioSubsystem>())
	{
		++Audio->FramesSinceSort;
		Audio->UpdatesThisFrame = 0;
		if (Audio->UpdateCursor >= Audio->SoundComponents.Num())
		{
			Audio->UpdateCursor = 0;
		}
		APlayerController* PC = Audio->GetWorld()->GetFirstPlayerController();
		if (APawn* Listener = PC ? PC->GetPawnOrSpectator() : nullptr) // 0x143d24c40
		{
			const FVector ListenerLocation = Listener->GetActorLocation(); // RootComponent(+0x1A8) ComponentToWorld translation, else ZeroVector
			if (Audio->FramesSinceSort > 360)
			{
				// 0x1453d1440 = Algo::IntroSort(Data, Num, FIdentityFunctor, Pred) with Pred capturing ListenerLocation by value.
				// Comparator from the partition loops: ascending squared distance of ComponentToWorld translation (+0x1F0..+0x200)
				// to the listener, each term computed as (Component - Listener)^2 in X, Y, Z order.
				Algo::Sort(Audio->SoundComponents, [ListenerLocation](const UA2SoundComponent* A, const UA2SoundComponent* B)
				{
					return (A->GetComponentLocation() - ListenerLocation).SizeSquared() < (B->GetComponentLocation() - ListenerLocation).SizeSquared();
				});
				Audio->FramesSinceSort = 0;
			}
			// Shipping walks indices 0..50 from the start of the array (UpdateCursor is only wrapped above).
			for (int32 Index = 0; Index <= 50; ++Index)
			{
				if (Index >= Audio->SoundComponents.Num() || Audio->UpdatesThisFrame >= Audio->MaxUpdatesPerFrame)
				{
					break;
				}
				// 0x14537d510; shipping calls through the element without a null check.
				if (Audio->SoundComponents[Index]->UpdateMultiplePositions())
				{
					++Audio->UpdatesThisFrame;
				}
			}
		}
	}

	if (UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>()) // 0x145358580
	{
		ReplaySystem->Tick(DeltaSeconds); // 0x145487560 (bin1 #7)
	}
}

// 0x1452e2910
FString AAxGameState::FAxTickFunction::DiagnosticMessage()
{
	return TEXT("AAxGameState::FAxTickFunction");
}

// 0x1452e28e0
FName AAxGameState::FAxTickFunction::DiagnosticContext(bool bDetailed)
{
	return FName(TEXT("AAxGameState::AxTickFunction"));
}

// vtable slot 62, shipping 0x1453ea940
void AAxGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AAxGameState, ServerTimings);
	DOREPLIFETIME(AAxGameState, ServerCounters);
	DOREPLIFETIME(AAxGameState, ServerActorCount);
	DOREPLIFETIME(AAxGameState, ServerPlayerControllerCount);
	DOREPLIFETIME(AAxGameState, ServerAIControllerCount);
}

// native thunk 0x1452e3910
// impl 0x1453eb290
TArray<AAxPlayerState*> AAxGameState::GetPlayerStates() const
{
	TArray<AAxPlayerState*> Result;
	for (APlayerState* PlayerState : PlayerArray)
	{
		if (AAxPlayerState* AxPlayerState = Cast<AAxPlayerState>(PlayerState))
		{
			Result.Add(AxPlayerState);
		}
	}
	return Result;
}

// native thunk 0x1452e3e80
void AAxGameState::NotifyReplicatedServerActorCount()
{
	// empty in shipping (exec thunk calls a folded empty function)
}

// native thunk 0x1452e3e80
void AAxGameState::NotifyReplicatedServerAIControllerCount()
{
	// empty in shipping (exec thunk calls a folded empty function)
}

// native thunk 0x1452e3e80
void AAxGameState::NotifyReplicatedServerCounters()
{
	// empty in shipping (exec thunk calls a folded empty function)
}

// native thunk 0x1452e3e80
void AAxGameState::NotifyReplicatedServerPlayerControllerCount()
{
	// empty in shipping (exec thunk calls a folded empty function)
}

// native thunk 0x1452e3e80
void AAxGameState::NotifyReplicatedServerTimings()
{
	// empty in shipping (exec thunk calls a folded empty function)
}

