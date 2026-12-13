// @reconstructed
// NOTE: Done: ExitLoadingPawn (0x1453e95c0); ctor 0x1453d4130; overrides BeginPlay 0x1453dc730, EndPlay 0x1453e8050, Tick 0x1453f8d90,
// NOTE:   InitGame 0x1453ed9e0, PreLogin 0x1453f2470, PostLogin 0x1453f20b0 (partial), Logout 0x1453efc50 (partial),
// NOTE:   SpawnPlayerController 0x1453f7d60, InitNewPlayer 0x1453edeb0; delegate handlers 0x1453ec380 / 0x1453ec130.
// NOTE: Done (bin1 #4): SetupPlayerAfterLogin 0x1453f8340, InitializePlayerStarts 0x1453e1de0, ChoosePlayerStart 0x1453eb210.
// NOTE: Done (bin1 #5): PostLogin's UA2SessionSubsystem::DestroyJoinedSession (0x14541ac10).
// NOTE: Done (gm helper #1): PostLogin's NetVars control flow (NetConnection, GetSubsystem<UNetVarsManager>, netVarSystem branch,
// NOTE:   Cast<UNetVarDataChannel>(Channels[2000])), pedis-verified.
// NOTE: Done (gm helper #1): PostLogin creates the per-player FNetVarConnection, binds it to the data channel and hands it to the server
// NOTE:   endpoint (AddConnection 0x144652260) or queues it in UNetVarsManager::PendingConnections; Logout calls RemoveConnection 0x144675540.
// NOTE: Findings: vtable 0x14847bc10. GameSessionClass = A2EOSGameSession. Original source A2\Private\Game\A2GameModeBase.cpp.
// NOTE:   Shipping EndPlay does NOT call Super::EndPlay. Tick only calls Super::Tick on authority. The ctor's 0x1FF-based array is a
// NOTE:   TCircularBuffer<float>(256, 0.011f). qword_149A35970 = GEngine. 0x140f9a450 is an empty (folded) function.
// NOTE:   0x143924180 / 0x14392c8e0 / 0x14392bcf0 / 0x143927440 = AGameModeBase::InitGame / PreLogin / PostLogin / Logout.
// NOTE:   0x143abc570 = UWorld::SpawnActor(UClass*, const FVector*, const FRotator*, const FActorSpawnParameters&).
// NOTE: Uncertain: InitNewPlayer's PC vfunc +0xEB0 is taken as StartSpectatingOnly (stock flow; vtlayout names slot 470 differently).
#include "AA2GameModeBase.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "ABallSimManager.h"
#include "ADiscEntity.h"
#include "A2EOSGameSession.h"
#include "UA2SessionSubsystem.h"
#include "UA2AuthSubsystem.h"
#include "UA2FeatureFlagSubsystem.h"
#include "UNetVarsManager.h"
#include "UNetVarDataChannel.h"
#include "UNetVarSystem.h"
#include "NetVarEndpoint.h"
#include "Engine/NetConnection.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/GameSession.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"


namespace
{
	// shipping 0x1453f1c90: parses "x,y,z" (comma separated, at most 255 chars per field) with _wtof.
	bool ParseVectorString(const TCHAR* Str, int32 MaxLen, FVector& OutVector)
	{
		if (!Str)
		{
			return false;
		}
		float Values[3];
		const TCHAR* Cursor = Str;
		for (int32 Component = 0; Component < 3; ++Component)
		{
			TCHAR Field[256];
			int32 Len = 0;
			while (Len < MaxLen && Len < 255 && Cursor[Len] != 0 && Cursor[Len] != TEXT(','))
			{
				Field[Len] = Cursor[Len];
				++Len;
			}
			Field[Len] = 0;
			Values[Component] = FCString::Atof(Field);
			Cursor += Len + 1;
		}
		// verified against 0x1453f1c90: every field advances Len + 1 (past the separator, or past the terminator on short input)
		OutVector = FVector(Values[0], Values[1], Values[2]);
		return true;
	}
}

