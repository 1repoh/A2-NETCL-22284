// A2 in-game level editor host (remake of the stripped /Script/AALevelEditor module): opens the shipping-styled ImGui editor over the
// running game, edits a loaded SandboxEngine gamemode live and saves its level.json.
//   Toggle: F8, or the console command "A2.LevelEditor"; -A2LevelEditor on the command line opens it once a gamemode is loaded.
//   Fly: hold the right mouse button in the viewport + WASD / QE, wheel = speed. Click to select (line trace), W / E / R gizmo modes.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "ImGuiDelegates.h"
#include "UA2LevelEditorSubsystem.generated.h"

class A2EditorUI;
class FLiveEditorModel;
class ACameraActor;
class AActor;
class UTexture;

UCLASS()
class AALEVELEDITOR_API UA2LevelEditorSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	UA2LevelEditorSubsystem();
	virtual ~UA2LevelEditorSubsystem() override;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual bool IsTickableWhenPaused() const override { return true; } // A2 pauses without a worn headset; the editor works regardless
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

	void Toggle();
	void Open();
	void Close();
	bool IsOpen() const { return bOpen; }
	// "A2.LevelEditor.SelfTest": spawn / pick / move / undo / delete without mouse input, results in the log (LevelEditor: ...)
	void RunSelfTest();

private:
	void Draw();
	void RegisterIcons();
	void SetGameInput(bool bEditor);
	bool ProjectToCanvas(const FVector& World, float& OutX, float& OutY) const;
	bool CanvasToViewport(float X, float Y, FVector2D& OutViewport) const;

	TSharedPtr<FLiveEditorModel> Model;
	TSharedPtr<A2EditorUI> Editor;
	FImGuiDelegateHandle DrawHandle;
	bool bOpen = false;
	bool bStyled = false;
	bool bCloseRequested = false;
	bool bAutoOpenDone = false;
	bool bLoggedFirstTick = false;
	bool bHadOnScreenMessages = true;
	bool bHadMapWarnings = true;
	float AutoOpenWait = 0.f;
	float PendingDeltaTime = 0.f;
	float GamemodeRefreshWait = 0.f;
	int32 SelfTestStep = -1;  // -1 = idle; runs inside the ImGui frame (the pick hook needs the canvas)
	int32 SelfTestFrames = 0;
	FString SelfTestTarget;   // editor object id the pick test aims at
	void StepSelfTest();

	// The game's own gizmo actors (LevelEditorConfiguration PositionWidget / RotationWidget / ScaleWidget = LocationGizmo / RotationGizmo /
	// ScaleGizmo BPs) render the transform gizmo; index = EGizmoMode (Position, Rotation, Scale). Plain C++ members: the actors are owned by
	// the world and only referenced weakly here.
	struct FGameGizmo
	{
		TWeakObjectPtr<AActor> Actor;
		TArray<TWeakObjectPtr<class UStaticMeshComponent>> Axis[3];
		TMap<TWeakObjectPtr<class UStaticMeshComponent>, TArray<class UMaterialInterface*>> OriginalMaterials;
		class UMaterialInterface* HoveredMaterial = nullptr;
		double NativeRadius = 100.0; // actor-space size at scale 1
		int32 Highlighted = -1;
		bool bTried = false;
	};
	FGameGizmo GameGizmos[3];
	FGameGizmo* EnsureGameGizmo(int32 Mode);
	void UpdateGameGizmos(bool bVisible, int32 Mode, const FVector& Origin, const FVector Axes[3], int32 HighlightAxis);
	int32 PickGameGizmoAxis(float X, float Y);
	void DestroyGameGizmos();
	int32 VisibleGizmoMode = -1;

	UPROPERTY()
	TObjectPtr<ACameraActor> EditorCamera;
	UPROPERTY()
	TObjectPtr<AActor> PreviousViewTarget;
	UPROPERTY()
	TArray<TObjectPtr<UTexture>> IconTextures;

	TMap<FString, void*> IconIds; // prefab UniqueID -> ImTextureID (FImGuiModule::RegisterTexture, "LE_Asset_" + UniqueID as shipping)
};
