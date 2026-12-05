// @reconstructed
// NOTE: partial (bin0 helper #2, 2026-12-05). done: ctor 0x145455640 (paths verified: sub_1411641E0 = FPlatformProcess::UserDir (FOLDERID_Documents),
// NOTE: sub_1411131A0 = FPaths::ProjectContentDir, sub_141101310 = FPaths::Combine), BeginPlay 0x14545b860 (except the scriptRunner lambda bind).
// NOTE: left: TickComponent 0x145488910 (5 fixed debug keys -> Luau world calls 0x1445c3fc0/0x1445c1040 on 0x1445be300(World); then per loaded
// NOTE: camera: key just pressed -> 0x1454cbde0(cameraManager?, entry+0x78, name, 0.5f, 0.5f, World); then the Luau "alwaysTick"/"tick" calls through
// NOTE: the raw Luau C API 0x1446277xx), EndPlay/OnComponentDestroyed (destroy each entry's component owner, empty the +0xA8 array;
// NOTE: OnComponentDestroyed also unbinds the +0xC0/+0xD0 delegates), OnKeyPressed 0x145470050 (remaps the key of the entry whose name ==
// NOTE: CurrentKeybindRemappingCamera). All need the 0x90-byte entry type (see header).
#include "UCameraLoader.h"
#include "UA2GameUserSettings.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformProcess.h"
#include "Misc/Paths.h"

UCameraLoader::UCameraLoader()
{
	UserCamerasDirectory = FPaths::Combine(FPlatformProcess::UserDir(), FString("Another-Axiom"), FString("A2"), FString("Cameras"));
	DevCamerasScriptDirectory = FPaths::Combine(FPaths::ProjectContentDir(), FString("Scripts"), FString("DevCameras"));
	CamerasScriptDirectory = FPaths::Combine(FPaths::ProjectContentDir(), FString("Scripts"), FString("Cameras"));
	CameraDirectories = { UserCamerasDirectory, CamerasScriptDirectory };
	CurrentKeybindRemappingCamera = FString("");
	bUnknown_0x160 = false;
	PrimaryComponentTick.bCanEverTick = true; // +0x42 |= 2
	PrimaryComponentTick.TickGroup = TG_PostPhysics; // +0x40 = 4
}

void UCameraLoader::BeginPlay()
{
	Super::BeginPlay();
	PlayerController = GetWorld()->GetFirstPlayerController();
	// TODO(ida 0x14545b860): scriptRunner's delegate at ULuauScriptRunner+0xB0 is (re)bound to a lambda capturing this
	// (functor delegate instance vtable 0x14856dec8; body = its Execute slot). Member not declared in ULuauScriptRunner yet.
	GameUserSettings = Cast<UA2GameUserSettings>(GEngine->GetGameUserSettings());
}

void UCameraLoader::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// TODO(ida 0x145461e50): for each +0xA8 entry: Entry.Component->GetOwner()->Destroy(); then empty the array.
	Super::EndPlay(EndPlayReason);
}

void UCameraLoader::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// TODO(ida 0x145488910): see NOTE at the top (debug keys + per-camera Luau tick).
}

void UCameraLoader::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	// TODO(ida 0x14546f6e0): same entry teardown as EndPlay, then unbind the delegates at +0xC0 and +0xD0.
	Super::OnComponentDestroyed(bDestroyingHierarchy);
}

// native thunk 0x1453180a0
void UCameraLoader::OnKeyPressed(const FKey& Key)
{
	// TODO(ida 0x145470050): remap the key of the +0xA8 entry whose name (FString +0x18) == CurrentKeybindRemappingCamera (needs the entry type).
}
