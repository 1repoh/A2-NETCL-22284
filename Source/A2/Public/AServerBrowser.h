// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/TimerHandle.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "AServerBrowser.generated.h"

class AKeypadButton;
class UAxTextRenderComponent;
class UMaterial;
class UStaticMesh;

// shipping size 0x380
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AServerBrowser : public AActor, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// +0x298..+0x2B7 = IImGuiDebuggable base (0x20 bytes, I-side state modelled in UImGuiDebuggable.h).
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> HeaderTextRenderer; // 0x02B8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> ClientNetCLTextRenderer; // 0x02C0
	// Non-reflected (shipping offsets)
	int32 SearchChangelist = 0;                            // shipping +0x2C8
	bool bSearchSpecificChangelist = false;                // shipping +0x2CC
	uint8 Pad_02CD[0x3] = {};
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterial> OnMaterial; // 0x02D0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterial> OffMaterial; // 0x02D8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> buttonBaseMesh; // 0x02E0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<AKeypadButton>> Keys; // 0x02E8
	UPROPERTY(EditAnywhere, Category="A2")
	float stepDistance = 0.f; // 0x02F8
	uint8 Pad_02FC[0x4] = {};
	UPROPERTY()
	FTimerHandle SearchTimerHandle; // 0x0300
	FDelegateHandle AuthDelegateHandleA;                   // shipping +0x308 (UA2AuthSubsystem native delegate at +0x90 -> 0x145436d00)
	FDelegateHandle AuthDelegateHandleB;                   // shipping +0x310 (UA2AuthSubsystem native delegate at +0x40 -> 0x145434750)
	FDelegateHandle SessionSearchDelegateHandle;           // shipping +0x318 (UA2SessionSubsystem native delegate at +0x48 -> 0x14542bd70)
	TMap<FString, FA2SessionSearchResult> SessionsByButtonValue; // shipping +0x320
	float RefreshAccumulator = 0.f;                        // shipping +0x370
	UPROPERTY(EditAnywhere, Category="A2")
	float RefreshTiming = 0.f; // 0x0374

	UFUNCTION()
	void GetSearchResults(); // thunk 0x14533db70
	UFUNCTION()
	void HandleButtonPressed(const FString& buttonVal); // thunk 0x14533dcd0

	AServerBrowser();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

	bool bReadyToSearch = false;                           // shipping +0x378
	bool bSearchInProgress = false;                        // shipping +0x379

	void OnPlatformLoginComplete(bool bWasSuccess, const FString& Error); // 0x145436d00
	void OnEOSLoginComplete(bool bWasSuccess, const FString& Error);      // 0x145434750
	void OnSessionSearchComplete(bool bWasSuccessful, const TArray<FA2SessionSearchResult>& SearchResults); // 0x14542bd70
	uint8 Pad_037A[0x6] = {};
};
