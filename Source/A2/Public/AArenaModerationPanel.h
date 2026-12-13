// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "ULuauPlugin.h"
#include "AArenaModerationPanel.generated.h"

class AActor;
class AModuleSlot;
class AVRPawn;
class UA2GameInstance;
class UBoxComponent;
class UMaterialInstance;
class UModerationPanelWidget;
class UPrefabComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;
class UTicketHolder;
class UWidgetComponent;

// shipping size 0x360
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AArenaModerationPanel : public AActor, public ILuauPlugin
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UA2GameInstance> GameInstance; // 0x02A0
	UPROPERTY()
	TArray<TObjectPtr<AVRPawn>> PawnList; // 0x02B8
	UPROPERTY()
	TArray<FString> PlayerNameList; // 0x02C8
	UPROPERTY()
	TObjectPtr<AModuleSlot> ModuleSlot; // 0x02E0
	UPROPERTY()
	TObjectPtr<AVRPawn> SavedPawn; // 0x02E8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPrefabComponent> ObjectPrefabComp; // 0x02F0
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> LoadingBar; // 0x02F8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstance> ParentMaterial; // 0x0300
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> HandPrintIconMesh; // 0x0308
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> ScoreboardMesh; // 0x0310
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> HandScannerCollider; // 0x0318
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> ProximityCollider; // 0x0320
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> WidgetComponent; // 0x0328
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UModerationPanelWidget> ModerationPanelWidget; // 0x0330

	UFUNCTION()
	void HandScannerEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14530a160
	UFUNCTION()
	void HandScannerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14530a2c0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void PlayLockSound();
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateVerifiedTicketHolders(const TArray<TScriptInterface<ITicketHolder>>& VerifiedTicketHolders); // thunk 0x14530ab70


protected:
	TArray<TScriptInterface<ITicketHolder>> LastVerifiedTicketHolders; // shipping +0x350 (non-reflected), last list passed to UpdateVerifiedTicketHolders
	void OnHandScannerOverlap(AActor* OtherActor); // shared body 0x1453a27a0 (both overlap thunks call it: identical-code folding)

	// 0x14538f4e0 (body of the prefab OnBindGameData lambda): module slot from the prefab's gamemode, and the module state's verified
	// ticket holder list routed to UpdateVerifiedTicketHolders.
	void BindModuleState();
	// Non-reflected members (shipping offsets; ctor 0x1453890a0 defaults).
	FDelegateHandle VerifiedTicketHoldersHandle; // +0x2D8
	float Unknown2A8 = 0.1f;                    // +0x2A8 (ctor only; use unknown)
	float LoadingPercent = 1.0f;                // +0x2AC (LoadingBar material "Percent"; 0 = unlocked)
	bool bPanelUnlocked = true;                 // +0x2B0 (set when the scan completes, cleared when the panel relocks)
	FDelegateHandle BindGameDataHandle;         // +0x340
	FDelegateHandle UnbindNetVarsHandle;        // +0x348

public:
	virtual void BeginPlay() override;                                       // slot 114, 0x145393780
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x14539e750
	virtual void Tick(float DeltaSeconds) override;                          // slot 158, 0x1453c5090

protected:

	AArenaModerationPanel(); // 0x1453890a0
};
