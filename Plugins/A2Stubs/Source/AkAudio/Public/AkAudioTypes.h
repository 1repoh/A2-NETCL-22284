// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Curves/RealCurve.h"
#include "Curves/RichCurve.h"
#include "Engine/DataTable.h"
#include "Evaluation/MovieSceneEvalTemplate.h"
#include "UObject/NoExportTypes.h"
#include "AkAudioTypes.generated.h"

class UAkAcousticTexture;
class UAkAudioDeviceShareSet;
class UAkAuxBus;
class UAkCallbackInfo;
class UAkExternalMediaAsset;
class UMovieSceneAkAudioEventSection;
class UMovieSceneAkAudioRTPCSection;
class UPhysicalMaterial;
class UPrimitiveComponent;

UENUM(BlueprintType)
enum class AkAcousticPortalState : uint8
{
	Closed = 0,
	Open = 1,
};

UENUM(BlueprintType)
enum class AkActionOnEventType : uint8
{
	Stop = 0,
	Pause = 1,
	Resume = 2,
	Break = 3,
	ReleaseEnvelope = 4,
};

UENUM(BlueprintType)
enum class AkChannelConfiguration : uint8
{
	Ak_Parent = 0,
	Ak_MainMix = 1,
	Ak_Passthrough = 2,
	Ak_LFE = 3,
	AK_Audio_Objects = 4,
	Ak_1_0 = 5,
	Ak_2_0 = 6,
	Ak_2_1 = 7,
	Ak_3_0 = 8,
	Ak_3_1 = 9,
	Ak_4_0 = 10,
	Ak_4_1 = 11,
	Ak_5_0 = 12,
	Ak_5_1 = 13,
	Ak_7_1 = 14,
	Ak_5_1_2 = 15,
	Ak_7_1_2 = 16,
	Ak_7_1_4 = 17,
	Ak_Auro_9_1 = 18,
	Ak_Auro_10_1 = 19,
	Ak_Auro_11_1 = 20,
	Ak_Auro_13_1 = 21,
	Ak_Ambisonics_1st_order = 22,
	Ak_Ambisonics_2nd_order = 23,
	Ak_Ambisonics_3rd_order = 24,
	Ak_Ambisonics_4th_order = 25,
	Ak_Ambisonics_5th_order = 26,
};

UENUM(BlueprintType)
enum class AkCodecId : uint8
{
	None = 0,
	PCM = 1,
	ADPCM = 2,
	XMA = 3,
	Vorbis = 4,
	ATRAC9 = 12,
	OpusNX = 17,
	AkOpus = 19,
	AkOpusWEM = 20,
};

UENUM(BlueprintType)
enum class AkMeshType : uint8
{
	StaticMesh = 0,
	CollisionMesh = 1,
};

UENUM(BlueprintType)
enum class AkMultiPositionType : uint8
{
	SingleSource = 0,
	MultiSources = 1,
	MultiDirections = 2,
};

UENUM()
enum class AkSpeakerConfiguration : int32
{
	Ak_Speaker_Front_Left = 1,
	Ak_Speaker_Front_Right = 2,
	Ak_Speaker_Front_Center = 4,
	Ak_Speaker_Low_Frequency = 8,
	Ak_Speaker_Back_Left = 16,
	Ak_Speaker_Back_Right = 32,
	Ak_Speaker_Back_Center = 256,
	Ak_Speaker_Side_Left = 512,
	Ak_Speaker_Side_Right = 1024,
	Ak_Speaker_Top = 2048,
	Ak_Speaker_Height_Front_Left = 4096,
	Ak_Speaker_Height_Front_Center = 8192,
	Ak_Speaker_Height_Front_Right = 16384,
	Ak_Speaker_Height_Back_Left = 32768,
	Ak_Speaker_Height_Back_Center = 65536,
	Ak_Speaker_Height_Back_Right = 131072,
};

UENUM(BlueprintType)
enum class EAkAndroidAudioAPI : uint8
{
	AAudio = 0,
	OpenSL_ES = 1,
};

UENUM(BlueprintType)
enum class EAkAudioContext : uint8
{
	Foreign = 0,
	GameplayAudio = 1,
	EditorAudio = 2,
	AlwaysActive = 3,
};

UENUM()
enum class EAkAudioSessionCategory : int32
{
	Ambient = 0,
	SoloAmbient = 1,
	PlayAndRecord = 2,
};

