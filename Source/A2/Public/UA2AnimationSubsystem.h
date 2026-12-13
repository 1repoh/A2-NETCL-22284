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
class UPoseAsset;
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

/** 32-byte data-asset record at manager +0x128 (searched by FindDataAssetIndex 0x145370050). Filled by post-init 0x1453650a0. */
struct FA2AnimDataAssetRecord
{
	FName DataAssetName;            // +0x00 (compared as one qword) = DataAsset->GetFName()
	FName SkeletonName;             // +0x08 (compared with Skeleton->GetFName() in 0x145370050) = DataAsset->PlayerSkeleton->GetFName()
	int32 BakedDataIndex = 0;       // +0x10 index into FA2AnimationSubsystemImpl::BakedData
	int32 Pad14 = 0;                // +0x14 (stack garbage in shipping)
	UA2AnimationSubsystemDataAsset* DataAsset = nullptr; // +0x18 (0x1453650a0 stores the asset pointer here)
};
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME // shipping FName is 8 bytes
static_assert(STRUCT_OFFSET(FA2AnimDataAssetRecord, SkeletonName) == 0x08, "FA2AnimDataAssetRecord +0x08");
static_assert(STRUCT_OFFSET(FA2AnimDataAssetRecord, BakedDataIndex) == 0x10, "FA2AnimDataAssetRecord +0x10");
static_assert(STRUCT_OFFSET(FA2AnimDataAssetRecord, DataAsset) == 0x18, "FA2AnimDataAssetRecord +0x18");
static_assert(sizeof(FA2AnimDataAssetRecord) == 0x20, "FA2AnimDataAssetRecord is 0x20");
#endif

/** 0x30-byte baked pose (BakePose 0x1453662c0): a UPoseAsset evaluated at weight 1 over a filter bone list. Transforms[i] belongs to
 *  BoneIndices[i]; BoneNames are the pose asset tracks that fall inside the filter (filled on the first bake only). */
struct FA2AnimPoseRecord
{
	TArray<FTransform3f> Transforms;  // +0x00 (0x145366010: rotation normalized, translation / scale narrowed)
	TArray<int32> BoneIndices;        // +0x10
	TArray<FName> BoneNames;          // +0x20
};
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FA2AnimPoseRecord) == 0x30, "FA2AnimPoseRecord is 0x30");
#endif

/** 0x90-byte finger layer of a baked hand set: the layer's three poses over one finger bone list (bake 0x145366d30). */
struct FA2AnimBakedLayer
{
	FA2AnimPoseRecord Closed;    // +0x00 ("Thumb/Trigger/Grip Closed": the data asset's Closed pose)
	FA2AnimPoseRecord Neutral;   // +0x30 (Neutral pose; 0x145362100 sizes the layer state from its BoneIndices, Num +0x48)
	FA2AnimPoseRecord Extended;  // +0x60 (thumb: Thumbs Up, trigger: Point, grip: Flat)
};
static_assert(STRUCT_OFFSET(FA2AnimBakedLayer, Neutral) == 0x30, "FA2AnimBakedLayer +0x30");
static_assert(sizeof(FA2AnimBakedLayer) == 0x90, "FA2AnimBakedLayer is 0x90");

/** Named hand poses in FA2AnimBakedSet::NamedPoses (bake order 0x145366d30; the high nibble of a hand pose byte selects one). */
enum class EA2AnimNamedHandPose : uint8
{
	Neutral, Flat, Closed, GrabBall, Horns, OK, Peace, Point, Shaka, ThumbsUp, FingerGun, Num
};

/** 0x3D0-byte baked hand set; two live in each FA2AnimBakedData (+0xA0 left, +0x470 right). */
struct FA2AnimBakedSet
{
	TArray<FA2AnimBakedLayer, TFixedAllocator<3>> Layers;      // +0x000 thumb / trigger / grip (inline 3 * 0x90, Num +0x1B0)
	TArray<FA2AnimPoseRecord, TFixedAllocator<11>> NamedPoses; // +0x1B8 EA2AnimNamedHandPose order (inline 11 * 0x30, Num +0x3C8)
};
static_assert(STRUCT_OFFSET(FA2AnimBakedSet, NamedPoses) == 0x1B8, "FA2AnimBakedSet +0x1B8");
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

