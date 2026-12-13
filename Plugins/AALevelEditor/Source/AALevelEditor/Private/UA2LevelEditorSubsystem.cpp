#include "UA2LevelEditorSubsystem.h"

#include "EditorUI.h"
#include "LiveEditorModel.h"

#include "ImGuiModule.h"
#include "ImGuiModuleProperties.h"
#include "imgui.h"

#include "USandboxEngine.h"
#include "ULoadedGameMode.h"
#include "UGamemodesManager.h"
#include "UPrefabComponent.h"
#include "ULuauScriptComponent.h"
#include "UObjectPrefabDefinition.h"
#include "UObjectPrefabDefinitionSettings.h"
#include "AModuleSlot.h"

#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Engine/Texture.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "InputCoreTypes.h"
#include "Misc/CommandLine.h"
#include "Misc/App.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "HAL/PlatformProcess.h"
#include "ULevelEditorConfiguration.h"
#include "ULevelEditorMinimalSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/UnrealType.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2LevelEditor, Log, All);

namespace
{
	std::string ToStd(const FString& S) { return std::string(TCHAR_TO_UTF8(*S)); }

	FAutoConsoleCommandWithWorld GLevelEditorToggleCommand(
		TEXT("A2.LevelEditor"),
		TEXT("Opens / closes the A2 in-game level editor (also F8)."),
		FConsoleCommandWithWorldDelegate::CreateLambda([](UWorld* World)
		{
			if (World != nullptr)
			{
				if (UA2LevelEditorSubsystem* Subsystem = World->GetSubsystem<UA2LevelEditorSubsystem>())
				{
					Subsystem->Toggle();
				}
			}
		}));

	FAutoConsoleCommandWithWorld GLevelEditorSelfTestCommand(
		TEXT("A2.LevelEditor.SelfTest"),
		TEXT("Runs the A2 level editor self test (pick / spawn / move / undo) and logs the results."),
		FConsoleCommandWithWorldDelegate::CreateLambda([](UWorld* World)
		{
			if (UA2LevelEditorSubsystem* Subsystem = World != nullptr ? World->GetSubsystem<UA2LevelEditorSubsystem>() : nullptr)
			{
				Subsystem->RunSelfTest();
			}
		}));
}

UA2LevelEditorSubsystem::UA2LevelEditorSubsystem() = default;
UA2LevelEditorSubsystem::~UA2LevelEditorSubsystem() = default;

bool UA2LevelEditorSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

TStatId UA2LevelEditorSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UA2LevelEditorSubsystem, STATGROUP_Tickables);
}

void UA2LevelEditorSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogA2LevelEditor, Log, TEXT("A2 level editor ready in %s (F8 / A2.LevelEditor%s)"), *GetWorld()->GetName(),
		FParse::Param(FCommandLine::Get(), TEXT("A2LevelEditor")) ? TEXT(", auto-open") : TEXT(""));
}

void UA2LevelEditorSubsystem::Deinitialize()
{
	Close();
	Super::Deinitialize();
}

void UA2LevelEditorSubsystem::Toggle()
{
	if (bOpen)
	{
		Close();
	}
	else
	{
		Open();
	}
}

