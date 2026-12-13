// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UA2CosmeticInterface.h"
#include "AA2RedCoinActor.generated.h"

class AA2RedCoinTimedQuestActor;
class AActor;
class UA2CosmeticLoadout;
class UA2SoundComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2RedCoinActor : public AActor, public IA2CosmeticInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	bool DoAnimate = false; // 0x02A3
	UPROPERTY(Transient)
	TObjectPtr<AA2RedCoinTimedQuestActor> TimedQuestActor; // 0x02A8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UA2CosmeticLoadout> CosmeticLoadout; // 0x02B0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> RedCoinSoundComponent; // 0x02B8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x02C0

	UFUNCTION(BlueprintPure, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout(); // thunk 0x1452dec70

	bool bCollectedByDisc = false; // shipping +0x2A0 (true: any ADiscEntity collects the coin; false: only the local player pawn)
	bool bShownInScene = false;   // shipping +0x2A1 (cleared when collected)
	bool bUsesSceneManager = false; // shipping +0x2A2 (drawn through the game-object scene manager instead of the mesh)
	bool bActive = false;          // shipping +0x2A4 (collectable; armed by the timed quest)
	// 0x145485e80: the coin stops being collectable: material off, hidden (or unregistered from the scene manager), overlap unbound
	void Collect();
	AA2RedCoinActor(); // 0x145453940
	UFUNCTION()
	void OnStaticMeshBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1452f6bd0
};
