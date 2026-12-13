// @reconstructed
// NOTE: Done: ctor (0x1454968d0, default ctor), PossessedBy (0x1454bc600), Server_ExitSpectator_Implementation (slot 271, 0x1454c1db0)
// NOTE:   control flow, SetHideNearestHead (impl 0x1454c4fc0) control flow.
// NOTE: BeginPlay 0x1454a1180, SetupPlayerInputComponent 0x1454c9c20 (+ the action handlers), the code-LODs toggle 0x1454c6750 and its
// NOTE:   delayed re-apply 0x1454c6910, Tick 0x1454cc8a0 (+ InitializeSpectator 0x1454c99f0), SetActiveCamera 0x1454cbde0 and the
// NOTE:   overlay-UI toggles 0x1454d1110 / 0x1454d10a0 done. Left: Vivox calls (TODO(vivox)).
// NOTE: Ctor: the raw stores +0x328/+0x330/+0x3B0 = 0 after the APawn ctor are ActiveCameraName and Transition's IsSet (member defaults).
// NOTE: PossessedBy attach rules are the .bss global 0x149A072B4 (zero-initialised = KeepRelativeTransform).
// NOTE: Finding: USpectatorCamera +0x190 is this pawn; 0x1454C4FC0 = ASpectatorCameraManagerPawn::SetHideNearestHead impl.
#include "ASpectatorCameraManagerPawn.h"
#include "ULuauScriptRunner.h"
#include "ULuauCameraPlugin.h"
#include "UCameraLoader.h"
#include "ULuauInputPlugin.h"
#include "UA2SpectatorEntity.h"
#include "UA2GravityComponent.h"
#include "USpectatorManager.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "APlayerRenderer.h"
#include "AA2GameModeBase.h"
#include "A2NetVarUtils.h"
#include "GameFramework/PlayerState.h"
#include "AAxGameState.h"
#include "AVRPlayerController.h"
#include "A2ConfigSchema.h"
#include "UA2Config.h"
#include "UA2CharacterSceneManagerComponent.h"
#include "UA2GameUserSettings.h"
#include "UA2VOIPSubsystem.h"
#include "UOverlayUISubsystem.h"
#include "UAPIServerSubsystem.h"
#include "ASpectatorRenderer.h"
#include "USpectatorCamera.h"
#include "UA2EntityRenderer.h"
#include "Components/TextRenderComponent.h"
#include "Camera/CameraComponent.h"
#include "UExclusionVolumeManagerComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/Level.h"
#include "Engine/LocalPlayer.h"
#include "Components/PrimitiveComponent.h"
#include "HAL/IConsoleManager.h"
#include "RenderingThread.h"
#include "TimerManager.h"

// byte 0x149c5ce20: set by ScheduleSpectatorCodeLODs, cleared by SetSpectatorCodeLODs; the delayed re-apply only runs while set.
static bool GSpectatorCodeLODsPending = false;

ASpectatorCameraManagerPawn::ASpectatorCameraManagerPawn()
{
	NetVarsSubscription.DebugName = TEXT(""); // +0x490
	PrimaryActorTick.bCanEverTick = true;           // +0x3A |= 2
	bReplicates = true;                             // +0x63 |= 8
	bOnlyRelevantToOwner = false;                   // +0x60 &= ~4
	bFlag4A0 = false;
	PrimaryActorTick.TickGroup = TG_PostPhysics;    // +0x38 = 4

	scriptRunner = CreateDefaultSubobject<ULuauScriptRunner>(TEXT("Script Runner"));
	cameraPlugin = CreateDefaultSubobject<ULuauCameraPlugin>(TEXT("Camera Plugin"));
	cameraLoader = CreateDefaultSubobject<UCameraLoader>(TEXT("Camera Loader"));
	inputPlugin = CreateDefaultSubobject<ULuauInputPlugin>(TEXT("Input Plugin"));
	Entity = CreateDefaultSubobject<UA2SpectatorEntity>(TEXT("Spectator Entity"));
	cameraLoader->scriptRunner = scriptRunner;
	cameraLoader->rootFolder = TEXT("Scripts/Cameras");
	gravityComponent = CreateDefaultSubobject<UA2GravityComponent>(TEXT("Gravity"));
}