void UA2LevelEditorSubsystem::Open()
{
	UWorld* World = GetWorld();
	USandboxEngine* Engine = World != nullptr ? World->GetSubsystem<USandboxEngine>() : nullptr;
	APlayerController* PC = World != nullptr ? World->GetFirstPlayerController() : nullptr;
	if (bOpen || Engine == nullptr || PC == nullptr || !FImGuiModule::IsAvailable())
	{
		UE_LOG(LogA2LevelEditor, Warning, TEXT("Level editor unavailable (sandbox engine %d, player %d, ImGui %d)"), Engine != nullptr, PC != nullptr,
			FImGuiModule::IsAvailable());
		return;
	}

	Model = MakeShared<FLiveEditorModel>(Engine);
	// default gamemode: the attached one closest to the player
	ULoadedGameMode* Best = nullptr;
	double BestDistance = TNumericLimits<double>::Max();
	const FVector ViewLocation = PC->PlayerCameraManager != nullptr ? PC->PlayerCameraManager->GetCameraLocation() : FVector::ZeroVector;
	UGamemodesManager* Gamemodes = World->GetSubsystem<UGamemodesManager>();
	for (ULoadedGameMode* Loaded : Gamemodes != nullptr ? Gamemodes->loadedGamemodes : TArray<TObjectPtr<ULoadedGameMode>>())
	{
		if (Loaded == nullptr || Loaded->ProjectFolder.IsEmpty())
		{
			continue;
		}
		// nearest attached gamemode that has objects (an empty one, e.g. a quest slot, only when nothing else is loaded)
		double Distance = Loaded->AttachedSlot != nullptr ? FVector::Dist(Loaded->AttachedSlot->GetActorLocation(), ViewLocation) : 1e12;
		if (Loaded->loadedPrefabs.Num() == 0)
		{
			Distance += 1e9;
		}
		if (Best == nullptr || Distance < BestDistance)
		{
			Best = Loaded;
			BestDistance = Distance;
		}
	}
	if (Best == nullptr || !Model->OpenGamemode(Best))
	{
		UE_LOG(LogA2LevelEditor, Warning, TEXT("Level editor: no loaded gamemode with a level folder"));
		Model.Reset();
		return;
	}

	Editor = MakeShared<A2EditorUI>(*Model);
	Editor->bGameViewport = true;
	Editor->ProjectHook = [this](const double W[3], float& X, float& Y) { return ProjectToCanvas(FVector(W[0], W[1], W[2]), X, Y); };
	Editor->BoundsHook = [this](const std::string& Id, double Center[3], double Extent[3])
	{
		UPrefabComponent* Prefab = Model.IsValid() ? Model->FindPrefab(Id) : nullptr;
		if (Prefab == nullptr || Prefab->actor == nullptr)
		{
			return false;
		}
		FVector Origin, BoxExtent;
		Prefab->actor->GetActorBounds(false, Origin, BoxExtent, true);
		for (int32 I = 0; I < 3; ++I) { Center[I] = Origin[I]; Extent[I] = BoxExtent[I]; }
		return true;
	};
	Editor->PickHook = [this](float X, float Y) -> std::string
	{
		UWorld* W = GetWorld();
		APlayerController* Player = W != nullptr ? W->GetFirstPlayerController() : nullptr;
		FVector2D ViewportPos;
		FVector Origin, Direction;
		if (Player == nullptr || !CanvasToViewport(X, Y, ViewportPos) || !Player->DeprojectScreenPositionToWorld(ViewportPos.X, ViewportPos.Y, Origin, Direction))
		{
			return std::string();
		}
		FCollisionQueryParams Params(TEXT("A2LevelEditorPick"), true);
		if (EditorCamera != nullptr) Params.AddIgnoredActor(EditorCamera);
		if (Player->GetPawn() != nullptr) Params.AddIgnoredActor(Player->GetPawn());
		// the first blocking hit is often not an object (the gamemode slot's volume, level geometry around the slot): those are skipped and
		// the trace repeated, up to 32 times
		FString Skipped;
		for (int32 Attempt = 0; Attempt < 32 && Model.IsValid(); ++Attempt)
		{
			FHitResult Hit;
			if (!W->LineTraceSingleByChannel(Hit, Origin, Origin + Direction * 1000000.0, ECC_Visibility, Params) || Hit.GetActor() == nullptr)
			{
				break;
			}
			const std::string Id = Model->FindObjectIdForActor(Hit.GetActor());
			if (!Id.empty())
			{
				UE_LOG(LogA2LevelEditor, Log, TEXT("Pick (%.0f, %.0f): %s -> %s (skipped: %s)"), X, Y, *GetNameSafe(Hit.GetActor()), UTF8_TO_TCHAR(Id.c_str()), *Skipped);
				return Id;
			}
			Skipped += GetNameSafe(Hit.GetActor()) + TEXT(" ");
			Params.AddIgnoredActor(Hit.GetActor());
		}
		UE_LOG(LogA2LevelEditor, Log, TEXT("Pick (%.0f, %.0f): no object of the edited gamemode (hit: %s)"), X, Y, *Skipped);
		return std::string();
	};
	Editor->GizmoHook = [this](const A2EditorUI::FGizmoState& State)
	{
		const FVector Axes[3] = { FVector(State.Axes[0][0], State.Axes[0][1], State.Axes[0][2]), FVector(State.Axes[1][0], State.Axes[1][1], State.Axes[1][2]),
			FVector(State.Axes[2][0], State.Axes[2][1], State.Axes[2][2]) };
		UpdateGameGizmos(State.bVisible, (int32)State.Mode, FVector(State.Origin[0], State.Origin[1], State.Origin[2]), Axes,
			State.ActiveAxis >= 0 ? State.ActiveAxis : State.HoveredAxis);
	};
	Editor->GizmoPickHook = [this](float X, float Y) { return PickGameGizmoAxis(X, Y); };
	Editor->OpenExternalHook = [](const std::string& Path)
	{
		const FString Full = FPaths::ConvertRelativePathToFull(UTF8_TO_TCHAR(Path.c_str()));
		if (FPaths::DirectoryExists(Full)) FPlatformProcess::ExploreFolder(*Full);
		else FPlatformProcess::LaunchFileInDefaultExternalApplication(*Full, nullptr, ELaunchVerb::Edit);
	};
	Editor->IconLookup = [this](const std::string& Name) -> void*
	{
		void* const* Found = IconIds.Find(FString(UTF8_TO_TCHAR(Name.c_str())));
		return Found != nullptr ? *Found : nullptr;
	};

	// the editor camera starts at the player's view; the UI's fly camera drives it from then on
	PreviousViewTarget = PC->GetViewTarget();
	FActorSpawnParameters Params;
	Params.ObjectFlags |= RF_Transient;
	EditorCamera = World->SpawnActor<ACameraActor>(ViewLocation, PC->GetControlRotation(), Params);
	if (EditorCamera != nullptr)
	{
		EditorCamera->GetCameraComponent()->SetFieldOfView(90.f);
		EditorCamera->GetCameraComponent()->bConstrainAspectRatio = false;
		PC->SetViewTarget(EditorCamera);
		const FRotator View = PC->PlayerCameraManager != nullptr ? PC->PlayerCameraManager->GetCameraRotation() : FRotator::ZeroRotator;
		const double Pos[3] = { ViewLocation.X, ViewLocation.Y, ViewLocation.Z };
		Editor->SetCamera(Pos, View.Yaw, View.Pitch);
	}

	if (GEngine != nullptr)
	{
		bHadOnScreenMessages = GEngine->bEnableOnScreenDebugMessages;
		bHadMapWarnings = !GEngine->bSuppressMapWarnings;
		GEngine->bEnableOnScreenDebugMessages = false; // the dev build's on-screen warnings would draw over the panels
		GEngine->bSuppressMapWarnings = true;           // "LIGHTING NEEDS TO BE REBUILT" / "HLOD CLUSTERS NEED TO BE REBUILT"
	}
	RegisterIcons();
	DrawHandle = FImGuiModule::Get().AddWorldImGuiDelegate(World, FImGuiDelegate::CreateUObject(this, &UA2LevelEditorSubsystem::Draw));
	SetGameInput(true);
	bOpen = true;
	UE_LOG(LogA2LevelEditor, Log, TEXT("Level editor opened on %s"), *Best->ProjectFolder);
}

