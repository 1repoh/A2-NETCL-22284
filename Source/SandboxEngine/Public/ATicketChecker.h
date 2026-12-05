// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "ATicketChecker.generated.h"

class AActor;
class ULuauScriptComponent;
class UPrefabComponent;

// shipping size 0x348
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ATicketChecker : public AActor, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UPrefabComponent> objectPrefabComponent; // 0x02C0
	UPROPERTY()
	TObjectPtr<AActor> ticketChecker; // 0x02D0
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> luauComp; // 0x0338
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 teamColorIndex = 0; // 0x0340

	virtual void BeginPlay() override;
};