UENUM(BlueprintType)
enum class EAkAudioSessionCategoryOptions : uint8
{
	MixWithOthers = 0,
	DuckOthers = 1,
	AllowBluetooth = 2,
	DefaultToSpeaker = 3,
};

UENUM()
enum class EAkAudioSessionMode : int32
{
	Default = 0,
	VoiceChat = 1,
	GameChat = 2,
	VideoRecording = 3,
	Measurement = 4,
	MoviePlayback = 5,
	VideoChat = 6,
};

UENUM(BlueprintType)
enum class EAkCallbackType : uint8
{
	EndOfEvent = 0,
	Marker = 2,
	Duration = 3,
	Starvation = 5,
	MusicPlayStarted = 7,
	MusicSyncBeat = 8,
	MusicSyncBar = 9,
	MusicSyncEntry = 10,
	MusicSyncExit = 11,
	MusicSyncGrid = 12,
	MusicSyncUserCue = 13,
	MusicSyncPoint = 14,
	MIDIEvent = 16,
};

UENUM()
enum class EAkChannelConfigType : int32
{
	Anonymous = 0,
	Standard = 1,
	Ambisonic = 2,
};

UENUM(BlueprintType)
enum class EAkChannelMask : uint8
{
	FrontLeft = 0,
	FrontRight = 1,
	FrontCenter = 2,
	LowFrequency = 3,
	BackLeft = 4,
	BackRight = 5,
	BackCenter = 8,
	SideLeft = 9,
	SideRight = 10,
	Top = 11,
	HeightFrontLeft = 12,
	HeightFrontCenter = 13,
	HeightFrontRight = 14,
	HeightBackLeft = 15,
	HeightBackCenter = 16,
	HeightBackRight = 17,
};

UENUM(BlueprintType)
enum EAkCollisionChannel : int
{
	EAKCC_WorldStatic = 0,
	EAKCC_WorldDynamic = 1,
	EAKCC_Pawn = 2,
	EAKCC_Visibility = 3,
	EAKCC_Camera = 4,
	EAKCC_PhysicsBody = 5,
	EAKCC_Vehicle = 6,
	EAKCC_Destructible = 7,
	EAKCC_UseIntegrationSettingsDefault = 8,
};

UENUM()
enum class EAkCommSystem : int32
{
	Socket = 0,
	HTCS = 1,
};

UENUM(BlueprintType)
enum class EAkCurveInterpolation : uint8
{
	Log3 = 0,
	Sine = 1,
	Log1 = 2,
	InvSCurve = 3,
	Linear = 4,
	SCurve = 5,
	Exp1 = 6,
	SineRecip = 7,
	Exp3 = 8,
	LastFadeCurve = 8,
	Constant = 9,
};

UENUM(BlueprintType)
enum class EAkFitToGeometryMode : uint8
{
	OrientedBox = 0,
	AlignedBox = 1,
	ConvexPolyhedron = 2,
};