void UA2LevelEditorSubsystem::Close()
{
	if (!bOpen)
	{
		return;
	}
	bOpen = false;
	if (FImGuiModule::IsAvailable())
	{
		FImGuiModule::Get().RemoveImGuiDelegate(DrawHandle);
	}
	DrawHandle.Reset();
	if (GEngine != nullptr)
	{
		GEngine->bEnableOnScreenDebugMessages = bHadOnScreenMessages;
		GEngine->bSuppressMapWarnings = !bHadMapWarnings;
	}
	SetGameInput(false);
	if (UWorld* World = GetWorld())
	{
		if (APlayerController* PC = World->GetFirstPlayerController())
		{
			PC->SetViewTarget(PreviousViewTarget != nullptr ? PreviousViewTarget.Get() : PC->GetPawn());
		}
	}
	if (EditorCamera != nullptr)
	{
		EditorCamera->Destroy();
	}
	EditorCamera = nullptr;
	DestroyGameGizmos();
	PreviousViewTarget = nullptr;
	Editor.Reset();
	Model.Reset();
}

void UA2LevelEditorSubsystem::SetGameInput(bool bEditor)
{
	if (FImGuiModule::IsAvailable())
	{
		FImGuiModuleProperties& Properties = FImGuiModule::Get().GetProperties();
		Properties.SetInputEnabled(bEditor);
		Properties.SetKeyboardNavigationEnabled(false);
		Properties.SetMouseInputShared(false);
		Properties.SetKeyboardInputShared(!bEditor);
		Properties.SetGamepadInputShared(!bEditor);
	}
	if (UWorld* World = GetWorld())
	{
		if (APlayerController* PC = World->GetFirstPlayerController())
		{
			PC->bShowMouseCursor = bEditor;
			PC->bEnableClickEvents = bEditor;
			PC->bEnableMouseOverEvents = bEditor;
		}
	}
}

// Prefab thumbnails: each definition's settings AssetTexture (autogenerated icon or hand-made texture), registered with the ImGui module
// as "LE_Asset_" + UniqueID, as shipping's USandboxEngine::SetupPrefabTypes did for the level editor UI.
void UA2LevelEditorSubsystem::RegisterIcons()
{
	if (!IconIds.IsEmpty() || Model == nullptr || Model->GetEngine() == nullptr)
	{
		return;
	}
	for (const TPair<FName, TObjectPtr<UObjectPrefabDefinition>>& Pair : Model->GetEngine()->prefabTypes)
	{
		const UObjectPrefabDefinition* Definition = Pair.Value.Get();
		UTexture* Texture = Definition != nullptr && Definition->Settings != nullptr ? Definition->Settings->AssetTexture.Get() : nullptr;
		if (Texture == nullptr)
		{
			continue;
		}
		const FImGuiTextureHandle Handle = FImGuiModule::Get().RegisterTexture(FName(*(TEXT("LE_Asset_") + Pair.Key.ToString())), Texture);
		if (Handle.IsValid())
		{
			IconIds.Add(Pair.Key.ToString(), (void*)Handle.GetTextureId());
			IconTextures.Add(Texture);
		}
	}
	UE_LOG(LogA2LevelEditor, Log, TEXT("Level editor: %d prefab icons"), IconIds.Num());
}

bool UA2LevelEditorSubsystem::ProjectToCanvas(const FVector& World, float& OutX, float& OutY) const
{
	UWorld* W = GetWorld();
	APlayerController* PC = W != nullptr ? W->GetFirstPlayerController() : nullptr;
	FVector2D Screen;
	if (PC == nullptr || GEngine == nullptr || GEngine->GameViewport == nullptr || !PC->ProjectWorldLocationToScreen(World, Screen, false))
	{
		return false;
	}
	// behind the camera -> not visible
	if (PC->PlayerCameraManager != nullptr && FVector::DotProduct(World - PC->PlayerCameraManager->GetCameraLocation(), PC->PlayerCameraManager->GetCameraRotation().Vector()) < 1.0)
	{
		return false;
	}
	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	const ImVec2 Display = ImGui::GetIO().DisplaySize; // the ImGui canvas covers the game viewport
	OutX = (float)(Screen.X * (ViewportSize.X > 0 ? Display.x / ViewportSize.X : 1.0));
	OutY = (float)(Screen.Y * (ViewportSize.Y > 0 ? Display.y / ViewportSize.Y : 1.0));
	return true;
}

bool UA2LevelEditorSubsystem::CanvasToViewport(float X, float Y, FVector2D& OutViewport) const
{
	if (GEngine == nullptr || GEngine->GameViewport == nullptr)
	{
		return false;
	}
	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	const ImVec2 Display = ImGui::GetIO().DisplaySize;
	OutViewport = FVector2D(Display.x > 0 ? X * ViewportSize.X / Display.x : X, Display.y > 0 ? Y * ViewportSize.Y / Display.y : Y);
	return true;
}