/** 8-byte sway bone record (FA2AnimBakedData +0x870; built by 0x145368270 from the data asset's SwayBones). */
struct FA2AnimSwayBone
{
	int32 BoneIndex = INDEX_NONE;  // +0x0
	float Stiffness = 0.5f;        // +0x4 1.2 for the bone named "Chest", else 0.5 (name inferred)
};
static_assert(sizeof(FA2AnimSwayBone) == 8, "FA2AnimSwayBone is 8 bytes");

/** 0x140-byte per-arm bone data inside FA2AnimBakedData (left +0x890, right +0x9D0; same ctor/bake pattern 0x140 apart).
 *  Indices filled by 0x145367380 / 0x145367560 (names inferred from the data asset fields they are looked up from). */
struct alignas(16) FA2AnimArmData
{
	int32 HandBoneIndex = -1;         // +0x00 bone of the data asset's Left/RightHandSocket (0x145367560)
	int32 ElbowBoneIndex = -1;        // +0x04 Left/RightElbowBone
	int32 ShoulderBoneIndex = -1;     // +0x08 Left/RightShoulderBone
	int32 ElbowParentBoneIndex = -1;  // +0x0C parent of the elbow bone, when that parent is not the shoulder
	int32 HandParentBoneIndex = -1;   // +0x10 parent of the hand bone, when that parent is not the elbow
	// +0x14..+0x20 baked by BakeArm 0x145364ae0 from ComponentBasePose (names inferred from the solver 0x14536b370).
	float UpperArmLength = 0.f;       // +0x14 |elbow - shoulder|
	float ForearmLength = 0.f;        // +0x18 |elbow - hand|
	float ElbowParentToElbow = 0.f;   // +0x1C |elbow - ElbowParentBone| (when that bone exists)
	float HandParentToHand = 0.f;     // +0x20 |hand - HandParentBone| (when that bone exists)
	uint8 Unknown24[0x0C] = {};       // +0x24
	FMatrix44f HandSocketMatrix;      // +0x30 FTransform(socket RelativeRotation, RelativeLocation) as a matrix
	FMatrix44f HandSocketInverse;     // +0x70 its inverse
	FMatrix44f ShoulderAxisCorrection; // +0xB0 inverse of the basis whose X is the elbow's local offset (0x145364ae0)
	TArray<int32> HandBones;          // +0xF0 every descendant of the hand bone, sorted (0x145369160; named-pose filter)
	TArray<TArray<int32>, TFixedAllocator<3>> FingerBoneLists; // +0x100 thumb / trigger / grip bones (Num +0x130; grip = the rest of HandBones)
	uint8 Unknown138[0x08] = {};      // +0x138
};
static_assert(STRUCT_OFFSET(FA2AnimArmData, HandSocketMatrix) == 0x30, "FA2AnimArmData +0x30");
static_assert(STRUCT_OFFSET(FA2AnimArmData, HandSocketInverse) == 0x70, "FA2AnimArmData +0x70");
static_assert(STRUCT_OFFSET(FA2AnimArmData, FingerBoneLists) == 0x100, "FA2AnimArmData +0x100");
static_assert(sizeof(FA2AnimArmData) == 0x140, "FA2AnimArmData is 0x140");

/** 0xC30-byte baked animation data at manager +0x138 (stride in 0x1453764f0). ctor 0x14535ea30; element dtor 0x145360e90 = member destruction (compiler-generated here). */
struct alignas(16) FA2AnimBakedData
{
	FA2AnimBakedData(); // 0x14535ea30