// 0x1454c6750 (World, bEnable): the spectator "code LODs" toggle. Callers: BeginPlay 0x1454a1180, the spectator settings ImGui
// 0x14547ea20 ("Enable LODs") and the delayed re-apply timer lambdas 0x1454aaa90 / 0x1454ab180 (ScheduleSpectatorCodeLODs).
void SetSpectatorCodeLODs(UWorld* World, bool bEnable)
{
	GSpectatorCodeLODsPending = false; // byte 0x149c5ce20
	// qword 0x149c5ce98 = this TU's a2.SpectatorForceCodeLODsOff cvar (static init 0x140f0ad90): "1" when the LODs are off.
	if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(TEXT("a2.SpectatorForceCodeLODsOff")))
	{
		CVar->Set(bEnable ? TEXT("0") : TEXT("1"), ECVF_SetByCode);
	}
	const int32 LODLevel = (int32)!bEnable - 1; // enabled -> -1 (engine default), disabled -> 0
	IConsoleManager::Get().FindConsoleVariable(TEXT("r.HLOD.MaximumLevel"))->Set(LODLevel, ECVF_SetByCode);
	IConsoleManager::Get().FindConsoleVariable(TEXT("r.ForceLOD"))->Set(LODLevel, ECVF_SetByCode);
	UA2CharacterSceneManagerComponent::EnableCharacterLODsNoManager(World, bEnable);
	IConsoleManager::Get().FindConsoleVariable(TEXT("r.MaxDrawDistanceDisabled"))->Set(bEnable ? TEXT("0") : TEXT("1"), ECVF_SetByCode);
	// 0x1454b3e00: every primitive component of every actor of every level gets the lambda (0x148574a90 enabled / 0x148574a60 disabled).
	for (ULevel* Level : World->GetLevels())
	{
		for (AActor* Actor : Level->Actors)
		{
			if (Actor == nullptr)
			{
				continue;
			}
			TArray<UPrimitiveComponent*> Components;
			Actor->GetComponents<UPrimitiveComponent>(Components);
			for (UPrimitiveComponent* Component : Components)
			{
				if (bEnable)
				{
					// 0x1454d3910: back to the component's own draw distance, then the cull-distance volumes re-apply theirs
					Component->SetCachedMaxDrawDistance(Component->LDMaxDrawDistance); // +0x24C
					Component->GetWorld()->UpdateCullDistanceVolumes(nullptr, Component); // 0x144050880
				}
				else
				{
					Component->SetCachedMaxDrawDistance(2097152.0f); // 0x1454d3900: WORLD_MAX (float 0x147374680)
				}
			}
		}
	}
	if (AAxGameState* GameState = World->GetGameState<AAxGameState>()) // world +0x160 -> +0x360 (0x1453ea4d0, not null-checked in shipping)
	{
		GameState->ExclusionVolumeManagerComponent->EnableInclusionExclusionSystem(bEnable); // 0x1453e7db0
	}
	FlushRenderingCommands(); // 0x142d39b40
}

namespace
{
	// USpectatorManager +0x730 in shipping (a timer handle the reconstructed USpectatorManager does not declare).
	FTimerHandle GSpectatorCodeLODsTimer;
}

// 0x1454c6910 (SpectatorManager, bEnable): sets the pending flag and re-applies SetSpectatorCodeLODs 5 s later (one shot) unless
// something applied it meanwhile (lambda instance vtable 0x1485749f8, bodies 0x1454aaa90 / 0x1454ab180).
void ScheduleSpectatorCodeLODs(UObject* SpectatorManager, bool bEnable)
{
	UWorld* World = SpectatorManager->GetWorld();
	GSpectatorCodeLODsPending = true;
	TWeakObjectPtr<UObject> WeakManager(SpectatorManager);
	World->GetTimerManager().SetTimer(GSpectatorCodeLODsTimer, FTimerDelegate::CreateLambda([WeakManager, bEnable]()
	{
		if (GSpectatorCodeLODsPending && WeakManager.IsValid())
		{
			SetSpectatorCodeLODs(WeakManager->GetWorld(), bEnable);
		}
	}), 5.0f, false, -1.0f);
}

