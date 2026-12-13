// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UA2CosmeticInterface.h"
#include "UA2LODChild.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "APlayerRenderer.generated.h"

class AVRPawn;
class UA2AnimationSubsystem;
class UA2BatchableStaticMeshComponent;
class UA2CosmeticLoadout;
class UA2EntityRenderer;
class UA2LODComponent;
class UA2SoundComponent;
class UASimpleTimelineComponent;
class UAkAudioEvent;
class UAkRtpc;
class UAxTextRenderComponent;
class UHUDCanvas;
class ULuauVM;
class UMaterialInterface;
class UParticleSystemComponent;
class USceneComponent;
class USkeletalMesh;
class USkinnedAsset;
class UStaticMesh;
class UStaticMeshComponent;
class UTeamColors;
class UWidgetComponent;
class UWorld;

// shipping size 0xD60
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API APlayerRenderer : public AActor, public ILuauPlugin, public IA2LODChild, public IA2CosmeticInterface
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerRendererDelegate, bool, SkinnedAssetValid);
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> rootSceneComponent; // 0x02B8
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UA2EntityRenderer> entityRenderer; // 0x02C0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2BatchableStaticMeshComponent> RightRoller; // 0x02C8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2BatchableStaticMeshComponent> LeftRoller; // 0x02D0
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> HeartBallProxy; // 0x02E0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMaterialInterface> DefaultBallMaterial; // 0x0380
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> head; // 0x0388
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> lHand; // 0x0390
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> rHand; // 0x0398
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> lowerBody; // 0x03A0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	FVector LeftHandVelocity; // 0x03A8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	FVector rightHandVelocity; // 0x03C0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	FVector LeftHandOnlyVelocity; // 0x03D8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	FVector RightHandOnlyVelocity; // 0x03F0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	FVector LeftHandImpactImpulse; // 0x0408
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	FVector RightHandImpactImpulse; // 0x0420
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	float LowerBodyImpactForce = 0.f; // 0x0438
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USkeletalMesh> SkeletalMeshSimple; // 0x0440
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USkeletalMesh> FirstPersonSkeletalMeshSimple; // 0x0448
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USkeletalMesh> SkeletalMeshComplex; // 0x0450
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USkeletalMesh> FirstPersonSkeletalMeshComplex; // 0x0458
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float handGrabAnimDuration = 0.f; // 0x0460
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UASimpleTimelineComponent> lTrigTimeline; // 0x0468
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UASimpleTimelineComponent> rTrigTimeline; // 0x0470
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bDebugAnimData = false; // 0x047A
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UA2LODComponent> LODComponent; // 0x0480
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> NameTagText; // 0x0488
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> hudMeshParent; // 0x0490
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UStaticMesh> hudMesh; // 0x0498
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> HUDWidget; // 0x04A0
	UPROPERTY(Instanced)
	TObjectPtr<UHUDCanvas> hudCanvas; // 0x04A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FText speedometerText; // 0x04B0
	UPROPERTY(EditAnywhere, Category="A2")
	FString playerName; // 0x04C0
	UPROPERTY(EditAnywhere, Category="A2")
	FColor playerColor; // 0x04D0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isLocalPlayer = false; // 0x04D4
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	bool isLocalPlayerProxy = false; // 0x04D5
	UPROPERTY(Instanced)
	TObjectPtr<UTeamColors> teamColors; // 0x04D8
	UPROPERTY(EditAnywhere, Category="A2")
	bool BlinkEnable = false; // 0x04E0
	UPROPERTY(EditAnywhere, Category="A2")
	FFloatInterval BlinkDuration; // 0x04E4
	UPROPERTY(EditAnywhere, Category="A2")
	FFloatInterval BlinkDelay; // 0x04EC
	UPROPERTY(EditAnywhere, Category="A2")
	bool CommsVFXEnable = false; // 0x0500
	UPROPERTY(EditAnywhere, Category="A2")
	FName DefaultCosmeticMeshMetadata; // 0x0508
	UPROPERTY(EditAnywhere, Category="A2")
	float MaxRenderDistanceInMeters = 0.f; // 0x0510
	UPROPERTY(EditAnywhere, Category="A2")
	int32 MaxLODForCosmeticUpdate = 0; // 0x0514
	UPROPERTY(EditAnywhere, Category="A2")
	int32 MaxLODForVFXUpdate = 0; // 0x0518
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> leftHandSoundComponent; // 0x0520
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> rightHandSoundComponent; // 0x0528
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> headSoundComponent; // 0x0530
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> lowerBodySoundComponent; // 0x0538
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> assignedBodySoundComponent; // 0x0540
	UPROPERTY(BlueprintAssignable)
	FPlayerRendererDelegate OnPoseableMeshSkinnedAssetUpdated; // 0x05C8
	UPROPERTY(VisibleAnywhere, Category="A2")
	FVRControllerState currentControllerState; // 0x05E0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FReplicatedFrequentData LatestFreqData; // 0x06F0
	UPROPERTY(Transient)
	FA2PlayerCosmeticsFragment cachedCosmetics; // 0x0800
	UPROPERTY()
	TObjectPtr<AVRPawn> LinkedPawn; // 0x0960
	UPROPERTY(Transient)
	TObjectPtr<USkinnedAsset> CurrentSkinnedMesh; // 0x0968
	UPROPERTY(Transient)
	TObjectPtr<UA2AnimationSubsystem> AnimationSubsystem; // 0x0970
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FColor PartyColor; // 0x097C
	UPROPERTY()
	TObjectPtr<UA2CosmeticLoadout> CosmeticLoadout; // 0x0990
	UPROPERTY()
	TArray<FName> ItemIdsPerSlot; // 0x0998
	UPROPERTY()
	TArray<TObjectPtr<UA2BatchableStaticMeshComponent>> WearableComponentsPerSlot; // 0x09A8
	UPROPERTY()
	TArray<FName> SocketsPerSlot; // 0x09B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float BallHideTransitionTime = 0.f; // 0x09CC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float BallHideDelayAfterCollision = 0.f; // 0x09D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float BallShowDelayAfterGrip = 0.f; // 0x09D4
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerBigBoostAudioEvent; // 0x09D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerBigBoostAudioEvent; // 0x09E0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UParticleSystemComponent> LeftSlideBrakeSparksComponent; // 0x09E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerBrakingAudioEvent; // 0x09F0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UParticleSystemComponent> RightSlideBrakeSparksComponent; // 0x09F8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsSlideBrakeProperties SlideBrakeProperties; // 0x0A00
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerConveyorAudioEvent; // 0x0A58
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerConveyorAudioEvent; // 0x0A60
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerHandSlideRailAudioEvent; // 0x0A68
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerHandSlideRailAudioEvent; // 0x0A70
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerGrabEnemyAudioEvent; // 0x0A78
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerGrabGeoAudioEvent; // 0x0A80
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerGrabTeammateAudioEvent; // 0x0A88
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> LowerBodyImpact; // 0x0A90
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerBodyCollideAudioEvent; // 0x0AA0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerHeadImpactAudioEvent; // 0x0AA8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> PlayerHeadImpactSpeed; // 0x0AB0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerBodySlideAudioEvent; // 0x0AB8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerBodySlideAudioEvent; // 0x0AC0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsMeshProperties HandSlapMeshEffectProperties; // 0x0AD0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float HandSlapImpactMinimumImpulse = 0.f; // 0x0B60
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerPaddleAttackAudioEvent; // 0x0B68
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerPaddleReleaseAudioEvent; // 0x0B70
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> HandImpactImpulse; // 0x0B80
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> HandSpeedRelativeToPlayer; // 0x0B88
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> HandSpeedRelativeToWorld; // 0x0B90
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> PlayerSpeed; // 0x0B98
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsTrailProperties SlidingTrailProperties; // 0x0BA0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartHandSlideAudioEvent; // 0x0C28
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopHandSlideAudioEvent; // 0x0C30
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerSlideBrakeAudioEvent; // 0x0C38
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerSlideBrakeAudioEvent; // 0x0C40
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerSlidePaddleAudioEvent; // 0x0C48
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> HandballOnAudioEvent; // 0x0C50
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> HandballOffAudioEvent; // 0x0C58
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bBatchThrusterEffects = false; // 0x0C60
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> LeftLocalThrusterMeshComponent; // 0x0C68
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> LeftRemoteThrusterMeshComponent; // 0x0C70
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> RightLocalThrusterMeshComponent; // 0x0C78
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> RightRemoteThrusterMeshComponent; // 0x0C80
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartThrustLoopAudioEvent; // 0x0C88
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopThrustLoopAudioEvent; // 0x0C90
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> ThrustersEmptyRTPC; // 0x0C98
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsTrailProperties ThrusterTrailProperties; // 0x0CA0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ThrustReleaseAudioEvent; // 0x0D28
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> HighSpeedWindAudioEvent; // 0x0D30
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 LODAtWhichSFXAreDisabled = 0; // 0x0D3C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 LODAtWhichVFXAreDisabled = 0; // 0x0D40
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bShowLODDebug = false; // 0x0D5A

	UFUNCTION(BlueprintCallable, Category="A2")
	void ApplyCosmeticMeshMetadata(FName NewCosmeticMeshMetadataName, bool ForceDirty, bool ForceFirstPerson); // thunk 0x145334860
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LeftSlidePaddlingChanged(const bool bIsActive, const FVector& LeftHandSpeed, const FVector& LeftHandImpulse, const FVector& LeftHandOnlySpeed); // thunk 0x145334f10
	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM, UWorld* world); // thunk 0x145334a00
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void RightSlidePaddlingChanged(const bool bIsActive, const FVector& RightHandSpeed, const FVector& RightHandImpulse, const FVector& RightHandOnlySpeed); // thunk 0x1453355e0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void DestroyBPComponentsOnRemotePlayers();
	UFUNCTION(BlueprintCallable, Category="A2")
	void DisableAllSoundComponents(); // thunk 0x145334b50
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void BigBoostChanged(const bool bIsActive); // thunk 0x145334970
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void BrakingChanged(const bool bIsActive); // thunk 0x145334ac0
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LeftClimbingChanged(const bool bIsActive, const bool bGrabbingPlayer, const bool bTeammate); // thunk 0x145334d20
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void RightClimbingChanged(const bool bIsActive, const bool bGrabbingPlayer, const bool bTeammate); // thunk 0x1453353f0
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LeftSlidingChangedSFX(const bool bIsActive); // thunk 0x1453350c0
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void RightSlidingChangedSFX(const bool bIsActive); // thunk 0x145335790
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LeftSlidingChangedVFX(const bool bIsActive); // thunk 0x145335150
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void RightSlidingChangedVFX(const bool bIsActive); // thunk 0x145335820
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void OnHeadImpact(const FVector& ImpactVelocity); // thunk 0x1453352b0
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LeftGrabConveyorChanged(const bool bIsOnConveyor, const bool bIsGrindRail); // thunk 0x145334e40
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void RightGrabConveyorChanged(const bool bIsOnConveyor, const bool bIsGrindRail); // thunk 0x145335510
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LowerBodyCollisionChanged(const bool bIsActive, const float ImpactForce); // thunk 0x1453351e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHeartBallProxyVisibility(const bool bNewVisibility) const; // thunk 0x145335ca0
	UFUNCTION()
	void SetPlayerMaterial(const FColor& RoleColor, const FTeamColor& CurrentTeamColor, const int8 TeamIndex, const bool bIsInMyParty); // thunk 0x145335dc0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ShieldingChanged(bool isActive);
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowHandRollers(const bool& bUseComplexMesh); // thunk 0x1453361d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowHUD(bool bShow); // thunk 0x145336020
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowHUDMesh(bool bShow); // thunk 0x1453360b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowHUDWidget(bool bShow); // thunk 0x145336140
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void StunnedChanged(bool isStunned);
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateLocalHUD(); // thunk 0x145336270
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdateMaxDrawDistanceOfHandComponents(float MaxDrawDistance);
	UFUNCTION(BlueprintCallable, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout(); // thunk 0x14484ce80

	APlayerRenderer();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	/** IA2LODChild slot 2 override, shipping 0x145434d70 (mc helper #42). */
	virtual void OnLODUpdated(float Distance, bool bInView) override;
	/** shipping 0x145416360 (mc helper #46; name INFERRED; callers OnLODUpdated, ApplyChassisMetadata): attaches HeartBallProxy / RightRoller /
	 *  LeftRoller to the animation instance's ball sockets once (bNonReflected_941). */
	void AttachBallSockets();
	/** shipping 0x1454142b0 (mc helper #46; name INFERRED; only caller ApplyCosmeticMeshMetadata 0x145414610): applies a chassis item. */
	void ApplyChassisMetadata(const FA2ItemChassisMetadata* Chassis, bool ForceDirty, bool ForceFirstPerson);

	// Non-reflected members. Offsets are LABELS (Theo's ruling): APlayerRenderer is not laid out to shipping (reflected members
	// unpadded, editor AActor differs); layoutfix #1's generator will pad it later. Notes on a member go on the line above it.
	float RollerSphereRadius = 0.1f; // shipping +0x2D8 (label; class not laid out to shipping)
	bool bSoundComponentsDisabled = false; // shipping +0x548 (label; class not laid out to shipping)
	// meaning unknown
	float NonReflected_5D8 = 1500.f; // shipping +0x5D8 (label; class not laid out to shipping)
	// checked before starting slide VFX trails; toggled by OnLODUpdated 0x145434d70 (1 = hidden by LOD, despite the name)
	bool bHeartBallVisible = false; // shipping +0x5DC (label; class not laid out to shipping)
	float BlinkDurationCurrent = 0.f; // shipping +0x4F8 (label; class not laid out to shipping)
	float BlinkDelayCurrent = 0.f; // shipping +0x4FC (label; class not laid out to shipping)
	float CommsVFXTimer = 0.f; // shipping +0x504 (label; class not laid out to shipping)
	float HUDSpeedUpdateTimer = 0.f; // shipping +0x8F0 (label; class not laid out to shipping)
	float HUDPacketLossUpdateTimer = 0.f; // shipping +0x8F4 (label; class not laid out to shipping)
	bool bShowNetDebugText = false; // shipping +0x8F8 (label; class not laid out to shipping)
	int32 MissedInputCount = -1; // shipping +0x948 (label; class not laid out to shipping)
	int32 MissedInputBufferCount = -1; // shipping +0x94C (label; class not laid out to shipping)
	// Character scene (bin1 #6, Theo-approved additive): written by UA2CharacterSceneManagerComponent::TickComponent.
	// ctor 0x8-byte -1 store with +0x948; -1 = no animation manager slot
	int32 AnimationInstanceId = -1; // shipping +0x944 (label; class not laid out to shipping)
	int32 CharacterSceneNumLODs = 0; // shipping +0x980 (label; class not laid out to shipping)
	int32 CharacterSceneDesiredLOD = 0; // shipping +0x984 (label; class not laid out to shipping)
	int32 CharacterSceneVisibleLOD = 0; // shipping +0x988 (label; class not laid out to shipping)

	// 0x145441230 (only caller: UA2CharacterSceneManagerComponent::TickComponent; name inferred).
	void SetCharacterSceneLODs(int32 InNumLODs, int32 InDesiredLOD, int32 InVisibleLOD);
	bool bBodySlideAudioActive = false; // shipping +0xA98 (label; class not laid out to shipping)
	float LeftHandSlideStartTime = 0.f; // shipping +0xB78 (label; class not laid out to shipping)
	float RightHandSlideStartTime = 0.f; // shipping +0xB7C (label; class not laid out to shipping)
	bool bAudioDisabledByLOD = false; // shipping +0xD38 (label; class not laid out to shipping)
	bool bLeftHandSlidingSFX = false; // shipping +0xD4C (label; class not laid out to shipping)
	bool bRightHandSlidingSFX = false; // shipping +0xD4D (label; class not laid out to shipping)
	// both Left/Right VFX handlers write this same byte
	bool bHandSlidingVFX = false; // shipping +0xD4E (label; class not laid out to shipping)
	// read by OnLODUpdated 0x145434d70 for RightRoller's trail (+0xD4E is LeftRoller's there); no writer identified (mc helper #46)
	bool bNonReflected_D4F = false; // shipping +0xD4F (label; class not laid out to shipping)
	bool bLowerBodyColliding = false; // shipping +0xD54 (label; class not laid out to shipping)
	bool bLeftOnConveyor = false; // shipping +0xD55 (label; class not laid out to shipping)
	bool bLeftOnGrindRail = false; // shipping +0xD56 (label; class not laid out to shipping)
	bool bRightOnConveyor = false; // shipping +0xD57 (label; class not laid out to shipping)
	bool bRightOnGrindRail = false; // shipping +0xD58 (label; class not laid out to shipping)
	bool bBigBoostActive = false; // shipping +0xD59 (label; class not laid out to shipping)
	// meaning unknown
	bool bNonReflected_9C8 = true; // shipping +0x9C8 (label; class not laid out to shipping)

	// ctor 0x14540d17f..0x14540d1a0 (mc helper #42): -1/-1/1/1, read by the remote hand-roller update 0x14544b3e0; meaning unknown
	float NonReflected_360 = -1.f; // shipping +0x360 (label; class not laid out to shipping)
	float NonReflected_364 = -1.f; // shipping +0x364 (label; class not laid out to shipping)
	float NonReflected_370 = 1.f; // shipping +0x370 (label; class not laid out to shipping)
	float NonReflected_374 = 1.f; // shipping +0x374 (label; class not laid out to shipping)
	// ctor 0x14540c0ec (mc helper #42): -1; meaning unknown
	int32 NonReflected_D44 = -1; // shipping +0xD44 (label; class not laid out to shipping)

	// Local hand state pushed by the AVRPawn every tick (setters below); read by the local hand-roller update 0x14544a560. Names inferred.
	FQuat RollerRotation[2] = { FQuat::Identity, FQuat::Identity }; // shipping +0x2F0 / +0x310 (label) roller rotation relative to the hand (0x14544a560)
	FVector RollerAngularVelocity[2] = { FVector::ZeroVector, FVector::ZeroVector }; // shipping +0x330 / +0x348 (label) spin kept for coasting
	float TimeSinceRollerContact[2] = { 0.f, 0.f }; // shipping +0x368 / +0x36C (label)
	/** 0x14543b920: snaps the rollers and the heart ball proxy onto their socket attachments. */
	void SnapRollersToSockets();
	/** 0x14544a560: local-player hand rollers (spin + ball visibility). */
	void UpdateLocalRollers(float DeltaTime);
	/** 0x14544b3e0: other players' hand rollers. */
	void UpdateRemoteRollers(float DeltaTime);
	FVector LeftHandContactDelta = FVector::ZeroVector;   // shipping +0x550 (label) hand start location - hand collision location
	FVector RightHandContactDelta = FVector::ZeroVector;  // shipping +0x568 (label)
	FVector LeftHandContactNormal = FVector::ZeroVector;  // shipping +0x580 (label)
	FVector RightHandContactNormal = FVector::ZeroVector; // shipping +0x598 (label)
	bool bRightHandHolding = false;                       // shipping +0x5B0 (label)
	bool bLeftHandHolding = false;                        // shipping +0x5B1 (label)
	float RightGripValue = 0.f;                           // shipping +0x5B4 (label)
	float LeftGripValue = 0.f;                            // shipping +0x5B8 (label)
	bool bRightHandCarving = false;                       // shipping +0x5BC (label)
	bool bLeftHandCarving = false;                        // shipping +0x5BD (label)
	float RightCarvingTurnForce = 0.f;                    // shipping +0x5C0 (label)
	float LeftCarvingTurnForce = 0.f;                     // shipping +0x5C4 (label)

	/** shipping 0x145440b80 (name inferred): stores one hand's contact delta and normal. */
	void SetHandContact(bool bLeftHand, const FVector& Delta, const FVector& Normal);
	/** shipping 0x145440bf0 (name inferred): first-person hand pose inputs to the animation manager, plus the grip values. */
	void SetHandPoseInputs(float InLeftGrip, float InLeftTrigger, float InRightGrip, float InRightTrigger);
	/** shipping 0x145440d00 (name inferred) */
	void SetHandsHolding(bool bLeftHolding, bool bRightHolding);
	/** shipping 0x145440a40 (name inferred): carving flags / turn forces, and the hand sound RTPCs unless the sound components are disabled. */
	void SetHandsCarving(bool bLeftCarving, bool bRightCarving, float InLeftTurnForce, float InRightTurnForce);

	// Lua-exposed cvar caches written in BeginPlay (+0x378..+0x37B)
	uint8 CachedSettingBytes[4] = {}; // shipping +0x378 (label; class not laid out to shipping)

	// Push path (bin1 #10). Shared by replay playback (UA2ReplaySystem::ApplyFrame, UInstantReplaySubsystem::Tick) and
	// AA2PlayerProxy::Tick's visible path (0x14537a848). Names inferred.
	// UpdateFromFragments: last Data.baseVelocity
	FVector PrevBaseVelocity = FVector::ZeroVector; // shipping +0x900 (label; class not laid out to shipping)
	// UpdateFromFragments: last CurrentPawnTrans translation
	FVector PrevRootLocation = FVector::ZeroVector; // shipping +0x918 (label; class not laid out to shipping)
	// UpdateFloorPlane; not written by the ctor
	FPlane4f FloorPlane; // shipping +0x950 (label; class not laid out to shipping)

	/** 0x1454152f0: builds an FA2PlayerTransformsFragment from Data and forwards everything to UpdateFromFragments. */
	void PushReplicatedState(const FReplicatedFrequentData& Data, const FA2PlayerCosmeticsFragment& Cosmetics);
	/** 0x1454146b0 (callers 0x1454152f0 and 0x145416000): applies transforms, velocities, cosmetics and animation for one frame. */
	void UpdateFromFragments(const FA2PlayerTransformsFragment& Transforms, const FReplicatedFrequentData& Data,
		const FA2PlayerCosmeticsFragment& Cosmetics, const FVRControllerState* ControllerState);
	/** 0x1454364e0: FloorPlane = plane through the root lowered by headToFloorDistance along the actor up vector. */
	void UpdateFloorPlane();
	/** 0x145440d50: NameTagText text (skipped for the local player / local proxy or when unchanged). Name taken by value. */
	void SetNameTag(FString Name);
	/** 0x145448dc0 (called by UpdateFromFragments): blink/comms scalars, name-tag colour, loadout colours, wearables, cachedCosmetics. */
	void ApplyCosmeticsFragment(const FA2PlayerCosmeticsFragment& Cosmetics);
	/** 0x145448930 (called by UpdateFromFragments when AnimationInstanceId != -1 && AnimationSubsystem): animation inputs. */
	void UpdateAnimationInputs(const FA2PlayerTransformsFragment& Transforms);
	/** 0x145447760 (tail of UpdateFromFragments, DeltaTime = World->GetDeltaSeconds()): replicated-flag change events, RTPCs, HUD, blink. */
	void TickStateEffects(float DeltaTime);

	// State-effect helpers called by TickStateEffects (bin1 #11). Unnamed non-UFUNCTION members in shipping; names inferred.
	/** 0x145430d90 / 0x14543ca50: slide-brake sound on the hand sound component (PlayerSpeed RTPC + start/stop event). */
	void UpdateLeftSlideBrakeSFX(bool bActive);
	void UpdateRightSlideBrakeSFX(bool bActive);
	/** 0x145430e80 / 0x14543cb40: slide-brake sparks (activate + orient along the hand impact impulse, or deactivate). */
	void UpdateLeftSlideBrakeVFX(bool bActive);
	void UpdateRightSlideBrakeVFX(bool bActive);
	/** 0x145441ce0: hand-slap mesh effect at the hand, oriented along Impulse (UA2VisualEffectsSubsystem::AddMeshEffect). */
	void SpawnHandSlapEffect(bool bRightHand, const FVector& Impulse);
	/** 0x145444f30: thrust loop start / stop + release sound. */
	void UpdateThrusterSFX(bool bActive, bool& bStateFlag, UA2SoundComponent* SoundComponent);
	/** 0x145444fe0: thruster mesh show/hide (batched or SetHiddenInGame) and trail (remote players only). bRightHand is unused in shipping. */
	void UpdateThrusterVFX(bool bRightHand, bool bActive, bool& bStateFlag, UStaticMeshComponent* LocalMesh, UStaticMeshComponent* RemoteMesh);
	/** 0x145446d30 (tail of TickStateEffects): turns the SFX / VFX off when CharacterSceneVisibleLOD reaches LODAtWhichSFX/VFXAreDisabled and
	 *  replays the active effects when it drops below again. */
	void UpdateLODEffects();

	/** 0x145413b90 (bin1 #13; only caller ApplyCosmeticsFragment; name inferred): per slot, applies the equipped item's catalog
	 *  metadata (colour preset, chassis, pattern, eyes, badge) and creates/attaches the wearable mesh components. */
	void ApplyEquippedItems(const TArray<FName>& EquippedItems);

	// Non-reflected state for the per-update visuals (bin1 #11). Labels as above. Ctor 0x14540bab0 zeroes
	// +0x930..+0x941, +0x978, +0xD38/+0xD39, +0xD48..+0xD57; +0x4F4 = 0 through the qword store of BlinkDelay.Max (+0x4F0).
	// EA2CosmeticMaterialScalarParam::BlinkValue, 0..1; TickStateEffects
	float BlinkValue = 0.f; // shipping +0x4F4 (label; class not laid out to shipping)
	// ApplyCosmeticsFragment: party state last applied
	bool bCachedCosmeticsInParty = false; // shipping +0x978 (label; class not laid out to shipping)
	// previous LatestFreqData flags, TickStateEffects change detection (+0x930..+0x940)
	bool bPrevLeftThrusterActive = false; // shipping +0x930 (label; class not laid out to shipping)
	bool bPrevRightThrusterActive = false; // shipping +0x931 (label; class not laid out to shipping)
	bool bPrevLeftClimbing = false; // shipping +0x932 (label; class not laid out to shipping)
	bool bPrevRightClimbing = false; // shipping +0x933 (label; class not laid out to shipping)
	bool bPrevLeftSliding = false; // shipping +0x934 (label; class not laid out to shipping)
	bool bPrevRightSliding = false; // shipping +0x935 (label; class not laid out to shipping)
	bool bPrevLeftSlideBrake = false; // shipping +0x936 (label; class not laid out to shipping)
	bool bPrevRightSlideBrake = false; // shipping +0x937 (label; class not laid out to shipping)
	bool bPrevLeftColliding = false; // shipping +0x938 (label; class not laid out to shipping)
	bool bPrevRightColliding = false; // shipping +0x939 (label; class not laid out to shipping)
	bool bPrevLowerBodyColliding = false; // shipping +0x93A (label; class not laid out to shipping)
	bool bPrevLeftSlidePaddling = false; // shipping +0x93B (label; class not laid out to shipping)
	bool bPrevRightSlidePaddling = false; // shipping +0x93C (label; class not laid out to shipping)
	bool bPrevStunned = false; // shipping +0x93D (label; class not laid out to shipping)
	bool bPrevShielding = false; // shipping +0x93E (label; class not laid out to shipping)
	bool bPrevBigBoosting = false; // shipping +0x93F (label; class not laid out to shipping)
	bool bPrevBraking = false; // shipping +0x940 (label; class not laid out to shipping)
	// gates the hand-roller update 0x14544b3e0; writer not identified
	bool bNonReflected_941 = false; // shipping +0x941 (label; class not laid out to shipping)
	// name inferred from +0xD38 bAudioDisabledByLOD; gates the slide-brake VFX
	bool bVFXDisabledByLOD = false; // shipping +0xD39 (label; class not laid out to shipping)
	bool bLeftSlideBrakeSFX = false; // shipping +0xD48 (label; class not laid out to shipping)
	bool bLeftSlideBrakeVFX = false; // shipping +0xD49 (label; class not laid out to shipping)
	bool bRightSlideBrakeSFX = false; // shipping +0xD4A (label; class not laid out to shipping)
	bool bRightSlideBrakeVFX = false; // shipping +0xD4B (label; class not laid out to shipping)
	bool bLeftThrusterSFX = false; // shipping +0xD50 (label; class not laid out to shipping)
	bool bRightThrusterSFX = false; // shipping +0xD51 (label; class not laid out to shipping)
	bool bLeftThrusterVFX = false; // shipping +0xD52 (label; class not laid out to shipping)
	bool bRightThrusterVFX = false; // shipping +0xD53 (label; class not laid out to shipping)
};