	TArray<int32> ParentIndices;           // +0x000 per bone: RefSkeleton FinalRefBoneInfo[i].ParentIndex (0x145367380)
	int32 NumBones = 0;                    // +0x010
	int32 HeadBoneIndex = -1;              // +0x014 bone of the data asset's HeadSocket (0x145367560)
	int32 PogoBoneIndex = -1;              // +0x018 bone of the data asset's PogoSocket (bake step 2 0x145364f40, only when bEnablePogo)
	uint8 Pad01C[4] = {};
	TArray<FMatrix44f> LocalBasePose;      // +0x020 Num 64 (ctor); per bone FinalRefBonePose[i] as a matrix (0x145365c80). Copied into
	                                       //        every instance's InstanceLocalPose at the start of each Tick.
	TArray<FMatrix44f> ComponentBasePose;  // +0x030 Num 64 (ctor); LocalBasePose accumulated to component space (0x14536a130)
	FA2AnimPoseRecord LookStraightPose;    // +0x040 data asset LookStraightPose over HeadChainBones (bake step 3)
	FA2AnimPoseRecord LookDownPose;        // +0x070 data asset LookDownPose over HeadChainBones
	FA2AnimBakedSet Set0;                  // +0x0A0 left hand poses (bake step 3)
	FA2AnimBakedSet Set1;                  // +0x470 right hand poses (bake step 3)
	TArray<int32> HeadChainBones;          // +0x840 head bone -> root, plus the top bone's direct children, sorted (0x145365770)
	TArray<int32> ArmChainBones;           // +0x850 union of both hand -> root chains, sorted (0x1453647b0)
	TArray<int32> PogoChainBones;          // +0x860 pogo bone -> root, reversed (root first)
	TArray<FA2AnimSwayBone> SwayBones;     // +0x870 sorted by bone (0x145368270)
	TArray<int32> SwayChainBones;          // +0x880 union of the sway bones' chains to the root, sorted (0x145368270)
	FA2AnimArmData LeftArm;                // +0x890
	FA2AnimArmData RightArm;               // +0x9D0
	FMatrix44f HeadSocketMatrix;           // +0xB10
	FMatrix44f HeadSocketInverse;          // +0xB50
	FMatrix44f PogoSocketMatrix;           // +0xB90 (bake step 2, only when bEnablePogo)
	FMatrix44f PogoSocketInverse;          // +0xBD0
	TArray<FA2AnimSocketRecord> Sockets;   // +0xC10 one per USkeleton socket (mc helper #46: the former NumC18 is this array's Num, +0xC18)
	TArray<FMatrix44f> SocketLocalMatrices; // +0xC20 parallel to Sockets: GetSocketLocalTransform() as a matrix (0x145367b50)
};
static_assert(STRUCT_OFFSET(FA2AnimBakedData, HeadBoneIndex) == 0x14, "FA2AnimBakedData +0x14");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, LocalBasePose) == 0x20, "FA2AnimBakedData +0x20");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, ComponentBasePose) == 0x30, "FA2AnimBakedData +0x30");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, HeadChainBones) == 0x840, "FA2AnimBakedData +0x840");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, SwayChainBones) == 0x880, "FA2AnimBakedData +0x880");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, PogoSocketMatrix) == 0xB90, "FA2AnimBakedData +0xB90");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, Set0) == 0xA0, "FA2AnimBakedData +0xA0");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, Set1) == 0x470, "FA2AnimBakedData +0x470");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, LeftArm) == 0x890, "FA2AnimBakedData +0x890");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, RightArm) == 0x9D0, "FA2AnimBakedData +0x9D0");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, HeadSocketMatrix) == 0xB10, "FA2AnimBakedData +0xB10");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, Sockets) == 0xC10, "FA2AnimBakedData +0xC10");
static_assert(STRUCT_OFFSET(FA2AnimBakedData, SocketLocalMatrices) == 0xC20, "FA2AnimBakedData +0xC20");
static_assert(sizeof(FA2AnimBakedData) == 0xC30, "FA2AnimBakedData is 0xC30");

