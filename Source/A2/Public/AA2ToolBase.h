// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/TimerHandle.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "UObject/NoExportTypes.h"
#include "AA2ToolBase.generated.h"

class AVRPawn;
class UA2ToolSpawnerKioskComponent;
class UGrabComponent;
class UGrabbableComponent;
class UPrimitiveComponent;
class UPropMovementComponent;

// shipping size 0x300
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2ToolBase : public AActor
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FDelegateTriggerAction, AVRPawn*, OwnerPawn, UGrabComponent*, Grabber, bool, ActionState, EControllerHand, Hand);
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateTriggerAction OnTriggerAction; // 0x0298
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> GrabbableComponent; // 0x02A8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UPrimitiveComponent> SphereComponent; // 0x02B0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UPropMovementComponent> PropMovement; // 0x02B8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AVRPawn> HoldingPawn; // 0x02C0
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2ToolSpawnerKioskComponent> ToolKiosk; // 0x02C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ReturnToKioskDelay = 0.f; // 0x02D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ReturnToKioskPawnDistance = 0.f; // 0x02D4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ReturnToKioskDelayLimit = 0.f; // 0x02D8
	UPROPERTY()
	float ReturnToKioskDelayTotal = 0.f; // 0x02DC
	UPROPERTY()
	FTimerHandle ReturnToKioskTimer; // 0x02E0
	UPROPERTY(ReplicatedUsing=OnRep_ActiveGrabComponent, Instanced)
	TObjectPtr<UGrabComponent> ActiveGrabComponent; // 0x02E8
	UPROPERTY()
	bool bTriggerInputPressed = false; // 0x02F8

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void CheckReturnToKiosk(); // thunk 0x145303600
	UFUNCTION(BlueprintPure, Category="A2")
	UGrabComponent* GetActiveGrabComponent() const; // thunk 0x145303760
	UFUNCTION(BlueprintPure, Category="A2")
	AVRPawn* GetVRPawn() const; // thunk 0x145303b20
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsGrabbed() const; // thunk 0x145303bd0
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ToolTaken(); // thunk 0x1434ab040
	UFUNCTION()
	virtual void OnGrabbed(UGrabComponent* GrabComponent); // thunk 0x145303d60 (vtable slot 234)
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnOwnerComponentChanged();
	UFUNCTION()
	virtual void OnReleased(UGrabComponent* GrabComponent); // thunk 0x145303ea0 (vtable slot 235)
	UFUNCTION()
	void OnRep_ActiveGrabComponent(); // thunk 0x145303f30
	UFUNCTION()
	virtual void OnThrown(UGrabComponent* GrabComponent, const FVector& ThrowVelocity, const FVector& ThrowAngularVelocity); // thunk 0x145304150 (vtable slot 236)
	UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category="A2")
	void Multicast_TriggerAction(AVRPawn* OwnerPawn, UGrabComponent* Grabber, bool ActionState, EControllerHand Hand); // thunk 0x145303c00
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHoldingPawn(AVRPawn* NewPawn); // thunk 0x145304750
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetToolKiosk(UA2ToolSpawnerKioskComponent* NewToolKiosk); // thunk 0x145304970
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void TriggerActionInBP(AVRPawn* OwnerPawn, UGrabComponent* Grabber, bool ActionState, EControllerHand Hand);

	// Constructor 0x145495740 (forwards its FObjectInitializer).
	AA2ToolBase(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override; // slot 114, 0x1454a0540
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x1454a9cc0
	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x14303e6e0 (Super only)
	virtual bool IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const override; // slot 160, 0x1454b3370

	// Game virtuals (vtable 0x1484b54b0): 227 Multicast_TriggerAction_Implementation, 228 Server_ToolTaken_Implementation,
	// 229 AttachToPawn, 230 HasActiveGrabComponent, 231 Unknown231, 232 OnTriggerPressed, 233 OnTriggerReleased,
	// 234 OnGrabbed, 235 OnReleased, 236 OnThrown.
	// Slot 229, 0x1454a02e0: called by UA2ToolSpawnerComponent on the spawned tool. Name from its log "Attaching to pawn (%s)".
	virtual void AttachToPawn();
	// Slot 230, 0x1454b3d00: IsValid(ActiveGrabComponent). Called by IsNetRelevantFor with the Super result (the base ignores it;
	// AA2TetherTool 0x1454b3cd0 stays relevant while its tether is attached and Super says relevant).
	virtual bool HasActiveGrabComponent(bool bSuperRelevant) const;
	// Slot 231, 0x140f9a580 (shared "return false" body); AA2TetherTool overrides it with "return bTetherAttached" (0x1454a29a0).
	// The real name is not recoverable: it is not a UFUNCTION and no code calls vtable +0x738 on a tool (all +0x738 call sites in
	// 0x145300000..0x145600000 checked: they are UPrimitiveComponent::SetCollisionProfileName or APlayerRenderer slot 231).
	// Name kept because AA2TetherTool overrides it under this name.
	virtual bool Unknown231() const;
	// Slots 232/233 (empty in the base, 0x140f9a450): called by Multicast_TriggerAction_Implementation on press/release.
	virtual void OnTriggerPressed();
	virtual void OnTriggerReleased();

protected:
	// Non-reflected members.
	UGrabComponent* LastRepGrabComponent = nullptr; // shipping +0x2F0 (last remotely-owned grabber seen by OnRep_ActiveGrabComponent)
	uint8 Unknown2F9 = 0;                           // shipping +0x2F9 (zeroed by the ctor, no other access found)
public:
	bool bHasHoldingPawn = false;                   // shipping +0x2FA (SetHoldingPawn bookkeeping; read by UA2ToolSpawnerKioskComponent::ReturnTool)
};
