// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "SandboxEngineTypes.h"
#include "UA2Entity.h"
#include "UA2LODChild.h"
#include "UA2PlayerEntity.generated.h"

class AActor;
class AAxPlayerState;
class ADiscEntity;
class AVRPawn;
class UA2LODComponent;
class UA2ReplaySystem;

// shipping size 0x338
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2PlayerEntity : public UA2Entity, public IA2LODChild
{
	GENERATED_BODY()
	friend class AVRPawn; // AVRPawn calls the entity's private Server_* RPCs (Server_SetCurrentColor / Server_SetEquippedItems / Server_SetCosmeticData)
	friend class AVRPlayerController; // Server_LoginToStationDashboard / GetUserRolesResponseHandler call SetRoleColor (0x14543fde0)
	friend class AA2TowBot; // TickMatchPlayer (0x145402920) reads the owner's GetLatestData
	friend class UPasserSpawnerComponent; // TickComponent (0x1453c90b0) reads the passing player's root position
	friend class UA2PhysicsSync; // ApplyServerData (0x145415b30) reads the thrower's GetLatestData (thunk body 0x1452ef230)

	// Non-reflected, between the IA2LODChild subobject (+0xD0, 0x10) and pawn (+0xE8). Defaults from ctor 0x14540df90.
	float LODHideDistance = 600.f;   // shipping +0xE0 (OnLODUpdated 0x145435080: pawn is parked away at/above this distance)
	bool bPawnHiddenByLOD = false;   // shipping +0xE4 (set by OnLODUpdated, read by ApplyRemotePawnTransform 0x14541ae00)

public:
	UPROPERTY()
	TObjectPtr<AVRPawn> pawn; // 0x00E8
	UPROPERTY(Replicated)
	FReplicatedFrequentData FrequentDataReplicationOnly; // 0x00F0
	UPROPERTY(ReplicatedUsing=OnRep_CosmeticsFragment)
	FA2PlayerCosmeticsFragment CosmeticsFragmentReplicationOnly; // 0x0200
	UPROPERTY()
	TObjectPtr<AActor> lastGrabbedPlayer; // 0x02F0
	UPROPERTY()
	TArray<TObjectPtr<UA2PlayerEntity>> playersGrabbingPlayer; // 0x02F8
	UPROPERTY()
	TArray<TObjectPtr<UA2PlayerEntity>> discGrabChainCheckedPlayers; // 0x0308
	UPROPERTY()
	TObjectPtr<UA2ReplaySystem> ReplaySystem; // 0x0320
	UPROPERTY(Instanced)
	TObjectPtr<UA2LODComponent> LODComponent; // 0x0328

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	UA2PlayerEntity();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	/** IA2LODChild slot 2, shipping 0x145435080. */
	virtual void OnLODUpdated(float Distance, bool bInView) override;

	/** shipping 0x145430a40 (name inferred; called by the UA2MassApplyRenderDataProcessor chunk lambda 0x1453da920): pawn && pawn->IsLocallyControlled(). */
	bool IsLocallyControlled() const;
	/** shipping 0x14541ae00 (name inferred; same caller): moves a remote pawn to the replicated transform unless the data is stale or the pawn is LOD-parked. */
	void ApplyRemotePawnTransform(double TimeSeconds, const FA2PlayerTransformsFragment& Transforms, const FA2PlayerReplicatedDataFragment& RepData);
	/** shipping 0x145416000 (name inferred; same caller, after ApplyRemotePawnTransform): pushes this entity's fragments into the pawn's APlayerRenderer. */
	void UpdatePlayerRenderer();
	/** shipping 0x14541b290 (name inferred; UA2MassLocalPlayerProcessor lambda 0x1453d9bb0): grab-chain disc debuff (A2PlayerEntity.cpp:615 log). */
	void UpdateGrabChainDiscDebuff();
	/** shipping 0x14544ba30 (name inferred; UA2MassFrequentDataProcessor lambda 0x1453db020): replicated copy -> fragment, stamped with WorldTime. */
	void CopyReplicatedFrequentDataToFragment(FA2PlayerReplicatedDataFragment& Fragment, double WorldTime) const;

	// Fragment-only helpers (no entity; names inferred), from A2PlayerEntity.cpp's code range.
	/** shipping 0x145430a20 (UA2MassRemotePlayerProcessor lambda 0x1453db460): Rep.climbingActor && !Transforms.localVelocityOverrideActive. */
	static bool IsClimbDriven(const FA2PlayerTransformsFragment& Transforms, const FA2PlayerReplicatedDataFragment& RepData);
	/** shipping 0x145427c40: replicated base velocity (+ override impulse, clamped to localVelocityClampAmount while the clamp is active). */
	static FVector GetReplicatedVelocity(const FA2PlayerTransformsFragment& Transforms, const FA2PlayerReplicatedDataFragment& RepData);
	/** shipping 0x14541ae90 (UA2MassFrequentDataProcessor lambda 0x1453db380): extrapolates the replicated root, snaps past 250 cm. */
	static void UpdateExtrapolatedTransforms(FA2PlayerTransformsFragment& Transforms, const FA2PlayerReplicatedDataFragment& RepData, double ServerWorldTime);
	/** shipping 0x145438df0: Current{Head,LeftHand,RightHand}TransWorld = local (head: FTransform(CurrentHMDRotation)) * CurrentPawnTrans. */
	static void UpdateWorldTransforms(FA2PlayerTransformsFragment& Transforms);
	/** shipping 0x145431230: Prev = Current, then RInterpTo/VInterpTo/QInterpTo of HMD, hands and pawn toward the replicated data; UpdateWorldTransforms. */
	static void InterpolateRemoteTransforms(FA2PlayerTransformsFragment& Transforms, float DeltaTime, double TimeSeconds, const FA2PlayerReplicatedDataFragment& RepData);
	/** shipping 0x14541ba50 (UA2MassRemotePlayerProcessor lambda 0x1453db150): not climb-driven; interpolate, then velocity + position correction. */
	static void UpdateUnclimbedRemoteTransforms(FA2PlayerTransformsFragment& Transforms, float DeltaTime, double TimeSeconds, const FA2PlayerReplicatedDataFragment& RepData);
	/** shipping 0x14541b480 (lambda 0x1453db460): climb-driven; follows the climbed actor (recursing into a climbed player's entity). */
	static void UpdateClimbDrivenRemoteTransforms(FA2PlayerTransformsFragment& Transforms, float DeltaTime, double TimeSeconds, const FA2PlayerReplicatedDataFragment& RepData);
	/** shipping 0x14541b460: IsClimbDriven ? UpdateClimbDrivenRemoteTransforms : UpdateUnclimbedRemoteTransforms. */
	static void UpdateRemoteTransforms(FA2PlayerTransformsFragment& Transforms, float DeltaTime, double TimeSeconds, const FA2PlayerReplicatedDataFragment& RepData);
	/** shipping 0x145441790 (AVRPawn tick, local player): Prev = Current pawn transform, store the new local transforms, UpdateWorldTransforms. */
	static void SetLocalTransforms(FA2PlayerTransformsFragment& Transforms, const FTransform& PawnTransform, const FTransform& LeftHandTransform,
		const FTransform& RightHandTransform, const FRotator& HMDRotation);
	/** shipping 0x145440700 / 0x1454412a0 (AVRPawn::UpdateHandTransforms): store one hand's world transform (+0x200 / +0x260) and recompute
	 *  the rotation and translation (not the scale) of its pawn-relative transform (+0xC0 / +0x120) from CurrentPawnTrans. */
	static void SetHandWorldTransform(FA2PlayerTransformsFragment& Transforms, bool bLeftHand, const FTransform& WorldTransform);
	/** shipping 0x145413730 (name inferred; climb tackle): transforms fragment velocity override = Impulse, active, cleared at tackle generation 127. */
	void SetLocalVelocityOverride(const FVector& Impulse);
	/** shipping 0x1454135f0 (name inferred; climbing onto a fast player): transforms fragment velocity clamp of Amount for Duration seconds. */
	void SetLocalVelocityClamp(float Amount, float Duration);
	/** shipping 0x145427d90 (name inferred): GetReplicatedVelocity over this entity's transforms and replicated-data fragments. */
	FVector GetCurrentReplicatedVelocity() const;
	/** shipping 0x14541c040 (AVRPawn tick, local player): root / hmdRotation / hands of Data from the fragment's current local transforms. */
	static void WriteTransformsToFrequentData(const FA2PlayerTransformsFragment& Transforms, FReplicatedFrequentData& Data);

	// Non-reflected (shipping offsets)
	bool bGrabChainDebuffApplied = false; // shipping +0x318 (set/cleared by UpdateGrabChainDiscDebuff 0x14541b290)
	FDelegateHandle PlayerStateUpdatedHandle; // shipping +0x330, removed from AAxPlayerState::OnPlayerStateUpdated in EndPlay

	/** shipping 0x145427ef0 (UA2ReplaySystem::TickRecording player fill; name inferred): fills OutPlayer from the Mass fragments. */
	void FillReplayPlayer(FReplayPlayer& OutPlayer) const;

	/** shipping 0x145440350 (name inferred): writes Data into the entity's FA2PlayerReplicatedDataFragment::FrequentData and, when the
	 *  owner has a net connection, sends Server_SetFrequentData on even GFrameNumber frames. */
	void SetLocalFrequentData(const FReplicatedFrequentData& Data);

	// Client-side prediction wrappers (names inferred; A2PlayerEntity.cpp range): write the value into the local cosmetics fragment, then send
	// the matching Server RPC through its UHT caller. Called by AVRPawn's cosmetics code.
	/** shipping 0x1454401e0: CurrentTeamColor / TeamIndex, then Server_SetCurrentColor (only while the Mass handle is set). */
	void SetCurrentColor(const FTeamColor& TeamColor, int8 NewTeamIndex);
	/** shipping 0x145440270: EquippedItems, then Server_SetEquippedItems (always). */
	void SetEquippedItems(const TArray<FName>& NewEquippedItems);
	/** shipping 0x145440040: mesh name / material metadata / preferred and custom team, then Server_SetCosmeticData (always). */
	void SetCosmeticData(const FName& MeshName, const FA2CosmeticMaterialMetadata& Metadata, const FTeamColor& PreferredTeamColor, const FTeamColor& CustomTeamColor);

	/** shipping 0x1454418b0 (name inferred; only caller AVRPawn::BeginPlay 0x1454de082, before Super::BeginPlay): stores the pawn, tags a
	 *  locally controlled entity with FA2MassLocalPlayerTag, seeds the cosmetics fragment, and binds to the pawn's AAxPlayerState. */
	void SetPawn(AVRPawn* InPawn);

private:
	/** shipping 0x145427870: the entity's FA2PlayerStateFragment (inlined entity view, checked access). */
	FA2PlayerStateFragment& GetPlayerStateFragment() const;
	/** shipping 0x145436d80 (name inferred): AAxPlayerState::OnPlayerStateUpdated listener bound in SetPawn (AddUObject). */
	void HandlePlayerStateUpdated(AAxPlayerState* PlayerState);

	/** shipping 0x145424af0: the entity's FA2PlayerCosmeticsFragment (Mass entity view, checked access). */
	FA2PlayerCosmeticsFragment& GetCosmeticsFragment() const;
	/** shipping 0x14543f960: copies Fragment into CosmeticsFragmentReplicationOnly, stamps it, marks it dirty and mirrors it back. */
	void ApplyCosmeticsFragment(const FA2PlayerCosmeticsFragment& Fragment);
	/** shipping 0x14543fde0 (name from IDA): with a valid Mass handle, the cosmetics fragment's RoleColor (+0xEC) = Color, then ApplyCosmeticsFragment. */
	void SetRoleColor(FColor Color);
	/** shipping 0x14543fda0: with a valid Mass handle, the cosmetics fragment's PartyId (+0xC) = InPartyId, then ApplyCosmeticsFragment. */
	void SetPartyId(int32 InPartyId);

	UFUNCTION()
	ADiscEntity* FindDiscInGrabChain(UA2PlayerEntity* entity); // thunk 0x1452ef190
	UFUNCTION(BlueprintPure, Category="A2")
	FReplicatedFrequentData GetLatestData() const; // thunk 0x1452ef230
	UFUNCTION()
	void OnRep_CosmeticsFragment(); // thunk 0x1452ef780
	UFUNCTION(Server, Unreliable)
	void Server_SetFrequentData(const FReplicatedFrequentData& FrequentData); // thunk 0x1452f04c0
	UFUNCTION(Server, Reliable)
	void Server_SetCosmeticData(const FName& MeshName, const FA2CosmeticMaterialMetadata& Metadata, const FTeamColor& PreferredTeamColor, const FTeamColor& CustomTeamColor); // thunk 0x1452f00c0
	UFUNCTION(Server, Reliable)
	void Server_SetEquippedItems(const TArray<FName>& NewEquippedItems); // thunk 0x1452f0420
	UFUNCTION(Server, Reliable)
	void Server_SetCurrentColor(const FTeamColor& TeamColor, const int8 NewTeamIndex); // thunk 0x1452f02f0
};
