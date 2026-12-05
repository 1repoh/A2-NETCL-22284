// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "ATackleballMatchmakingTerminal.generated.h"

class UStaticMeshComponent;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ATackleballMatchmakingTerminal : public AActor
{
	GENERATED_BODY()

public:
	// ctor 0x1453d7130 (default ctor: InternalConstructor 0x145341790 does not forward the initializer)
	ATackleballMatchmakingTerminal();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> TerminalMesh; // 0x0298
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> JoinQueueButton; // 0x02A0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> LeaveQueueButton; // 0x02A8

protected:
	virtual void BeginPlay() override; // slot 114, 0x143033410
};
