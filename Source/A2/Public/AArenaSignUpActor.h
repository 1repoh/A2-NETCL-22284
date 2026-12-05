// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "AArenaSignUpActor.generated.h"

class AArenaSignUpDrone;
class ATeamDisplay;
class ATicketManager;
class AVRPawn;
class UArenaSignUpComponent;
class UAxTextRenderComponent;
class ULuauScriptComponent;
class UPrefabComponent;

// shipping size 0x2F8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AArenaSignUpActor : public AActor, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UPrefabComponent> ObjectPrefabComp; // 0x02C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> DisplayText; // 0x02C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TSubclassOf<AArenaSignUpDrone> DroneClass; // 0x02D0
	UPROPERTY(Instanced)
	TObjectPtr<UArenaSignUpComponent> ArenaSignUpComponent; // 0x02D8
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<ATeamDisplay> ArenaSignUpDisplay; // 0x02E0
	UPROPERTY()
	TObjectPtr<ATicketManager> TicketManager; // 0x02E8
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> luauComp; // 0x02F0

	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ClientRequestingTicket(AVRPawn* Pawn); // thunk 0x1453036d0
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ClientLeaving(AVRPawn* Pawn); // thunk 0x1439495c0

	AArenaSignUpActor(const FObjectInitializer& ObjectInitializer); // shipping 0x1453893b0
};