void UA2LevelEditorSubsystem::Tick(float DeltaTime)
{
	UWorld* World = GetWorld();
	APlayerController* PC = World != nullptr ? World->GetFirstPlayerController() : nullptr;
	if (bCloseRequested)
	{
		bCloseRequested = false;
		Close();
	}
	if (PC != nullptr && PC->WasInputKeyJustPressed(EKeys::F8))
	{
		Toggle();
	}
	// -A2LevelEditor on the command line: open as soon as a gamemode with a level folder is loaded (desktop editing sessions)
	if (!bLoggedFirstTick)
	{
		bLoggedFirstTick = true;
		UE_LOG(LogA2LevelEditor, Log, TEXT("A2 level editor ticking (player controller %d)"), PC != nullptr);
	}
	if (!bOpen && !bAutoOpenDone && PC != nullptr && FParse::Param(FCommandLine::Get(), TEXT("A2LevelEditor")))
	{
		UGamemodesManager* Gamemodes = World->GetSubsystem<UGamemodesManager>();
		bool bReady = false;
		for (ULoadedGameMode* Loaded : Gamemodes != nullptr ? Gamemodes->loadedGamemodes : TArray<TObjectPtr<ULoadedGameMode>>())
		{
			bReady |= Loaded != nullptr && !Loaded->ProjectFolder.IsEmpty() && Loaded->AttachedSlot != nullptr;
		}
		AutoOpenWait += (float)FApp::GetDeltaTime(); // real time: the game world is paused without a worn headset (DeltaTime 0)
		if (bReady && AutoOpenWait > 3.f)
		{
			bAutoOpenDone = true;
			Open();
		}
		else if (AutoOpenWait > 180.f)
		{
			bAutoOpenDone = true;
			UE_LOG(LogA2LevelEditor, Warning, TEXT("-A2LevelEditor: no attached gamemode with a level folder after 180 s (%d loaded)"),
				Gamemodes != nullptr ? Gamemodes->loadedGamemodes.Num() : -1);
			for (ULoadedGameMode* Loaded : Gamemodes != nullptr ? Gamemodes->loadedGamemodes : TArray<TObjectPtr<ULoadedGameMode>>())
			{
				if (Loaded != nullptr)
				{
					UE_LOG(LogA2LevelEditor, Warning, TEXT("  gamemode '%s' slot '%s' folder '%s' attached %d"), *Loaded->GamemodeName, *Loaded->SlotIDString,
						*Loaded->ProjectFolder, Loaded->AttachedSlot != nullptr);
				}
			}
		}
	}
	if (!bOpen)
	{
		return;
	}
	PendingDeltaTime = (float)FApp::GetDeltaTime(); // real time, also while the game is paused
	// gamemodes keep attaching for a minute after the map loads (and slots swap them): keep the Gamemodes panel current
	GamemodeRefreshWait -= PendingDeltaTime;
	if (GamemodeRefreshWait <= 0.f && Model.IsValid())
	{
		GamemodeRefreshWait = 1.f;
		Model->RefreshGamemodes();
	}
	// -A2LevelEditorSelfTest: run the self test once the gamemodes have had time to attach
	static bool bAutoSelfTestDone = false;
	if (!bAutoSelfTestDone && FParse::Param(FCommandLine::Get(), TEXT("A2LevelEditorSelfTest")))
	{
		static float SelfTestWait = 0.f;
		SelfTestWait += PendingDeltaTime;
		if (SelfTestWait > 60.f)
		{
			bAutoSelfTestDone = true;
			RunSelfTest();
		}
	}
	// the UI camera drives the editor camera
	if (EditorCamera != nullptr && Editor != nullptr)
	{
		double Pos[3], Yaw, Pitch;
		Editor->GetCamera(Pos, Yaw, Pitch);
		EditorCamera->SetActorLocationAndRotation(FVector(Pos[0], Pos[1], Pos[2]), FRotator(Pitch, Yaw, 0.0));
	}
}

// the module's world delegate: runs inside this world's ImGui frame
void UA2LevelEditorSubsystem::Draw()
{
	if (!bOpen || Editor == nullptr)
	{
		return;
	}
	if (!bStyled)
	{
		A2EditorUI::ApplyStyle();
		ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
		bStyled = true;
	}
	Editor->Draw(PendingDeltaTime > 0.f ? PendingDeltaTime : 1.f / 60.f);
	if (SelfTestStep >= 0)
	{
		StepSelfTest();
	}
	bCloseRequested |= Editor->WantsQuit(); // closed from Tick (not while the module broadcasts this delegate)
}

// ---------------------------------------------------------------- self test (no mouse needed: drives the same model / hooks the UI uses)
void UA2LevelEditorSubsystem::RunSelfTest()
{
	if (!bOpen)
	{
		Open();
	}
	if (!bOpen || !Model.IsValid() || !Editor.IsValid())
	{
		UE_LOG(LogA2LevelEditor, Warning, TEXT("SelfTest: the editor could not open"));
		return;
	}
	UE_LOG(LogA2LevelEditor, Log, TEXT("SelfTest: start"));
	SelfTestStep = 0;
	SelfTestFrames = 0;
}

