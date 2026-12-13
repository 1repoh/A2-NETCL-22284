// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Curves/CurveFloat.h"
#include "Framework/Text/TextLayout.h"
#include "Engine/DataTable.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/EngineTypes.h"
#include "CollisionShape.h"
#include "Engine/HitResult.h"
#include "Engine/NetSerialization.h"
#include "Framework/Text/TextLayout.h"
#include "GameplayTagContainer.h"
#include "InstanceDataTypes.h" // FPrimitiveInstanceId (mc helper #13, UA2VisualEffectsSubsystem)
#include "InputCoreTypes.h"
#include "MassEntityTypes.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "A2Types.generated.h"

class AA2OutOfBoundsRecoverySpot;
class AA2ProgressionButtonActor;
class AA2RecoveryNavNode;
class AA2RedCoinActor;
class AA2RedCoinTimedQuestActor;
class AActor;
class AAxPlayerState;
class ADiscEntity;
class ATicketManager;
class AVRPawn;
class UA2LODComponent;
class UA2PhysicsSync;
class UA2PlayerEntity;
class UActorComponent;
class UDataTableEntry;
class UDataTableGrid;
class UInstancedStaticMeshComponent;
class UMaterialInstance;
class UMaterialInterface;
class UObject;
class UPoseAsset;
class UPrimitiveComponent;
class UReplayBuffer;
class USceneComponent;
class USkinnedAsset;
class USpectatorCamera;
class UStaticMesh;
class UTexture2D;
class UTexture2DArray;
class UWidgetTree;

UENUM(BlueprintType)
enum class A2ChannelType : uint8
{
	PTT = 0,
	Positional = 1,
	Echo = 2,
};

UENUM(BlueprintType)
enum class EA2CatalogItemCategory : uint8
{
	Generic = 0,
	Cosmetic = 1,
	Bundle = 2,
	Metagame = 3,
	Count = 4,
};

UENUM(BlueprintType)
enum class EA2CosmeticMaterialScalarParam : uint8
{
	BlinkValue = 0,
	CommsValue = 1,
	BadgeTextureIndex = 2,
	EyesTextureIndex = 3,
	Max = 4,
};

UENUM(BlueprintType)
enum class EA2CosmeticMaterialVec2Param : uint8
{
	MaskAtlasUVOffsets = 0,
	NumberAtlasUVOffsets = 1,
	Max = 2,
};

UENUM(BlueprintType)
enum class EA2CosmeticMaterialVec4Param : uint8
{
	BaseColor = 0,
	MaskColor1 = 1,
	MaskColor2 = 2,
	MaskColor3 = 3,
	Max = 4,
};

UENUM(BlueprintType)
enum class EA2FeatureFlagValueType : uint8
{
	Bool = 0,
	String = 1,
	Int = 2,
	Float = 3,
};

UENUM(BlueprintType)
enum class EA2HandPose : uint8
{
	Neutral = 0,
	Flat = 1,
	Closed = 2,
	GrabBall = 3,
	Horns = 4,
	OK = 5,
	Peace = 6,
	Point = 7,
	Shaka = 8,
	ThumbsUp = 9,
	FingerGun = 10,
	MAX = 11,
};

UENUM(BlueprintType)
enum class EA2ItemFlag : uint8
{
	NoFlags = 0,
	AllowMultiple = 1,
};

UENUM(BlueprintType)
enum class EA2ItemSlot : uint8
{
	Chassis = 0,
	ChassisColorPrimary = 1,
	ChassisColorSecondary = 2,
	ChassisPattern = 3,
	ChassisEyes = 4,
	HeartballColor = 5,
	HeartballPattern = 6,
	ColorPalette = 7,
	ColorPreset = 8,
	Head = 9,
	Face = 10,
	BackLeft = 11,
	BackRight = 12,
	LeftForearm = 13,
	RightForearm = 14,
	LeftHand = 15,
	RightHand = 16,
	Badge = 17,
	PreferredTeam = 18,
	CurrentTeam = 19,
	Count = 20,
};

UENUM(BlueprintType)
enum class EA2ItemType : uint8
{
	Generic = 0,
	Color = 1,
	ColorPalette = 2,
	ColorPreset = 3,
	ChassisType = 4,
	ChassisPattern = 5,
	ChassisEyes = 6,
	HeartballPattern = 7,
	Wearable = 8,
	Badge = 9,
	Team = 10,
	Bundle = 11,
	Metagame = 12,
	Count = 13,
};

UENUM(BlueprintType)
enum class EA2NetMode : uint8
{
	Standalone = 0,
	DedicatedServer = 1,
	ListenServer = 2,
	Client = 3,
	Count = 4,
};

UENUM(BlueprintType)
enum class EA2OutOfBoundsMode : uint8
{
	None = 0,
	TowBot = 1,
	Max = 2,
};

UENUM(BlueprintType)
enum class EA2PersistenceSubsystemLoadDataFailed : uint8
{
	IdentityInterfaceFail = 0,
	MothershipSubsystemFail = 1,
	UniquePlayerIdFail = 2,
	NetIdFail = 3,
	KeyFail = 4,
};

UENUM(BlueprintType)
enum class EA2PlayerZoneType : uint8
{
	Station = 0,
	Space = 1,
	Arena = 2,
};

UENUM(BlueprintType)
enum class EA2RedCoinThrusterResponseType : uint8
{
	PreventThrusters = 0,
	FailOnThrusters = 1,
	AllowThrusters = 2,
};

UENUM(BlueprintType)
enum class EA2RedCoinTimedQuestManagerThrusterResponseType : uint8
{
	FailOnThrusters = 0,
	PreventThrusters = 1,
	AllowThrusters = 2,
};

UENUM(BlueprintType)
enum class EA2RockWallThrusterResponseType : uint8
{
	FailOnThrusters = 0,
	PreventThrusters = 1,
	AllowThrusters = 2,
};

UENUM(BlueprintType)
enum class EA2SessionFleetCategory : uint8
{
	Calibration = 0,
	Core = 1,
	Special = 2,
};

UENUM(BlueprintType)
enum class EA2SettingsAndSafetyPlayerSortType : uint8
{
	Alphabetic = 0,
	Proximity = 1,
};

UENUM(BlueprintType)
enum class EA2StationSortingMode : uint8
{
	Population = 0,
	Name = 1,
};

UENUM(BlueprintType)
enum class EA2TowBotState : uint8
{
	ScalingInAndMatchingPlayer = 0,
	MatchingPlayer = 1,
	Towing = 2,
	ScalingOut = 3,
	Destroying = 4,
};

UENUM(BlueprintType)
enum class EA2WearableSlot : uint8
{
	Head = 0,
	Face = 1,
	BackLeft = 2,
	BackRight = 3,
	LeftForearm = 4,
	RightForearm = 5,
	Count = 6,
};

UENUM()
namespace EAxHeadlessClientActions
{
	enum Type : int
	{
		RandomInput = 1,
		Hangout = 2,
	};
}

UENUM(BlueprintType)
namespace EAxKeypadButtonState
{
	enum Type : int
	{
		Off = 0,
		On = 1,
		Count = 2,
	};
}

UENUM(BlueprintType)
enum EBallSimContactType : int
{
	HAND = 0,
	HEAD = 1,
	BODY = 2,
};

UENUM(BlueprintType)
enum EBallType : int
{
	BALL_Unknown = 0,
	BALL_Arena = 1,
	BALL_Heartball = 2,
	BALL_Training = 3,
	BALL_Volleyball = 4,
	BALL_Golf = 5,
	BALL_Corn = 6,
	BALL_BigBall = 7,
	BALL_TestBall = 8,
};

UENUM(BlueprintType)
enum class EDistrictAudioZone : uint8
{
	GENERAL = 0,
	DRIFTBALL = 1,
	PARKOUR = 2,
	CLUB = 3,
	NUM = 4,
};

UENUM(BlueprintType)
enum EGolfClientMode : int
{
	GOLF_Inactive = 0,
	GOLF_Playing = 1,
};

UENUM(BlueprintType)
enum EGrabbableSocketFullBehavior : int
{
	FullSocketDropNew = 0,
	FullSocketDropOld = 1,
	FullSocketDestroyOld = 2,
};

UENUM(BlueprintType)
enum class EGravityAxis : uint8
{
	X = 0,
	Y = 1,
	Z = 2,
};

UENUM(BlueprintType)
enum class EHeartBallInReceptacleState : uint8
{
	InterpolatingToEntry = 0,
	InterpolatingInside = 1,
	FinishedInterpolating = 2,
};

UENUM(BlueprintType)
enum class EHeartCoreStateNew : uint8
{
	Available = 0,
	Activating = 1,
	Active = 2,
	Complete = 3,
};

UENUM(BlueprintType)
enum class EOneillType : uint8
{
	POLYHEDRON = 0,
	SPHERE = 1,
};

UENUM(BlueprintType)
enum class EOneillVolumeType : uint8
{
	VOLUMES = 0,
	HARD_CODED_CYLINDER = 1,
};

UENUM(BlueprintType)
enum EPhysicsSyncMode : int
{
	PHYSICS = 0,
	HELD = 1,
	INTERPOLATE = 2,
};

UENUM(BlueprintType)
enum EPlayerHand : int
{
	PlayerLeftHand = 0,
	PlayerRightHand = 1,
	PlayerHandCount = 2,
};

UENUM(BlueprintType)
enum EPlayerMovementAnchor : int
{
	LeftHandAnchor = 0,
	RightHandAnchor = 1,
	HeadAnchor = 2,
};

UENUM(BlueprintType)
enum class EPooledObjectState : uint8
{
	Pooled = 0,
	Active = 1,
};

UENUM(BlueprintType)
enum EPropBouncePhysicsMode : int
{
	ReflectedBounces = 0,
	NoSlipFrictionalBounces = 1,
	FrictionalBounces = 2,
	DaishModelBounces = 3,
	EPropBouncePhysicsModeLast = 4,
};

UENUM(BlueprintType)
enum class EPropHomeDistanceMode : uint8
{
	None = 0,
	FromStart = 1,
	FromPoint = 2,
	FromStaticActor = 3,
	FromMovingActor = 4,
};

UENUM(BlueprintType)
enum EPropMassMode : int
{
	Solid = 0,
	Shell = 1,
	EPropMassModeLast = 2,
};

UENUM(BlueprintType)
enum ERotationMode : int
{
	SNAP = 0,
	SMOOTH_EASE = 1,
	SMOOTH_LINEAR = 2,
	MANUAL_ROTATE_TOWARDS = 3,
	MANUAL_ROTATE_AWAY = 4,
	MANUAL_ROTATE_ALL = 5,
	MANUAL_ANALOG = 6,
	MANUAL_ANALOG_SNAP = 7,
	MANUAL_HAND_PUSH = 8,
	TOUCH = 9,
};

UENUM(BlueprintType)
enum EStateNames : int
{
	NOT_RUNNING = 0,
	WAITING_TO_START = 1,
	GAME_BEGIN_ENTER = 2,
	GAME_BEGIN = 3,
	GAME_START_COUNTDOWN = 4,
	RUNNING = 5,
	TEAM_SCORED_ENTER = 6,
	TEAM_SCORED = 7,
	NEXT_POINT_COUNTDOWN = 8,
	TIMER_ENDED = 9,
	GAME_EXIT = 10,
	OVERTIME_ENTER = 11,
	OVERTIME_COUNTDOWN = 12,
	OVERTIME_RUNNING = 13,
	BEGIN_PLAY = 14,
	PRACTICE_START = 15,
	PRACTICE_ON_SCORED = 16,
	PRACTICE_FLING_BALL = 17,
	PRACTICE_RUNNING = 18,
	PRACTICE_ON_PASS_CAUGHT = 19,
};