// 0x149c5c880: set by BeginPlay on listen/standalone hosts; read by the Iris sphere prioritizer (0x1454387b0 / 0x145438cb0 / 0x145427660)
// as the world for its config lookups (0x1453d03d0).
UWorld* GA2PrioritizationWorld = nullptr;

// shipping 0x1453d4130
AA2GameModeBase::AA2GameModeBase()
{
	GameSessionClass = A2EOSGameSession::StaticClass();
	PrimaryActorTick.bCanEverTick = true;       // +0x3A |= 2
	PrimaryActorTick.TickGroup = TG_PrePhysics; // +0x38 = 0
}

// slot 114, shipping 0x1453dc730
void AA2GameModeBase::BeginPlay()
{
	Super::BeginPlay();
	if ((GetWorld() && GetWorld()->GetNetMode() == NM_ListenServer) || (GetWorld() && GetWorld()->GetNetMode() == NM_Standalone))
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.Name = FName("BallSimManager");
		const FVector Location(-541.0, 12167.0, -24688.0);
		const FRotator Rotation(0.0, -90.0, 0.0);
		GetWorld()->SpawnActor(ABallSimManager::StaticClass(), &Location, &Rotation, SpawnParams);
		GA2PrioritizationWorld = GetWorld(); // global 0x149c5c880: the config world of UA2IrisSpherePrioritizer (0x1454387b0 / 0x145438cb0)
	}
}

// slot 115, shipping 0x1453e8050 (no Super::EndPlay call in shipping)
void AA2GameModeBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// Shipping fetches GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>() (0x1453cf6c0) and passes it to an empty (folded)
	// function 0x140f9a450; nothing observable.
	if (bOnlineDelegatesBound)
	{
		UGameInstance* GameInstance = GetGameInstance();
		UA2SessionSubsystem* SessionSubsystem = GameInstance->GetSubsystem<UA2SessionSubsystem>();
		if (SessionJoinCompleteHandle.IsValid())
		{
			SessionSubsystem->OnA2SessionJoinComplete.Remove(SessionJoinCompleteHandle);
		}
		UA2AuthSubsystem* AuthSubsystem = GameInstance->GetSubsystem<UA2AuthSubsystem>();
		if (DisplayNameChangedHandle.IsValid())
		{
			AuthSubsystem->OnDisplayNameChanged.Remove(DisplayNameChangedHandle);
		}
		bOnlineDelegatesBound = false;
	}
}

// slot 158, shipping 0x1453f8d90
void AA2GameModeBase::Tick(float DeltaSeconds)
{
	if (GetLocalRole() == ROLE_Authority)
	{
		Super::Tick(DeltaSeconds);
	}
}