UENUM(BlueprintType)
enum class EAkMidiCcValues : uint8
{
	AkMidiCcBankSelectCoarse = 0,
	AkMidiCcModWheelCoarse = 1,
	AkMidiCcBreathCtrlCoarse = 2,
	AkMidiCcCtrl3Coarse = 3,
	AkMidiCcFootPedalCoarse = 4,
	AkMidiCcPortamentoCoarse = 5,
	AkMidiCcDataEntryCoarse = 6,
	AkMidiCcVolumeCoarse = 7,
	AkMidiCcBalanceCoarse = 8,
	AkMidiCcCtrl9Coarse = 9,
	AkMidiCcPanPositionCoarse = 10,
	AkMidiCcExpressionCoarse = 11,
	AkMidiCcEffectCtrl1Coarse = 12,
	AkMidiCcEffectCtrl2Coarse = 13,
	AkMidiCcCtrl14Coarse = 14,
	AkMidiCcCtrl15Coarse = 15,
	AkMidiCcGenSlider1 = 16,
	AkMidiCcGenSlider2 = 17,
	AkMidiCcGenSlider3 = 18,
	AkMidiCcGenSlider4 = 19,
	AkMidiCcCtrl20Coarse = 20,
	AkMidiCcCtrl21Coarse = 21,
	AkMidiCcCtrl22Coarse = 22,
	AkMidiCcCtrl23Coarse = 23,
	AkMidiCcCtrl24Coarse = 24,
	AkMidiCcCtrl25Coarse = 25,
	AkMidiCcCtrl26Coarse = 26,
	AkMidiCcCtrl27Coarse = 27,
	AkMidiCcCtrl28Coarse = 28,
	AkMidiCcCtrl29Coarse = 29,
	AkMidiCcCtrl30Coarse = 30,
	AkMidiCcCtrl31Coarse = 31,
	AkMidiCcBankSelectFine = 32,
	AkMidiCcModWheelFine = 33,
	AkMidiCcBreathCtrlFine = 34,
	AkMidiCcCtrl3Fine = 35,
	AkMidiCcFootPedalFine = 36,
	AkMidiCcPortamentoFine = 37,
	AkMidiCcDataEntryFine = 38,
	AkMidiCcVolumeFine = 39,
	AkMidiCcBalanceFine = 40,
	AkMidiCcCtrl9Fine = 41,
	AkMidiCcPanPositionFine = 42,
	AkMidiCcExpressionFine = 43,
	AkMidiCcEffectCtrl1Fine = 44,
	AkMidiCcEffectCtrl2Fine = 45,
	AkMidiCcCtrl14Fine = 46,
	AkMidiCcCtrl15Fine = 47,
	AkMidiCcCtrl20Fine = 52,
	AkMidiCcCtrl21Fine = 53,
	AkMidiCcCtrl22Fine = 54,
	AkMidiCcCtrl23Fine = 55,
	AkMidiCcCtrl24Fine = 56,
	AkMidiCcCtrl25Fine = 57,
	AkMidiCcCtrl26Fine = 58,
	AkMidiCcCtrl27Fine = 59,
	AkMidiCcCtrl28Fine = 60,
	AkMidiCcCtrl29Fine = 61,
	AkMidiCcCtrl30Fine = 62,
	AkMidiCcCtrl31Fine = 63,
	AkMidiCcHoldPedal = 64,
	AkMidiCcPortamentoOnOff = 65,
	AkMidiCcSustenutoPedal = 66,
	AkMidiCcSoftPedal = 67,
	AkMidiCcLegatoPedal = 68,
	AkMidiCcHoldPedal2 = 69,
	AkMidiCcSoundVariation = 70,
	AkMidiCcSoundTimbre = 71,
	AkMidiCcSoundReleaseTime = 72,
	AkMidiCcSoundAttackTime = 73,
	AkMidiCcSoundBrightness = 74,
	AkMidiCcSoundCtrl6 = 75,
	AkMidiCcSoundCtrl7 = 76,
	AkMidiCcSoundCtrl8 = 77,
	AkMidiCcSoundCtrl9 = 78,
	AkMidiCcSoundCtrl10 = 79,
	AkMidiCcGeneralButton1 = 80,
	AkMidiCcGeneralButton2 = 81,
	AkMidiCcGeneralButton3 = 82,
	AkMidiCcGeneralButton4 = 83,
	AkMidiCcReverbLevel = 91,
	AkMidiCcTremoloLevel = 92,
	AkMidiCcChorusLevel = 93,
	AkMidiCcCelesteLevel = 94,
	AkMidiCcPhaserLevel = 95,
	AkMidiCcDataButtonP1 = 96,
	AkMidiCcDataButtonM1 = 97,
	AkMidiCcNonRegisterCoarse = 98,
	AkMidiCcNonRegisterFine = 99,
	AkMidiCcAllSoundOff = 120,
	AkMidiCcAllControllersOff = 121,
	AkMidiCcLocalKeyboard = 122,
	AkMidiCcAllNotesOff = 123,
	AkMidiCcOmniModeOff = 124,
	AkMidiCcOmniModeOn = 125,
	AkMidiCcOmniMonophonicOn = 126,
	AkMidiCcOmniPolyphonicOn = 127,
};

UENUM(BlueprintType)
enum class EAkMidiEventType : uint8
{
	AkMidiEventTypeInvalid = 0,
	AkMidiEventTypeNoteOff = 128,
	AkMidiEventTypeNoteOn = 144,
	AkMidiEventTypeNoteAftertouch = 160,
	AkMidiEventTypeController = 176,
	AkMidiEventTypeProgramChange = 192,
	AkMidiEventTypeChannelAftertouch = 208,
	AkMidiEventTypePitchBend = 224,
	AkMidiEventTypeSysex = 240,
	AkMidiEventTypeEscape = 247,
	AkMidiEventTypeMeta = 255,
};

