// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Containers/Set.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2AnimationSubsystem.generated.h"

class UA2AnimationSubsystem;
class UA2AnimationSubsystemDataAsset;
class USkeleton;
class USceneComponent;

// ---- Native animation manager (anim helper #1). Original source: A2\Source\A2\Private\Animation\A2AnimationSubsystemImpl.cpp
// ---- (log records 0x1485526c8 / 0x1485527b0). The type name is inferred from that file name. Layout from its ctor 0x14535c7f0,
// ---- dtor 0x145361280 and allocation in UA2AnimationSubsystem::Initialize 0x1453736e0 (FMemory::Malloc(0x230, 16)).
// ---- Element types marked "opaque" are only sized/destroyed here; nothing in the reconstruction reads them yet.

/** Per-instance animation inputs, 0xF0 bytes. Built by APlayerRenderer::UpdateAnimationInputs 0x145448930 (layout from there),
 *  copied whole into FA2AnimationSubsystemImpl::InstanceInputs[Id] by UA2AnimationSubsystem::SetAnimationInputs 0x14537d3c0. */
struct FA2AnimationInputs
{
	FMatrix44f Head;          // +0x00
	FMatrix44f LeftHand;      // +0x40
	FMatrix44f RightHand;     // +0x80
	FPlane4f FloorPlane;      // +0xC0
	FVector2D LocalVelocity;  // +0xD0 (only X/Y of the actor-local base velocity)
	uint8 LeftHandPose = 0;   // +0xE0
	uint8 RightHandPose = 0;  // +0xE1
};
static_assert(STRUCT_OFFSET(FA2AnimationInputs, LeftHand) == 0x40, "FA2AnimationInputs +0x40");
static_assert(STRUCT_OFFSET(FA2AnimationInputs, RightHand) == 0x80, "FA2AnimationInputs +0x80");
static_assert(STRUCT_OFFSET(FA2AnimationInputs, FloorPlane) == 0xC0, "FA2AnimationInputs +0xC0");
static_assert(STRUCT_OFFSET(FA2AnimationInputs, LocalVelocity) == 0xD0, "FA2AnimationInputs +0xD0");
static_assert(STRUCT_OFFSET(FA2AnimationInputs, LeftHandPose) == 0xE0, "FA2AnimationInputs +0xE0");
static_assert(STRUCT_OFFSET(FA2AnimationInputs, RightHandPose) == 0xE1, "FA2AnimationInputs +0xE1");
static_assert(sizeof(FA2AnimationInputs) == 0xF0, "FA2AnimationInputs is 0xF0 (stride in 0x14537d3c0 / memset in 0x1453764f0)");

/** 36-byte per-instance record at manager +0x118: three FVector3f. 0x145378d80 writes +0x00 and (optionally) +0x0C. Meaning unknown. */
struct FA2AnimInstanceVectors
{
	FVector3f Vector0;  // +0x00
	FVector3f Vector1;  // +0x0C
	FVector3f Vector2;  // +0x18 (not written by any reconstructed function)
};
static_assert(sizeof(FA2AnimInstanceVectors) == 0x24, "FA2AnimInstanceVectors is 0x24");

/** 32-byte data-asset record at manager +0x128 (searched by FindDataAssetIndex 0x145370050). Filled by post-init 0x1453650a0 (TODO). */
struct FA2AnimDataAssetRecord
{
	FName DataAssetName;            // +0x00 (compared as one qword)
	FName SkeletonName;             // +0x08 (compared with Skeleton->GetFName() in 0x145370050)
	int32 BakedDataIndex = 0;       // +0x10 index into FA2AnimationSubsystemImpl::BakedData
	uint8 Unknown14[0x0C] = {};     // +0x14 opaque
};
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME // shipping FName is 8 bytes
static_assert(STRUCT_OFFSET(FA2AnimDataAssetRecord, SkeletonName) == 0x08, "FA2AnimDataAssetRecord +0x08");
static_assert(STRUCT_OFFSET(FA2AnimDataAssetRecord, BakedDataIndex) == 0x10, "FA2AnimDataAssetRecord +0x10");
static_assert(sizeof(FA2AnimDataAssetRecord) == 0x20, "FA2AnimDataAssetRecord is 0x20");
#endif