/** 0x20-byte per-layer instance state (inline element of FA2AnimInstanceState::Layers). */
struct FA2AnimInstanceLayerState
{
	int32 Pose = 0;                    // +0x00 index of the layer pose being shown (0 Closed, 1 Neutral, 2 Extended; 3 = none, set by 0x1453622b0)
	uint8 bInitialized = 0;            // +0x04 skips the snapshot of the next pose change (not written by the reconstructed code)
	uint8 bBlending = 0;               // +0x05 blending from Transforms toward the pose
	uint8 Pad06[2] = {};
	float Alpha = 0.f;                 // +0x08 blend progress
	uint8 Pad0C[4] = {};
	TArray<FTransform3f> Transforms;   // +0x10 snapshot taken on a pose change (sized by 0x145362100)
};
static_assert(sizeof(FA2AnimInstanceLayerState) == 0x20, "FA2AnimInstanceLayerState is 0x20");

/** 0x88-byte per-instance state at manager +0x1D8 / +0x1E8 (default ctor inlined in 0x14535c7f0; dtor loop 0x145361180). */
struct FA2AnimInstanceState
{
	uint8 Unknown00 = 0;                 // +0x00
	uint8 Unknown01[7];                  // +0x01 (not written)
	uint8 HandPose = 0;                  // +0x08 hand pose byte last applied (0x145359160 snapshots when it changes; 11 = layered)
	bool bInitialized = false;           // +0x09 set by 0x145362100 (name inferred)
	uint8 bBlending = 0;                 // +0x0A blending from Transforms toward the named pose
	float Alpha = 0.f;                   // +0x0C blend progress
	TArray<FTransform3f> Transforms;     // +0x10 snapshot taken on a named pose change
	TArray<FA2AnimInstanceLayerState, TFixedAllocator<3>> Layers;  // +0x20 (Num +0x80, Max +0x84 = 3)
};
static_assert(STRUCT_OFFSET(FA2AnimInstanceState, bInitialized) == 0x09, "FA2AnimInstanceState +0x09");
static_assert(STRUCT_OFFSET(FA2AnimInstanceState, Alpha) == 0x0C, "FA2AnimInstanceState +0x0C");
static_assert(STRUCT_OFFSET(FA2AnimInstanceState, Transforms) == 0x10, "FA2AnimInstanceState +0x10");
static_assert(STRUCT_OFFSET(FA2AnimInstanceState, Layers) == 0x20, "FA2AnimInstanceState +0x20");
static_assert(sizeof(FA2AnimInstanceState) == 0x88, "FA2AnimInstanceState is 0x88");

/** Opaque fixed-size blocks (element types unknown). */
struct FA2AnimBlock16 { uint8 Bytes[0x10]; };
struct FA2AnimBlock64 { uint8 Bytes[0x40]; };
struct FA2AnimBlock128 { uint8 Bytes[0x80]; };

/** 0x38-byte per-frame batch at manager +0x218 (dtor 0x1434500a0 frees the three arrays), built by BuildBatches 0x145368810: one batch
 *  per data asset record plus a trailing one for the first-person instance. Instance ids are routed by InstanceFlags bits. */
struct FA2AnimBatch
{
	int32 DataAssetIndex = 0;      // +0x00 index into DataAssetRecords
	bool bFirstPerson = false;     // +0x04 set only on the trailing first-person batch
	uint8 Pad05[3] = {};
	TArray<int32> InstanceIds;     // +0x08 flag bit 1 (posed + converted to component space every frame)
	TArray<int32> Flag4Ids;        // +0x18 flag bit 4 (the tick's second pose stage: hand poses / 0x14536d740)
	TArray<int32> Flag2Ids;        // +0x28 flag bit 2
};
static_assert(STRUCT_OFFSET(FA2AnimBatch, InstanceIds) == 0x08, "FA2AnimBatch +0x08");
static_assert(STRUCT_OFFSET(FA2AnimBatch, Flag4Ids) == 0x18, "FA2AnimBatch +0x18");
static_assert(STRUCT_OFFSET(FA2AnimBatch, Flag2Ids) == 0x28, "FA2AnimBatch +0x28");
static_assert(sizeof(FA2AnimBatch) == 0x38, "FA2AnimBatch is 0x38");

