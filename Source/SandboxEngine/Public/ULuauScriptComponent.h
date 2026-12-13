// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "ULuauScriptRunner.h"
#include "ULuauScriptComponent.generated.h"

class UPrefabComponent;


// shipping size 0x200
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ULuauScriptComponent : public ULuauScriptRunner
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<FName> luaScriptNames; // 0x01B0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<FBindableEventDef> bindableEventDefs; // 0x01C0

	ULuauScriptComponent();

	// Loads the prefab's script components (data "components": script file under FolderLocation, the External Definitions rewritten into
	// globals 0x1446f21d0, Gamemode = the gamemode's GamemodeState API). Server-only components are skipped on clients.
	void LoadPrefabScripts(UPrefabComponent* Prefab);
	// The PreLoad / PostLoad hook of a prefab script (0x14471af30 -> 0x1447191c0): every external definition of the script ("references"
	// blob: name -> prefab id + component key) is set to the referenced Luau behavior, and "props" gets the component's property values.
	void BindExternalReferences(UPrefabComponent* Prefab);
	// Calls the global function Name (no arguments) in every loaded script ("BeginPlay", 0x14470ec00).
	void CallScriptFunction(const char* Name);

};