/** 0x90-byte layer of a baked set (opaque except the count read by 0x145362100 at +0x48). */
struct FA2AnimBakedLayer
{
	uint8 Unknown00[0x40];
	TArray<uint8> Unknown40;  // +0x40 element type unknown (TODO); 0x145362100 reads its Num() (+0x48)
	uint8 Unknown50[0x40];
};
static_assert(STRUCT_OFFSET(FA2AnimBakedLayer, Unknown40) == 0x40, "FA2AnimBakedLayer +0x40");
static_assert(sizeof(FA2AnimBakedLayer) == 0x90, "FA2AnimBakedLayer is 0x90");

/** 0x3D0-byte baked set; two live in each FA2AnimBakedData (+0xA0, +0x470). this of 0x145362100. */
struct FA2AnimBakedSet
{
	TArray<FA2AnimBakedLayer, TFixedAllocator<3>> Layers;  // +0x000 (inline 3 * 0x90, Num +0x1B0)
	uint8 Unknown1B8[0x10];
	TArray<uint8> Unknown1C8;  // +0x1C8 element type unknown (TODO); 0x145362100 reads its Num() (+0x1D0)
	uint8 Unknown1D8[0x3D0 - 0x1D8];
};
static_assert(STRUCT_OFFSET(FA2AnimBakedSet, Unknown1C8) == 0x1C8, "FA2AnimBakedSet +0x1C8");
static_assert(sizeof(FA2AnimBakedSet) == 0x3D0, "FA2AnimBakedSet is 0x3D0");

/** 12-byte socket record of a baked data set (+0xC10 table; searched by SocketName in AttachToSocket 0x1453623c0). mc helper #46; names INFERRED. */
struct FA2AnimSocketRecord
{
	FName SocketName;   // +0x00 (compared as one qword)
	int32 BoneIndex;    // +0x08 (not read by the reconstructed code)
};
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME // shipping FName is 8 bytes
static_assert(sizeof(FA2AnimSocketRecord) == 0x0C, "FA2AnimSocketRecord stride 12 (0x1453623c0)");
#endif

/** 0xC30-byte baked animation data at manager +0x138 (stride in 0x1453764f0). Opaque; the real element dtor is 0x145360e90 (TODO). */
struct FA2AnimBakedData
{
	uint8 Unknown000[0xA0];
	FA2AnimBakedSet Set0;  // +0x0A0
	FA2AnimBakedSet Set1;  // +0x470
	uint8 Unknown840[0xC10 - 0x840];
	TArray<FA2AnimSocketRecord> Sockets;  // +0xC10 (mc helper #46: the former NumC18 is this array's Num, +0xC18)
	uint8 UnknownC20[0x10];
};
static_assert(STRUCT_OFFSET(FA2AnimBakedData, Set0) == 0xA0, "FA2AnimBakedData +0xA0");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, Set1) == 0x470, "FA2AnimBakedData +0x470");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, Sockets) == 0xC10, "FA2AnimBakedData +0xC10");
static_assert(sizeof(FA2AnimBakedData) == 0xC30, "FA2AnimBakedData is 0xC30");

/** 0x20-byte per-layer instance state (inline element of FA2AnimInstanceState::Layers). */
struct FA2AnimInstanceLayerState
{
	uint8 Unknown00[0x10];             // not initialised by the ctor (TFixedAllocator storage)
	TArray<FTransform3f> Transforms;   // +0x10 sized by 0x145362100 (SetNumZeroed)
};
static_assert(sizeof(FA2AnimInstanceLayerState) == 0x20, "FA2AnimInstanceLayerState is 0x20");