// 0x1454a1180
void ASpectatorCameraManagerPawn::BeginPlay()
{
	Super::BeginPlay(); // APawn::BeginPlay 0x143c83ce0
	AddTickPrerequisiteComponent(cameraLoader); // vtable +0x378

	if (IsLocallyControlled()) // vtable +0x7D8
	{
		GameUserSettings = Cast<UA2GameUserSettings>(UGameUserSettings::GetGameUserSettings()); // +0x4A8
		if (GameUserSettings)
		{
			if (!GameUserSettings->EnableLods) // +0x160
			{
				SetSpectatorCodeLODs(GetWorld(), false); // 0x1454c6750
				if (USpectatorManager* SpectatorManager = GetWorld()->GetSubsystem<USpectatorManager>()) // 0x145450cc0
				{
					ScheduleSpectatorCodeLODs(SpectatorManager, false); // 0x1454c6910
				}
			}
			// TODO(vivox 0x1454339d0): VOIPSubsystem (0x1454934a0) -> VivoxCore IClient (+0x158) vt+0x30 (audio input devices) vt+0x58
			// SetMuted(!GameUserSettings->EnableVoip (+0x161)).
		}
		if (AVRPlayerController* PlayerController = Cast<AVRPlayerController>(Controller)) // +0x2D0
		{
			PlayerController->LoginToStationDashboardFromClient(); // 0x14550e790
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("PlayerController is null"));
		}
	}
	else
	{
		// vtable +0x458 (DestroyComponent(false)) then +0x3D8 (SetComponentTickEnabled(false)) on the four Luau components
		scriptRunner->DestroyComponent(false);
		scriptRunner->SetComponentTickEnabled(false);
		cameraPlugin->DestroyComponent(false);
		cameraPlugin->SetComponentTickEnabled(false);
		cameraLoader->DestroyComponent(false);
		cameraLoader->SetComponentTickEnabled(false);
		inputPlugin->DestroyComponent(false);
		inputPlugin->SetComponentTickEnabled(false);
	}

	// config.spectator (0x145358380, FNames 0x149C545F0 / 0x149C54CA8): plain subscription bound to 0x14549e340, run once, handle -> +0x480.
	{
		FNetVarRef SpectatorConfigRef = FNetVarRef::FindOrAddObject(UNetVarsManager::Get(GetWorld())->netVarSystem->GetRootRef(),
			FName(TEXT("config")), FName(TEXT("spectator")));
		FNetVarSubscriptionHandle Handle = SpectatorConfigRef.Holder->SubscriptionManager->Subscribe(SpectatorConfigRef, this,
			&ASpectatorCameraManagerPawn::OnSpectatorConfigChanged); // 0x1446b90a0
		OnSpectatorConfigChanged();
		NetVarsSubscription = MoveTemp(Handle);
	}

	Entity->Pawn = this; // 0x141f74ad0 (setter of +0x100)
}

// 0x14549e340: bAllowSpectatorVoip (+0x4A0) = config.spectator.allowSpectatorVoip; a local spectator without it is muted.
void ASpectatorCameraManagerPawn::OnSpectatorConfigChanged()
{
	bFlag4A0 = *UA2Config::GetConfigValuePtr(this, A2ConfigKeys::allowSpectatorVoip) != 0; // key 0x149c55048
	if (IsLocallyControlled() && !bFlag4A0)
	{
		GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>()->MuteInput(true); // 0x1454934a0 / thunk 0x14530a560
	}
}

// 0x1454a9dc0
void ASpectatorCameraManagerPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x143c8ab40
	if (EndPlayReason != EEndPlayReason::Quit)
	{
		A2UnsubscribeNetVar(this, NetVarsSubscription); // copy of +0x480; manager -> system -> registry (+0x80) Unregister 0x14467c280
	}
}

