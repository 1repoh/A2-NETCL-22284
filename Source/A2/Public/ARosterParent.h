// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "Engine/TimerHandle.h"
#include "GameFramework/Actor.h"
#include "ARosterParent.generated.h"

class AActor;
class UBoxComponent;
class UPrimitiveComponent;
class URosterUI;
class UWidgetComponent;

// shipping size 0x2F8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ARosterParent : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FTimerHandle RefreshTimerHandle; // 0x0298
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString MapArea; // 0x02A0
	UPROPERTY()
	uint32 PlayerCount = 0; // 0x02B0
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> RosterUIComponent; // 0x02B8
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<URosterUI> RosterUIParent; // 0x02C0
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString PlayerNames; // 0x02C8
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString ZoneNames; // 0x02D8
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> Bounds; // 0x02E8
	UPROPERTY()
	bool bAllowTick = false; // 0x02F0

	ARosterParent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453399d0
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145339c30
	UFUNCTION()
	void RosterSetup(); // thunk 0x14533a010
	UFUNCTION()
	void SetRoster(); // thunk 0x14533a7e0
};
