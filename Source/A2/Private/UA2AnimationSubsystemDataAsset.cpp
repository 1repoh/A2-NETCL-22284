// @reconstructed
// NOTE: Complete: ctor (0x1452dbff0, forwards the initializer; default socket/bone names and tuning values) and
// NOTE:   GetPrimaryAssetId (slot 58, 0x145370fe0). PostLoad (slot 20) is the shared Super thunk.
#include "UA2AnimationSubsystemDataAsset.h"

// shipping 0x1452dbff0
UA2AnimationSubsystemDataAsset::UA2AnimationSubsystemDataAsset(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	HeadSocket = FName(TEXT("HeadSocket"));
	LeftHandSocket = FName(TEXT("HandLIKSocket"));
	RightHandSocket = FName(TEXT("HandRIKSocket"));
	LeftElbowBone = FName(TEXT("ForearmUpperL"));
	RightElbowBone = FName(TEXT("ForearmUpperR"));
	LeftShoulderBone = FName(TEXT("ArmL"));
	RightShoulderBone = FName(TEXT("ArmR"));
	LeftHandThumbRootBone = FName(TEXT("ThumbLA"));
	LeftHandTriggerFingerRootBone = FName(TEXT("IndexLA"));
	RightHandThumbRootBone = FName(TEXT("ThumbRA"));
	RightHandTriggerFingerRootBone = FName(TEXT("IndexRA"));
	MinAdditionalArmLengthPercent = 10.0f;
	MaxArmGrowthPercent = 15.0f;
	bAllowForearmExtension = true;
	bEnablePogo = true;
	PogoSocket = NAME_None;
	MaxPogoCompression = 10.0f;
	PogoCompressionRate = 100.0f;
	PogoExtensionRate = 5.0f;
}

// slot 58, shipping 0x145370fe0
FPrimaryAssetId UA2AnimationSubsystemDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(FName(TEXT("A2AnimationSubsystem")), GetFName());
}