// slot 239, shipping 0x1453ed9e0
void AA2GameModeBase::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	int32 TestSpawnBallCount = 0;
	if (FParse::Value(FCommandLine::Get(), TEXT("TestSpawnBallCount="), TestSpawnBallCount) && TestSpawnBallCount > 0)
	{
		FVector Location(-204.60000610351562, -4409.39990234375, -28201.30078125);
		TCHAR Buffer[256];
		if (FParse::Value(FCommandLine::Get(), TEXT("TestSpawnBallLocation="), Buffer, 256, false))
		{
			ParseVectorString(Buffer, 256, Location);
		}
		FVector Offset = FVector::ZeroVector; // NOTE: uninitialized in shipping when the option is absent
		if (FParse::Value(FCommandLine::Get(), TEXT("TestSpawnBallOffset="), Buffer, 256, false))
		{
			ParseVectorString(Buffer, 256, Offset);
		}
		const FVector Origin = Location + Offset;

		FString BallType(TEXT("default"));
		FParse::Value(FCommandLine::Get(), TEXT("TestSpawnBallType="), BallType, true);
		UClass* BallClass = FCString::Strcmp(*BallType, TEXT("golf")) != 0 ? tackleBallClass.Get() : golfBallClass.Get();

		const FString Message = FString::Printf(TEXT("Spawning %d test balls at (%.0f,%.0f,%.0f)."), TestSpawnBallCount, Origin.X, Origin.Y, Origin.Z);
		// Shipping passes Message (with GEngine) to an empty folded function 0x140f9a450 (stripped debug output).

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		const int32 Side = (int32)FMath::Pow((double)TestSpawnBallCount, 0.3333333333333333);
		for (int32 Index = 0; Index < TestSpawnBallCount; ++Index)
		{
			const int32 X = (int32)((float)(Index % Side) * 100.f);
			const int32 Y = (int32)((float)(Index / Side % Side) * 100.f);
			const int32 Z = (int32)((float)(Side + Index / (Side * Side)) * 100.f);
			const FVector SpawnLocation((double)X + Origin.X, (double)Y + Origin.Y, (double)Z + Origin.Z);
			GetWorld()->SpawnActor(BallClass, &SpawnLocation, &FRotator::ZeroRotator, SpawnParams);
		}
	}

	if (!bOnlineDelegatesBound)
	{
		UGameInstance* GameInstance = GetGameInstance();
		SessionJoinCompleteHandle = GameInstance->GetSubsystem<UA2SessionSubsystem>()->OnA2SessionJoinComplete.AddUObject(this, &AA2GameModeBase::HandleSessionJoinComplete);
		DisplayNameChangedHandle = GameInstance->GetSubsystem<UA2AuthSubsystem>()->OnDisplayNameChanged.AddUObject(this, &AA2GameModeBase::HandleDisplayNameChanged);
		bOnlineDelegatesBound = true;
	}
}

// slot 262, shipping 0x1453f2470
void AA2GameModeBase::PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	UE_LOG(LogTemp, Display, TEXT("LOGIN: PreLogin connect request recieved from: %s"), *Address);
	Super::PreLogin(Options, Address, UniqueId, ErrorMessage);
	UE_LOG(LogTemp, Display, TEXT("LOGIN: Processed login, result: %s"), *ErrorMessage);
}

// slot 265, shipping 0x1453f20b0
void AA2GameModeBase::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	SetupPlayerAfterLogin(NewPlayer);
	Cast<AVRPlayerController>(NewPlayer)->Client_RequestMothershipToken();
	UE_LOG(LogTemp, Display, TEXT("LOGIN: PostLogin, spawned player! Index is %i"), PlayerIndexCounter);
	if (NewPlayer->GetLocalRole() == ROLE_Authority)
	{
		if (UGameInstance* GameInstance = GetGameInstance())
		{
			if (UA2SessionSubsystem* SessionSubsystem = GameInstance->GetSubsystem<UA2SessionSubsystem>())
			{
				SessionSubsystem->DestroyJoinedSession(); // 0x14541ac10
			}
		}
	}
	// NetVars hookup (0x1453f2157..0x1453f244f, pedis-verified). No null checks on GetGameInstance() / the manager (0x14470dc80 = the inlined
	// GetSubsystem<UNetVarsManager>, GameInstance +0x100). The data channel is Connection->Channels[2000] (UNetConnection +0x13C0 = Channels, read
	// at element offset 0x3E80 without a bounds check), cast through the TObjectPtr IsA 0x1412d0300 with UNetVarDataChannel::StaticClass 0x14463a680.
	if (UNetConnection* Connection = NewPlayer->NetConnection) // APlayerController +0x520
	{
		UNetVarsManager* NetVarsManager = GetGameInstance()->GetSubsystem<UNetVarsManager>();
		if (NetVarsManager->netVarSystem)
		{
			if (UNetVarDataChannel* DataChannel = Cast<UNetVarDataChannel>(Connection->Channels[2000]))
			{
				FNetVarConnection* NetVarConnection = new FNetVarConnection(); // operator new 0xA0 (0x145361530), fields zeroed inline
				NetVarConnection->PlayerController = NewPlayer;
				NetVarConnection->SendData.BindUObject(DataChannel, &UNetVarDataChannel::SendData); // 0x14463cb20, 0x144678060
				DataChannel->OnDataReceived.BindRaw(NetVarConnection, &FNetVarConnection::ReceiveData); // 0x14463ca90, 0x144670150
				NetVarsManager->netVarSystem->ServerEndpoint->AddConnection(NetVarConnection); // netVarSystem +0x1A0, 0x144652260
			}
		}
		else if (UNetVarDataChannel* DataChannel = Cast<UNetVarDataChannel>(Connection->Channels[2000]))
		{
			// No system yet: same connection and binds (the BindUObject is inlined here), queued for InitNetVarSystem (0x1446558d7).
			FNetVarConnection* NetVarConnection = new FNetVarConnection();
			NetVarConnection->PlayerController = NewPlayer;
			NetVarConnection->SendData.BindUObject(DataChannel, &UNetVarDataChannel::SendData);
			DataChannel->OnDataReceived.BindRaw(NetVarConnection, &FNetVarConnection::ReceiveData);
			NetVarsManager->PendingConnections.Add(NetVarConnection); // +0x78, TArray8 grow 0x140fb4ea0
		}
	}
}

