// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/DataAsset.h"
#include "UA2AnimationSubsystemDataAsset.generated.h"

class UPoseAsset;
class USkeleton;

// shipping size 0x180
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2AnimationSubsystemDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<USkeleton> PlayerSkeleton; // 0x0030
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> LookStraightPose; // 0x0038
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> LookDownPose; // 0x0040
	UPROPERTY(EditAnywhere, Category="A2")
	FA2HandPoseSet LeftHandPoses; // 0x0048
	UPROPERTY(EditAnywhere, Category="A2")
	FA2HandPoseSet RightHandPoses; // 0x00A0
	UPROPERTY(EditAnywhere, Category="A2")
	FName HeadSocket; // 0x00F8
	UPROPERTY(EditAnywhere, Category="A2")
	FName LeftHandSocket; // 0x0100
	UPROPERTY(EditAnywhere, Category="A2")
	FName RightHandSocket; // 0x0108
	UPROPERTY(EditAnywhere, Category="A2")
	FName LeftElbowBone; // 0x0110
	UPROPERTY(EditAnywhere, Category="A2")
	FName RightElbowBone; // 0x0118
	UPROPERTY(EditAnywhere, Category="A2")
	FName LeftShoulderBone; // 0x0120
	UPROPERTY(EditAnywhere, Category="A2")
	FName RightShoulderBone; // 0x0128
	UPROPERTY(EditAnywhere, Category="A2")
	FName LeftHandThumbRootBone; // 0x0130
	UPROPERTY(EditAnywhere, Category="A2")
	FName LeftHandTriggerFingerRootBone; // 0x0138
	UPROPERTY(EditAnywhere, Category="A2")
	FName RightHandThumbRootBone; // 0x0140
	UPROPERTY(EditAnywhere, Category="A2")
	FName RightHandTriggerFingerRootBone; // 0x0148
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FName> SwayBones; // 0x0150
	UPROPERTY(EditAnywhere, Category="A2")
	float MinAdditionalArmLengthPercent = 0.f; // 0x0160
	UPROPERTY(EditAnywhere, Category="A2")
	float MaxArmGrowthPercent = 0.f; // 0x0164
	UPROPERTY(EditAnywhere, Category="A2")
	bool bAllowForearmExtension = false; // 0x0168
	UPROPERTY(EditAnywhere, Category="A2")
	bool bEnablePogo = false; // 0x0169
	UPROPERTY(EditAnywhere, Category="A2")
	FName PogoSocket; // 0x016C
	UPROPERTY(EditAnywhere, Category="A2")
	float MaxPogoCompression = 0.f; // 0x0174
	UPROPERTY(EditAnywhere, Category="A2")
	float PogoCompressionRate = 0.f; // 0x0178
	UPROPERTY(EditAnywhere, Category="A2")
	float PogoExtensionRate = 0.f; // 0x017C

	UA2AnimationSubsystemDataAsset(const FObjectInitializer& ObjectInitializer);
	virtual FPrimaryAssetId GetPrimaryAssetId() const override; // slot 58, 0x145370fe0
};