/** 0x88-byte per-instance state at manager +0x1D8 / +0x1E8 (default ctor inlined in 0x14535c7f0; dtor loop 0x145361180). */
struct FA2AnimInstanceState
{
	uint8 Unknown00 = 0;                 // +0x00
	uint8 Unknown01[7];                  // +0x01 (not written)
	uint8 Unknown08 = 0;                 // +0x08
	bool bInitialized = false;           // +0x09 set by 0x145362100 (name inferred)
	uint8 Unknown0A = 0;                 // +0x0A
	int32 Unknown0C = 0;                 // +0x0C
	TArray<FTransform3f> Transforms;     // +0x10
	TArray<FA2AnimInstanceLayerState, TFixedAllocator<3>> Layers;  // +0x20 (Num +0x80, Max +0x84 = 3)
};
static_assert(STRUCT_OFFSET(FA2AnimInstanceState, bInitialized) == 0x09, "FA2AnimInstanceState +0x09");
static_assert(STRUCT_OFFSET(FA2AnimInstanceState, Unknown0C) == 0x0C, "FA2AnimInstanceState +0x0C");
static_assert(STRUCT_OFFSET(FA2AnimInstanceState, Transforms) == 0x10, "FA2AnimInstanceState +0x10");
static_assert(STRUCT_OFFSET(FA2AnimInstanceState, Layers) == 0x20, "FA2AnimInstanceState +0x20");
static_assert(sizeof(FA2AnimInstanceState) == 0x88, "FA2AnimInstanceState is 0x88");

/** Opaque fixed-size blocks (element types unknown). */
struct FA2AnimBlock16 { uint8 Bytes[0x10]; };
struct FA2AnimBlock64 { uint8 Bytes[0x40]; };
struct FA2AnimBlock128 { uint8 Bytes[0x80]; };

/** 0x38-byte element of manager +0x218 (dtor 0x1434500a0 frees three arrays at +0x08/+0x18/+0x28). Element types unknown. */
struct FA2AnimUnknown218Entry
{
	uint8 Unknown00[8];
	TArray<uint8> Unknown08;
	TArray<uint8> Unknown18;
	TArray<uint8> Unknown28;
};
static_assert(sizeof(FA2AnimUnknown218Entry) == 0x38, "FA2AnimUnknown218Entry is 0x38");

/** The native manager owned by UA2AnimationSubsystem (+0x40). 0x230 bytes, 16-byte aligned allocation. */
struct alignas(16) FA2AnimationSubsystemImpl
{
	static constexpr int32 MaxInstances = 512;  // 0x200 in 0x14535c7f0
	static constexpr int32 MaxBones = 64;       // 0x40 inner sizes in 0x14535c7f0 (name inferred)

	/** 0x14535c7f0 */
	explicit FA2AnimationSubsystemImpl(UA2AnimationSubsystem* InSubsystem);
	// dtor 0x145361280 = compiler-generated member destruction (verified order); BakedData's element dtor is TODO.

	/** 0x1453764f0: pops a free id and initialises its per-instance data. Returns -1 when none is free. */
	int32 AllocateInstance(UObject* Owner, FName DataAssetName, bool bInUnknown28, bool bFirstPerson);
	/** 0x145370050 (called on DataAssetRecords): index of the data asset by name, or by the owner's skeleton when the name is None. */
	int32 FindDataAssetIndex(UObject* Owner, FName DataAssetName) const;
	/** 0x145362100 (FA2AnimBakedSet member in shipping): sizes an instance state from a baked set. */
	static void InitInstanceState(const FA2AnimBakedSet& Set, FA2AnimInstanceState& State);