void UA2LevelEditorSubsystem::StepSelfTest()
{
	auto Report = [](bool bPass, const FString& What) { UE_LOG(LogA2LevelEditor, Log, TEXT("SelfTest: %s %s"), bPass ? TEXT("PASS") : TEXT("FAIL"), *What); };
	auto FindObject = [this](const std::string& Id) -> EditorObject*
	{
		for (EditorObject& Object : Model->GetObjects()) { if (Object.Id == Id) return &Object; }
		return nullptr;
	};
	++SelfTestFrames;
	switch (SelfTestStep)
	{
	case 0:
	{
		Model->RefreshGamemodes();
		Report(Model->GetGamemodes().size() > 2, FString::Printf(TEXT("gamemodes listed: %d (current %s)"), (int32)Model->GetGamemodes().size(),
			UTF8_TO_TCHAR(Model->GetCurrentGamemode().c_str())));
		// the pick target: the first object with a visible, collidable actor
		SelfTestTarget.Reset();
		for (const EditorObject& Object : Model->GetObjects())
		{
			UPrefabComponent* Prefab = Model->FindPrefab(Object.Id);
			if (Prefab == nullptr || Prefab->actor == nullptr || Prefab->actor->IsHidden())
			{
				continue;
			}
			FVector Origin, Extent;
			Prefab->actor->GetActorBounds(true, Origin, Extent, false);
			if (Extent.GetMax() < 20.0 || Extent.GetMax() > 2000.0)
			{
				continue;
			}
			double LW[3];
			Model->LocalToWorld(Object.Position, LW);
			const double Error = FVector::Dist(FVector(LW[0], LW[1], LW[2]), Prefab->actor->GetActorLocation());
			Report(Error < 1.0, FString::Printf(TEXT("data position -> world matches the actor of %s (error %.2f cm)"), UTF8_TO_TCHAR(Object.Name.c_str()), Error));
			SelfTestTarget = UTF8_TO_TCHAR(Object.Id.c_str());
			const double Back = Extent.GetMax() * 3.0 + 300.0;
			const double Pos[3] = { Origin.X - Back, Origin.Y, Origin.Z };
			Editor->SetCamera(Pos, 0.0, 0.0);
			break;
		}
		Report(!SelfTestTarget.IsEmpty(), TEXT("found an object with a spawned actor"));
		SelfTestStep = SelfTestTarget.IsEmpty() ? 2 : 1;
		SelfTestFrames = 0;
		break;
	}
	case 1:
		if (SelfTestFrames < 5)
		{
			break; // the editor camera follows the UI camera in Tick
		}
		{
			const std::string Id = TCHAR_TO_UTF8(*SelfTestTarget);
			UPrefabComponent* Prefab = Model->FindPrefab(Id);
			FVector Origin, Extent;
			Prefab->actor->GetActorBounds(true, Origin, Extent, false);
			float X = 0.f, Y = 0.f;
			const bool bProjected = ProjectToCanvas(Origin, X, Y);
			const std::string Picked = bProjected && Editor->PickHook ? Editor->PickHook(X, Y) : std::string();
			Report(Picked == Id, FString::Printf(TEXT("click-pick at (%.0f, %.0f) selects %s (got '%s')"), X, Y, *SelfTestTarget, UTF8_TO_TCHAR(Picked.c_str())));
		}
		SelfTestStep = 2;
		SelfTestFrames = 0;
		break;
	case 2:
	{
		// spawn a prefab the game knows, 1000 cm in front of the camera (as double-clicking an asset tile does)
		const EditorAsset* Asset = nullptr;
		for (const EditorAsset& Candidate : Model->GetAssets())
		{
			if (Candidate.Category == "Prefabs" && Model->GetEngine() != nullptr && Model->GetEngine()->prefabTypes.Contains(FName(Candidate.Name.c_str())))
			{
				Asset = &Candidate;
				if (Candidate.Name.find("Cube") != std::string::npos || Candidate.Name.find("Block") != std::string::npos)
				{
					break;
				}
			}
		}
		if (Asset == nullptr)
		{
			Report(false, TEXT("no spawnable prefab asset"));
			SelfTestStep = -1;
			break;
		}
		double CamPos[3], Yaw, Pitch;
		Editor->GetCamera(CamPos, Yaw, Pitch);
		const FVector Ahead = FVector(CamPos[0], CamPos[1], CamPos[2]) + FRotator(Pitch, Yaw, 0.0).Vector() * 1000.0;
		const double AheadW[3] = { Ahead.X, Ahead.Y, Ahead.Z };
		const std::string Id = Model->SpawnAsset(*Asset, Model->WorldToLocal(AheadW));
		UPrefabComponent* Prefab = Id.empty() ? nullptr : Model->FindPrefab(Id);
		const double Error = Prefab != nullptr && Prefab->actor != nullptr ? FVector::Dist(Prefab->actor->GetActorLocation(), Ahead) : -1.0;
		Report(Prefab != nullptr && Error >= 0.0 && Error < 1.0, FString::Printf(TEXT("spawn %s in front of the camera (actor %s, error %.2f cm)"),
			UTF8_TO_TCHAR(Asset->Name.c_str()), Prefab != nullptr ? *GetNameSafe(Prefab->actor) : TEXT("none"), Error));
		if (Prefab != nullptr && Prefab->actor != nullptr)
		{
			FVector Origin, Extent;
			Prefab->actor->GetActorBounds(false, Origin, Extent, true);
			Report(!Prefab->actor->IsHidden() && Extent.GetMax() > 1.0, FString::Printf(TEXT("spawned actor is visible (hidden %d, extent %s)"),
				Prefab->actor->IsHidden(), *Extent.ToCompactString()));
		}
		SelfTestTarget = UTF8_TO_TCHAR(Id.c_str());
		SelfTestStep = Id.empty() ? -1 : 3;
		SelfTestFrames = 0;
		break;
	}
	case 3:
	{
		const std::string Id = TCHAR_TO_UTF8(*SelfTestTarget);
		EditorObject* Object = FindObject(Id);
		UPrefabComponent* Prefab = Model->FindPrefab(Id);
		if (Object == nullptr || Prefab == nullptr || Prefab->actor == nullptr)
		{
			Report(false, TEXT("move: spawned object missing"));
			SelfTestStep = -1;
			break;
		}
		const FVector Before = Prefab->actor->GetActorLocation();
		EditorVec3 Moved = Object->Position;
		Moved.Z += 150.0;
		const EditorVec3 Rot = Object->Rotation, Scale = Object->Scale;
		Model->SetTransform(Id, Moved, Rot, Scale, "Move");
		const double Delta = FVector::Dist(Prefab->actor->GetActorLocation(), Before);
		Report(FMath::IsNearlyEqual(Delta, 150.0, 1.0), FString::Printf(TEXT("move +150 cm moves the actor (moved %.2f cm)"), Delta));
		SelfTestStep = 5;
		SelfTestFrames = 0;
		break;
	}
	case 4:
	{
		const std::string Id = TCHAR_TO_UTF8(*SelfTestTarget);
		Model->Undo(); // the server data edit
		Model->Undo(); // the script
		Model->Undo(); // the move
		Model->Undo(); // the spawn
		IFileManager::Get().Delete(*FPaths::Combine(UTF8_TO_TCHAR(Model->GetScriptsFolder().c_str()), TEXT("__selftest.luau")));
		UPrefabComponent* Prefab = Model->FindPrefab(Id);
		Report(FindObject(Id) == nullptr && (Prefab == nullptr || Prefab->actor == nullptr || !IsValid(Prefab->actor)),
			FString::Printf(TEXT("undo removes the spawned object (prefab still mapped %d)"), Prefab != nullptr));
		UE_LOG(LogA2LevelEditor, Log, TEXT("SelfTest: done"));
		SelfTestStep = -1;
		break;
	}
	case 5:
	{
		// add a user script: the object is respawned with the new component and its script component loads it
		const std::string Id = TCHAR_TO_UTF8(*SelfTestTarget);
		Model->WriteScript("__selftest.luau", "-- editor self test\nfunction BeginPlay()\nend\n");
		Model->SetObjectData(Id, "components", "{\"__selftest.luau\": {\"script\": \"__selftest.luau\", \"serverOnly\": false, \"props\": {\"speed\": 3}}}", "Add script");
		UPrefabComponent* Prefab = Model->FindPrefab(Id);
		const bool bRespawned = Prefab != nullptr && Prefab->actor != nullptr && IsValid(Prefab->actor);
		Report(bRespawned, TEXT("adding a script respawns the object"));
		Report(bRespawned && Prefab->scriptComponent != nullptr, FString::Printf(TEXT("the respawned object has a script component (%s)"),
			bRespawned && Prefab->scriptComponent != nullptr ? *Prefab->scriptComponent->FolderLocation : TEXT("none")));
		Model->RecompileScripts({ Id });
		SelfTestStep = 6;
		break;
	}
	case 6:
	{
		// server data edit: respawned with the new value in its net var data
		const std::string Id = TCHAR_TO_UTF8(*SelfTestTarget);
		Model->SetObjectData(Id, "serverData", "{\"default__isVisible\": true, \"selftestKey\": 7}", "Edit Server Data of");
		UPrefabComponent* Prefab = Model->FindPrefab(Id);
		bool bHasKey = false;
		if (Prefab != nullptr)
		{
			if (TOptional<FNetVarRef> ServerData = Prefab->RootRef.FindChild(FName(TEXT("serverData"))))
			{
				bHasKey = ServerData->FindChild(FName(TEXT("selftestKey"))).IsSet();
			}
		}
		Report(bHasKey, TEXT("server data edit reaches the live object's net vars"));
		SelfTestStep = 4;
		break;
	}
	default:
		SelfTestStep = -1;
		break;
	}
}