// slot 267, shipping 0x1453efc50
void AA2GameModeBase::Logout(AController* Exiting)
{
	Super::Logout(Exiting);
	UNetVarsManager* NetVars = GetGameInstance()->GetSubsystem<UNetVarsManager>();
	if (NetVars && NetVars->netVarSystem && Cast<APlayerController>(Exiting))
	{
		// netVarSystem +0x1A0; the Cast is evaluated again (0x1453efcb7).
		NetVars->netVarSystem->ServerEndpoint->RemoveConnection(Cast<APlayerController>(Exiting)); // 0x144675540
	}
}

// slot 269, shipping 0x1453f7d60
APlayerController* AA2GameModeBase::SpawnPlayerController(ENetRole InRemoteRole, const FString& Options)
{
	const bool bSpectatorOnly = Options.Contains(TEXT("SpectatorOnly=1")) && ReplaySpectatorPlayerControllerClass.Get() != nullptr;
	if (bSpectatorOnly)
	{
		return SpawnReplayPlayerController(InRemoteRole, FVector::ZeroVector, FRotator::ZeroRotator);
	}
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		GameInstance->GetSubsystem<UA2SessionSubsystem>(); // result unused in shipping
	}
	return SpawnPlayerControllerCommon(InRemoteRole, FVector::ZeroVector, FRotator::ZeroRotator, PlayerControllerClass);
}

// slot 282, shipping 0x1453edeb0 (stock flow without the player-start lookup)
FString AA2GameModeBase::InitNewPlayer(APlayerController* NewPlayerController, const FUniqueNetIdRepl& UniqueId, const FString& Options, const FString& Portal)
{
	if (NewPlayerController->PlayerState == nullptr)
	{
		return FString(TEXT("PlayerState is null"));
	}
	GameSession->RegisterPlayer(NewPlayerController, UniqueId, UGameplayStatics::HasOption(Options, TEXT("bIsFromInvite")));

	const bool bSpectator = FCString::Stricmp(*UGameplayStatics::ParseOption(Options, TEXT("SpectatorOnly")), TEXT("1")) == 0;
	if (bSpectator || MustSpectate(NewPlayerController))
	{
		NewPlayerController->StartSpectatingOnly();
	}

	FString InName = UGameplayStatics::ParseOption(Options, TEXT("Name")).Left(20);
	if (InName.IsEmpty())
	{
		InName = FString::Printf(TEXT("%s%i"), *DefaultPlayerName.ToString(), NewPlayerController->PlayerState->GetPlayerId());
	}
	ChangeName(NewPlayerController, InName, false);
	return FString();
}