UENUM()
enum class EAkPanningRule : int32
{
	Speakers = 0,
	Headphones = 1,
};

UENUM(BlueprintType)
enum class EAkResult : uint8
{
	NotImplemented = 0,
	Success = 1,
	Fail = 2,
	PartialSuccess = 3,
	NotCompatible = 4,
	AlreadyConnected = 5,
	InvalidFile = 7,
	AudioFileHeaderTooLarge = 8,
	MaxReached = 9,
	InvalidID = 14,
	IDNotFound = 15,
	InvalidInstanceID = 16,
	NoMoreData = 17,
	InvalidStateGroup = 20,
	ChildAlreadyHasAParent = 21,
	InvalidLanguage = 22,
	CannotAddItselfAsAChild = 23,
	InvalidParameter = 31,
	ElementAlreadyInList = 35,
	PathNotFound = 36,
	PathNoVertices = 37,
	PathNotRunning = 38,
	PathNotPaused = 39,
	PathNodeAlreadyInList = 40,
	PathNodeNotInList = 41,
	DataNeeded = 43,
	NoDataNeeded = 44,
	DataReady = 45,
	NoDataReady = 46,
	InsufficientMemory = 52,
	Cancelled = 53,
	UnknownBankID = 54,
	BankReadError = 56,
	InvalidSwitchType = 57,
	FormatNotReady = 63,
	WrongBankVersion = 64,
	FileNotFound = 66,
	DeviceNotReady = 67,
	BankAlreadyLoaded = 69,
	RenderedFX = 71,
	ProcessNeeded = 72,
	ProcessDone = 73,
	MemManagerNotInitialized = 74,
	StreamMgrNotInitialized = 75,
	SSEInstructionsNotSupported = 76,
	Busy = 77,
	UnsupportedChannelConfig = 78,
	PluginMediaNotAvailable = 79,
	MustBeVirtualized = 80,
	CommandTooLarge = 81,
	RejectedByFilter = 82,
	InvalidCustomPlatformName = 83,
	DLLCannotLoad = 84,
	DLLPathNotFound = 85,
	NoJavaVM = 86,
	OpenSLError = 87,
	PluginNotRegistered = 88,
	DataAlignmentError = 89,
	DeviceNotCompatible = 90,
	DuplicateUniqueID = 91,
	InitBankNotLoaded = 92,
	DeviceNotFound = 93,
	PlayingIDNotFound = 94,
	InvalidFloatValue = 95,
	FileFormatMismatch = 96,
	NoDistinctListener = 97,
	ACP_Error = 98,
	ResourceInUse = 99,
	InvalidBankType = 100,
	AlreadyInitialized = 101,
	NotInitialized = 102,
	FilePermissionError = 103,
	UnknownFileError = 104,
	TooManyConcurrentOperations = 105,
	InvalidFileSize = 106,
	Deferred = 107,
	FilePathTooLong = 108,
};

UENUM()
enum class EAkUnrealAudioRouting : int32
{
	Custom = 0,
	Separate = 1,
	AudioLink = 2,
	AudioMixer = 3,
	EnableWwiseOnly = 4,
	EnableUnrealOnly = 5,
};

UENUM(BlueprintType)
enum class ERTPCValueType : uint8
{
	Default = 0,
	Global = 1,
	GameObject = 2,
	PlayingID = 3,
	Unavailable = 4,
};

UENUM(BlueprintType)
enum class EReflectionFilterBits : uint8
{
	Wall = 0,
	Ceiling = 1,
	Floor = 2,
};

UENUM(BlueprintType)
enum class PanningRule : uint8
{
	PanningRule_Speakers = 0,
	PanningRule_Headphones = 1,
};

// size 0x10
USTRUCT(BlueprintType)
struct AKAUDIO_API FAKWaapiJsonObject
{
	GENERATED_BODY()

};

// size 0x18
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkAcousticSurface
{
	GENERATED_BODY()

	UPROPERTY()
	uint32 Texture = 0; // 0x0000
	UPROPERTY()
	float Occlusion = 0.f; // 0x0004
	UPROPERTY()
	FString Name; // 0x0008
};

// size 0x30
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkAcousticTextureParams
{
	GENERATED_BODY()

	UPROPERTY()
	FVector4 AbsorptionValues; // 0x0000
};