namespace
{
	// Same cubic-Bezier ease as USpectatorCamera::TickComponent 0x145489260 (inlined in Tick 0x1454cc8a0): bisects the curve
	// parameter whose x reaches T (control-point x = P1X and 1 - OneMinusP2X), returns its y.
	float SpectatorPawnTransitionEase(float T, float P1X, float OneMinusP2X)
	{
		float Hi = 1.0f;
		float Lo = 0.0f;
		do
		{
			const float S = Hi + Lo;
			const float S2 = S * S;
			const float S3Eighth = S2 * (S * 0.125f);
			const float X = ((S3Eighth * 3.0f - S2 * 1.5f) + S * 1.5f) * P1X + (S2 * 0.75f - S3Eighth * 3.0f) * (1.0f - OneMinusP2X) + S3Eighth;
			if (X >= T)
			{
				Hi = S * 0.5f;
			}
			else
			{
				Lo = S * 0.5f;
			}
		}
		while (Hi - Lo > 0.000099999997f);
		const float S = Hi + Lo;
		return (S * S) * 0.75f - (((S * S) * S) * 0.125f + ((S * S) * S) * 0.125f);
	}

	FVector ActorRootLocation(const AActor* Actor)
	{
		const USceneComponent* Root = Actor->GetRootComponent(); // +0x1A8
		return Root ? Root->GetComponentLocation() : FVector::ZeroVector; // +0x1F0 / global 0x14953C2E0
	}
}

// 0x1454cc8a0
void ASpectatorCameraManagerPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x14351f760
	if (!bFirstTickDone) // +0x320
	{
		InitializeSpectator(IsLocallyControlled()); // vtable +0x7D8, 0x1454c99f0
	}

	// Name tag of this spectator's renderer actor = the player name.
	APlayerState* SpectatorPlayerState = GetPlayerState(); // +0x2B8
	if (Entity->renderer != nullptr && SpectatorPlayerState != nullptr) // Entity +0xB8
	{
		ASpectatorRenderer* SpectatorRenderer = Cast<ASpectatorRenderer>(Entity->renderer->GetOwner()); // +0x98 (not null-checked in shipping)
		SpectatorRenderer->SetSpectatorName(SpectatorPlayerState->GetPlayerName()); // 0x1454c7350 inlined
	}

	if (!bIsLocalSpectator || activeCamera == nullptr) // +0x321 / +0x4E0
	{
		return;
	}
	const AActor* CameraOwner = activeCamera->GetOwner(); // +0x98 (no null check in shipping)
	FVector TargetLocation = ActorRootLocation(CameraOwner);
	const USceneComponent* CameraRoot = CameraOwner->GetRootComponent();
	FQuat TargetRotation = (CameraRoot ? CameraRoot->GetComponentRotation() : FRotator::ZeroRotator).Quaternion(); // 0x141099650
	float FieldOfView = activeCamera->CurrentFieldOfView; // +0x290

	if (bHideNearestHead) // +0x4E8: keep the nearest player's head hidden as the camera moves
	{
		APlayerRenderer* Nearest = FindNearestPlayerRenderer(); // 0x1454ac4c0
		if (Nearest != HiddenHeadEntity) // +0x4F0
		{
			if (HiddenHeadEntity != nullptr)
			{
				HiddenHeadEntity->ApplyCosmeticMeshMetadata(HiddenHeadEntity->cachedCosmetics.CosmeticMeshMetadataName, true, false); // 0x145424b80 / 0x145414610
			}
			if (Nearest != nullptr)
			{
				Nearest->ApplyCosmeticMeshMetadata(Nearest->cachedCosmetics.CosmeticMeshMetadataName, true, true);
			}
			HiddenHeadEntity = Nearest;
		}
	}

	if (Transition.IsSet()) // +0x3B0
	{
		USpectatorCamera::FFollowTransition& Blend = Transition.GetValue();
		const float T = (float)((GetWorld()->GetTimeSeconds() - Blend.StartTime) / Blend.PositionBlendTime); // world +0x6C0
		if (T < 1.0f)
		{
			const float Alpha = SpectatorPawnTransitionEase(T, Blend.RotationBlendTime, Blend.FieldOfViewBlendTime);
			const FVector From = ActorRootLocation(Blend.FromCamera->GetOwner()); // +0x3A8 -> +0x98
			TargetLocation = From + (TargetLocation - From) * Alpha;
			TargetRotation = FQuat::Slerp(Blend.StartRotation, TargetRotation, Alpha).GetNormalized(); // Quat_Slerp + normalise
			const float FromFieldOfView = Blend.FromCamera->CurrentFieldOfView;
			FieldOfView = (FieldOfView - FromFieldOfView) * Alpha + FromFieldOfView;
		}
		else
		{
			// 0x145497750 copy + 0x1454a26e0: activeCamera +0x100 broadcast. NOTE: shipping passes the finished transition by value;
			// USpectatorCamera.h declares that delegate parameterless (not owned here), so it is broadcast without it.
			activeCamera->UnknownDelegate_100.Broadcast();
			Transition.Reset(); // IsSet = 0, Name freed
		}
	}

	SetActorLocation(TargetLocation, false, nullptr, ETeleportType::None); // 0x14351a8c0
	SetActorRotation(TargetRotation, ETeleportType::None);                 // 0x14351b7a0
	if (AVRPlayerController* VRController = Cast<AVRPlayerController>(Controller)) // +0x2D0
	{
		// 0x145512270 (AVRPlayerController helper, inlined here): vrCamera (+0x890) vtable +0x5F0 = SetFieldOfView
		if (VRController->vrCamera != nullptr)
		{
			VRController->vrCamera->SetFieldOfView(FieldOfView);
		}
	}

	// Velocities from the previous frame.
	PreviousLocation = CurrentLocation; // +0x3C0 <- +0x400
	PreviousRotation = CurrentRotation; // +0x3E0 <- +0x420
	const USceneComponent* Root = GetRootComponent();
	CurrentLocation = Root ? Root->GetComponentLocation() : FVector::ZeroVector;
	CurrentRotation = Root ? Root->GetComponentQuat() : FQuat::Identity; // +0x1D0
	const double InvDelta = 1.0 / DeltaSeconds;
	LinearVelocity = (CurrentLocation - PreviousLocation) * InvDelta; // +0x440
	AngularVelocity = (CurrentRotation * PreviousRotation.Inverse()).Rotator().Quaternion() / DeltaSeconds; // +0x460 (0x14109d8d0, 0x141099650)

	FReplicatedTransformData Data;
	Data.position = TargetLocation;
	Data.rotation = TargetRotation.Rotator();
	Entity->Server_ApplyData(Data); // 0x1452fe250 (ProcessEvent NAME_Server_ApplyData)
	Entity->LocalData = Data;       // Entity +0xD0..+0xFF
}