/** The native manager owned by UA2AnimationSubsystem (+0x40). 0x230 bytes, 16-byte aligned allocation. */
struct alignas(16) FA2AnimationSubsystemImpl
{
	static constexpr int32 MaxInstances = 512;  // 0x200 in 0x14535c7f0
	static constexpr int32 MaxBones = 64;       // 0x40 inner sizes in 0x14535c7f0 (name inferred)

	/** 0x14535c7f0 */
	explicit FA2AnimationSubsystemImpl(UA2AnimationSubsystem* InSubsystem);
	// dtor 0x145361280 = compiler-generated member destruction (verified order), including BakedData (0x145360e90).

	/** 0x1453764f0: pops a free id and initialises its per-instance data. Returns -1 when none is free. */
	int32 AllocateInstance(UObject* Owner, FName DataAssetName, bool bInUnknown28, bool bFirstPerson);
	/** 0x145370050 (called on DataAssetRecords): index of the data asset by name, or by the owner's skeleton when the name is None. */
	int32 FindDataAssetIndex(UObject* Owner, FName DataAssetName) const;
	/** 0x145362100 (FA2AnimBakedSet member in shipping): sizes an instance state from a baked set. */
	static void InitInstanceState(const FA2AnimBakedSet& Set, FA2AnimInstanceState& State);