// ---- the game's gizmo actors -------------------------------------------------------------------------------------------------------------

namespace
{
	// LevelEditorConfiguration's PositionWidget / RotationWidget / ScaleWidget (the editor pawn's MainConfiguration when one is live, else
	// the A2LevelEditorConfiguration BP's defaults), falling back to the gizmo BPs it names
	UClass* GameGizmoClass(UWorld* World, int32 Mode)
	{
		const ULevelEditorConfiguration* Config = nullptr;
		if (ULevelEditorMinimalSubsystem* Minimal = World != nullptr ? World->GetSubsystem<ULevelEditorMinimalSubsystem>() : nullptr)
		{
			Config = Minimal->MainConfiguration;
		}
		if (Config == nullptr)
		{
			if (UClass* ConfigClass = LoadClass<ULevelEditorConfiguration>(nullptr, TEXT("/Game/A2/Core/Systems/A2LevelEditorConfiguration.A2LevelEditorConfiguration_C")))
			{
				Config = ConfigClass->GetDefaultObject<ULevelEditorConfiguration>();
			}
		}
		if (Config != nullptr)
		{
			UClass* FromConfig = Mode == 0 ? Config->PositionWidget.Get() : Mode == 1 ? Config->RotationWidget.Get() : Config->ScaleWidget.Get();
			if (FromConfig != nullptr)
			{
				return FromConfig;
			}
		}
		static const TCHAR* const Paths[3] = { TEXT("/Game/LocationGizmo.LocationGizmo_C"), TEXT("/Game/RotationGizmo.RotationGizmo_C"), TEXT("/Game/ScaleGizmo.ScaleGizmo_C") };
		return LoadClass<AActor>(nullptr, Paths[Mode]);
	}

