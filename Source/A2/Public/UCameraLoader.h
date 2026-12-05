// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "InputCoreTypes.h"
#include "UCameraLoader.generated.h"

class ASpectatorCameraManagerPawn;
class UA2GameUserSettings;
class UDirectoryWatcher;
class ULuauScriptRunner;

// shipping size 0x358
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UCameraLoader : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UDirectoryWatcher>> ScriptDirectoryWatchers; // 0x00E0
	UPROPERTY()
	TArray<TObjectPtr<UDirectoryWatcher>> ConfigDirectoryWatchers; // 0x00F0
	UPROPERTY()
	TArray<FString> JustSavedConfigs; // 0x0100
	UPROPERTY()
	FString CurrentKeybindRemappingCamera; // 0x0150
	UPROPERTY()
	TObjectPtr<UA2GameUserSettings> GameUserSettings; // 0x0330
	UPROPERTY(EditAnywhere, Category="A2")
	FString rootFolder; // 0x0338
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<ASpectatorCameraManagerPawn> cameraManager; // 0x0348
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<ULuauScriptRunner> scriptRunner; // 0x0350

	UFUNCTION()
	void OnKeyPressed(const FKey& Key); // thunk 0x1453180a0


	UCameraLoader(); // 0x145455640 (default ctor: FObjectInitializer::Get)

	virtual void BeginPlay() override;                                       // slot 118, 0x14545b860
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x145461e50
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x145488910
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;   // slot 141, 0x14546f6e0

protected:
	// non-reflected (shipping offsets). +0xA8: TArray of 0x90-byte loaded-camera entries (keybind at +0, FString +0x18 camera name,
	// FString +0x58, Luau ref +0x68, component +0x78 whose owner is destroyed on EndPlay, FString +0x80). TODO(ida 0x145454d80 / 0x1453149c0): type.
	class APlayerController* PlayerController = nullptr; // +0xB8 (GetFirstPlayerController in BeginPlay)
	// +0xC0 / +0xD0: two delegates unbound by OnComponentDestroyed. TODO: types.
	FString UserCamerasDirectory;      // +0x110 <UserDir>/Another-Axiom/A2/Cameras
	FString DevCamerasScriptDirectory; // +0x120 <ProjectContentDir>/Scripts/DevCameras
	FString CamerasScriptDirectory;    // +0x130 <ProjectContentDir>/Scripts/Cameras
	TArray<FString> CameraDirectories; // +0x140 { UserCamerasDirectory, CamerasScriptDirectory }
	bool bUnknown_0x160 = false;       // +0x160 TODO: purpose
	// +0x168..+0x32F: Luau-side state constructed by 0x1445e59c0. TODO(ida 0x1445e59c0): type.
};