// 0x1454c99f0
void ASpectatorCameraManagerPawn::InitializeSpectator(bool bLocallyControlled)
{
	Entity->Pawn = this; // 0x141f74ad0
	if (Controller != nullptr) // +0x2D0
	{
		// global 0x149543BB8 = {SnapToTarget x3, bWeld false}
		Controller->AttachToActor(this, FAttachmentTransformRules::SnapToTargetIncludingScale, NAME_None); // 0x1434f6070
	}
	if (bLocallyControlled)
	{
		// world +0x1D8 game instance (not null-checked in shipping) -> subsystem collection +0x100
		if (UAPIServerSubsystem* APIServer = GetWorld()->GetGameInstance()->GetSubsystem<UAPIServerSubsystem>())
		{
			APIServer->SpectatorPawn = this; // +0x30
		}
		const USceneComponent* Root = GetRootComponent();
		CurrentLocation = Root ? Root->GetComponentLocation() : FVector::ZeroVector;
		CurrentRotation = Root ? Root->GetComponentQuat() : FQuat::Identity;
		PreviousLocation = CurrentLocation;
		PreviousRotation = CurrentRotation;
		cameraLoader->cameraManager = this; // +0x4C0 -> +0x348
		cameraLoader->ReloadCameras();      // 0x145469700
		UE_LOG(LogTemp, Warning, TEXT("Spectator Pawn locally controlled"));
	}
	bIsLocalSpectator = bLocallyControlled; // +0x321
	bFirstTickDone = true;                  // +0x320
}