	UA2AnimationSubsystem* Subsystem = nullptr;           // +0x000
	TArray<int32> FreeInstanceIds;                        // +0x008 (stack; ctor pushes 511..0)
	TArray<UObject*> InstanceOwners;                      // +0x018
	TArray<uint8> InstanceUnknown28;                      // +0x028
	TArray<int32> InstanceDataAssetIndices;               // +0x038 (-1 = none)
	TArray<int32> InstanceFlags;                          // +0x048 (0x145379110; 0xFF at allocation)
	TArray<int32> FreeAttachmentIndices;                  // +0x058 (0x14537c9d0)
	TMap<USceneComponent*, int32> AttachedComponents;     // +0x068 component -> index in Subsystem->Attachments (pair stride 24: 0x1453623c0 Emplace
	                                                      // 0x1413685e0, 0x14536afa0 lookup + Remove 0x141114ca0; mc helper #46)
	int32 Unknown0B8 = 1;                                 // +0x0B8
	TArray<FA2AnimationInputs> InstanceInputs;            // +0x0C0 (0x14537d3c0)
	int32 FirstPersonInstanceId = -1;                     // +0x0D0 (set in the ctor body; name inferred)
	uint8 Unknown0D4[0x10];                               // +0x0D4 not initialised by the ctor; zeroed by AllocateInstance(bFirstPerson)
	uint8 Unknown0E4[0x30] = {};                          // +0x0E4
	uint8 Pad114[4];                                      // +0x114
	TArray<FA2AnimInstanceVectors> InstanceVectors;       // +0x118 (0x145378d80)
	TArray<FA2AnimDataAssetRecord> DataAssetRecords;      // +0x128
	TArray<FA2AnimBakedData> BakedData;                   // +0x138
	TArray<TArray<FA2AnimBlock64>> InstanceAnimationData; // +0x148 (0x145370bc0)
	TArray<TArray<FA2AnimBlock64>> InstanceUnknown158;    // +0x158
	TArray<FA2AnimBlock64> Unknown168;                    // +0x168
	TArray<FA2AnimBlock64> Unknown178;                    // +0x178
	TArray<TArray<FA2AnimBlock128>> InstanceUnknown188;   // +0x188
	TArray<TArray<FA2AnimBlock64>> InstanceUnknown198;    // +0x198
	TArray<TArray<int32>> InstanceUnknown1A8;             // +0x1A8
	TArray<int32> Unknown1B8;                             // +0x1B8
	TArray<FA2AnimBlock16> Unknown1C8;                    // +0x1C8
	TArray<FA2AnimInstanceState> InstanceStates0;         // +0x1D8
	TArray<FA2AnimInstanceState> InstanceStates1;         // +0x1E8
	TArray<TArray<FTransform3f>> InstanceTransforms;      // +0x1F8
	TArray<int32> Unknown208;                             // +0x208
	TArray<FA2AnimUnknown218Entry> Unknown218;            // +0x218
	bool bUnknown228 = true;                              // +0x228
};

// shipping size 0x70
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2AnimationSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	// Native animation manager, shipping +0x40 (declared first so it sits right after UTickableWorldSubsystem; asserted in the .cpp).
	FA2AnimationSubsystemImpl* AnimationManager = nullptr;

	UPROPERTY()
	TArray<TObjectPtr<UA2AnimationSubsystemDataAsset>> ReferencedDataAssets; // 0x0048
	UPROPERTY()
	TArray<FA2AnimAttachment> Attachments; // 0x0058
	UPROPERTY()
	bool bPuppetMode = false; // 0x0068

	UFUNCTION(BlueprintCallable, Category="A2")
	void GatherComponents(); // thunk 0x1452deac0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPuppetMode(bool bDoPuppetMode); // thunk 0x1452df7b0

	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

	// ---- Native API (non-reflected; names inferred from behaviour). Owner is the registering object (APlayerRenderer in shipping).
	/** 0x145376800: AnimationManager->AllocateInstance(Owner, DataAssetName, false, bFirstPerson). */
	int32 RegisterInstance(UObject* Owner, FName DataAssetName, bool bFirstPerson);
	/** 0x14537c9d0: frees Id if Owner still owns it. */
	void UnregisterInstance(int32 InstanceId, UObject* Owner);
	/** 0x14537d3c0: AnimationManager->InstanceInputs[InstanceId] = Inputs. Owner is passed but unused. */
	void SetAnimationInputs(int32 InstanceId, UObject* Owner, const FA2AnimationInputs& Inputs);
	/** 0x145378d80: InstanceVectors[InstanceId].Vector0 = A; if bSetB, .Vector1 = B. Owner unused. */
	void SetInstanceVectors(int32 InstanceId, UObject* Owner, const FVector3f& A, const FVector3f& B, bool bSetB);
	/** 0x145379110: AnimationManager->InstanceFlags[InstanceId] = Flags. */
	void SetInstanceFlags(int32 InstanceId, int32 Flags);
	/** 0x145370bc0: &AnimationManager->InstanceAnimationData[InstanceId]. */
	TArray<FA2AnimBlock64>* GetInstanceAnimationData(int32 InstanceId);
	/** 0x1453623c0 (mc helper #46; name INFERRED): records Component as attached to SocketName of InstanceId's baked data, with LocalTransform. */
	void AttachToSocket(int32 InstanceId, FName SocketName, const FMatrix& LocalTransform, USceneComponent* Component);
	/** 0x14536afa0 (mc helper #46; name INFERRED): frees Component's attachment record. InstanceId and SocketName are not read. */
	void DetachFromSocket(int32 InstanceId, FName SocketName, USceneComponent* Component);
};