// size 0x30
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkAdvancedInitializationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint32 IO_MemorySize = 0; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 IO_Granularity = 0; // 0x0004
	UPROPERTY(EditAnywhere, Category="A2")
	float TargetAutoStreamBufferLength = 0.f; // 0x0008
	UPROPERTY(EditAnywhere, Category="A2")
	bool UseStreamCache = false; // 0x000C
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 MaximumPinnedBytesInCache = 0; // 0x0010
	UPROPERTY(EditAnywhere, Category="A2")
	bool EnableGameSyncPreparation = false; // 0x0014
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 ContinuousPlaybackLookAhead = 0; // 0x0018
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 MonitorQueuePoolSize = 0; // 0x001C
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 MaximumHardwareTimeoutMs = 0; // 0x0020
	UPROPERTY(EditAnywhere, Category="A2")
	bool DebugOutOfRangeCheckEnabled = false; // 0x0024
	UPROPERTY(EditAnywhere, Category="A2")
	float DebugOutOfRangeLimit = 0.f; // 0x0028
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 VmPageSize = 0; // 0x002C
};

// size 0x3C
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkAdvancedInitializationSettingsWithMultiCoreRendering : public FAkAdvancedInitializationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	bool EnableMultiCoreRendering = false; // 0x0030
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 MaxNumJobWorkers = 0; // 0x0034
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 JobWorkerMaxExecutionTimeUSec = 0; // 0x0038
};

// size 0x44
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkAndroidAdvancedInitializationSettings : public FAkAdvancedInitializationSettingsWithMultiCoreRendering
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint32 AudioAPI = 0; // 0x003C
	UPROPERTY(EditAnywhere, Category="A2")
	bool RoundFrameSizeToHardwareSize = false; // 0x0040
	UPROPERTY(EditAnywhere, Category="A2")
	bool UseLowLatencyMode = false; // 0x0041
	UPROPERTY(EditAnywhere, Category="A2")
	bool bVerboseSink = false; // 0x0042
};

// size 0xC
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkAudioSession
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Config, Category="A2")
	EAkAudioSessionCategory AudioSessionCategory; // 0x0000
	UPROPERTY(EditAnywhere, Config, Category="A2")
	uint32 AudioSessionCategoryOptions = 0; // 0x0004
	UPROPERTY(EditAnywhere, Config, Category="A2")
	EAkAudioSessionMode AudioSessionMode; // 0x0008
};

// size 0x10
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkBoolPropertyToControl
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FString ItemProperty; // 0x0000
};

// size 0x4
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkChannelMask
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 ChannelMask = 0; // 0x0000
};

// size 0x28
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkMainOutputSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	FString AudioDeviceShareSet; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 DeviceID = 0; // 0x0010
	UPROPERTY(EditAnywhere, Category="A2")
	EAkPanningRule PanningRule; // 0x0014
	UPROPERTY(EditAnywhere, Category="A2")
	EAkChannelConfigType ChannelConfigType; // 0x0018
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 ChannelMask = 0; // 0x001C
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 NumberOfChannels = 0; // 0x0020
};

// size 0x2C
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkSpatialAudioSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint32 MaxSoundPropagationDepth = 0; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	float MovementThreshold = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 NumberOfPrimaryRays = 0; // 0x0008
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 ReflectionOrder = 0; // 0x000C
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 DiffractionOrder = 0; // 0x0010
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 MaxEmitterRoomAuxSends = 0; // 0x0014
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 DiffractionOnReflectionsOrder = 0; // 0x0018
	UPROPERTY(EditAnywhere, Category="A2")
	float MaximumPathLength = 0.f; // 0x001C
	UPROPERTY(EditAnywhere, Category="A2")
	float CPULimitPercentage = 0.f; // 0x0020
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 LoadBalancingSpread = 0; // 0x0024
	UPROPERTY(EditAnywhere, Category="A2")
	bool EnableGeometricDiffractionAndTransmission = false; // 0x0028
	UPROPERTY(EditAnywhere, Category="A2")
	bool CalcEmitterVirtualPosition = false; // 0x0029
};

// size 0x70
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkCommonInitializationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint32 MaximumNumberOfMemoryPools = 0; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 MaximumNumberOfPositioningPaths = 0; // 0x0004
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 CommandQueueSize = 0; // 0x0008
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 SamplesPerFrame = 0; // 0x000C
	UPROPERTY(EditAnywhere, Category="A2")
	FAkMainOutputSettings MainOutputSettings; // 0x0010
	UPROPERTY(EditAnywhere, Category="A2")
	float StreamingLookAheadRatio = 0.f; // 0x0038
	UPROPERTY(EditAnywhere, Category="A2")
	uint16 NumberOfRefillsInVoice = 0; // 0x003C
	UPROPERTY(EditAnywhere, Category="A2")
	FAkSpatialAudioSettings SpatialAudioSettings; // 0x0040
};