// 0x1454cbde0
void ASpectatorCameraManagerPawn::SetActiveCamera(USpectatorCamera* Camera, FString Name, float BlendTime, float EaseIn, float EaseOut, UWorld* World)
{
	UE_LOG(LogTemp, Warning, TEXT("speccammngrpwn SWITCHING CAMERA TO cam @ %s called %s"), *Camera->cameraPosition.ToString(), *Name); // +0xA8
	if (World == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("world doesn't exist"));
		return;
	}
	ActiveCameraName = Name; // +0x328
	EaseIn = FMath::Max(FMath::Min(EaseIn, 1.0f), 0.0f);
	EaseOut = FMath::Max(FMath::Min(EaseOut, 1.0f), 0.0f);
	if (activeCamera != nullptr) // +0x4E0
	{
		activeCamera->isCameraActive = false; // +0x1A8
	}
	Camera->isCameraActive = true;
	USpectatorCamera* FromCamera = activeCamera != nullptr ? activeCamera.Get() : Camera;
	UE_LOG(LogTemp, Warning, TEXT("transitionlength: %f, camid: %s"), BlendTime, *Name);

	USpectatorCamera::FFollowTransition NewTransition;
	NewTransition.PositionBlendTime = BlendTime;
	NewTransition.RotationBlendTime = EaseIn;
	NewTransition.FieldOfViewBlendTime = EaseOut;
	NewTransition.StartTime = World->GetTimeSeconds(); // +0x6C0
	NewTransition.StartPosition = CurrentLocation + LinearVelocity * BlendTime; // +0x400 / +0x440 (extrapolated)
	const USceneComponent* Root = GetRootComponent();
	NewTransition.StartRotation = (Root ? Root->GetComponentRotation() : FRotator::ZeroRotator).Quaternion();
	NewTransition.StartFieldOfView = activeCamera != nullptr ? activeCamera->CurrentFieldOfView : 90.0f; // +0x290
	NewTransition.Name = Name;
	NewTransition.FromCamera = FromCamera;
	Transition = NewTransition; // +0x340 (0x145497750 copy, IsSet +0x3B0 = 1)

	if (activeCamera != nullptr)
	{
		activeCamera->UnknownDelegate_118.Broadcast(); // +0x118, 0x140fda4b0
	}
	activeCamera = Camera;
	Camera->UnknownDelegate_0E8.Broadcast(NewTransition); // +0xE8, 0x1454a26e0

	FTransition ModeChange; // same layout as the follow transition (0x1453420c0)
	ModeChange.length = NewTransition.PositionBlendTime;
	ModeChange.easeIn = NewTransition.RotationBlendTime;
	ModeChange.easeOut = NewTransition.FieldOfViewBlendTime;
	ModeChange.startTime = NewTransition.StartTime;
	ModeChange.startPosition = NewTransition.StartPosition;
	ModeChange.startRotation = NewTransition.StartRotation;
	ModeChange.startFieldOfView = NewTransition.StartFieldOfView;
	ModeChange.mode = NewTransition.Name;
	ModeChange.previousCamera = NewTransition.FromCamera;
	onCameraModeChanged.Broadcast(ModeChange); // +0x4F8
}

// slot 245, 0x1454bc600
void ASpectatorCameraManagerPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	// 0x149A072B4: a 4-byte .bss global only referenced by address (lea, engine-wide); all-zero = {KeepRelative x3, bWeld false} =
	// FAttachmentTransformRules::KeepRelativeTransform.
	NewController->AttachToActor(this, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);
}