	// ---- Bake steps run by UA2AnimationSubsystem::LoadDataAssets 0x1453650a0 per data asset (names inferred).
	/** 0x145367380: bone hierarchy (parent indices), BakeSockets, then shoulder/elbow indices for both arms. */
	void BakeSkeleton(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked);
	/** 0x145367b50: one record + local matrix per USkeleton socket, then the head / left hand / right hand socket bones. */
	void BakeSockets(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked);
	/** 0x145367560: bone index and socket matrix (+ inverse) of SocketName; logs and clears bBakeSucceeded when the socket is missing. */
	void BakeSocketBone(const USkeleton* Skeleton, FName SocketName, int32& OutBoneIndex, FMatrix44f& OutMatrix, FMatrix44f& OutInverse);
	/** 0x145364f40 (bake step 2): arm / head / sway bone lists, the optional pogo socket chain, then the finger lists (BakeFingerLists 0x1453655d0). */
	void BakeBoneLists(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked);
	/** 0x145368270: SwayBones -> {bone, stiffness} + their chains. Clears bBakeSucceeded when the list is empty or a bone is missing. */
	void BakeSwayBones(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked);
	/** 0x145366d30 (bake step 3): base poses, arm data (0x145364ae0), look poses and the hand pose sets (BakePose 0x1453662c0). */
	void BakePoses(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked);
	/** 0x1453662c0 (name inferred): evaluates PoseAsset (first pose, weight 1) over FilterBones into Record; first bake also fills the
	 *  track lists. A null PoseAsset clears bBakeSucceeded. */
	void BakePose(const USkeleton* Skeleton, UPoseAsset* PoseAsset, const TArray<int32>& FilterBones, FA2AnimPoseRecord& Record, const TCHAR* DebugName);
	/** 0x145364ae0 (bake step 3, name inferred): arm segment lengths and the shoulder axis correction from the base pose. */
	static void BakeArm(const FA2AnimBakedData& Baked, FA2AnimArmData& Arm);
	/** 0x1453655d0: per-bone child lists, then 0x145369160 per arm (finger bone lists). */
	void BakeFingerLists(const UA2AnimationSubsystemDataAsset* DataAsset, FA2AnimBakedData& Baked);
	/** 0x145369160 */
	void BakeArmFingerLists(const FReferenceSkeleton& RefSkel, const TArray<TArray<int32, TInlineAllocator<32>>>& Children, FName ThumbRoot,
		FName TriggerRoot, FA2AnimArmData& Arm);
	/** 0x14537d0a0: first-person hand from the finger springs. */
	void UpdateFirstPersonHand(const FA2AnimBakedSet& Set, uint8 HandPose, const float* Spring, FA2AnimInstanceState& State, TArray<FMatrix44f>& Local,
		TArray<FTransform3f>& Current, float DeltaTime);
	/** 0x14537d250: another player's hand from the replicated pose bits. */
	void UpdateRemoteHand(const FA2AnimBakedSet& Set, uint8 HandPose, FA2AnimInstanceState& State, TArray<FMatrix44f>& Local,
		TArray<FTransform3f>& Current, float DeltaTime);
	/** 0x14536d740 */
	void UpdateRemoteHands(const FA2AnimBakedData& Baked, const TArray<int32>& Ids, float DeltaTime);
	/** 0x14536d150 (Tick stage 3, name inferred): body sway from the smoothed local velocity. */
	void UpdateSway(const FA2AnimBakedData& Baked, const TArray<int32>& Ids, float DeltaTime);
	/** 0x14536cae0 (Tick stage 4, name inferred): pogo bone compression against the floor plane. */
	void UpdatePogo(const UA2AnimationSubsystemDataAsset* DataAsset, const FA2AnimBakedData& Baked, const TArray<int32>& Ids, float DeltaTime);
	/** 0x14536c8b0 (Tick stage 5, name inferred): two-bone arm IK toward the hand inputs, then the hand bones onto the targets. */
	void UpdateArms(const UA2AnimationSubsystemDataAsset* DataAsset, const FA2AnimBakedData& Baked, const TArray<int32>& Ids);
	/** 0x14536b370: one arm of one instance (shoulder + elbow local matrices, optional twist bone offsets). */
	void SolveArm(const UA2AnimationSubsystemDataAsset* DataAsset, const FA2AnimBakedData& Baked, int32 Id, bool bLeft);
	/** 0x1453795d0: hand bone local matrix so that its component matrix is the hand input target. */
	void SetHandBone(const FA2AnimArmData& Arm, int32 Id, const FMatrix44f& HandInput, bool bLeft);
	/** 0x145369340 (Tick stage 1, name inferred): turns InstanceVectors[Id].Vector1 (body forward) toward the head / hands. */
	void UpdateBodyFacing(const TArray<int32>& Ids, float DeltaTime);
	/** 0x14536db20 (Tick stage 2, name inferred): look pose blend, root orientation, head bone from the HMD, root moved under the head. */
	void UpdateHeadPose(const FA2AnimBakedData& Baked, const TArray<int32>& Ids, float DeltaTime);
	/** 0x14536a130 / 0x145369f80 inner loop: Out[Order[0]] = Local[Order[0]]; Out[b] = Local[b] * Out[Parent[b]] for the rest of Order. */
	static void AccumulateComponentSpace(const TArray<int32>& ParentIndices, const FMatrix44f* Local, FMatrix44f* Out, const TArray<int32>& BoneOrder);

	// ---- Per-frame update (UA2AnimationSubsystem::Tick -> 0x145378380).
	/** 0x145378380 */
	void Tick(float DeltaTime);
	/** 0x145368810: rebuilds Batches from the active instance ids. */
	void BuildBatches(const TArray<int32>& ActiveIds);
	/** 0x145365900: InstanceRootRotation[Id] = rotation of FRotator(0, -90, 0); InstanceRootRotationInverse[Id] = its inverse. */
	void UpdateRootRotations(const TArray<int32>& Ids);
	/** 0x145369f80: InstanceAnimationData[Id] = InstanceLocalPose[Id] accumulated to component space along BoneOrder. */
	void ToComponentSpace(const FA2AnimBakedData& Baked, const TArray<int32>& Ids, const TArray<int32>& BoneOrder);
	/** 0x14537d850: socket matrices of Id (cached per FrameCounter). */
	void UpdateSocket(int32 InstanceId, int32 SocketIndex);
	/** 0x145371350 (name inferred): SocketName's matrix of InstanceId. Space 0 = world (cached), 1 = component with the root rotation,
	 *  2 = component, 3 = bone-local; OutMatrix is left untouched for an unknown socket or space. */
	void GetSocketMatrix(int32 InstanceId, FName SocketName, int32 Space, FMatrix& OutMatrix);
	/** 0x14536FC20 (name inferred): Component's attachment matrix (attachment LocalTransform times the socket matrix in Space 0..2, or LocalTransform
	 *  alone for 3); OutMatrix untouched for an unknown space. The component must be attached (no lookup check in shipping). */
	void GetAttachmentMatrix(int32 InstanceId, USceneComponent* Component, int32 Space, FMatrix& OutMatrix);
	/** 0x14537CBD0 (name inferred): sets Component's attachment LocalTransform so its world matrix becomes World (cached socket world, inverse or identity). */
	void SetAttachmentWorldMatrix(int32 InstanceId, USceneComponent* Component, const FMatrix& World);