UENUM(BlueprintType)
enum class ETetherDeployMethod : uint8
{
	GrabRelease = 0,
	Gun = 1,
};

UENUM(BlueprintType)
enum ETrainingBlock : int
{
	TOP_LEFT = 0,
	TOP_RIGHT = 1,
	MIDDLE = 2,
	BOT_LEFT = 3,
	BOT_RIGHT = 4,
};

UENUM(BlueprintType)
enum class OcclusionType : uint8
{
	NONE = 0,
	MUTED = 1,
	MUFFLED = 2,
};

UENUM(BlueprintType)
enum class OptimizationType : uint8
{
	None = 0,
	PerRow = 1,
	QuadTree = 2,
};

// size 0xA0
USTRUCT(BlueprintType)
struct A2_API FA2AnimAttachment
{
	GENERATED_BODY()

	// Non-reflected (mc helper #46; shipping layout from UA2AnimationSubsystem::AttachToSocket 0x1453623c0 / DetachFromSocket 0x14536afa0;
	// the default ctor stores dword -1 at +0x00 and 0 at +0x90). Names INFERRED. Asserted in UA2AnimationSubsystem.cpp.
	int16 InstanceId = -1;   // +0x00
	int16 SocketIndex = -1;  // +0x02 index into the baked data's socket table (-1 = not found)
	FMatrix LocalTransform;  // +0x10

	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Component; // 0x0090
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2MetadataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName Id; // 0x0008
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FA2DisplayableItemMetadata : public FA2MetadataTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UTexture2D> Icon; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UTexture2D> SmallIcon; // 0x0038
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2ItemMetadataTableRowReference
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FDataTableRowHandle TableRowHandle; // 0x0000
};

// size 0x88
USTRUCT(BlueprintType)
struct A2_API FA2CatalogItemMetadata : public FA2DisplayableItemMetadata
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2CatalogItemCategory ItemCategory = static_cast<EA2CatalogItemCategory>(0); // 0x0060
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemMetadataTableRowReference ItemMetadataHandle; // 0x0068
};

// size 0x4
USTRUCT(BlueprintType)
struct A2_API FA2CompressedQuat
{
	GENERATED_BODY()

	UPROPERTY()
	uint32 CompressedValue = 0; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2CompressedVectorUBase
{
	GENERATED_BODY()

};

// size 0xC
USTRUCT(BlueprintType)
struct A2_API FA2CompressedVector1e6_2 : public FA2CompressedVectorUBase
{
	GENERATED_BODY()

};

// size 0xC
USTRUCT(BlueprintType)
struct A2_API FA2CompressedVector5000_0 : public FA2CompressedVectorUBase
{
	GENERATED_BODY()

};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FA2ItemMetadataBase : public FA2MetadataTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2ItemType ItemType = static_cast<EA2ItemType>(0); // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Flags = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGameplayTagContainer GameplayTagContainer; // 0x0028
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticMaskMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector2D MaskAtlasUVOffsets = FVector2D(ForceInit); // 0x0048
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticMaterialMetadata : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor BaseColor = FLinearColor(ForceInit); // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor MaskColor1 = FLinearColor(ForceInit); // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor MaskColor2 = FLinearColor(ForceInit); // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor MaskColor3 = FLinearColor(ForceInit); // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D MaskAtlasUVOffsets = FVector2D(ForceInit); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D LogoAtlasUVOffsets = FVector2D(ForceInit); // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 TeamLogoIndex = 0; // 0x0068
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticMeshLODInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<float> LODDistances; // 0x0000
};

// size 0xB0
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticMeshMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<USkinnedAsset> FirstPersonMesh; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<USkinnedAsset> ThirdPersonMesh; // 0x0070
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName AnimAssetName; // 0x0098
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2CosmeticMeshLODInfo ThirdPersonMeshLODInfo; // 0x00A0
};

// size 0x78
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticTextureArrayMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UTexture2DArray> TextureArray; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 ArrayIndex = 0; // 0x0070
};

// size 0xC0
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticPatternMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2CosmeticTextureArrayMetadata TextureArrayMetadataHandle; // 0x0048
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticWearableMeshSlotToBone : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2ItemSlot ItemSlot = static_cast<EA2ItemSlot>(0); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName BoneName; // 0x004C
};

// size 0xB0
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticWearableStaticMeshMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UStaticMesh> FirstPersonMesh; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UStaticMesh> ThirdPersonMesh; // 0x0070
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaxRenderDistanceInMeters = 0.f; // 0x0098
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2ItemMetadataTableRowReference> ItemSlotMetadata; // 0x00A0
};

// size 0xA0
USTRUCT(BlueprintType)
struct A2_API FA2DataTableReplicationKeyMap
{
	GENERATED_BODY()

};

// size 0x8
USTRUCT(BlueprintType)
struct A2_API FA2EntityFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(Transient, Instanced)
	TObjectPtr<UActorComponent> EntityComp; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2EventDelegateDummyBugWorkaround
{
	GENERATED_BODY()

};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FA2FeatureFlag
{
	GENERATED_BODY()

	UPROPERTY()
	FName Name; // 0x0000
	UPROPERTY()
	EA2FeatureFlagValueType Type = static_cast<EA2FeatureFlagValueType>(0); // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool Defined = false; // 0x0009
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool BoolVal = false; // 0x000A
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString StringVal; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 IntVal = 0; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float FloatVal = 0.f; // 0x0024
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FA2FeatureFlagValue
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FName Name; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool BoolVal = false; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString StringVal; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 IntVal = 0; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float FloatVal = 0.f; // 0x0024
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2Gravity
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector GravityDir = FVector(ForceInit); // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float GravityScale = 0.f; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bAffectsOrientation = false; // 0x001C
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	bool bInitialized = false; // 0x001D
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	bool bIsAdditive = false; // 0x001E
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2HandPoseSet
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Neutral; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Flat; // 0x0008
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Closed; // 0x0010
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> GrabBall; // 0x0018
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Horns; // 0x0020
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> OK; // 0x0028
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Peace; // 0x0030
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Point; // 0x0038
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Shaka; // 0x0040
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> ThumbsUp; // 0x0048
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> FingerGun; // 0x0050
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FA2ItemTextureArrayEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UTexture2DArray> TextureArray; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 TextureIndex = 0; // 0x0028
};

// size 0x78
USTRUCT(BlueprintType)
struct A2_API FA2ItemBadgeMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemTextureArrayEntry TextureArrayEntry; // 0x0048
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FA2ItemState
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FName ItemId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Count = 0; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsEquipped = false; // 0x001C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EA2ItemType ItemType = static_cast<EA2ItemType>(0); // 0x001D
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<EA2ItemSlot> SupportedSlots; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 ItemFlags = 0; // 0x0030
	UPROPERTY()
	TObjectPtr<UObject> InitContext; // 0x0038
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FA2ItemCatalog
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<FName, FA2ItemState> Catalog; // 0x0000
};

// size 0x78
USTRUCT(BlueprintType)
struct A2_API FA2ItemChassisEyesMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemTextureArrayEntry TextureArrayEntry; // 0x0048
};

// size 0xB0
USTRUCT(BlueprintType)
struct A2_API FA2ItemChassisMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<USkinnedAsset> FirstPersonMesh; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<USkinnedAsset> ThirdPersonMesh; // 0x0070
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName AnimAssetName; // 0x0098
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<float> LODDistances; // 0x00A0
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2ItemChassisPatternMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector2D UVOffsets = FVector2D(ForceInit); // 0x0048
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2ItemColorMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor Color = FLinearColor(ForceInit); // 0x0048
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2ItemColorPaletteMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2ItemMetadataTableRowReference> ColorPalette; // 0x0048
};

// size 0x68
USTRUCT(BlueprintType)
struct A2_API FA2ItemColorPresetMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor PrimaryColor = FLinearColor(ForceInit); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor SecondaryColor = FLinearColor(ForceInit); // 0x0058
};

// size 0x78
USTRUCT(BlueprintType)
struct A2_API FA2ItemHeartballPatternMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemTextureArrayEntry TextureArrayEntry; // 0x0048
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2ItemSlots
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FName> Slots; // 0x0000
};

// size 0xA8
USTRUCT(BlueprintType)
struct A2_API FA2ItemTeamMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor PrimaryColor = FLinearColor(ForceInit); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor SecondaryColor = FLinearColor(ForceInit); // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemTextureArrayEntry TextureArrayEntry; // 0x0068
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString TeamName; // 0x0098
};

// size 0xB0
USTRUCT(BlueprintType)
struct A2_API FA2ItemWearableMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UStaticMesh> FirstPersonMesh; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UStaticMesh> ThirdPersonMesh; // 0x0070
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaxRenderDistanceInMeters = 0.f; // 0x0098
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2ItemMetadataTableRowReference> ItemSlotMetadata; // 0x00A0
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2ItemWearableSlotToSocket : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2ItemSlot ItemSlot = static_cast<EA2ItemSlot>(0); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName SocketName; // 0x004C
};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2MassLocalPlayerTag : public FMassTag
{
	GENERATED_BODY()

};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FA2MothershipEntitlementDeltaSummary
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString EntitlementId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Name; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString InGameId; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Type; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Delta = 0; // 0x0040
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2OnlineBundleMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2ItemMetadataTableRowReference> CatalogItems; // 0x0048
};

// size 0x98
USTRUCT(BlueprintType)
struct A2_API FA2OnlineStoreMothershipOffer
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString OfferId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ExternalEntitlementId; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ExternalService; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString RealMoneyDisplayPrice; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString OfferDisplayId; // 0x0040
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool PurchaseAllowed = false; // 0x0050
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 DisplayIndex = 0; // 0x0054
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FA2MothershipEntitlementDeltaSummary> RawCredits; // 0x0058
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FA2MothershipEntitlementDeltaSummary> RawDebits; // 0x0068
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FA2MothershipEntitlementDeltaSummary> PersonalCredits; // 0x0078
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FA2MothershipEntitlementDeltaSummary> PersonalDebits; // 0x0088
};

// size 0x8
USTRUCT(BlueprintType)
struct A2_API FA2PhysicsSyncFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2PhysicsSync> Component; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2PhysicsSyncTickDisabledTag : public FMassTag
{
	GENERATED_BODY()

};

// size 0x8
USTRUCT(BlueprintType)
struct A2_API FTimestamp
{
	GENERATED_BODY()

	UPROPERTY()
	int32 seconds = 0; // 0x0000
	UPROPERTY()
	uint16 fractional = 0; // 0x0004
};

// size 0xF0
USTRUCT(BlueprintType)
struct A2_API FA2PlayerCosmeticsFragment : public FMassFragment
{
	GENERATED_BODY()
	FA2PlayerCosmeticsFragment(); // 0x1452ec720 (out-of-line; defined in APlayerRenderer.cpp)

