// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "ULuauScriptRunner.h"
#include "ULuauScriptComponent.generated.h"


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

};