	UA2AnimationSubsystem* Subsystem = nullptr;           // +0x000
	TArray<int32> FreeInstanceIds;                        // +0x008 (stack; ctor pushes 511..0)
	TArray<UObject*> InstanceOwners;                      // +0x018
	TArray<uint8> InstanceUnknown28;                      // +0x028
	TArray<int32> InstanceDataAssetIndices;               // +0x038 (-1 = none)
	TArray<int32> InstanceFlags;                          // +0x048 (0x145379110; 0xFF at allocation)
	TArray<int32> FreeAttachmentIndices;                  // +0x058 (0x14537c9d0)
	TMap<USceneComponent*, int32> AttachedComponents;     // +0x068 component -> index in Subsystem->Attachments (pair stride 24: 0x1453623c0 Emplace
	                                                      // 0x1413685e0, 0x14536afa0 lookup + Remove 0x141114ca0; mc helper #46)
	int32 FrameCounter = 1;                               // +0x0B8 ++ at the start of every Tick 0x145378380; stamps InstanceSocketFrame
	TArray<FA2AnimationInputs> InstanceInputs;            // +0x0C0 (0x14537d3c0)
	int32 FirstPersonInstanceId = -1;                     // +0x0D0 (set in the ctor body; name inferred)
	float FirstPersonHandInputs[4];                       // +0x0D4 {LeftGrip, LeftTrigger, RightGrip, RightTrigger} (SetFirstPersonHandInputs 0x14537d240);
	                                                      //        not initialised by the ctor; zeroed by AllocateInstance(bFirstPerson)
	float HandSprings[2][6] = {};                         // +0x0E4 right, +0x0FC left: {grip, grip vel, trigger, trigger vel, thumb, thumb vel} (0x14537cf20)
	uint8 Pad114[4];                                      // +0x114
	TArray<FA2AnimInstanceVectors> InstanceVectors;       // +0x118 (0x145378d80)
	TArray<FA2AnimDataAssetRecord> DataAssetRecords;      // +0x128
	TArray<FA2AnimBakedData> BakedData;                   // +0x138
	TArray<TArray<FMatrix44f>> InstanceAnimationData;     // +0x148 per instance: component-space bone matrices (ToComponentSpace 0x145369f80);
	                                                      //        the instanced skinning renderer reads these (GetInstanceAnimationData 0x145370bc0)
	TArray<TArray<FMatrix44f>> InstanceLocalPose;         // +0x158 per instance: local-space bone matrices, reset to the base pose each Tick
	TArray<FMatrix44f> InstanceRootRotation;              // +0x168 per instance: FRotator(0, -90, 0) rotation (0x145365900)
	TArray<FMatrix44f> InstanceRootRotationInverse;       // +0x178 its inverse
	TArray<TArray<FMatrix>> InstanceSocketWorld;          // +0x188 per instance per socket: world matrix (UpdateSocket 0x14537d850)
	TArray<TArray<FMatrix44f>> InstanceSocketComponent;   // +0x198 per instance per socket: socket * bone * root rotation (float)
	TArray<TArray<int32>> InstanceSocketFrame;            // +0x1A8 per instance per socket: FrameCounter of the last update (per-frame cache)
	TArray<float> InstanceLookAmount;                     // +0x1B8 per instance: smoothed head pitch in [-1, 1] (UpdateHeadPose 0x14536db20)
	TArray<FVector2D> InstanceSmoothedVelocity;           // +0x1C8 per instance: LocalVelocity input smoothed by the sway stage 0x14536d150
	TArray<FA2AnimInstanceState> InstanceStates0;         // +0x1D8
	TArray<FA2AnimInstanceState> InstanceStates1;         // +0x1E8
	TArray<TArray<FTransform3f>> InstanceTransforms;      // +0x1F8
	TArray<float> InstancePogoCompression;                // +0x208 per instance: current pogo compression (stage 0x14536cae0)
	TArray<FA2AnimBatch> Batches;                         // +0x218 rebuilt every Tick (BuildBatches 0x145368810)
	bool bBakeSucceeded = true;                           // +0x228 cleared by BakeSocketBone 0x145367560 on a missing socket; gates the later bake steps
	                                                      // in 0x1453650a0 (formerly bUnknown228)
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