	UPROPERTY()
	FTimestamp timestamp; // 0x0000
	UPROPERTY()
	int8 TeamIndex = 0; // 0x0008
	UPROPERTY()
	int32 PartyId = 0; // 0x000C
	UPROPERTY()
	FName CosmeticMeshMetadataName; // 0x0010
	UPROPERTY()
	FA2CosmeticMaterialMetadata CosmeticMaterialMetadata; // 0x0018
	UPROPERTY()
	TArray<FName> EquippedItems; // 0x0088
	UPROPERTY()
	FTeamColor PreferredTeam; // 0x0098
	UPROPERTY()
	FTeamColor CustomTeam; // 0x00B4
	UPROPERTY()
	FTeamColor CurrentTeamColor; // 0x00D0
	UPROPERTY()
	FColor RoleColor; // 0x00EC
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FReplicatedTransformData
{
	GENERATED_BODY()

	UPROPERTY()
	FVector_NetQuantize10 position; // 0x0000
	UPROPERTY()
	FRotator rotation = FRotator(ForceInit); // 0x0018
};

// size 0x110
USTRUCT(BlueprintType)
struct A2_API FReplicatedFrequentData
{
	GENERATED_BODY()
	FReplicatedFrequentData(); // 0x1452ecbb0 (out-of-line; defined in APlayerRenderer.cpp)

	UPROPERTY()
	FTimestamp timestamp; // 0x0000
	UPROPERTY()
	float ping = 0.f; // 0x0008
	UPROPERTY()
	FReplicatedTransformData root; // 0x0010
	UPROPERTY()
	FRotator hmdRotation; // 0x0040
	UPROPERTY()
	FReplicatedTransformData leftHand; // 0x0058
	UPROPERTY()
	FReplicatedTransformData rightHand; // 0x0088
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector_NetQuantize baseVelocity; // 0x00B8
	UPROPERTY()
	uint8 CommsData = 0; // 0x00D0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftThrusterActive = false; // 0x00D1
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightThrusterActive = false; // 0x00D2
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isShielding = false; // 0x00D3
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isStunned = false; // 0x00D4
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isBraking = false; // 0x00D5
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isBigBoosting = false; // 0x00D6
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftClimbing = false; // 0x00D7
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightClimbing = false; // 0x00D8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftColliding = false; // 0x00D9
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightColliding = false; // 0x00DA
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool lowerBodyColliding = false; // 0x00DB
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftSliding = false; // 0x00DC
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightSliding = false; // 0x00DD
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftSlideBrake = false; // 0x00DE
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightSlideBrake = false; // 0x00DF
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftSlidePaddling = false; // 0x00E0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightSlidePaddling = false; // 0x00E1
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bCanHoldBall = false; // 0x00E2
	UPROPERTY()
	int8 tackleGeneration = 0; // 0x00E3
	UPROPERTY()
	uint8 leftHandPose = 0; // 0x00E4
	UPROPERTY()
	uint8 rightHandPose = 0; // 0x00E5
	UPROPERTY()
	uint8 headToFloorDistance = 0; // 0x00E6
	UPROPERTY()
	uint8 CurrentBigChinDistance = 0; // 0x00E7
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> climbingActor; // 0x00E8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector_NetQuantize localClimbOffset; // 0x00F0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float boostPercentage = 0.f; // 0x0108
};

// size 0x118
USTRUCT(BlueprintType)
struct A2_API FA2PlayerReplicatedDataFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	FReplicatedFrequentData FrequentData; // 0x0000
	UPROPERTY(Transient)
	float LastTimeGotRepData = 0.f; // 0x0110
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2PlayerStateFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	int32 PlayerId = 0; // 0x0000
	UPROPERTY(Transient)
	FString PlayerName; // 0x0008
	UPROPERTY(Transient)
	bool bIsLocalPlayer = false; // 0x0018
};

// size 0x370
USTRUCT(BlueprintType)
struct A2_API FA2PlayerTransformsFragment : public FMassFragment
{
	GENERATED_BODY()
	FA2PlayerTransformsFragment(); // 0x1452ec840 (out-of-line; defined in APlayerRenderer.cpp)

	UPROPERTY(Transient)
	FTransform CurrentPawnTrans; // 0x0000
	UPROPERTY(Transient)
	FTransform PrevPawnTrans; // 0x0060
	UPROPERTY(Transient)
	FTransform CurrentLeftHandTrans; // 0x00C0
	UPROPERTY(Transient)
	FTransform CurrentRightHandTrans; // 0x0120
	UPROPERTY(Transient)
	FRotator CurrentHMDRotation; // 0x0180
	UPROPERTY(Transient)
	FTransform CurrentHeadTransWorld; // 0x01A0
	UPROPERTY(Transient)
	FTransform CurrentLeftHandTransWorld; // 0x0200
	UPROPERTY(Transient)
	FTransform CurrentRightHandTransWorld; // 0x0260
	UPROPERTY(Transient)
	bool localVelocityClampActive = false; // 0x02C0
	UPROPERTY(Transient)
	bool localVelocityOverrideActive = false; // 0x02C1
	UPROPERTY(Transient)
	double localVelocityClampStartTime = 0.0; // 0x02C8
	UPROPERTY(Transient)
	double localVelocityClampDuration = 0.0; // 0x02D0
	UPROPERTY(Transient)
	float localVelocityClampAmount = 0.f; // 0x02D8
	UPROPERTY(Transient)
	FVector localVelocityOverrideImpulse = FVector(ForceInit); // 0x02E0
	UPROPERTY(Transient)
	int8 clearVelocityOverrideOnGeneration = 0; // 0x02F8
	UPROPERTY(Transient)
	FVector repPositionCorrectionNeeded = FVector(ForceInit); // 0x0300
	UPROPERTY(Transient)
	float lastGrabNewPlayerTimer = 0.f; // 0x0318
	UPROPERTY(Transient)
	TObjectPtr<AActor> lastGrabbedPlayer; // 0x0320
	UPROPERTY(Transient)
	TArray<TObjectPtr<UA2PlayerEntity>> playersGrabbingPlayer; // 0x0328
	UPROPERTY(Transient)
	uint64 UpdateRemotePawnTransformsLastFrame = 0; // 0x0338
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float playerinterpSpeed = 0.f; // 0x0340
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float bodyPartInterpSpeed = 0.f; // 0x0344
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float repPositionCorrectionRate = 0.f; // 0x0348
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxExtrapolationTime = 0.f; // 0x034C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float multiLerpGrabbingPlayers = 0.f; // 0x0350

	// Non-reflected tail (bin1 #11). Written only by the ctor 0x1452ec840; readers not identified, names unknown.
	// Natural alignment puts them at +0x354..+0x360 (no pad needed); static_asserts in APlayerRenderer.cpp.
	float Unknown354 = 0.f; // +0x354 (ctor 0.05f)
	float Unknown358 = 0.f; // +0x358 (ctor 100.0f)
	float Unknown35C = 0.f; // +0x35C (ctor 500.0f)
	bool bUnknown360 = false; // +0x360 (ctor true)
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RedCoinTimedQuestManagerPair
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AA2ProgressionButtonActor> Button; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AA2RedCoinTimedQuestActor> RedCoinTimedQuest; // 0x0008
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RedCoinTimedQuestArray
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2RedCoinTimedQuestManagerPair> Pairs; // 0x0000
};

class FOnlineSessionSearchResult; // OnlineSubsystem (OnlineSessionSettings.h); forward-declared, A2Types.h is included widely

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FA2SessionSearchResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ConnectString; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Name; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString SessionId; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString FleetName; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EA2SessionFleetCategory FleetCategory = static_cast<EA2SessionFleetCategory>(0); // 0x0040
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 AvailableSlots = 0; // 0x0044
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 TotalSlots = 0; // 0x0048
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 BuildId = 0; // 0x004C

	// Non-reflected (bin0 #2, approved by Theo 2026-12-05): set by UA2SessionSubsystem::OnFindSessionsComplete 0x145429520,
	// copied by the copy ctor 0x14540daf0, null-checked by A2JoinSession 0x145412c30 ("Join session invalid").
	TSharedPtr<FOnlineSessionSearchResult> OnlineResult; // 0x0050
};
static_assert(sizeof(FA2SessionSearchResult) == 0x60, "FA2SessionSearchResult: shipping size 0x60");
static_assert(STRUCT_OFFSET(FA2SessionSearchResult, OnlineResult) == 0x50, "FA2SessionSearchResult::OnlineResult: shipping +0x50");

// size 0x14
USTRUCT(BlueprintType)
struct A2_API FA2SettingsAndSafety
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AnnouncerVolume = 0.f; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MusicVolume = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bMuteMicrophone = false; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SoundEffectsVolume = 0.f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float VOIPVolume = 0.f; // 0x0010
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2SettingsAndSafetyPlayerEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bGhosted = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bMuted = false; // 0x0001
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Name; // 0x0008
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	TObjectPtr<AVRPawn> Pawn; // 0x0018
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2TimedQuestActivePlayer
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	FString Name; // 0x0000
	UPROPERTY(Transient)
	float Time = 0.f; // 0x0010
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> VRPawn; // 0x0018
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsMeshKey
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<UMaterialInterface>> MaterialOverrides; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 NumberCustomDataFloats = 0; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UStaticMesh> StaticMesh; // 0x0018

	// Non-reflected helpers (mc helper #13), defined in UA2VisualEffectsSubsystem.cpp.
	// 0x145309820: StaticMesh's material slots, each replaced by the non-null override at the same index.
	TArray<UMaterialInterface*> GetMaterials() const;
	// 0x14549a690 (TMap/TSet key compare).
	bool operator==(const FA2VisualEffectsMeshKey& Other) const;
};
// Hash used by the TMap/TSet lookups inlined at 0x1454af420 / 0x1454a6e50 (defined in UA2VisualEffectsSubsystem.cpp).
A2_API uint32 GetTypeHash(const FA2VisualEffectsMeshKey& Key);

// Non-reflected (mc helper #13): 8-byte {time, instance id} entries of FA2VisualEffectsSlideBrakeProperties::Instances
// (Time = world-time end, 0x1454ce9b0) and FA2VisualEffectsSpeedLinesProperties::Lines (Time = remaining life, 0x1454cf1e0).
struct FA2VisualEffectsTimedInstance
{
	float Time = 0.f;                 // +0x00
	FPrimitiveInstanceId InstanceId;  // +0x04
};

// Non-reflected (mc helper #13): 0x38-byte trail sample of FA2VisualEffectsTrailProperties::Samples
// (RemoveTrailingComponent 0x1454c05c0 reads InstanceId at +0x18; TickTrails 0x1454cffc0 appends {ZeroVector, -1, location}).
struct FA2VisualEffectsTrailSample
{
	FVector Segment = FVector::ZeroVector;   // +0x00
	FPrimitiveInstanceId InstanceId;         // +0x18
	FVector Location = FVector::ZeroVector;  // +0x20
};

