// NOTE(Theo): NOT COMPLETE (Luau VM calls in BindLuauClasses 0x14545bcd0 are TODO) - unmarked; Do NOT regen.
// NOTE: Done: InitializeComponent (slot 116, 0x14546a650); BindLuauClasses (0x14545bcd0) control flow with the Luau VM calls as TODO.
// NOTE:   BeginPlay (118) / TickComponent (121) are shared Super jump thunks. ctor not decompiled (inlined in the ictor).
// NOTE: Findings: AActor vtable slot 222 (+0x6F0) = FindComponentByClass.
#include "ULuauCameraPlugin.h"
#include "UCameraLoader.h"
#include "GameFramework/Actor.h"

// slot 116, shipping 0x14546a650
void ULuauCameraPlugin::InitializeComponent()
{
	Super::InitializeComponent();
	CameraLoader = Cast<UCameraLoader>(GetOwner()->FindComponentByClass(UCameraLoader::StaticClass()));
}

// native thunk 0x14532c010, impl 0x14545bcd0
void ULuauCameraPlugin::BindLuauClasses(ULuauVM* luauVM)
{
	// TODO(ida 0x14545bcd0): on the VM's lua_State (luauVM +0x458): lua_getfield(L, LUA_GLOBALSINDEX, "_G") (0x144627770),
	//   create/get the class table "Camera" under it and register the camera API (0x145452920), then pop both temporary stack
	//   slots (0x144627a50 / 0x1446277b0). Needs the Luau binding layer.
}