// 0x1454c9c20 (shipping does not call Super; APawn's version is empty)
void ASpectatorCameraManagerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	ULocalPlayer* LocalPlayer = GetWorld()->GetFirstLocalPlayerFromController();
	if (LocalPlayer == nullptr)
	{
		return;
	}
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(); // 0x144eb54f0
	if (InputSubsystem == nullptr)
	{
		return;
	}
	if (spectatorInputMapping == nullptr || inputExitSpectator == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Spectator settings not set"));
		return;
	}
	FModifyContextOptions Options;
	Options.bIgnoreAllPressedKeysUntilRelease = true;
	Options.bForceImmediately = false;
	Options.bNotifyUserSettings = false;
	InputSubsystem->AddMappingContext(spectatorInputMapping, 6, Options); // vtable +0x98 of the IEnhancedInputSubsystemInterface base

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent); // +0x168
	// binder 0x145490fa0 = BindAction(Action, ETriggerEvent::Triggered, this, Func)
	EnhancedInput->BindAction(inputExitSpectator, ETriggerEvent::Triggered, this, &ASpectatorCameraManagerPawn::HandleExitSpectatorInput);
	EnhancedInput->BindAction(inputToggleSpectatorUI, ETriggerEvent::Triggered, this, &ASpectatorCameraManagerPawn::HandleToggleSpectatorUI);
	EnhancedInput->BindAction(inputToggleCustomSpectatorUI, ETriggerEvent::Triggered, this, &ASpectatorCameraManagerPawn::HandleToggleCustomSpectatorUI);
	EnhancedInput->BindAction(inputEnableMic, ETriggerEvent::Triggered, this, &ASpectatorCameraManagerPawn::HandleEnableMic);
	EnhancedInput->BindAction(inputDisableMic, ETriggerEvent::Triggered, this, &ASpectatorCameraManagerPawn::HandleDisableMic);
	EnhancedInput->BindAction(inputEnableGodVoice, ETriggerEvent::Triggered, this, &ASpectatorCameraManagerPawn::HandleEnableGodVoice);
	EnhancedInput->BindAction(inputDisableGodVoice, ETriggerEvent::Triggered, this, &ASpectatorCameraManagerPawn::HandleDisableGodVoice);
	// 0x145491510: BindKey(AnyKey (FKey global 0x1497c87b8), IE_Pressed, cameraLoader (+0x4C0), UCameraLoader::OnKeyPressed 0x145470050)
	// (OnKeyPressed takes const FKey&; the engine template wants FKey by value, so the key delegate is bound manually.)
	FInputKeyBinding AnyKeyBinding(FInputChord(EKeys::AnyKey), IE_Pressed);
	AnyKeyBinding.KeyDelegate.GetDelegateWithKeyForManualSet().BindWeakLambda(cameraLoader.Get(), [Loader = cameraLoader.Get()](FKey Key) { Loader->OnKeyPressed(Key); });
	EnhancedInput->KeyBindings.Emplace(MoveTemp(AnyKeyBinding));
}

// Shipping binds inputExitSpectator to the COMDAT-folded empty function 0x140f9a450 (the exit itself goes through Server_ExitSpectator).
void ASpectatorCameraManagerPawn::HandleExitSpectatorInput()
{
}

// 0x1454d1110 / 0x1454d10a0: switch GameUserSettings->SpectatorUseCustomUIDir (+0x158) off / on (reload + show the overlay), or toggle the
// overlay when it is already in that mode.
void ASpectatorCameraManagerPawn::HandleToggleSpectatorUI()
{
	UOverlayUISubsystem* Overlay = GetWorld()->GetSubsystem<UOverlayUISubsystem>(); // 0x1454935a0
	if (GameUserSettings->SpectatorUseCustomUIDir) // +0x4A8 -> +0x158
	{
		GameUserSettings->SpectatorUseCustomUIDir = false;
		Overlay->ReloadOverlay(); // 0x14547b280
		Overlay->ShowOverlay();   // 0x145484750
	}
	else if (!Overlay->bOverlayActive) // +0x40
	{
		Overlay->ShowOverlay();
	}
	else
	{
		Overlay->HideOverlay(); // 0x145468e20
	}
}

void ASpectatorCameraManagerPawn::HandleToggleCustomSpectatorUI()
{
	UOverlayUISubsystem* Overlay = GetWorld()->GetSubsystem<UOverlayUISubsystem>();
	if (!GameUserSettings->SpectatorUseCustomUIDir)
	{
		GameUserSettings->SpectatorUseCustomUIDir = true;
		Overlay->ReloadOverlay();
		Overlay->ShowOverlay();
	}
	else if (!Overlay->bOverlayActive)
	{
		Overlay->ShowOverlay();
	}
	else
	{
		Overlay->HideOverlay();
	}
}

// 0x1454a9a70
void ASpectatorCameraManagerPawn::HandleEnableMic()
{
	AVRPlayerController* PlayerController = Cast<AVRPlayerController>(Controller); // +0x2D0
	if (PlayerController == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("3487: Controller is null"));
		return;
	}
	bool bAllowed = true;
	if (!bFlag4A0) // allowSpectatorVoip off: only players with the dashboard "global_voip" permission (0x145511460)
	{
		bAllowed = false;
		for (const FRoleResponse& DashboardRole : PlayerController->StationDashboardRoles) // +0xA40
		{
			if (DashboardRole.permissions.Contains(FString(TEXT("global_voip"))))
			{
				bAllowed = true;
				break;
			}
		}
	}
	if (bAllowed)
	{
		GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>()->MuteInput(false);
	}
}