// shipping 0x1453ec380
void AA2GameModeBase::HandleSessionJoinComplete(bool bWasSuccessful, const FA2SessionSearchResult& JoinedSession)
{
	if (!bWasSuccessful)
	{
		return;
	}
	FURL URL(nullptr, *JoinedSession.ConnectString, TRAVEL_Absolute);
	FString Error;
	if (GEngine->Browse(*GEngine->GetWorldContextFromWorld(GetWorld()), URL, Error) == EBrowseReturnVal::Failure)
	{
		UE_LOG(LogA2SessionSubsystem, Error, TEXT("Failed to browse for dedicated server. Error is: %s"), *Error);
	}
}

// shipping 0x1453ec130
void AA2GameModeBase::HandleDisplayNameChanged(const FString& NewName)
{
	// Shipping passes NewName as an argument, but the format string has no %s.
	UE_LOG(LogTemp, Display, TEXT("My new display name is"));
}

// shipping 0x1453f8340
void AA2GameModeBase::SetupPlayerAfterLogin(APlayerController* NewPlayer)
{
	// Shipping evaluates Cast<AVRPlayerController>(NewPlayer) here and discards the result.

	// Where the pawn should end up (consumed by ExitLoadingPawn); default when no player start is available.
	FTransform DesiredTransform(FRotator(0.0, 90.0, 0.0), FVector(150.0, -3275.0, -27275.0));
	if (bPlayerStartsInitialized || (InitializePlayerStarts(), bPlayerStartsInitialized))
	{
		if (AActor* PlayerStart = ChoosePlayerStart(NormalPlayerStarts, NextPlayerStartIndex))
		{
			DesiredTransform.SetTranslation(PlayerStart->GetActorLocation());
			DesiredTransform.SetRotation(PlayerStart->GetActorQuat());
		}
	}
	ControllerDesiredPosition.Add(NewPlayer, DesiredTransform); // 0x1453ced10

	// The pawn is spawned (deferred) far outside the station, then finished at the desired transform.
	const FTransform SpawnTransform(FRotator::ZeroRotator, FVector(100000.0, 100000.0, -100000.0));
	UClass* SpawnClass = (pawnClass.Get() && pawnClass->IsChildOf(APawn::StaticClass())) ? pawnClass.Get() : nullptr;
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParams.TransformScaleMethod = ESpawnActorScaleMethod::MultiplyWithRoot;
	SpawnParams.bDeferConstruction = true;
	APawn* NewPawn = SpawnClass ? Cast<APawn>(GetWorld()->SpawnActor(SpawnClass, &SpawnTransform, SpawnParams)) : nullptr; // 0x143abb120
	AVRPawn* VRPawn = Cast<AVRPawn>(NewPawn); // shipping does not null-check below
	VRPawn->OwningController = NewPlayer;

	// Next free PlayerIndex in 1..254 (wraps), at most 256 attempts.
	bool bFoundFreeIndex = false;
	for (int32 Attempts = 0;;)
	{
		++PlayerIndexCounter;
		if ((uint32)PlayerIndexCounter >= 0xFF)
		{
			PlayerIndexCounter = 1;
		}
		if (AVRPawn::GetPlayerByID(GetWorld(), PlayerIndexCounter) == nullptr) // 0x1454eb5e0
		{
			bFoundFreeIndex = true;
		}
		if (++Attempts > 255)
		{
			UE_LOG(LogTemp, Error, TEXT("ERROR: A2GameModeBase attempted to find a free index for player joining but couldn't! Assigning the same index as an existing player!"));
			break;
		}
		if (bFoundFreeIndex)
		{
			break;
		}
	}
	VRPawn->PlayerIndex = (uint8)PlayerIndexCounter;

	// The controller is temporarily visible on the pawn while it finishes spawning.
	AController* PreviousController = VRPawn->Controller;
	VRPawn->Controller = NewPlayer;
	UGameplayStatics::FinishSpawningActor(NewPawn, DesiredTransform, ESpawnActorScaleMethod::MultiplyWithRoot); // 0x14391bd10
	VRPawn->Controller = PreviousController;
	NewPlayer->Possess(VRPawn); // 0x1438303d0
}