// size 0x78
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkCommonInitializationSettingsWithSampleRate : public FAkCommonInitializationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Config, Category="A2")
	uint32 SampleRate = 0; // 0x0070
};

// size 0x18
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkCommunicationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint32 PoolSize = 0; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	uint16 DiscoveryBroadcastPort = 0; // 0x0004
	UPROPERTY(EditAnywhere, Category="A2")
	uint16 CommandPort = 0; // 0x0006
	UPROPERTY(EditAnywhere, Category="A2")
	FString NetworkName; // 0x0008
};

// size 0x20
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkCommunicationSettingsWithCommSelection : public FAkCommunicationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Config, Category="A2")
	EAkCommSystem CommunicationSystem; // 0x0018
};

// size 0x20
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkCommunicationSettingsWithSystemInitialization : public FAkCommunicationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Config, Category="A2")
	bool InitializeSystemComms = false; // 0x0018
};

// size 0x38
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkExternalSourceInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString ExternalSrcName; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	AkCodecId CodecID; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString FileName; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UAkExternalMediaAsset> ExternalSourceAsset; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool IsStreamed = false; // 0x0030
};

// size 0x8
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkTriangle
{
	GENERATED_BODY()

	UPROPERTY()
	uint16 Point0 = 0; // 0x0000
	UPROPERTY()
	uint16 Point1 = 0; // 0x0002
	UPROPERTY()
	uint16 Point2 = 0; // 0x0004
	UPROPERTY()
	uint16 Surface = 0; // 0x0006
};

// size 0x50
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkGeometryData
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FVector> Vertices; // 0x0000
	UPROPERTY()
	TArray<FAkAcousticSurface> Surfaces; // 0x0010
	UPROPERTY()
	TArray<FAkTriangle> Triangles; // 0x0020
	UPROPERTY()
	TArray<TObjectPtr<UPhysicalMaterial>> ToOverrideAcousticTexture; // 0x0030
	UPROPERTY()
	TArray<TObjectPtr<UPhysicalMaterial>> ToOverrideOcclusion; // 0x0040
};

// size 0x18
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkGeometrySurfaceOverride
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UAkAcousticTexture> AcousticTexture; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableOcclusionOverride = false; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OcclusionValue = 0.f; // 0x000C
	UPROPERTY()
	float SurfaceArea = 0.f; // 0x0010
};

// size 0x30
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkGeometrySurfacePropertiesToMap
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	TSoftObjectPtr<UAkAcousticTexture> AcousticTexture; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	float OcclusionValue = 0.f; // 0x0028
};

// size 0x44
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkIOSAdvancedInitializationSettings : public FAkAdvancedInitializationSettingsWithMultiCoreRendering
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint32 uNumSpatialAudioPointSources = 0; // 0x003C
	UPROPERTY(EditAnywhere, Category="A2")
	bool bVerboseSystemOutput = false; // 0x0040
};

// size 0x44
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkMacAdvancedInitializationSettings : public FAkAdvancedInitializationSettingsWithMultiCoreRendering
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint32 uNumSpatialAudioPointSources = 0; // 0x003C
	UPROPERTY(EditAnywhere, Category="A2")
	bool bVerboseSystemOutput = false; // 0x0040
};

// size 0x2
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkMidiEventBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EAkMidiEventType Type; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Chan = 0; // 0x0001
};

// size 0x4
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkMidiCc : public FAkMidiEventBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EAkMidiCcValues Cc; // 0x0002
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Value = 0; // 0x0003
};

// size 0x3
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkMidiChannelAftertouch : public FAkMidiEventBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Value = 0; // 0x0002
};

// size 0x4
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkMidiGeneric : public FAkMidiEventBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Param1 = 0; // 0x0002
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Param2 = 0; // 0x0003
};

// size 0x4
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkMidiNoteAftertouch : public FAkMidiEventBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Note = 0; // 0x0002
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Value = 0; // 0x0003
};

// size 0x4
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkMidiNoteOnOff : public FAkMidiEventBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Note = 0; // 0x0002
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Velocity = 0; // 0x0003
};