// 0x1454a7cb0
void ASpectatorCameraManagerPawn::HandleDisableMic()
{
	GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>()->MuteInput(true);
}

// 0x1454a9a20
void ASpectatorCameraManagerPawn::HandleEnableGodVoice()
{
	if (UA2VOIPSubsystem* VOIPSubsystem = GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>())
	{
		UE_LOG(LogTemp, Log, TEXT("Enable God Voice"));
		// TODO(vivox 0x1454439b0): VOIPSubsystem start push-to-talk transmission on the global channel (VivoxCore channel session +0x110).
		(void)VOIPSubsystem;
	}
}

// 0x1454a7c60
void ASpectatorCameraManagerPawn::HandleDisableGodVoice()
{
	if (UA2VOIPSubsystem* VOIPSubsystem = GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>())
	{
		UE_LOG(LogTemp, Log, TEXT("Disable God Voice"));
		// TODO(vivox 0x145444e30): VOIPSubsystem stop push-to-talk transmission (VivoxCore channel session +0x110).
		(void)VOIPSubsystem;
	}
}

// native thunk 0x145342e70 -> vtable slot 271 (0x1454c1db0)
void ASpectatorCameraManagerPawn::Server_ExitSpectator_Implementation(APlayerController* PlayerController)
{
	if (PlayerController == nullptr)
	{
		return;
	}
	USpectatorManager* SpectatorManager = GetWorld()->GetSubsystem<USpectatorManager>(); // result unused by the helper below
	(void)SpectatorManager;
	// 0x1454ab4d0 (inlined helper):
	ASpectatorCameraManagerPawn* SpectatorPawn = Cast<ASpectatorCameraManagerPawn>(PlayerController->GetPawn()); // +0x2D8
	PlayerController->PlayerState->SetIsSpectator(false); // +0x2A0, 0x143d8e220
	Cast<AA2GameModeBase>(GetWorld()->GetAuthGameMode())->SetupPlayerAfterLogin(PlayerController); // world +0x158, 0x1453ea530 / 0x1453f8340 (no null check)
	SpectatorPawn->Destroy(false, true); // 0x14354b6e0 (no null check)
}

// native thunk 0x145343940, impl 0x1454c4fc0
void ASpectatorCameraManagerPawn::SetHideNearestHead(bool Value)
{
	if (bHideNearestHead == Value)
	{
		return;
	}
	if (Value)
	{
		HiddenHeadEntity = FindNearestPlayerRenderer(); // 0x1454ac4c0 (+0x4F0)
		// NOTE: shipping does not check the result; the check here avoids a crash when no renderer exists.
		if (HiddenHeadEntity)
		{
			// 0x145424b80: cachedCosmetics.CosmeticMeshMetadataName (+0x810); re-applied with ForceDirty and ForceFirstPerson (head hidden).
			HiddenHeadEntity->ApplyCosmeticMeshMetadata(HiddenHeadEntity->cachedCosmetics.CosmeticMeshMetadataName, true, true); // 0x145414610
		}
	}
	else if (HiddenHeadEntity != nullptr)
	{
		HiddenHeadEntity->ApplyCosmeticMeshMetadata(HiddenHeadEntity->cachedCosmetics.CosmeticMeshMetadataName, true, false); // head shown again
		HiddenHeadEntity = nullptr;
	}
	bHideNearestHead = Value;
}

// 0x1454ac4c0
APlayerRenderer* ASpectatorCameraManagerPawn::FindNearestPlayerRenderer() const
{
	const FVector Origin = GetRootComponent() ? GetRootComponent()->GetComponentLocation() : FVector::ZeroVector; // +0x1A8 -> +0x1F0
	APlayerRenderer* Nearest = nullptr;
	double NearestDistSq = INFINITY;
	for (TActorIterator<APlayerRenderer> It(GetWorld()); It; ++It) // flags 5 (default iterator flags)
	{
		const double DistSq = FVector::DistSquared(Origin, It->head->GetComponentLocation()); // head (+0x388) ComponentToWorld translation
		if (DistSq < NearestDistSq)
		{
			NearestDistSq = DistSq;
			Nearest = *It;
		}
	}
	return Nearest;
}