// (mc #55) shipping 0x1453EB5C0, the out-of-line copy of SetupPlayerAfterLogin's index loop (same log record, A2GameModeBase.cpp:328).
uint8 AA2GameModeBase::GetNextFreePlayerIndex()
{
	bool bFoundFreeIndex = false;
	for (int32 Attempts = 0;;)
	{
		++PlayerIndexCounter;
		if ((uint32)PlayerIndexCounter >= 0xFF)
		{
			PlayerIndexCounter = 1;
		}
		if (AVRPawn::GetPlayerByID(GetWorld(), PlayerIndexCounter) == nullptr) // 0x1454eb5e0
		{
			bFoundFreeIndex = true;
		}
		if (++Attempts > 255)
		{
			break;
		}
		if (bFoundFreeIndex)
		{
			return (uint8)PlayerIndexCounter;
		}
	}
	UE_LOG(LogTemp, Error, TEXT("ERROR: A2GameModeBase attempted to find a free index for player joining but couldn't! Assigning the same index as an existing player!"));
	return (uint8)PlayerIndexCounter;
}

// shipping 0x1453e1de0
void AA2GameModeBase::InitializePlayerStarts()
{
	for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
	{
		if (*It)
		{
			AllPlayerStarts.AddUnique(*It);
		}
	}
	if (AllPlayerStarts.Num() == 0)
	{
		return;
	}
	// Shipping inlines TArray::SetNum(0): Num > 0 -> Num = 0 + ResizeShrink (0x140fb56b0); Num < 0 -> AddZeroed branch.
	NormalPlayerStarts.SetNum(0);
	StressTestPlayerStarts.SetNum(0);
	const FString StressTestTag(TEXT("StressTest"));
	for (AActor* Actor : AllPlayerStarts)
	{
		APlayerStart* PlayerStart = Cast<APlayerStart>(Actor);
		const FString Tag = PlayerStart->PlayerStartTag.ToString();
		if (!Tag.StartsWith(StressTestTag))
		{
			NormalPlayerStarts.Add(PlayerStart);
		}
		else if (Tag == StressTestTag)
		{
			StressTestPlayerStarts.Add(PlayerStart);
		}
	}
	bPlayerStartsInitialized = true;
}

// shipping 0x1453eb210
AActor* AA2GameModeBase::ChoosePlayerStart(const TArray<TObjectPtr<AActor>>& PlayerStarts, int32& InOutIndex) const
{
	if (PlayerStarts.Num() == 0)
	{
		return nullptr;
	}
	AActor* PlayerStart = PlayerStarts[InOutIndex++ % PlayerStarts.Num()];
	return Cast<APlayerStart>(PlayerStart);
}

// native thunk 0x1452e3440
// impl 0x1453e95c0
void AA2GameModeBase::ExitLoadingPawn(APlayerController* PlayerController)
{
	if (const FTransform* DesiredTransform = ControllerDesiredPosition.Find(PlayerController))
	{
		// AActor vtable slot 185 = TeleportTo(DestLocation, DestRotation, bIsATest=false, bNoCheck=true)
		PlayerController->GetPawn()->TeleportTo(DesiredTransform->GetTranslation(), DesiredTransform->GetRotation().Rotator(), false, true);
		ControllerDesiredPosition.Remove(PlayerController); // 0x1453f3b10
	}
	if (AVRPawn* VRPawn = Cast<AVRPawn>(PlayerController->GetPawn()))
	{
		VRPawn->Client_ExitLoadingScreen();
	}
}