	/** 0x1453650a0 (tail call of Initialize; name inferred): loads every "A2AnimationSubsystem" primary asset and bakes it into the manager. */
	void LoadDataAssets();

	// ---- Native API (non-reflected; names inferred from behaviour). Owner is the registering object (APlayerRenderer in shipping).
	/** 0x145376800: AnimationManager->AllocateInstance(Owner, DataAssetName, false, bFirstPerson). */
	int32 RegisterInstance(UObject* Owner, FName DataAssetName, bool bFirstPerson);
	/** 0x14537c9d0: frees Id if Owner still owns it. */
	void UnregisterInstance(int32 InstanceId, UObject* Owner);
	/** 0x14537d3c0: AnimationManager->InstanceInputs[InstanceId] = Inputs. Owner is passed but unused. */
	void SetAnimationInputs(int32 InstanceId, UObject* Owner, const FA2AnimationInputs& Inputs);
	/** 0x145371690 (name inferred): AnimationManager->GetSocketMatrix (9-byte forwarder). */
	void GetSocketMatrix(int32 InstanceId, FName SocketName, int32 Space, FMatrix& OutMatrix);
	/** 0x14536FFD0: AnimationManager->GetAttachmentMatrix. */
	void GetAttachmentMatrix(int32 InstanceId, USceneComponent* Component, int32 Space, FMatrix& OutMatrix);
	/** 0x14537CF10: AnimationManager->SetAttachmentWorldMatrix. */
	void SetAttachmentWorldMatrix(int32 InstanceId, USceneComponent* Component, const FMatrix& World);
	/** 0x14537d240 (name inferred; caller APlayerRenderer::SetHandPoseInputs 0x145440bf0): AnimationManager->FirstPersonHandInputs = Values. */
	void SetFirstPersonHandInputs(const float Values[4]);
	/** 0x145378d80: InstanceVectors[InstanceId].Vector0 = A; if bSetB, .Vector1 = B. Owner unused. */
	void SetInstanceVectors(int32 InstanceId, UObject* Owner, const FVector3f& A, const FVector3f& B, bool bSetB);
	/** 0x145379110: AnimationManager->InstanceFlags[InstanceId] = Flags. */
	void SetInstanceFlags(int32 InstanceId, int32 Flags);
	/** 0x145370bc0: &AnimationManager->InstanceAnimationData[InstanceId]. */
	TArray<FMatrix44f>* GetInstanceAnimationData(int32 InstanceId);
	/** 0x1453623c0 (mc helper #46; name INFERRED): records Component as attached to SocketName of InstanceId's baked data, with LocalTransform. */
	void AttachToSocket(int32 InstanceId, FName SocketName, const FMatrix& LocalTransform, USceneComponent* Component);
	/** 0x14536afa0 (mc helper #46; name INFERRED): frees Component's attachment record. InstanceId and SocketName are not read. */
	void DetachFromSocket(int32 InstanceId, FName SocketName, USceneComponent* Component);
};
