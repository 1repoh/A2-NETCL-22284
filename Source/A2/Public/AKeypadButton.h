// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AKeypadButton.generated.h"

class AActor;
class UAxTextRenderComponent;
class UMaterial;
class UMaterialInterface;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x340
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AKeypadButton : public AActor
{
	GENERATED_BODY()

public:
	AKeypadButton(); // shipping 0x14540aeb0 (ictor 0x14532a790)

	virtual void BeginPlay() override; // slot 114, 0x145416c10
	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x145445130

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBlueprintOnButtonPressDelegate, const FString&, ButtonName);
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> buttonMesh; // 0x0298
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> buttonRoot; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> buttonText; // 0x02A8
	UPROPERTY(BlueprintAssignable)
	FBlueprintOnButtonPressDelegate OnButtonBlueprintPressEvent; // 0x02D0
	UPROPERTY(BlueprintAssignable)
	FBlueprintOnButtonPressDelegate OnLocalBlueprintButtonPressEvent; // 0x02E0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TEnumAsByte<EAxKeypadButtonState::Type> ButtonState; // 0x02F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterial> OnMaterial; // 0x02F8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInterface> OffMaterial; // 0x0300
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldRegisterWithBatchRenderer = false; // 0x0308

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void EndCooldown();
	UFUNCTION(BlueprintPure, Category="A2")
	TEnumAsByte<EAxKeypadButtonState::Type> GetButtonState() const; // thunk 0x14532c0d0
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetButtonText() const; // thunk 0x14532c110
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetCallbackText() const; // thunk 0x14532c150
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14532c420
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14532c9b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetButtonColor(UMaterial* onMat); // thunk 0x14532ce70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetButtonText(const FString& text); // thunk 0x14532cf00
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCallbackText(const FString& text); // thunk 0x14532cfa0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void StartOnCooldown(float cdLength);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void StartOnCooldownServer(float cdLength);

	// Non-reflected members (shipping offsets). Delegate names are guesses.
	DECLARE_DELEGATE_OneParam(FOnKeypadButtonPressedNative, const FString&);
	FOnKeypadButtonPressedNative OnButtonPressedNative; // shipping +0x2B0
	FOnKeypadButtonPressedNative OnLocalButtonPressedNative; // shipping +0x2C0 (AKeypadParent binds HandleButtonPressed)
	float LastPressTime = 0.f; // shipping +0x310
	FString ButtonTextString; // shipping +0x320
	FString CallbackText; // shipping +0x330
	bool bRegisteredWithBatchRenderer = false; // shipping +0x30C (name is a guess)
	int32 UnknownInt318 = 250; // shipping +0x318 (ctor default only; use unknown)
	float ButtonCullDistance = 3000.f; // shipping +0x31C (applied in BeginPlay; name is a guess)

	// 0x14547bbb0: registers with the game state's batch renderer (true when a renderer accepted the button)
	bool RegisterWithBatchRenderer();
};