// size 0x90
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsMeshProperties
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float InitialScale = 0.f; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LifeSpan = 0.f; // 0x0004
	// Non-reflected (bin1 #13). TCppStructOps<FA2VisualEffectsMeshProperties>::Construct 0x145306d40 stores dword -1 here and
	// zeroes +0x0C. Meaning unknown (copied as part of the struct by APlayerRenderer 0x145441ce0).
	int32 Unknown08 = -1; // +0x08
	uint8 Pad_0C[0x4] = {}; // +0x0C (Construct writes 0)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FA2VisualEffectsMeshKey StaticMeshKey; // 0x0010
	// Non-reflected (bin1 #13). Construct 0x145306d40 copies the 0x60-byte runtime-initialised global at 0x1496ad0d0
	// (FTransform::Identity) here; APlayerRenderer 0x145441ce0 overwrites it with the spawn transform before AddMeshEffect.
	FTransform Transform = FTransform::Identity; // +0x30
};
// Layout checks for FA2VisualEffectsMeshProperties are in APlayerRenderer.cpp (bin1 #13).

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsMeshPropertiesArray
{
	GENERATED_BODY()

	// Non-reflected (mc helper #13): the only member (reflected size 0x10). Element stride 0x90 (0x14549d2b0, 0x1454ce3e0).
	TArray<FA2VisualEffectsMeshProperties> MeshProperties; // +0x00
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsSlideBrakeProperties
{
	GENERATED_BODY()

	// Non-reflected (mc helper #13, TickSlideBraking 0x1454ce9b0): spawning enabled. Writer not reconstructed yet.
	bool bActive = false; // +0x00
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Cooldown = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float GravityScalar = 0.f; // 0x0008
	// Non-reflected (mc helper #13): selects the APlayerRenderer vector used as spawn orientation
	// (false = renderer shipping +0x580, true = +0x598). Writer not reconstructed yet.
	bool bUseSecondRendererVector = false; // +0x0C
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> InstancedStaticMeshComponent; // 0x0010
	// Non-reflected (mc helper #13): live instances {end time, id}.
	TArray<FA2VisualEffectsTimedInstance> Instances; // +0x18
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LifeSpan = 0.f; // 0x0028
	// Non-reflected (mc helper #13): world time of the next allowed spawn (TimeSeconds + Cooldown).
	float NextSpawnTime = 0.f; // +0x2C
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> VRPawn; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FA2VisualEffectsMeshKey StaticMeshKey; // 0x0038
};

// size 0xB0
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsSpeedLinesProperties
{
	GENERATED_BODY()

	// Non-reflected (mc helper #13, TickSpeedLines 0x1454cf1e0): accumulated speed gain, clamped to AccumulatedVelocityMaximum.
	float AccumulatedVelocity = 0.f; // +0x00
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AccumulatedVelocityLossInterpolationSpeed = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AccumulatedVelocityMaximum = 0.f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float CircleLocationRadius = 0.f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float FastLinesSpawnPeriod = 0.f; // 0x0010
	uint8 Pad_0014[0x4] = {}; // +0x14
	// Non-reflected (mc helper #13): live lines {remaining life, id}.
	TArray<FA2VisualEffectsTimedInstance> Lines; // +0x18
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> InstancedStaticMeshComponent; // 0x0028
	// Non-reflected (mc helper #13): pawn velocity seen on the previous tick.
	FVector LastVelocity = FVector::ZeroVector; // +0x30
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D LifeSpanRange = FVector2D(ForceInit); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LinesSpawnPeriod = 0.f; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MinimumVelocityForSpeedLines = 0.f; // 0x005C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D ScaleRange = FVector2D(ForceInit); // 0x0060
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D Scale = FVector2D(ForceInit); // 0x0070
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FA2VisualEffectsMeshKey StaticMeshKey; // 0x0080
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TargetDistance = 0.f; // 0x00A0
	// Non-reflected (mc helper #13): time accumulated toward the next spawn.
	float SpawnTimer = 0.f; // +0xA4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float VelocityForLines = 0.f; // 0x00A8
};

// size 0x88
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsTrailProperties
{
	GENERATED_BODY()

	// Non-reflected members (mc helper #13); defaults from the AddTrailingComponent exec thunk 0x145309ea0.
	TArray<FA2VisualEffectsTrailSample> Samples; // +0x00
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> InstancedStaticMeshComponent; // 0x0010
	FVector LastLocation = FVector::ZeroVector; // +0x18 (previous component location, TickTrails 0x1454cffc0)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LocationSamplePeriod = 0.f; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D NumberOfInstancesRange = FVector2D(ForceInit); // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Radius = 0.f; // 0x0048
	float InitialComponentScale = 1.f; // +0x4C (component scale X when added, 0x14549de60)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FA2VisualEffectsMeshKey StaticMeshKey; // 0x0050
	float SampleTimer = 0.f; // +0x70 (time toward the next sample, TickTrails 0x1454cffc0)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseGetComponentVelocity = false; // 0x0074
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D VelocityRange = FVector2D(ForceInit); // 0x0078
};

// size 0x88
USTRUCT(BlueprintType)
struct A2_API FApiKeyData
{
	GENERATED_BODY()

	UPROPERTY()
	FString key_id; // 0x0000
	UPROPERTY()
	FString key_hash; // 0x0010
	UPROPERTY()
	FString key_desc; // 0x0020
	UPROPERTY()
	bool active = false; // 0x0030
	UPROPERTY()
	FString key_type; // 0x0038
	UPROPERTY()
	FString owner_id; // 0x0048
	UPROPERTY()
	FString created_by; // 0x0058
	UPROPERTY()
	FString created_at; // 0x0068
	UPROPERTY()
	FString last_used; // 0x0078
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FApiKeyInformation
{
	GENERATED_BODY()

	UPROPERTY()
	FString api_key; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FApiKeyResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString api_key; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FAssignPermsBody
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FString> permissions; // 0x0000
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FAxBatchRenderMeshDesc
{
	GENERATED_BODY()

	UPROPERTY()
	TWeakObjectPtr<AActor> RefActor; // 0x0000

	// Non-reflected (mc helper #16): built by UAxBatchRenderer::RegisterRenderable 0x14547b770 (defaults from FVector::ZeroVector
	// global 0x1494bc2e0, 0.f, -1). Offsets asserted in UAxBatchRenderer.cpp.
	FVector Origin = FVector::ZeroVector;    // shipping +0x08 (AActor::GetActorBounds origin)
	FVector BoxExtent = FVector::ZeroVector; // shipping +0x20 (AActor::GetActorBounds extent)
	float Radius = 0.f;                      // shipping +0x38 (max extent component)
	int32 InstanceIndex = -1;                // shipping +0x3C (ISM instance index, written by UpdateRenderer)
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FAxTickFunction : public FTickFunction
{
	GENERATED_BODY()

};

template<>
struct TStructOpsTypeTraits<FAxTickFunction> : public TStructOpsTypeTraitsBase2<FAxTickFunction>
{
	enum { WithCopy = false };
};

// size 0xD0
USTRUCT(BlueprintType)
struct A2_API FBallSimBallState
{
	GENERATED_BODY()

	UPROPERTY()
	FVector_NetQuantize100 Position; // 0x0000
	UPROPERTY()
	FA2CompressedQuat Rotation; // 0x0018
	UPROPERTY()
	FVector_NetQuantize10 Velocity; // 0x0020
	UPROPERTY()
	FVector_NetQuantize10 AngVelocity; // 0x0038
	UPROPERTY()
	bool bSimulationEnabled = false; // 0x0050
	UPROPERTY()
	bool bIsSliding = false; // 0x0051
	UPROPERTY()
	float PreviousHitTime = 0.f; // 0x0054
	UPROPERTY()
	FVector_NetQuantizeNormal PreviousHitNormal; // 0x0058
	UPROPERTY()
	FVector_NetQuantize10 PreviousLocation; // 0x0070
	UPROPERTY()
	FVector_NetQuantize10 QueuedSetVelocity; // 0x0088
	UPROPERTY()
	bool bIsRolling = false; // 0x00A0
	UPROPERTY()
	FVector_NetQuantizeNormal PreviousRollingNormal; // 0x00A8
	UPROPERTY()
	TArray<FVector_NetQuantize> AppliedVels; // 0x00C0
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FBallSimContactInput
{
	GENERATED_BODY()

	UPROPERTY()
	FVector_NetQuantize10 Position; // 0x0000
	UPROPERTY()
	FA2CompressedQuat Rotation; // 0x0018
	UPROPERTY()
	FVector_NetQuantize Velocity; // 0x0020
	UPROPERTY()
	FVector_NetQuantize InstantVelocity; // 0x0038
};

// size 0x90
USTRUCT(BlueprintType)
struct A2_API FBallSimContactState
{
	GENERATED_BODY()

	UPROPERTY()
	int8 Index = 0; // 0x0000
	UPROPERTY()
	FVector_NetQuantize10 Position; // 0x0008
	UPROPERTY()
	FA2CompressedQuat Rotation; // 0x0020
	UPROPERTY()
	FVector_NetQuantize10 Velocity; // 0x0028
	UPROPERTY()
	FVector_NetQuantize10 InstantVelocity; // 0x0040
	UPROPERTY()
	FVector_NetQuantize10 ParentHMDVelocity; // 0x0058
	UPROPERTY()
	FVector_NetQuantize10 PawnVelocity; // 0x0070
	UPROPERTY()
	bool Colliding = false; // 0x0088
	UPROPERTY()
	bool bPushingPlayerBack = false; // 0x0089
	UPROPERTY()
	float ContactDisabledTimer = 0.f; // 0x008C
};

// size 0x14
USTRUCT(BlueprintType)
struct A2_API FBallSimManagerStats
{
	GENERATED_BODY()

	UPROPERTY()
	int32 ServerFPS = 0; // 0x0000
	UPROPERTY()
	float InputsPerSimPlayerPerSecond = 0.f; // 0x0004
	UPROPERTY()
	int32 ServerFurthestExtrap = 0; // 0x0008
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FBallSimOfflineContactState
{
	GENERATED_BODY()

	UPROPERTY()
	TEnumAsByte<EBallSimContactType> ContactType = TEnumAsByte<EBallSimContactType>(); // 0x0000
	UPROPERTY()
	uint8 PlayerIndex = 0; // 0x0001
	UPROPERTY()
	bool IsLocalPlayer = false; // 0x0002
	UPROPERTY()
	EControllerHand Hand = static_cast<EControllerHand>(0); // 0x0003
	UPROPERTY()
	double LastPropImpactHaptics = 0.0; // 0x0008
	UPROPERTY()
	double LastPropImpactHapticsTime = 0.0; // 0x0010
	UPROPERTY()
	double CollisionStartTime = 0.0; // 0x0018
	UPROPERTY()
	double CollisionEndTime = 0.0; // 0x0020
	UPROPERTY()
	int32 RestingContactHapticMaxSize = 0; // 0x0028
	UPROPERTY()
	TArray<float> RestingContactHapticHistory; // 0x0030
	UPROPERTY()
	int32 CurrentRestingHapticIndex = 0; // 0x0040
	UPROPERTY()
	double LastPropCollisionSoundTime = 0.0; // 0x0048
	UPROPERTY()
	double LastPropCollisionVolume = 0.0; // 0x0050
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FBallSimPlayer
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 PlayerIndex = 0; // 0x0000
	UPROPERTY()
	TWeakObjectPtr<AVRPawn> Pawn; // 0x0004
	UPROPERTY()
	TArray<FBallSimContactState> Contacts; // 0x0010
	UPROPERTY()
	TArray<FBallSimOfflineContactState> OfflineContacts; // 0x0020
};

// size 0x148
USTRUCT(BlueprintType)
struct A2_API FBallSimPlayerInputs
{
	GENERATED_BODY()

	UPROPERTY()
	bool bMissedInputCaughtInBuffer = false; // 0x0000
	UPROPERTY()
	bool bMissedInput = false; // 0x0001
	UPROPERTY()
	int32 CommandFrame = 0; // 0x0004
	UPROPERTY()
	FVector_NetQuantize BaseVelocity; // 0x0008
	UPROPERTY()
	FVector_NetQuantize HMDVelocity; // 0x0020
	UPROPERTY()
	FBallSimContactInput LeftHand; // 0x0038
	UPROPERTY()
	FBallSimContactInput RightHand; // 0x0088
	UPROPERTY()
	FBallSimContactInput Head; // 0x00D8
	UPROPERTY()
	FVector_NetQuantize BodyPos; // 0x0128
	UPROPERTY()
	FA2CompressedQuat BodyRot; // 0x0140
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FBallSimPlayerState
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 PlayerIndex = 0; // 0x0000
	UPROPERTY()
	TArray<FBallSimContactState> ContactStates; // 0x0008
};

// size 0x220
USTRUCT(BlueprintType)
struct A2_API FBallSimReplayBallDebugState
{
	GENERATED_BODY()

	UPROPERTY()
	FVector DebugMoveDelta1 = FVector(ForceInit); // 0x0000
	UPROPERTY()
	FVector DebugMoveDelta2 = FVector(ForceInit); // 0x0018
	UPROPERTY()
	FHitResult Hit1; // 0x0030
	UPROPERTY()
	FHitResult Hit2; // 0x0128
};

// size 0xE0
USTRUCT(BlueprintType)
struct A2_API FBallSimReplayContactDebugState
{
	GENERATED_BODY()

	UPROPERTY()
	FVector HandVel = FVector(ForceInit); // 0x0000
	UPROPERTY()
	FVector AvgHandOnlyVel = FVector(ForceInit); // 0x0018
	UPROPERTY()
	FVector NormalVel = FVector(ForceInit); // 0x0030
	UPROPERTY()
	FVector NormalImpulse = FVector(ForceInit); // 0x0048
	UPROPERTY()
	FVector RelativeVel = FVector(ForceInit); // 0x0060
	UPROPERTY()
	FVector CollisionNormal = FVector(ForceInit); // 0x0078
	UPROPERTY()
	FVector PostImpactPropVel = FVector(ForceInit); // 0x0090
	UPROPERTY()
	FVector ScaledHandVel = FVector(ForceInit); // 0x00A8
	UPROPERTY()
	FVector InitialPropVel = FVector(ForceInit); // 0x00C0
	UPROPERTY()
	double NormalSpeed = 0.0; // 0x00D8
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FBallSimState
{
	GENERATED_BODY()

	UPROPERTY()
	int32 CommandFrame = 0; // 0x0000
	UPROPERTY()
	TArray<FBallSimPlayerState> PlayerStates; // 0x0008
	UPROPERTY()
	TArray<FBallSimBallState> BallStates; // 0x0018
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FBallSimReplayFrame
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FBallSimPlayerInputs> Inputs; // 0x0000
	UPROPERTY()
	TArray<FBallSimReplayContactDebugState> ContactDebugStates; // 0x0010
	UPROPERTY()
	TArray<FBallSimReplayBallDebugState> BallDebugStates; // 0x0020
	UPROPERTY()
	FBallSimState State; // 0x0030
};

// size 0x78
USTRUCT(BlueprintType)
struct A2_API FBallSimReplay
{
	GENERATED_BODY()

	UPROPERTY()
	int32 SimIndex = 0; // 0x0000
	UPROPERTY()
	TArray<FBallSimOfflineContactState> OfflineContactStates; // 0x0008
	UPROPERTY()
	TArray<FBallSimPlayer> Players; // 0x0018
	UPROPERTY()
	TMap<int32, FBallSimReplayFrame> Frames; // 0x0028
};

// size 0xE8. Non-reflected members from ABallSimManager 0x14545ccb0 (create/update), Tick 0x1454863c0 and Step 0x145464630.
USTRUCT(BlueprintType)
struct A2_API FBallSimulation
{
	GENERATED_BODY()

	int32 Version = 0;                 // +0x00 (outline Version this sim was built from)
	int32 Frame = 0;                   // +0x04 current command frame (one per 0.011112 s step)
	bool bUnknown08 = false;           // +0x08 (Step: when set, the local input is never flagged as the last sub-step)
	bool bFixedTimeStep = true;        // +0x09 (Step: consume exactly 0.011112 s, else the whole accumulator)
	double TimeAccumulator = 0.0;      // +0x10
	bool bUnknown18 = false;           // +0x18
	bool bUnknown19 = false;           // +0x19
	UPROPERTY()
	TObjectPtr<ATicketManager> TicketMan; // 0x0020
	TArray<uint8> PlayerIndexes;       // +0x28
	UPROPERTY()
	TArray<FBallSimPlayer> Players; // 0x0038
	UPROPERTY()
	TArray<TObjectPtr<UPrimitiveComponent>> Balls; // 0x0048
	UPROPERTY()
	TArray<FBallSimState> States; // 0x0058
	TMap<uint8, TArray<FBallSimPlayerInputs>> PlayerInputs; // +0x68 (keyed by player index; 32-byte pairs)
	TArray<uint8> UnknownA8;           // +0xA8 (moved with the sim; element type not identified)
	bool bUnknownB8 = false;           // +0xB8
	FBallSimState PendingServerState;  // +0xC0 (applied by Tick 0x14548fc40 when CommandFrame >= 0, then set to -1)
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FBallSimulationOutline
{
	GENERATED_BODY()

	UPROPERTY()
	int32 SimIndex = 0; // 0x0000
	UPROPERTY()
	int32 Version = 0; // 0x0004
	UPROPERTY()
	TObjectPtr<ATicketManager> TicketMan; // 0x0008
	UPROPERTY()
	TArray<uint8> PlayerIndexes; // 0x0010
	UPROPERTY()
	TArray<TObjectPtr<ADiscEntity>> Balls; // 0x0020
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FBallSpawnParameters
{
	GENERATED_BODY()

	UPROPERTY()
	bool IsPersonalBall = false; // 0x0000
	UPROPERTY()
	int32 TargetPlayerIndex = 0; // 0x0004
	UPROPERTY()
	FVector Position = FVector(ForceInit); // 0x0008
	UPROPERTY()
	FString Type; // 0x0020
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FBanRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString reason; // 0x0000
};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FBanResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString expiration; // 0x0020
	UPROPERTY()
	FString reason; // 0x0030
	UPROPERTY()
	bool revoked = false; // 0x0040
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FBansResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FBanResponse> bans; // 0x0000
};

// size 0xA8
USTRUCT(BlueprintType)
struct A2_API FBoostEconomyConfig
{
	GENERATED_BODY()

	FBoostEconomyConfig(); // shipping 0x14530cfe0 (UBasicBoostComponent.cpp)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnabled = false; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RechargeRate = 0.1f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RechargeLimit = 1.0f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RechargeDelay = 1.0f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SlidingGainRate = 1.0f; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ThrusterCostRate = 0.2f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ImpulseCost = 0.5f; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bAllowThrustWhenEmpty = false; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FRuntimeFloatCurve EnergyForceCurve; // 0x0020
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FCameraInfo
{
	GENERATED_BODY()

	UPROPERTY()
	FKey keybind; // 0x0000
	UPROPERTY()
	FString id; // 0x0018
	UPROPERTY()
	FString script; // 0x0028
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FCameraTransform
{
	GENERATED_BODY()

	UPROPERTY()
	FVector position = FVector(ForceInit); // 0x0000
	UPROPERTY()
	FQuat rotation = FQuat(ForceInit); // 0x0020
	UPROPERTY()
	float fieldOfView = 0.f; // 0x0040
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FCellData
{
	GENERATED_BODY()

};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FCellStyle
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_BackgroundColor = false; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor BackgroundColor = FLinearColor(ForceInit); // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_TextColor = false; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor TextColor = FLinearColor(ForceInit); // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_DefaultText = false; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString DefaultText; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_TextJustification = false; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<ETextJustify::Type> TextJustification = TEnumAsByte<ETextJustify::Type>(); // 0x0041
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FCellStyles
{
	GENERATED_BODY()

	// Native members only (no reflected properties, so nothing is serialized by name). Layout per 0x145390d50.
	TOptional<FLinearColor> BackgroundColor;                 // +0x00 (set +0x10)
	TOptional<FLinearColor> TextColor;                       // +0x14 (set +0x24)
	TOptional<FString> DefaultText;                          // +0x28 (set +0x38)
	TOptional<TEnumAsByte<ETextJustify::Type>> TextJustification; // +0x40 (set +0x41)
	int32 StartRow = 0;                                      // +0x44
	int32 StartCol = 0;                                      // +0x48
	int32 EndRow = 0;                                        // +0x4C
	int32 EndCol = 0;                                        // +0x50
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FClientLoginDeployment
{
	GENERATED_BODY()

	UPROPERTY()
	FString deployment_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString station_name; // 0x0020
	UPROPERTY()
	FString deployment_name; // 0x0030
	UPROPERTY()
	FString ip; // 0x0040
	UPROPERTY()
	bool is_whitelist = false; // 0x0050
	UPROPERTY()
	bool is_allowlist = false; // 0x0051
	UPROPERTY()
	bool is_public = false; // 0x0052
	UPROPERTY()
	bool is_joinable = false; // 0x0053
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FClientLoginRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString nonce; // 0x0000
	UPROPERTY()
	FString platform_id; // 0x0010
	UPROPERTY()
	FString username; // 0x0020
	UPROPERTY()
	FString platform; // 0x0030
	UPROPERTY()
	FString device; // 0x0040
};

// size 0x38
USTRUCT(BlueprintType)
struct A2_API FClientLoginResponse
{
	GENERATED_BODY()

	UPROPERTY()
	bool success = false; // 0x0000
	UPROPERTY()
	FString api_key; // 0x0008
	UPROPERTY()
	FString org_scoped_id; // 0x0018
	UPROPERTY()
	TArray<FClientLoginDeployment> server_deployments; // 0x0028
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FCoinType
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AA2RedCoinActor> OverrideBlueprint; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> StaticMeshes; // 0x0008
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInterface> Material; // 0x0010
};

// size 0xB0
USTRUCT(BlueprintType)
struct A2_API FCosmeticData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FA2CosmeticMaterialMetadata MaterialMetadata; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FName MeshNameMetadata; // 0x0070
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FTeamColor PreferredTeamColor; // 0x0078
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FTeamColor CustomTeamColor; // 0x0094
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FCreateDeploymentResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString api_key; // 0x0000
	UPROPERTY()
	FString deployment_id; // 0x0010
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FCreateRoleRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_name; // 0x0000
	UPROPERTY()
	FString role_description; // 0x0010
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FCreateStationRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_name; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FCreateStationResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
};

// size 0x148
USTRUCT(BlueprintType)
struct A2_API FDataTableSpan
{
	GENERATED_BODY()

	UPROPERTY()
	TSubclassOf<UDataTableEntry> TableClass; // 0x0008
	UPROPERTY()
	TObjectPtr<UWidgetTree> WidgetTree; // 0x0010
	UPROPERTY(Instanced)
	TObjectPtr<UDataTableGrid> GridBody; // 0x0018
	UPROPERTY()
	int32 StartRow = 0; // 0x0020
	UPROPERTY()
	int32 StartColumn = 0; // 0x0024
	UPROPERTY()
	int32 RowSpan = 0; // 0x0028
	UPROPERTY()
	int32 ColumnSpan = 0; // 0x002C
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FDeploymentConfigData
{
	GENERATED_BODY()

	UPROPERTY()
	FString deployment_id; // 0x0000
	UPROPERTY()
	FString key; // 0x0010
	UPROPERTY()
	FString value; // 0x0020
	UPROPERTY()
	FString created; // 0x0030
	UPROPERTY()
	FString updated; // 0x0040
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FDeploymentRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString ip; // 0x0000
	UPROPERTY()
	FString deployment_name; // 0x0010
	UPROPERTY()
	FString region; // 0x0020
	UPROPERTY()
	FString version; // 0x0030
	UPROPERTY()
	FString station_id; // 0x0040
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FDeploymentRequestIpAndVersion
{
	GENERATED_BODY()

	UPROPERTY()
	FString ip; // 0x0000
	UPROPERTY()
	FString version; // 0x0010
};

// size 0xE0
USTRUCT(BlueprintType)
struct A2_API FServerDeploymentResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString deployment_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString deployment_name; // 0x0020
	UPROPERTY()
	FString region; // 0x0030
	UPROPERTY()
	FString ip; // 0x0040
	UPROPERTY()
	FString version; // 0x0050
	UPROPERTY()
	FString created; // 0x0060
	UPROPERTY()
	bool online = false; // 0x0070
	UPROPERTY()
	FString last_event; // 0x0078
	UPROPERTY()
	int32 player_count = 0; // 0x0088
	UPROPERTY()
	TMap<FString, FString> config; // 0x0090
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FDeploymentsResponsePage
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	TArray<FServerDeploymentResponse> items; // 0x0010
};

// size 0x90
USTRUCT(BlueprintType)
struct A2_API FDetachedLODChildInfo
{
	GENERATED_BODY()

	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Parent; // 0x0000

	// Non-reflected (mc helper #46; shipping layout from UA2LODComponent::DetachLODChild 0x1454a7840 / ReattachLODChild 0x1454bd7a0;
	// map pair stride 0xB0). Names INFERRED. Asserted in UA2LODComponent.cpp.
	FTransform RelativeTransform;  // +0x10 the child's relative transform when it was detached
	bool bWasActive = false;       // +0x70 IsActive() when it was detached (Activate(false) on reattach)
	TArray<bool> HiddenStates;     // +0x78 [0] = the child's bHiddenInGame, then one per non-null attach child
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FGoalInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 ScoringTeam = 0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector Velocity = FVector(ForceInit); // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float Distance = 0.f; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector GoalPosition = FVector(ForceInit); // 0x0028
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString PlayerScored; // 0x0040
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 GoalPoints = 0; // 0x0050
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Bounces = 0; // 0x0054
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Passes = 0; // 0x0058
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 PlayerScoredTeam = 0; // 0x005C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 PlayerScoredID = 0; // 0x0060
	UPROPERTY(BlueprintReadOnly, Category="A2")
	double Timestamp = 0.0; // 0x0068
};
// 0x14538da30: net-event payload order (UGoalComponent "_GoalComponent_PostGoalWithDisc").
inline FArchive& operator<<(FArchive& Ar, FGoalInfo& Info)
{
	Ar << Info.ScoringTeam << Info.Velocity << Info.Distance << Info.GoalPosition << Info.PlayerScored << Info.GoalPoints << Info.Bounces
	   << Info.Passes << Info.PlayerScoredTeam << Info.PlayerScoredID << Info.Timestamp;
	return Ar;
}

// size 0x1C
USTRUCT(BlueprintType)
struct A2_API FHandReorientationParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ReorientationScale = 0.f; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float LerpIn = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float LerpOut = 0.f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float LerpOutRangeDegrees = 0.f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MinHorizontalSwimHandSpeed = 0.f; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float LingerTime = 0.f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bRequireSurfaceContact = false; // 0x0018
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FImageLoaderMapping
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInstance> Material; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	FString NetVarName; // 0x0008
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FString> ParameterNames; // 0x0018
};

// Non-reflected (bin1 #7): FInstantReplayPlayback::State values (UInstantReplaySubsystem::Tick 0x145487810 switch). Names inferred.
enum class EInstantReplayPlaybackState : int32
{
	NotPlaying = 0,     // Tick logs "Instant Replay NotPlaying" (InstantReplaySubsystem.cpp:156)
	WaitingToStart = 1, // StartInstantReplay 0x145484b00 sets this; StartDelay counts down
	Playing = 2,        // UReplayBuffer::TickPlayback until EndTime / end of buffer
	Finished = 3        // EndDelay counts down; RemoveAll 0x1454516f0 drops the entry once it is <= 0
};

// size 0x80
// Non-reflected layout (bin1 #7): StartInstantReplay 0x145484b00 (entry init), UInstantReplaySubsystem::Tick 0x145487810
// (state machine), notable-player scan 0x145473880, RemoveAll predicate 0x1454516f0. Only Replay is reflected.
USTRUCT(BlueprintType)
struct A2_API FInstantReplayPlayback
{
	GENERATED_BODY()

	float StartDelay = 0.f; // +0x00 (params +0x10; counts down in WaitingToStart)
	float EndDelay = 0.f; // +0x04 (params +0x14; counts down in Finished)
	FDateTime StartTime; // +0x08 (UtcNow - SecondsBefore)
	FDateTime EndTime; // +0x10 (UtcNow + SecondsAfter)

	UPROPERTY()
	TObjectPtr<UReplayBuffer> Replay; // 0x0018

	EInstantReplayPlaybackState State = EInstantReplayPlaybackState::NotPlaying; // +0x20
	TSet<int32> NotablePlayerIndices; // +0x28 (0x50 bytes; indices into FReplayFrame::Players, filled by 0x145473880)
	int32 Arena = 0; // +0x78 (params +0x18; -1 = any arena)
};
#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(FInstantReplayPlayback, Replay) == 0x18, "FInstantReplayPlayback layout");
static_assert(STRUCT_OFFSET(FInstantReplayPlayback, State) == 0x20, "FInstantReplayPlayback layout");
static_assert(STRUCT_OFFSET(FInstantReplayPlayback, NotablePlayerIndices) == 0x28, "FInstantReplayPlayback layout");
static_assert(STRUCT_OFFSET(FInstantReplayPlayback, Arena) == 0x78, "FInstantReplayPlayback layout");
static_assert(sizeof(FInstantReplayPlayback) == 0x80, "FInstantReplayPlayback size");
#endif

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FLODComponentWrapper
{
	GENERATED_BODY()

	UPROPERTY(Instanced)
	TObjectPtr<UA2LODComponent> Component; // 0x0000
	UPROPERTY()
	float Priority = 0.f; // 0x0008
	UPROPERTY()
	float CurrentScalar = 0.f; // 0x000C
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FLUA_CellData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_BackgroundColor = false; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor BackgroundColor = FLinearColor(ForceInit); // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_TextColor = false; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor TextColor = FLinearColor(ForceInit); // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_Text = false; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString Text; // 0x0030
};

// size 0x8
USTRUCT(BlueprintType)
struct A2_API FLayoutGap
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 TargetIndex = 0; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float Gap = 0.f; // 0x0004
};

// size 0x78
USTRUCT(BlueprintType)
struct A2_API FLayoutSettings
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 NumColumns = 0; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 NumRows = 0; // 0x0004
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<float> ColumnFill; // 0x0008
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float DefaultColumnFill = 1.f; // 0x0018 (shipping default ctor 0x145315ffc)
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<float> RowFill; // 0x0020
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float DefaultRowFill = 0.f; // 0x0030
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<float> ColumnWidthOverride; // 0x0038
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<float> RowHeightOverride; // 0x0048
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<FLayoutGap> ColumnGaps; // 0x0058
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<FLayoutGap> RowGaps; // 0x0068
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FLocalPlayerData
{
	GENERATED_BODY()

	UPROPERTY()
	FVector position = FVector(ForceInit); // 0x0000
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FLocalPlayerData2
{
	GENERATED_BODY()

	UPROPERTY()
	FVector position = FVector(ForceInit); // 0x0000
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FLogInServerRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	FString platform; // 0x0020
	UPROPERTY()
	FString device; // 0x0030
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FLogResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString timestamp; // 0x0000
	UPROPERTY()
	FString key_id; // 0x0010
	UPROPERTY()
	FString station_id; // 0x0020
	UPROPERTY()
	FString event_type; // 0x0030
	UPROPERTY()
	FString event_data; // 0x0040
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FStationPerm
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString permission; // 0x0010
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FStationUserData
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	FString discord_id; // 0x0020
	UPROPERTY()
	FString platform; // 0x0030
	UPROPERTY()
	FString created; // 0x0040
	UPROPERTY()
	FString last_login; // 0x0050
};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FLoginServerResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString api_key; // 0x0000
	UPROPERTY()
	FStationUserData user; // 0x0010
	UPROPERTY()
	TArray<FStationPerm> permissions; // 0x0070
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FLogsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FLogResponse> items; // 0x0000
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FLuauPhysicsObjectData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	double timestamp = 0.0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 TeamRecentHit = 0; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 TeamLastHit = 0; // 0x000C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isHolding = false; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isLeftHandHeld = false; // 0x0011
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector position = FVector::ZeroVector; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector velocity = FVector::ZeroVector; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector angVelocity = FVector::ZeroVector; // 0x0048
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 bounces = 0; // 0x0060
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 hitsCount = 0; // 0x0064
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool simulationEnabled = false; // 0x0068
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bShouldUpdate = false; // 0x0069
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FMatchStatsData
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString timestamp; // 0x0010
	UPROPERTY()
	FString deployment_id; // 0x0020
	UPROPERTY()
	FString match_id; // 0x0030
	UPROPERTY()
	FString game_mode_id; // 0x0040
	UPROPERTY()
	FString match_data; // 0x0050
};

// size 0x14
USTRUCT(BlueprintType)
struct A2_API FPageData
{
	GENERATED_BODY()

	UPROPERTY()
	int32 total_items = 0; // 0x0000
	UPROPERTY()
	int32 item_count = 0; // 0x0004
	UPROPERTY()
	int32 page_size = 0; // 0x0008
	UPROPERTY()
	int32 page = 0; // 0x000C
	UPROPERTY()
	int32 pages = 0; // 0x0010
};

// size 0x14
USTRUCT(BlueprintType)
struct A2_API FPageModel
{
	GENERATED_BODY()

	UPROPERTY()
	FPageData page; // 0x0000
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FPermList
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FStationPerm> perms; // 0x0000
	UPROPERTY()
	FString key_id; // 0x0010
	UPROPERTY()
	FString key_type; // 0x0020
	UPROPERTY()
	FString owner_id; // 0x0030
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FPlayerEventData
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString timestamp; // 0x0010
	UPROPERTY()
	FString deployment_id; // 0x0020
	UPROPERTY()
	FString event_type; // 0x0030
	UPROPERTY()
	FString event_data; // 0x0040
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FPlayerPresenceList
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<AAxPlayerState>> Players; // 0x0000
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FPlayerPresenceResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<FString, FPlayerPresenceList> players; // 0x0000
};

// size 0xE0
USTRUCT(BlueprintType)
struct A2_API FPlayerRendererOverrideHandInfo
{
	GENERATED_BODY()

};

// size 0x120
USTRUCT(BlueprintType)
struct A2_API FPropMoveDebugData
{
	GENERATED_BODY()

};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FPseudoResponse
{
	GENERATED_BODY()

	UPROPERTY()
	int32 status_code = 0; // 0x0000
	UPROPERTY()
	FString content; // 0x0008
};

// size 0x38
USTRUCT(BlueprintType)
struct A2_API FRayHit
{
	GENERATED_BODY()

	UPROPERTY()
	bool Successful = false; // 0x0000
	UPROPERTY()
	FVector Position = FVector(ForceInit); // 0x0008
	UPROPERTY()
	FVector Normal = FVector(ForceInit); // 0x0020
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FRecoverySpotInfo
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<AA2OutOfBoundsRecoverySpot> RecoverySpot; // 0x0000
	UPROPERTY()
	TObjectPtr<AA2RecoveryNavNode> NavNode; // 0x0008
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FReplayTransform
{
	GENERATED_BODY()

	FReplayTransform(); // inlined: Position 0 + Rotation (0,0,0,1) stores in 0x145454e60 / 0x145483550 / 0x145455010 (defined in UReplayBuffer.cpp)
	FReplayTransform(const FReplicatedTransformData& Data); // 0x145455300 (defined in UReplayBuffer.cpp)

	UPROPERTY()
	FVector Position; // 0x0000
	UPROPERTY()
	FQuat Rotation; // 0x0020
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FReplayBall
{
	GENERATED_BODY()

	FReplayBall(); // 0x145483550 (defined in UReplayBuffer.cpp)

	UPROPERTY()
	FReplayTransform Transform; // 0x0000
	UPROPERTY()
	FVector Velocity = FVector(ForceInit); // 0x0040
	UPROPERTY()
	int32 Arena = 0; // 0x0058
	UPROPERTY()
	uint8 Type = 0; // 0x005C
	UPROPERTY()
	float Size = 0.f; // 0x0060
	UPROPERTY()
	int32 Index = 0; // 0x0064
	UPROPERTY()
	FColor Color1 = FColor(ForceInit); // 0x0068
	UPROPERTY()
	FColor Color2 = FColor(ForceInit); // 0x006C
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FReplayCosmeticMaterialMetadata
{
	GENERATED_BODY()

	FReplayCosmeticMaterialMetadata(); // inlined: colours = xmmword 0x14735cb50 (1,1,1,1), UVs 0 in 0x145454e60 (defined in UReplayBuffer.cpp)

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor BaseColor; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor MaskColor1; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor MaskColor2; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor MaskColor3; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector2D MaskAtlasUVOffsets; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector2D LogoAtlasUVOffsets; // 0x0050
};

// size 0xC
USTRUCT(BlueprintType)
struct A2_API FReplayGameState
{
	GENERATED_BODY()

	UPROPERTY()
	int32 Team1Score = 0; // 0x0000
	UPROPERTY()
	int32 Team2Score = 0; // 0x0004
	UPROPERTY()
	float GameClock = 0.f; // 0x0008
};

// size 0x1C
USTRUCT(BlueprintType)
struct A2_API FReplayTeamColor
{
	GENERATED_BODY()

	FReplayTeamColor(); // inlined: "NoPreference" stores in 0x145454e60 / 0x145455230 / 0x145482f80 (defined in UReplayBuffer.cpp)
	FReplayTeamColor(const FTeamColor& TeamColor); // 0x145455230 (defined in UReplayBuffer.cpp)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FColor Primary; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FColor Secondary; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamLogoIndex = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FName TeamName; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FName TeamRowId; // 0x0014
};

// size 0x210
USTRUCT(BlueprintType)
struct A2_API FReplayPlayer
{
	GENERATED_BODY()

	FReplayPlayer(); // 0x145454e60 (defined in UReplayBuffer.cpp)
	// Recording fills called by UA2PlayerEntity 0x145427ef0 (defined in UReplayBuffer.cpp; names inferred)
	void SetFromReplicatedData(const FA2PlayerReplicatedDataFragment& Fragment); // 0x145483950
	void SetFromCosmetics(const FA2PlayerCosmeticsFragment& Fragment);           // 0x145482f80
	void SetFromPlayerState(const FA2PlayerStateFragment& Fragment);             // 0x145483830

	UPROPERTY()
	int32 PlayerId = 0; // 0x0000
	UPROPERTY()
	FString PlayerName; // 0x0008
	UPROPERTY()
	bool bIsLocalPlayer = false; // 0x0018
	UPROPERTY()
	FReplayTransform Root; // 0x0020
	UPROPERTY()
	FReplayTransform Head; // 0x0060
	UPROPERTY()
	FReplayTransform LeftHand; // 0x00A0
	UPROPERTY()
	FReplayTransform RightHand; // 0x00E0
	UPROPERTY()
	FVector Velocity = FVector(ForceInit); // 0x0120
	UPROPERTY()
	bool bLeftThrusterActive = false; // 0x0138
	UPROPERTY()
	bool bRightThrusterActive = false; // 0x0139
	UPROPERTY()
	bool bIsBraking = false; // 0x013A
	UPROPERTY()
	bool bIsBigBoosting = false; // 0x013B
	UPROPERTY()
	int32 TeamIndex = 0; // 0x013C
	UPROPERTY()
	FReplayTeamColor PlayerColor; // 0x0140
	UPROPERTY()
	bool bLeftClimbing = false; // 0x015C
	UPROPERTY()
	bool bRightClimbing = false; // 0x015D
	UPROPERTY()
	bool bLeftColliding = false; // 0x015E
	UPROPERTY()
	bool bRightColliding = false; // 0x015F
	UPROPERTY()
	bool bLeftSliding = false; // 0x0160
	UPROPERTY()
	bool bRightSliding = false; // 0x0161
	UPROPERTY()
	uint8 LeftHandPoseBits = 0; // 0x0162
	UPROPERTY()
	uint8 RightHandPoseBits = 0; // 0x0163
	UPROPERTY()
	FVector LocalClimbOffset = FVector(ForceInit); // 0x0168
	UPROPERTY()
	int32 GrabbedByAnotherPlayerCounter = 0; // 0x0180
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString CosmeticMeshMetadataName; // 0x0188
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FReplayCosmeticMaterialMetadata CosmeticMaterialMetadata; // 0x0198
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FName> EquippedItems; // 0x01F8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FColor RoleColor; // 0x0208
	UPROPERTY()
	int32 PartyId = 0; // 0x020C
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FReplaySpectator
{
	GENERATED_BODY()

	FReplaySpectator(); // 0x1454836d0 (defined in UReplayBuffer.cpp)

	UPROPERTY()
	int32 PlayerId = 0; // 0x0000
	UPROPERTY()
	FString PlayerName; // 0x0008
	UPROPERTY()
	bool bIsLocalPlayer = false; // 0x0018
	UPROPERTY()
	uint8 Ping = 0; // 0x0019
	UPROPERTY()
	FReplayTransform Transform; // 0x0020
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FReplayFrame
{
	GENERATED_BODY()

	FReplayFrame(); // 0x145454e10 (defined in UA2ReplaySystem.cpp)

	UPROPERTY()
	bool Interpolated = false; // 0x0000
	UPROPERTY()
	uint8 ReplayVersion = 0; // 0x0001
	UPROPERTY()
	FDateTime Time; // 0x0008
	UPROPERTY()
	uint32 GameVersion = 0; // 0x0010
	UPROPERTY()
	FReplayGameState GameState; // 0x0014
	UPROPERTY()
	TArray<FReplayPlayer> Players; // 0x0020
	UPROPERTY()
	TArray<FReplaySpectator> Spectators; // 0x0030
	UPROPERTY()
	TArray<FReplayBall> Balls; // 0x0040
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FReplayListResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FString> replays; // 0x0000
};

// size 0x88
USTRUCT(BlueprintType)
struct A2_API FReplicatedPhysicsObjectData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	double timestamp = 0.0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> owningActor; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isHolding = false; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isLeftHandHeld = false; // 0x0011
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector_NetQuantize100 position; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FRotator rotation = FRotator(ForceInit); // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector_NetQuantize10 velocity; // 0x0048
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector_NetQuantize10 angVelocity; // 0x0060
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 bounces = 0; // 0x0078
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 hitsCount = 0; // 0x007C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool simulationEnabled = false; // 0x0080
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bShouldUpdate = false; // 0x0081
};

// size 0xB0
USTRUCT(BlueprintType)
struct A2_API FRequestLogResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString timestamp; // 0x0000
	UPROPERTY()
	FString method; // 0x0010
	UPROPERTY()
	FString path; // 0x0020
	UPROPERTY()
	int32 status_code = 0; // 0x0030
	UPROPERTY()
	FString headers; // 0x0038
	UPROPERTY()
	FString request_body; // 0x0048
	UPROPERTY()
	FString response_body; // 0x0058
	UPROPERTY()
	FString client_ip; // 0x0068
	UPROPERTY()
	FString key_id; // 0x0078
	UPROPERTY()
	FString key_type; // 0x0088
	UPROPERTY()
	FString owner_id; // 0x0098
	UPROPERTY()
	float duration = 0.f; // 0x00A8
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FRequestLogsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FRequestLogResponse> items; // 0x0000
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FRoleData
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString role_name; // 0x0020
	UPROPERTY()
	FString role_description; // 0x0030
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FRolePermissionData
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_id; // 0x0000
	UPROPERTY()
	FString permission; // 0x0010
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FRoleResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString role_name; // 0x0020
	UPROPERTY()
	FString role_description; // 0x0030
	UPROPERTY()
	TArray<FString> permissions; // 0x0040
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FRolesResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FRoleResponse> roles; // 0x0000
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FSafeMoveUtil
{
	GENERATED_BODY()

	// The game's copy of UMovementComponent's move helpers, bodies in FSafeMoveUtil.cpp (pawn helper #9).
	// vftable 0x1484D6AA0, 5 slots in shipping order (the next vftable starts at 0x1484D6AC8):
	//   [0] 0x1453156A0 scalar deleting dtor (dtor 0x14549A340 only resets the vptr)
	//   [1] 0x1454AF920 GetPenetrationAdjustment   [2] 0x1454C0FC0 ResolvePenetration
	//   [3] 0x1454BAC10 OverlapTest                 [4] 0x1454B5B40 MoveUpdatedComponent
	// Owners' ctors (e.g. AVRPawn 0x1454D7950) store the vptr and null UpdatedPrimitive; MoveComponentFlags is left unwritten.
	virtual ~FSafeMoveUtil() {}
	virtual FVector GetPenetrationAdjustment(const FHitResult& Hit) const;
	virtual bool ResolvePenetration(const FVector& ProposedAdjustment, const FHitResult& Hit, const FQuat& NewRotationQuat);
	virtual bool OverlapTest(const FVector& Location, const FQuat& RotationQuat, const ECollisionChannel CollisionChannel, const FCollisionShape& CollisionShape, const AActor* IgnoreActor) const;
	virtual bool MoveUpdatedComponent(const FVector& Delta, const FQuat& NewRotation, bool bSweep, FHitResult* OutHit = nullptr, ETeleportType Teleport = ETeleportType::None);

	void Init(EMoveComponentFlags InMoveComponentFlags, TObjectPtr<UPrimitiveComponent> InUpdatedPrimitive); // 0x1454C9350 (name inferred)
	bool SafeMoveUpdatedComponent(const FVector& Delta, const FQuat& NewRotation, bool bSweep, FHitResult& OutHit, ETeleportType Teleport = ETeleportType::None); // 0x1454C1800
	bool SafeMoveUpdatedComponent(const FVector& Delta, const FRotator& NewRotation, bool bSweep, FHitResult& OutHit, ETeleportType Teleport = ETeleportType::None); // 0x1454C19C0

	// Non-reflected; the vptr takes +0x00. offsetof static_asserts in FSafeMoveUtil.cpp.
	EMoveComponentFlags MoveComponentFlags; // shipping +0x08 (4 bytes, then 4 bytes alignment padding)

	UPROPERTY(Instanced)
	TObjectPtr<UPrimitiveComponent> UpdatedPrimitive; // 0x0010
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FServerDeploymentData
{
	GENERATED_BODY()

	UPROPERTY()
	FString deployment_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString deployment_name; // 0x0020
	UPROPERTY()
	FString region; // 0x0030
	UPROPERTY()
	FString ip; // 0x0040
	UPROPERTY()
	FString version; // 0x0050
	UPROPERTY()
	FString created; // 0x0060
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FServerEventData
{
	GENERATED_BODY()

	UPROPERTY()
	FString deployment_id; // 0x0000
	UPROPERTY()
	FString timestamp; // 0x0010
	UPROPERTY()
	FString event_type; // 0x0020
	UPROPERTY()
	FString event_data; // 0x0030
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FServerEventRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString event_type; // 0x0000
	UPROPERTY()
	FString event_data; // 0x0010
};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FServerEventResponse
{
	GENERATED_BODY()

	UPROPERTY()
	int32 idx = 0; // 0x0000
	UPROPERTY()
	FString event_type; // 0x0008
	UPROPERTY()
	FString deployment_id; // 0x0018
	UPROPERTY()
	FString event_data; // 0x0028
	UPROPERTY()
	FString timestamp; // 0x0038
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FServerEventsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FServerEventResponse> server_events; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FServerEventsResponsePage
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FServerEventResponse> items; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FSpeedRecord
{
	GENERATED_BODY()

};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FStation
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString station_name; // 0x0010
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FStationConfig
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool is_whitelist = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool is_allowlist = false; // 0x0001
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool is_public = false; // 0x0002
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString motd; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString logo; // 0x0018
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FStationConfigData
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString key; // 0x0010
	UPROPERTY()
	FString value; // 0x0020
	UPROPERTY()
	FString created; // 0x0030
	UPROPERTY()
	FString updated; // 0x0040
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FStationData
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString station_name; // 0x0010
	UPROPERTY()
	FString created; // 0x0020
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FStationDeploymentsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	TArray<FServerDeploymentResponse> deployments; // 0x0010
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FStationResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString station_name; // 0x0010
	UPROPERTY()
	FString created; // 0x0020
	UPROPERTY()
	TArray<FServerDeploymentResponse> deployments; // 0x0030
	UPROPERTY()
	FString config; // 0x0040
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FStationsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FStationResponse> stations; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FStationsResponsePage
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FStationResponse> items; // 0x0000
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FStyleOverRange
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	FCellStyle Style; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	int32 StartRow = 0; // 0x0048
	UPROPERTY(EditAnywhere, Category="A2")
	int32 StartCol = 0; // 0x004C
	UPROPERTY(EditAnywhere, Category="A2")
	int32 EndRow = 0; // 0x0050
	UPROPERTY(EditAnywhere, Category="A2")
	int32 EndCol = 0; // 0x0054
};

// size 0x2
USTRUCT(BlueprintType)
struct A2_API FSuccessBoolean
{
	GENERATED_BODY()

	UPROPERTY()
	bool success = false; // 0x0000
	UPROPERTY()
	bool user_exists = false; // 0x0001
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FTransition
{
	GENERATED_BODY()

	UPROPERTY()
	float length = 0.f; // 0x0000
	UPROPERTY()
	float easeIn = 0.f; // 0x0004
	UPROPERTY()
	float easeOut = 0.f; // 0x0008
	UPROPERTY()
	double startTime = 0.0; // 0x0010
	UPROPERTY()
	FVector startPosition = FVector(ForceInit); // 0x0018
	UPROPERTY()
	FQuat startRotation = FQuat(ForceInit); // 0x0030
	UPROPERTY()
	float startFieldOfView = 0.f; // 0x0050
	UPROPERTY()
	FString mode; // 0x0058
	UPROPERTY(Instanced)
	TObjectPtr<USpectatorCamera> previousCamera; // 0x0068
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FUpdateStationRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_name; // 0x0000
};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FUserDataResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	FString discord_id; // 0x0020
	UPROPERTY()
	FString platform; // 0x0030
	UPROPERTY()
	FString created; // 0x0040
	UPROPERTY()
	FString last_login; // 0x0050
	UPROPERTY()
	TArray<FRoleResponse> roles; // 0x0060
	UPROPERTY()
	TArray<FBanResponse> ban; // 0x0070
};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FUserInformation
{
	GENERATED_BODY()

	UPROPERTY()
	FString aa_id; // 0x0000
	UPROPERTY()
	FString userid; // 0x0010
	UPROPERTY()
	FString username; // 0x0020
	UPROPERTY()
	FString discord_id; // 0x0030
	UPROPERTY()
	FString platform; // 0x0040
	UPROPERTY()
	FString created; // 0x0050
	UPROPERTY()
	FString last_login; // 0x0060
	UPROPERTY()
	FString global_role; // 0x0070
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FUserRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	FString discord_id; // 0x0020
	UPROPERTY()
	FString platform; // 0x0030
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FUserRoleByNameRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	int32 expires_hours = 0; // 0x0020
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FUserRoleData
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString role_id; // 0x0010
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FUserStationInformation
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString station_name; // 0x0010
	UPROPERTY()
	TArray<FString> permissions; // 0x0020
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FUsersResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FUserDataResponse> users; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FUsersResponsePage
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FUserDataResponse> items; // 0x0000
};

// size 0x110
USTRUCT(BlueprintType)
struct A2_API FVRControllerState
{
	GENERATED_BODY()

	// Non-reflected members (the reflected struct has no properties). Filled every frame by AVRPlayerController::Tick
	// (0x145514370, at AVRPlayerController+0xB08) and by its EnhancedInput handlers; consumed by AVRPawn (0x1454dbb40,
	// copy at pawn+0x358), AVRGorillaPawn (0x1454dba80, by value), APlayerRenderer (+0x5E0) and the controller's listeners.
	FVRControllerState()
		: bLeftGrip(false), bLeftTrigger(false), bLeftBrake(false), bLeftThruster(false)
		, bLeftXTouch(false), bLeftYTouch(false), bLeftThumbsUp(false), bLeftPoint(false)
		, bRightGrip(false), bRightTrigger(false), bRightBigBooster(false), bRightThruster(false)
		, bRightATouch(false), bRightBTouch(false), bRightThumbsUp(false), bRightPoint(false)
	{
		// shipping AVRPlayerController ctor zeroes only +0xC0..+0xDF of the embedded state.
	}

	FVector HeadLocation;            // +0x00 vrCamera relative location
	FRotator HeadRotation;           // +0x18 vrCamera relative rotation
	uint8 UnknownGap30[0x30];        // +0x30 never read/written: scanned AVRPlayerController (0x145500000..0x145530000), AVRPawn (0x1454d0000..), AVRGorillaPawn and APlayerRenderer code; only copied with the struct
	FVector LeftHandLocation;        // +0x60 leftMotionController relative location (made head-relative in Tick when the pawn is an AVRPawn)
	FRotator LeftHandRotation;       // +0x78
	FVector RightHandLocation;       // +0x90 rightMotionController relative location (head-relative, see above)
	FRotator RightHandRotation;      // +0xA8

	// +0xC0 left-hand buttons
	uint8 bLeftGrip : 1;             // bit0: grip axis > 0.5
	uint8 bLeftTrigger : 1;          // bit1: trigger axis > 0.5
	uint8 bLeftBrake : 1;            // bit2: inputBrake held
	uint8 bLeftThruster : 1;         // bit3: inputLeftThruster held
	uint8 bLeftXTouch : 1;           // bit4: X button touched
	uint8 bLeftYTouch : 1;           // bit5: Y button touched
	uint8 bLeftThumbsUp : 1;         // bit6
	uint8 bLeftPoint : 1;            // bit7
	float LeftThrusterValue = 0.f;   // +0xC4 1.0 while the left thruster is held
	float LeftTriggerValue = 0.f;    // +0xC8
	float LeftGripValue = 0.f;       // +0xCC

	// +0xD0 right-hand buttons
	uint8 bRightGrip : 1;            // bit0: grip axis > 0.5
	uint8 bRightTrigger : 1;         // bit1: trigger axis > 0.5
	uint8 bRightBigBooster : 1;      // bit2: inputBigBooster held
	uint8 bRightThruster : 1;        // bit3: inputRightThruster held
	uint8 bRightATouch : 1;          // bit4: A button touched
	uint8 bRightBTouch : 1;          // bit5: B button touched
	uint8 bRightThumbsUp : 1;        // bit6
	uint8 bRightPoint : 1;           // bit7
	float RightThrusterValue = 0.f;  // +0xD4 1.0 while the right thruster is held
	float RightTriggerValue = 0.f;   // +0xD8
	float RightGripValue = 0.f;      // +0xDC

	// +0xE0 (not initialised by the shipping ctor)
	uint8 bBigBooster : 1;           // bit0
	uint8 bBrake : 1;                // bit1
	FVector2f TurnAxis;              // +0xE4 inputTurn 2D value
	FVector2f TurnLeftHandAxis;      // +0xEC inputTurnLeftHand 2D value
	uint8 UnknownTailF4[0x1C];       // +0xF4 never read/written (same scan as +0x30); only copied with the struct
};

// Element of the non-reflected TSet that ATeamDisplay (+0x320) and AWhitelistDisplay (+0x310) embed (same layout as SandboxEngine's
// FLuauUnknownStringKeyedSetElement used for ULuauBehavior +0x3D8).
// From the shared TSparseArray::Empty 0x1417d2200 used by their dtors (0x145349920 / 0x145361940): the sparse element stride is
// 48 bytes (40-byte value + FSetElementId link + hash index) and each element only frees the heap pointer at value +0 (an
// FString/TArray), the remaining 24 bytes are trivially destructible. No code besides the ctors/dtors touches the sets, so the
// real key/value types are not recoverable; this keeps the exact layout and destruction behaviour.
struct FA2UnknownStringKeyedSetElement
{
	FString Key;          // +0x00 (the only member the dtor frees)
	uint64 Value[3] = {}; // +0x10 trivially destructible

	bool operator==(const FA2UnknownStringKeyedSetElement& Other) const { return Key == Other.Key; }
	friend uint32 GetTypeHash(const FA2UnknownStringKeyedSetElement& Element) { return GetTypeHash(Element.Key); }
};
static_assert(sizeof(FA2UnknownStringKeyedSetElement) == 40, "40-byte value (48-byte sparse element)");

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2GateBoxBeginOverlapPawn, AVRPawn*, VRPawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnHeartBallFinishedInterpolation, ADiscEntity*, HeartBall);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2OnInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnInventoryItemAdded, const FA2ItemState&, ItemState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2OnInventoryItemChanged, const FA2ItemState&, OldItemState, const FA2ItemState&, NewItemState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnInventoryItemRemoved, const FA2ItemState&, OldItemState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2OnRefreshOnlineInventoryComplete);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegateLaunchOneParam, const FVector&, ballLaunchLocation);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStartedBlockingSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStunnedSignature);
