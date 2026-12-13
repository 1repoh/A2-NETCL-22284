// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "GameFramework/Actor.h"
#include "UA2OwningConnectionInterface.h"
#include "AA2TimedQuestActor.generated.h"

class AVRPawn;
class UA2GlyphMeshComponent;
class UA2QuestProgressComponent;
class UA2TimedQuestUserWidget;
class USceneComponent;
class UWidgetComponent;

// shipping size 0x330
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2TimedQuestActor : public AActor, public IA2OwningConnectionInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2TimedQuestUserWidget> Widget; // 0x02A0
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02A8
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UA2GlyphMeshComponent> GlyphMeshComponent; // 0x02B0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2QuestProgressComponent> QuestProgressComponent; // 0x02B8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> WidgetComponent; // 0x02C0
	UPROPERTY(ReplicatedUsing=OnRep_ActivePlayers, Transient)
	TArray<FA2TimedQuestActivePlayer> ActivePlayers; // 0x02C8
	UPROPERTY(Transient)
	FA2TimedQuestActivePlayer UniqueClient; // 0x0308

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category="A2")
	void CompleteQuestFromServerInteraction(AVRPawn* Pawn); // thunk 0x145303640
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void CompleteQuestFromUniqueClientInteraction(); // thunk 0x1434ab060
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void FailQuestFromServer(AVRPawn* Pawn); // thunk 0x1453036d0
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void FailQuestFromUniqueClient(); // thunk 0x1434ab080
	UFUNCTION()
	virtual void OnLocalQuestUpdated(const FAARuntimeQuestState& Quest); // thunk 0x145303df0
	UFUNCTION()
	void OnRep_ActivePlayers(const TArray<FA2TimedQuestActivePlayer>& OldActivePlayers); // thunk 0x145303f50
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTimerFromServerForUniqueClientInteraction(AVRPawn* Pawn); // thunk 0x145304b40
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTimerFromServerInteraction(AVRPawn* Pawn); // thunk 0x145304bd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTimerLocallyForUniqueClient(AVRPawn* Pawn, uint8 Argument); // thunk 0x145304c60
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void StopTimerFromUniqueClient(); // thunk 0x143d94bf0
	UFUNCTION()
	void TestUniqueClientInteraction(); // thunk 0x1453056b0

	// Game virtuals in shipping (vtable 0x1484b7798): 227 OnLocalQuestUpdated, 228 FailQuestFromServer,
	// 229 CompleteQuestFromUniqueClientInteraction, 230 FailQuestFromUniqueClient, 231 StopTimerFromUniqueClient, 232 TickUniqueClientTimer.
	AA2TimedQuestActor(const FObjectInitializer& ObjectInitializer); // 0x145453e60
	virtual void BeginPlay() override; // slot 114, 0x14545b280
	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x145486350
	// IA2OwningConnectionInterface (I-vtable +0x10 = 0x145472e00; +0x18 is not overridden)
	virtual void OnClientOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument) override;
	virtual void TickUniqueClientTimer(float DeltaSeconds); // slot 232, 0x14548aee0

protected:
	void TickServerTimers(float DeltaSeconds); // 0x14548a8a0
	void RefreshWidgetComponent(); // 0x14547b210
	FString GetPlayerNameForPawn(AVRPawn* Pawn) const; // 0x145468420

	FCriticalSection ActivePlayersLock; // shipping +0x2D8 (spin count 4000)
	bool bServerTimerRunning = false; // shipping +0x300
	bool bUniqueClientTimerRunning = false; // shipping +0x328
};