	// mesh-local ray / box: entry distance along the (world) ray, or a negative value for a miss
	double RayBox(const FVector& O, const FVector& D, const FBox& Box)
	{
		double TMin = 0.0, TMax = TNumericLimits<double>::Max();
		for (int32 I = 0; I < 3; ++I)
		{
			if (FMath::Abs(D[I]) < UE_DOUBLE_SMALL_NUMBER)
			{
				if (O[I] < Box.Min[I] || O[I] > Box.Max[I]) return -1.0;
				continue;
			}
			double T0 = (Box.Min[I] - O[I]) / D[I], T1 = (Box.Max[I] - O[I]) / D[I];
			if (T0 > T1) Swap(T0, T1);
			TMin = FMath::Max(TMin, T0);
			TMax = FMath::Min(TMax, T1);
			if (TMin > TMax) return -1.0;
		}
		return TMin;
	}
}

UA2LevelEditorSubsystem::FGameGizmo* UA2LevelEditorSubsystem::EnsureGameGizmo(int32 Mode)
{
	if (Mode < 0 || Mode > 2)
	{
		return nullptr;
	}
	FGameGizmo& Gizmo = GameGizmos[Mode];
	if (Gizmo.Actor.IsValid() || Gizmo.bTried)
	{
		return Gizmo.Actor.IsValid() ? &Gizmo : nullptr;
	}
	Gizmo.bTried = true;
	UWorld* World = GetWorld();
	UClass* Class = GameGizmoClass(World, Mode);
	if (World == nullptr || Class == nullptr)
	{
		UE_LOG(LogA2LevelEditor, Warning, TEXT("LevelEditor: no gizmo class for mode %d, using the line gizmo"), Mode);
		return nullptr;
	}
	FActorSpawnParameters Params;
	Params.ObjectFlags |= RF_Transient;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor* Actor = World->SpawnActor<AActor>(Class, FTransform::Identity, Params);
	if (Actor == nullptr)
	{
		return nullptr;
	}
	Actor->SetActorEnableCollision(false); // picking is analytic; the gizmo must not block object picks or players
	Actor->SetActorHiddenInGame(true);
	// the BP's LevelEditorComponentSpawned hands its per-axis meshes to SetMembersInLESelectable, which tags them A2LE_Axis0/1/2
	if (UFunction* Spawned = Actor->FindFunction(TEXT("LevelEditorComponentSpawned")))
	{
		if (Spawned->ParmsSize == sizeof(UActorComponent*))
		{
			UActorComponent* Param = nullptr;
			Actor->ProcessEvent(Spawned, &Param);
		}
	}
	if (const FObjectProperty* Hovered = FindFProperty<FObjectProperty>(Actor->GetClass(), TEXT("HoveredMat")))
	{
		Gizmo.HoveredMaterial = Cast<UMaterialInterface>(Hovered->GetObjectPropertyValue_InContainer(Actor));
	}
	TInlineComponentArray<UStaticMeshComponent*> Meshes(Actor);
	bool bTagged = false;
	for (UStaticMeshComponent* Mesh : Meshes)
	{
		for (int32 Axis = 0; Axis < 3; ++Axis)
		{
			if (Mesh->ComponentHasTag(FName(*FString::Printf(TEXT("A2LE_Axis%d"), Axis))))
			{
				Gizmo.Axis[Axis].Add(Mesh);
				bTagged = true;
			}
		}
	}
	// untagged (the BP event did not run): classify by geometry in actor space (rings by their normal, arrows / handles by direction)
	if (!bTagged)
	{
		for (UStaticMeshComponent* Mesh : Meshes)
		{
			if (Mesh->GetStaticMesh() == nullptr) continue;
			const FBox Box = Mesh->GetStaticMesh()->GetBoundingBox().TransformBy(Mesh->GetComponentTransform());
			const FVector C = Box.GetCenter(), E = Box.GetExtent();
			int32 Axis = -1;
			if (Mode == 1)
			{
				Axis = E.X <= E.Y && E.X <= E.Z ? 0 : E.Y <= E.Z ? 1 : 2;
			}
			else
			{
				const FVector A = C.GetAbs();
				const int32 Best = A.X >= A.Y && A.X >= A.Z ? 0 : A.Y >= A.Z ? 1 : 2;
				const double Second = Best == 0 ? FMath::Max(A.Y, A.Z) : Best == 1 ? FMath::Max(A.X, A.Z) : FMath::Max(A.X, A.Y);
				if (A[Best] > 1.0 && Second < A[Best] * 0.5) Axis = Best; // plane / centre handles are skipped
			}
			if (Axis >= 0) Gizmo.Axis[Axis].Add(Mesh);
		}
	}
	FString Report;
	Gizmo.NativeRadius = 1.0;
	for (int32 Axis = 0; Axis < 3; ++Axis)
	{
		for (const TWeakObjectPtr<UStaticMeshComponent>& Mesh : Gizmo.Axis[Axis])
		{
			Report += FString::Printf(TEXT("%c:%s "), TEXT("XYZ")[Axis], *Mesh->GetName());
			Gizmo.OriginalMaterials.Add(Mesh, Mesh->GetMaterials());
			if (Mesh->GetStaticMesh() != nullptr)
			{
				const FBox Box = Mesh->GetStaticMesh()->GetBoundingBox().TransformBy(Mesh->GetComponentTransform());
				Gizmo.NativeRadius = FMath::Max(Gizmo.NativeRadius, FMath::Max(Box.Min.GetAbsMax(), Box.Max.GetAbsMax()));
			}
		}
	}
	UE_LOG(LogA2LevelEditor, Log, TEXT("LevelEditor: gizmo %s (%s, radius %.1f): %s"), *Class->GetName(), bTagged ? TEXT("BP axis lists") : TEXT("geometry"),
		Gizmo.NativeRadius, *Report);
	Gizmo.Actor = Actor;
	return &Gizmo;
}