// size 0x8
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkMidiPitchBend : public FAkMidiEventBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 ValueLsb = 0; // 0x0002
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 ValueMsb = 0; // 0x0003
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 FullValue = 0; // 0x0004
};

// size 0x3
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkMidiProgramChange : public FAkMidiEventBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 ProgramNum = 0; // 0x0002
};

// size 0x10
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkOutputSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UAkAudioDeviceShareSet> AudioDeviceShareSet; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 IdDevice = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	PanningRule PanRule; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	AkChannelConfiguration ChannelConfig; // 0x000D
};

// size 0x50
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkPS5AdvancedInitializationSettings : public FAkAdvancedInitializationSettingsWithMultiCoreRendering
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	bool UseHardwareCodecLowLatencyMode = false; // 0x003C
	UPROPERTY(EditAnywhere, Category="A2")
	bool bVorbisHwAcceleration = false; // 0x003D
	UPROPERTY(EditAnywhere, Category="A2")
	bool bEnable3DAudioSync = false; // 0x003E
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 uNumOperationsForHwMixing = 0; // 0x0040
	UPROPERTY(EditAnywhere, Category="A2")
	bool bPlotQueueLevel = false; // 0x0044
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 NumAudioOut2Ports = 0; // 0x0048
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 NumAudioOut2ObjectPorts = 0; // 0x004C
};

// size 0x10
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkPropertyToControl
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FString ItemProperty; // 0x0000
};

// size 0x28
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkReverbDescriptor
{
	GENERATED_BODY()

	UPROPERTY(Transient, Instanced)
	TObjectPtr<UPrimitiveComponent> Primitive; // 0x0018
};

// size 0x24
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkSegmentInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 CurrentPosition = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 PreEntryDuration = 0; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 ActiveDuration = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 PostExitDuration = 0; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 RemainingLookAheadTime = 0; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float BeatDuration = 0.f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float BarDuration = 0.f; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float GridDuration = 0.f; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float GridOffset = 0.f; // 0x0020
};

// size 0x50
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkSurfaceEdgeInfo
{
	GENERATED_BODY()

};

// size 0x30
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkSurfaceEdgeVerts
{
	GENERATED_BODY()

};

// size 0x18
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkSurfacePoly
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UAkAcousticTexture> Texture; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Occlusion = 0.f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool EnableSurface = false; // 0x000C
	UPROPERTY()
	float SurfaceArea = 0.f; // 0x0010
};

// size 0x44
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkTVOSAdvancedInitializationSettings : public FAkAdvancedInitializationSettingsWithMultiCoreRendering
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	uint32 uNumSpatialAudioPointSources = 0; // 0x003C
	UPROPERTY(EditAnywhere, Category="A2")
	bool bVerboseSystemOutput = false; // 0x0040
};

// size 0x10
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkWaapiFieldNames
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString FieldName; // 0x0000
};

// size 0x8
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkWaapiSubscriptionId
{
	GENERATED_BODY()

};

// size 0x10
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkWaapiUri
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Uri; // 0x0000
};

// size 0x44
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkWinGDKAdvancedInitializationSettings : public FAkAdvancedInitializationSettingsWithMultiCoreRendering
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	bool UseHeadMountedDisplayAudioDevice = false; // 0x003C
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 uMaxSystemAudioObjects = 0; // 0x0040
};

// size 0x44
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkWindowsAdvancedInitializationSettings : public FAkAdvancedInitializationSettingsWithMultiCoreRendering
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	bool UseHeadMountedDisplayAudioDevice = false; // 0x003C
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 MaxSystemAudioObjects = 0; // 0x0040
};

// size 0x30
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkWwiseObjectDetails
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FString ItemName; // 0x0000
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FString ItemPath; // 0x0010
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FString ItemId; // 0x0020
};

// size 0x40
USTRUCT(BlueprintType)
struct AKAUDIO_API FAkWwiseItemToControl
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, Category="A2")
	FAkWwiseObjectDetails ItemPicked; // 0x0000
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FString ItemPath; // 0x0030
};

// size 0x28
USTRUCT(BlueprintType)
struct AKAUDIO_API FMovieSceneAkAudioEventTemplate : public FMovieSceneEvalTemplate
{
	GENERATED_BODY()

	UPROPERTY(Instanced)
	TObjectPtr<UMovieSceneAkAudioEventSection> Section; // 0x0020
};

