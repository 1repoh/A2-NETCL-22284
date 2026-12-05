// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "ATeamDisplay.generated.h"

class AActor;
class ATicketManager;
class UAxTextRenderComponent;
class ULuauVM;
class UPrefabComponent;

// shipping size 0x380
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ATeamDisplay : public AActor, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UPrefabComponent> ObjectPrefabComp; // 0x02E0
	UPROPERTY()
	TObjectPtr<ATicketManager> TicketManager; // 0x02F8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> DisplayText; // 0x0300
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> TeamNameText; // 0x0308
	UPROPERTY()
	TObjectPtr<AActor> TeamDisplay; // 0x0310
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamIndex = 0; // 0x0378

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x14534d900
	UFUNCTION()
	void UpdateColors(); // thunk 0x1453563c0


	ATeamDisplay(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override; // 0x145395180
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x14539eb80
};