void UA2LevelEditorSubsystem::UpdateGameGizmos(bool bVisible, int32 Mode, const FVector& Origin, const FVector Axes[3], int32 HighlightAxis)
{
	FGameGizmo* Shown = bVisible ? EnsureGameGizmo(Mode) : nullptr;
	VisibleGizmoMode = Shown != nullptr ? Mode : -1;
	for (int32 I = 0; I < 3; ++I)
	{
		if (GameGizmos[I].Actor.IsValid() && &GameGizmos[I] != Shown)
		{
			GameGizmos[I].Actor->SetActorHiddenInGame(true);
		}
	}
	if (Shown == nullptr)
	{
		return;
	}
	AActor* Actor = Shown->Actor.Get();
	// constant on-screen size: ~12% of the view distance (90 degree FOV)
	UWorld* World = GetWorld();
	APlayerController* PC = World != nullptr ? World->GetFirstPlayerController() : nullptr;
	const FVector Eye = PC != nullptr && PC->PlayerCameraManager != nullptr ? PC->PlayerCameraManager->GetCameraLocation() : Origin - FVector(1000.0, 0.0, 0.0);
	const double Scale = FMath::Max(FVector::Dist(Eye, Origin) * 0.12 / Shown->NativeRadius, 0.001);
	const FRotator Rotation = FRotationMatrix::MakeFromXY(Axes[0], Axes[1]).Rotator();
	Actor->SetActorTransform(FTransform(Rotation, Origin, FVector(Scale)), false, nullptr, ETeleportType::TeleportPhysics);
	Actor->SetActorHiddenInGame(false);
	if (Shown->Highlighted != HighlightAxis)
	{
		Shown->Highlighted = HighlightAxis;
		for (int32 Axis = 0; Axis < 3; ++Axis)
		{
			for (const TWeakObjectPtr<UStaticMeshComponent>& Mesh : Shown->Axis[Axis])
			{
				const TArray<UMaterialInterface*>* Original = Shown->OriginalMaterials.Find(Mesh);
				if (!Mesh.IsValid() || Original == nullptr) continue;
				for (int32 Slot = 0; Slot < Original->Num(); ++Slot)
				{
					Mesh->SetMaterial(Slot, Axis == HighlightAxis && Shown->HoveredMaterial != nullptr ? Shown->HoveredMaterial : (*Original)[Slot]);
				}
			}
		}
	}
}

int32 UA2LevelEditorSubsystem::PickGameGizmoAxis(float X, float Y)
{
	FGameGizmo* Gizmo = VisibleGizmoMode >= 0 ? &GameGizmos[VisibleGizmoMode] : nullptr;
	UWorld* World = GetWorld();
	APlayerController* Player = World != nullptr ? World->GetFirstPlayerController() : nullptr;
	FVector2D ViewportPos;
	FVector Origin, Direction;
	if (Gizmo == nullptr || !Gizmo->Actor.IsValid() || Player == nullptr || !CanvasToViewport(X, Y, ViewportPos)
		|| !Player->DeprojectScreenPositionToWorld(ViewportPos.X, ViewportPos.Y, Origin, Direction))
	{
		return -1;
	}
	int32 BestAxis = -1;
	double BestT = TNumericLimits<double>::Max();
	for (int32 Axis = 0; Axis < 3; ++Axis)
	{
		for (const TWeakObjectPtr<UStaticMeshComponent>& Mesh : Gizmo->Axis[Axis])
		{
			if (!Mesh.IsValid() || Mesh->GetStaticMesh() == nullptr) continue;
			// in mesh space (the inverse keeps the ray parameter: world point = Origin + T * Direction)
			const FTransform& T = Mesh->GetComponentTransform();
			const FVector O = T.InverseTransformPosition(Origin), D = T.InverseTransformVector(Direction);
			FBox Box = Mesh->GetStaticMesh()->GetBoundingBox();
			const FVector Extent = Box.GetExtent();
			const double MinHalf = Extent.GetMax() * 0.08; // thin shafts get a usable thickness
			Box = FBox(Box.GetCenter() - Extent.ComponentMax(FVector(MinHalf)), Box.GetCenter() + Extent.ComponentMax(FVector(MinHalf)));
			double Hit = RayBox(O, D, Box);
			if (Hit < 0.0) continue;
			if (VisibleGizmoMode == 1)
			{
				// rings: the hit on the ring plane must lie on the band, not inside the disc
				const int32 N = Extent.X <= Extent.Y && Extent.X <= Extent.Z ? 0 : Extent.Y <= Extent.Z ? 1 : 2;
				if (FMath::Abs(D[N]) > UE_DOUBLE_SMALL_NUMBER)
				{
					const double TP = (Box.GetCenter()[N] - O[N]) / D[N];
					const FVector P = O + D * TP - Box.GetCenter();
					const int32 U = (N + 1) % 3, V = (N + 2) % 3;
					const double R = FMath::Sqrt(FMath::Square(P[U] / FMath::Max(Extent[U], 1e-3)) + FMath::Square(P[V] / FMath::Max(Extent[V], 1e-3)));
					if (R < 0.75 || R > 1.15) continue;
					Hit = TP;
				}
			}
			if (Hit < BestT)
			{
				BestT = Hit;
				BestAxis = Axis;
			}
		}
	}
	return BestAxis;
}

void UA2LevelEditorSubsystem::DestroyGameGizmos()
{
	for (FGameGizmo& Gizmo : GameGizmos)
	{
		if (Gizmo.Actor.IsValid())
		{
			Gizmo.Actor->Destroy();
		}
		Gizmo = FGameGizmo();
	}
	VisibleGizmoMode = -1;
}