// size 0x28
USTRUCT(BlueprintType)
struct AKAUDIO_API FMovieSceneAkAudioRTPCTemplate : public FMovieSceneEvalTemplate
{
	GENERATED_BODY()

	UPROPERTY(Instanced)
	TObjectPtr<UMovieSceneAkAudioRTPCSection> Section; // 0x0020
};

// size 0x14
USTRUCT(BlueprintType)
struct AKAUDIO_API FMovieSceneTangentDataSerializationHelper
{
	GENERATED_BODY()

	UPROPERTY()
	float ArriveTangent = 0.f; // 0x0000
	UPROPERTY()
	float LeaveTangent = 0.f; // 0x0004
	UPROPERTY()
	TEnumAsByte<ERichCurveTangentWeightMode> TangentWeightMode; // 0x0008
	UPROPERTY()
	float ArriveTangentWeight = 0.f; // 0x000C
	UPROPERTY()
	float LeaveTangentWeight = 0.f; // 0x0010
};

// size 0x1C
USTRUCT(BlueprintType)
struct AKAUDIO_API FMovieSceneFloatValueSerializationHelper
{
	GENERATED_BODY()

	UPROPERTY()
	float Value = 0.f; // 0x0000
	UPROPERTY()
	TEnumAsByte<ERichCurveInterpMode> InterpMode; // 0x0004
	UPROPERTY()
	TEnumAsByte<ERichCurveTangentMode> TangentMode; // 0x0005
	UPROPERTY()
	FMovieSceneTangentDataSerializationHelper Tangent; // 0x0008
};

// size 0x30
USTRUCT(BlueprintType)
struct AKAUDIO_API FMovieSceneFloatChannelSerializationHelper
{
	GENERATED_BODY()

	UPROPERTY()
	TEnumAsByte<ERichCurveExtrapolation> PreInfinityExtrap; // 0x0000
	UPROPERTY()
	TEnumAsByte<ERichCurveExtrapolation> PostInfinityExtrap; // 0x0001
	UPROPERTY()
	TArray<int32> Times; // 0x0008
	UPROPERTY()
	TArray<FMovieSceneFloatValueSerializationHelper> Values; // 0x0018
	UPROPERTY()
	float DefaultValue = 0.f; // 0x0028
	UPROPERTY()
	bool bHasDefaultValue = false; // 0x002C
};

// size 0x38
USTRUCT(BlueprintType)
struct AKAUDIO_API FWwiseDecayAuxBusRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Decay = 0.f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TSoftObjectPtr<UAkAuxBus> AuxBus; // 0x0010
};

// size 0x38
USTRUCT(BlueprintType)
struct AKAUDIO_API FWwiseGeometrySurfacePropertiesRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TSoftObjectPtr<UAkAcousticTexture> AcousticTexture; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TransmissionLoss = 0.f; // 0x0030
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAkOnCheckBoxComponentStateChanged, bool, bIsChecked);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAkOnFloatValueChangedEvent, float, Value);
DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnAkPostEventCallback, EAkCallbackType, CallbackType, UAkCallbackInfo*, CallbackInfo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBoolPropertyDropDetected, const FString&, PropertyDropped);
DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnEventCallback, const FAkWaapiSubscriptionId&, SubscriptionId, const FAKWaapiJsonObject&, WaapiJsonObject);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemBoolPropertyDragDetected, const FString&, PropertyDragged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemBoolPropertySelectionChanged, const FString&, PropertySelected);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnItemDragDetected, const FGuid&, ItemDraggedID, const FString&, ItemDraggedName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemDropDetected, const FGuid&, ItemDroppedID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemPropertyDragDetected, const FString&, PropertyDragged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemPropertySelectionChanged, const FString&, PropertySelected);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemSelectionChanged, const FGuid&, ItemSelectedID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPropertyDropDetected, const FString&, PropertyDropped);
DECLARE_DYNAMIC_DELEGATE_OneParam(FOnSetCurrentAudioCultureCallback, bool, Succeeded);
DECLARE_DYNAMIC_DELEGATE(FOnWaapiConnectionLost);
DECLARE_DYNAMIC_DELEGATE(FOnWaapiProjectLoaded);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWwiseItemDropDetected, const FGuid&, ItemDroppedID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPostEventAsyncOutputPin, int32, PlayingID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPostEventAtLocationAsyncOutputPin, int32, PlayingID);
