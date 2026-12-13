// @reconstructed
// NOTE: mc helper #23 round 2: UpdatePlayerRenderer 0x145416000, UpdateGrabChainDiscDebuff 0x14541b290, CopyReplicatedFrequentDataToFragment
// NOTE:   0x14544ba30, statics IsClimbDriven 0x145430a20, GetReplicatedVelocity 0x145427c40, UpdateExtrapolatedTransforms 0x14541ae90.
// NOTE: mc helper #34: remote transform chain, all static, all pedis/IDA-verified: InterpolateRemoteTransforms 0x145431230
// NOTE:   (engine helpers: 0x141099a70 = FMath::RInterpTo, 0x1410783a0 = FMath::QInterpTo<double>, 0x1410a4450 = FMath::VInterpTo),
// NOTE:   UpdateWorldTransforms 0x145438df0 (three inlined FTransform multiplies), UpdateUnclimbedRemoteTransforms 0x14541ba50,
// NOTE:   UpdateClimbDrivenRemoteTransforms 0x14541b480, and the dispatcher UpdateRemoteTransforms 0x14541b460.
// NOTE:   Grab-chain debuff apply 0x145362330 / remove 0x145377410 are file-local (ADiscEntity.cpp's code range, single caller here). They
// NOTE:   call the new AVRPawn tuning setters 0x145504150/0x145503760/0x145504210/0x1455041b0/0x1455041e0.
// NOTE: Vtable 0x148495bc0: slots 149-152 are the UHT-declared Server RPC _Implementation virtuals (149 SetCurrentColor 0x14543fbc0, 150
// NOTE:   SetEquippedItems 0x14543fc30, 151 SetCosmeticData 0x14543fa40, 152 SetFrequentData 0x14543fd20), bodies IDA/pedis-verified. Order deviation:
// NOTE:   UHT 5.4 emits _Implementation decls in REVERSE UFUNCTION order, so shipping implies source order FrequentData, CosmeticData, EquippedItems,
// NOTE:   CurrentColor; ours (reflection's alphabetical order) differs. Left as is (rule 2; Theo to raise with Boss).
// NOTE: done: ctor (0x14540df90), GetLifetimeReplicatedProps (push-based, 0x145425720), all 7 UFUNCTIONs, helpers 0x145424af0 / 0x14543f960,
// NOTE:   BeginPlay 0x145418f90 / EndPlay 0x145422030 (complete: UA2PlayerEntitySubsystem Register/UnregisterPlayerEntity 0x1453f2e90/0x145404120,
// NOTE:   UA2ReplaySystem Register/UnregisterPlayer, UA2LODComponent Register/UnregisterChild 0x1454bebe0/0x1454d1c80), IA2LODChild slot 2
// NOTE:   OnLODUpdated 0x145435080, IsLocallyControlled 0x145430a40, ApplyRemotePawnTransform 0x14541ae00, SetLocalFrequentData 0x145440350.
// NOTE: Layout: IA2LODChild subobject +0xD0 (vptr, LODDistance +0xD8, bLODInView +0xDC; now declared in UA2LODChild.h), LODHideDistance +0xE0 (600),
// NOTE:   bPawnHiddenByLOD +0xE4. UA2Entity::BeginPlay/EndPlay are inlined into the shipping overrides (written as Super:: calls).
// NOTE: entity #1: the AVRPawn call site of SetLocalFrequentData (0x145440350) is still open on AVRPawn's side.
// NOTE: SetPawn 0x1454418b0 real (AVRPawn::BeginPlay call site), with GetPlayerStateFragment 0x145427870, HandlePlayerStateUpdated
// NOTE:   0x145436d80 (the OnPlayerStateUpdated listener whose handle EndPlay removes) and file-local FillPlayerStateFragment 0x145441a00.
// NOTE: Cosmetics timestamp: seconds = (int)World->TimeSeconds, fractional = (TimeSeconds - seconds) * 10000.
#include "UA2PlayerEntity.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "AVRPawn.h"
#include "ADiscEntity.h"
#include "AAxPlayerState.h"
#include "UA2LODComponent.h"
#include "UA2ReplaySystem.h"
#include "UA2PlayerEntitySubsystem.h"
#include "MassEntitySubsystem.h"
#include "MassEntityView.h"
#include "Engine/World.h"
#include "APlayerRenderer.h"
#include "UA2EntityRenderer.h"

// ctor 0x14540df90 (UA2Entity ctor inlined)
UA2PlayerEntity::UA2PlayerEntity()
{
	PrimaryComponentTick.bCanEverTick = false;
	bGrabChainDebuffApplied = false;
}

// slot 62, 0x145425720
void UA2PlayerEntity::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2PlayerEntity, FrequentDataReplicationOnly, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2PlayerEntity, CosmeticsFragmentReplicationOnly, Params);
}

// slot 118, 0x145418f90
void UA2PlayerEntity::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}
	if (UA2PlayerEntitySubsystem* PlayerEntitySubsystem = World->GetSubsystem<UA2PlayerEntitySubsystem>()) // 0x145408070
	{
		PlayerEntitySubsystem->RegisterPlayerEntity(this); // 0x1453f2e90 (folded plain Add to its +0x30 TArray, no uniqueness check)
	}
	ReplaySystem = World->GetSubsystem<UA2ReplaySystem>();
	if (ReplaySystem)
	{
		ReplaySystem->RegisterPlayer(this); // 0x1453f2e90 (folded "Add to array at +0x30" body)
	}
	// 0x14541903b..0x145419048: pawn (unchecked) vtable +0x6F0 = AActor::FindComponentByClass (slot 222) with UA2LODComponent::StaticClass
	// 0x1452ebec0; the result is stored straight into LODComponent (+0x328) with no IsA check = FindComponentByClass<T>()'s C-style cast.
	LODComponent = pawn->FindComponentByClass<UA2LODComponent>();
	if (LODComponent)
	{
		LODComponent->RegisterChild(this); // 0x1454bebe0 with the IA2LODChild subobject (this + 0xD0, null-adjusted)
	}
}

// slot 119, 0x145422030
void UA2PlayerEntity::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (pawn)
	{
		if (AAxPlayerState* PlayerState = Cast<AAxPlayerState>(pawn->GetPlayerState()))
		{
			if (PlayerStateUpdatedHandle.IsValid())
			{
				PlayerState->OnPlayerStateUpdated.Remove(PlayerStateUpdatedHandle);
			}
		}
	}
	if (UWorld* World = GetWorld())
	{
		if (UA2PlayerEntitySubsystem* PlayerEntitySubsystem = World->GetSubsystem<UA2PlayerEntitySubsystem>()) // 0x145408070
		{
			PlayerEntitySubsystem->UnregisterPlayerEntity(this); // 0x145404120 (folded Remove from its +0x30 TArray)
		}
	}
	if (ReplaySystem)
	{
		ReplaySystem->UnregisterPlayer(this); // 0x145404120 (folded "Remove from array at +0x30" body)
	}
	if (pawn && LODComponent)
	{
		LODComponent->UnregisterChild(this); // 0x1454d1c80 with the IA2LODChild subobject (this + 0xD0)
	}
}

// IA2LODChild slot 2, shipping 0x145435080. Stores the bool (+0xDC) before the float (+0xD8), unlike the interface default 0x1452ee230,
// so the stores are written directly rather than as a Super call. Pawn vtable +0x7D8 = APawn::IsLocallyControlled (slot 251).
// The park location is the double triple {0, 0, 0xC0F869F000000000 = -100000.0}; SetActorLocation(.., false, nullptr, None).
void UA2PlayerEntity::OnLODUpdated(float Distance, bool bInView)
{
	bLODInView = bInView;
	LODDistance = Distance;
	if (pawn && !pawn->IsLocallyControlled())
	{
		if (Distance < LODHideDistance)
		{
			if (bPawnHiddenByLOD)
			{
				bPawnHiddenByLOD = false;
			}
		}
		else if (!bPawnHiddenByLOD)
		{
			pawn->SetActorLocation(FVector(0.0, 0.0, -100000.0), false, nullptr, ETeleportType::None);
			bPawnHiddenByLOD = true;
		}
	}
}

// shipping 0x145430a40
bool UA2PlayerEntity::IsLocallyControlled() const
{
	return pawn && pawn->IsLocallyControlled();
}

// shipping 0x14541ae00. RepData.LastTimeGotRepData (+0x110) is widened to double (cvtps2pd) and the gap compared with the double
// 1.0 at 0x14733d7f0 (comisd/ja = skip when greater). Then pawn->SetActorTransform(Transforms.CurrentPawnTrans (+0x0), false,
// nullptr, ETeleportType::None) = 0x14351b8b0.
void UA2PlayerEntity::ApplyRemotePawnTransform(double TimeSeconds, const FA2PlayerTransformsFragment& Transforms, const FA2PlayerReplicatedDataFragment& RepData)
{
	if (pawn && !pawn->IsLocallyControlled() && !(TimeSeconds - (double)RepData.LastTimeGotRepData > 1.0) && !bPawnHiddenByLOD)
	{
		pawn->SetActorTransform(Transforms.CurrentPawnTrans, false, nullptr, ETeleportType::None);
	}
}

// shipping 0x145424af0
FA2PlayerCosmeticsFragment& UA2PlayerEntity::GetCosmeticsFragment() const
{
	FMassEntityView View;
	UMassEntitySubsystem* MassSubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (MassSubsystem && MassHandle.IsSet())
	{
		View = FMassEntityView(MassSubsystem->GetEntityManager(), MassHandle);
	}
	return View.GetFragmentData<FA2PlayerCosmeticsFragment>();
}

// shipping 0x145427ef0. Two separate entity views are built (one per GetFragmentData: 0x1452ea500 = FA2PlayerReplicatedDataFragment,
// 0x1452ea540 = FA2PlayerStateFragment, via FMassEntityView::GetFragmentPtr 0x144754ea0), with GetCosmeticsFragment 0x145424af0 in between.
void UA2PlayerEntity::FillReplayPlayer(FReplayPlayer& OutPlayer) const
{
	if (!MassHandle.IsSet())
	{
		return;
	}

	FMassEntityView ReplicatedView;
	UMassEntitySubsystem* MassSubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>(); // 0x144e5d860
	if (MassSubsystem && MassHandle.IsSet())
	{
		ReplicatedView = FMassEntityView(MassSubsystem->GetEntityManager(), MassHandle); // 0x144e5d990 / 0x144740130
	}
	const FA2PlayerReplicatedDataFragment& ReplicatedData = ReplicatedView.GetFragmentData<FA2PlayerReplicatedDataFragment>();

	const FA2PlayerCosmeticsFragment& Cosmetics = GetCosmeticsFragment();

	FMassEntityView StateView;
	MassSubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (MassSubsystem && MassHandle.IsSet())
	{
		StateView = FMassEntityView(MassSubsystem->GetEntityManager(), MassHandle);
	}
	const FA2PlayerStateFragment& PlayerState = StateView.GetFragmentData<FA2PlayerStateFragment>();

	OutPlayer.SetFromReplicatedData(ReplicatedData); // 0x145483950
	OutPlayer.SetFromCosmetics(Cosmetics);           // 0x145482f80
	OutPlayer.SetFromPlayerState(PlayerState);       // 0x145483830
}

// shipping 0x14543f960
void UA2PlayerEntity::ApplyCosmeticsFragment(const FA2PlayerCosmeticsFragment& Fragment)
{
	CosmeticsFragmentReplicationOnly = Fragment;
	const double TimeSeconds = GetWorld()->TimeSeconds;
	CosmeticsFragmentReplicationOnly.timestamp.seconds = (int32)TimeSeconds;
	CosmeticsFragmentReplicationOnly.timestamp.fractional = (uint16)(int32)((TimeSeconds - (double)CosmeticsFragmentReplicationOnly.timestamp.seconds) * 10000.0);
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerEntity, CosmeticsFragmentReplicationOnly, this);

	const ENetMode NetMode = GetNetMode();
	if (NetMode == NM_Standalone || NetMode == NM_ListenServer)
	{
		if (MassHandle.IsSet())
		{
			GetCosmeticsFragment() = CosmeticsFragmentReplicationOnly;
		}
		if (pawn)
		{
			pawn->OnClientCosmeticsCustomizationUpdated.Broadcast();
		}
	}
}

// native thunk 0x1452ef190, impl 0x145423780
ADiscEntity* UA2PlayerEntity::FindDiscInGrabChain(UA2PlayerEntity* entity)
{
	for (UA2PlayerEntity* Grabber : entity->playersGrabbingPlayer)
	{
		if (Grabber == nullptr || Grabber->pawn == nullptr || discGrabChainCheckedPlayers.Contains(Grabber))
		{
			continue;
		}
		discGrabChainCheckedPlayers.Add(Grabber);

		AVRPawn* GrabberPawn = Grabber->pawn;
		AActor* LeftHeld = GrabberPawn->leftGrabbedActor;
		AActor* RightHeld = GrabberPawn->rightGrabbedActor;
		if (ADiscEntity* Disc = Cast<ADiscEntity>(LeftHeld))
		{
			return Disc;
		}
		if (ADiscEntity* Disc = Cast<ADiscEntity>(RightHeld))
		{
			return Disc;
		}
		if (ADiscEntity* Disc = FindDiscInGrabChain(Grabber))
		{
			return Disc;
		}
	}
	return nullptr;
}

// native thunk 0x1452ef230 (0x145425a80 entity view + checked FA2PlayerReplicatedDataFragment access)
FReplicatedFrequentData UA2PlayerEntity::GetLatestData() const
{
	// The thunk makes a real call to UA2Entity::GetEntityView 0x145425a80 (rule 3a, entity #1); GetCosmeticsFragment 0x145424af0 and
	// FillReplayPlayer 0x145427ef0 have it inlined (they call 0x144e5d860 directly), so they keep the expanded form.
	return GetEntityView().GetFragmentData<FA2PlayerReplicatedDataFragment>().FrequentData;
}

// shipping 0x145440350 (entity #1, pedis). UA2Entity::GetEntityView 0x145425a80 is inlined here (0x14544035a..0x1454403d3), then
// FMassEntityView::GetFragmentPtrChecked 0x144754ea0 with FA2PlayerReplicatedDataFragment::StaticStruct 0x1452ea500 and a 0x110-byte copy.
// GetOwner() = direct OwnerPrivate (+0x98) read, vtable +0x540 = AActor::GetNetConnection (slot 168).
// 0x1494bcb34 = GFrameNumber (only ++ at 0x1428f178f; -- at 0x1432a1d09 before GetRendererModule().BeginRenderingViewFamily = UMG Viewport.cpp).
// 0x1452eead0 = UHT caller of Server_SetFrequentData (FReplicatedFrequentData param copy + ProcessEvent +0x268).
void UA2PlayerEntity::SetLocalFrequentData(const FReplicatedFrequentData& Data)
{
	GetEntityView().GetFragmentData<FA2PlayerReplicatedDataFragment>().FrequentData = Data;
	if (GetOwner()->GetNetConnection() && (GFrameNumber & 1) == 0)
	{
		Server_SetFrequentData(Data);
	}
}

// shipping 0x1454401e0. GetCosmeticsFragment 0x145424af0; +0xD0 = CurrentTeamColor (16 + 8 + 4 byte copy), +0x08 = TeamIndex; then the
// UHT caller 0x1452ee960 of Server_SetCurrentColor, inside the handle check.
void UA2PlayerEntity::SetCurrentColor(const FTeamColor& TeamColor, int8 NewTeamIndex)
{
	if (MassHandle.IsSet())
	{
		FA2PlayerCosmeticsFragment& Fragment = GetCosmeticsFragment();
		Fragment.CurrentTeamColor = TeamColor;
		Fragment.TeamIndex = NewTeamIndex;
		Server_SetCurrentColor(TeamColor, NewTeamIndex);
	}
}

// shipping 0x145440270. Entity view inlined + checked FA2PlayerCosmeticsFragment (0x1452ea4c0); +0x88 = EquippedItems (TArray assign
// 0x141217da0); the UHT caller 0x1452eea20 of Server_SetEquippedItems runs whether or not the handle is set.
void UA2PlayerEntity::SetEquippedItems(const TArray<FName>& NewEquippedItems)
{
	if (MassHandle.IsSet())
	{
		GetCosmeticsFragment().EquippedItems = NewEquippedItems;
	}
	Server_SetEquippedItems(NewEquippedItems);
}

// shipping 0x145440040. Same view; +0x10 mesh name, +0x18 material metadata (fields from +0x20, the row base's vptr is not copied),
// +0x98 PreferredTeam, +0xB4 CustomTeam; the UHT caller 0x1452ee7b0 of Server_SetCosmeticData runs whether or not the handle is set.
void UA2PlayerEntity::SetCosmeticData(const FName& MeshName, const FA2CosmeticMaterialMetadata& Metadata, const FTeamColor& PreferredTeamColor, const FTeamColor& CustomTeamColor)
{
	if (MassHandle.IsSet())
	{
		FA2PlayerCosmeticsFragment& Fragment = GetCosmeticsFragment();
		Fragment.CosmeticMeshMetadataName = MeshName;
		Fragment.CosmeticMaterialMetadata = Metadata;
		Fragment.PreferredTeam = PreferredTeamColor;
		Fragment.CustomTeam = CustomTeamColor;
	}
	Server_SetCosmeticData(MeshName, Metadata, PreferredTeamColor, CustomTeamColor);
}

// shipping 0x145441a00 (file-local, name inferred; callers 0x1454418b0 / 0x145436d80). PlayerId is the direct APlayerState +0x29C read,
// the name is move-assigned from APlayerState::GetPlayerName, and the flag is AActor vtable +0x2D0 = HasLocalNetOwner (slot 90).
static void FillPlayerStateFragment(FA2PlayerStateFragment& Fragment, const APlayerState* PlayerState)
{
	Fragment.PlayerId = PlayerState->GetPlayerId();
	Fragment.PlayerName = PlayerState->GetPlayerName();
	Fragment.bIsLocalPlayer = PlayerState->HasLocalNetOwner();
}

// shipping 0x145427870. Entity view inlined (0x144e5d860 / 0x144e5d990 / 0x144740130), then FMassEntityView::GetFragmentPtrChecked
// 0x144754ea0 with FA2PlayerStateFragment::StaticStruct 0x1452ea540.
FA2PlayerStateFragment& UA2PlayerEntity::GetPlayerStateFragment() const
{
	FMassEntityView View;
	UMassEntitySubsystem* MassSubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (MassSubsystem && MassHandle.IsSet())
	{
		View = FMassEntityView(MassSubsystem->GetEntityManager(), MassHandle);
	}
	return View.GetFragmentData<FA2PlayerStateFragment>();
}

// shipping 0x145436d80 (bound with AddUObject in SetPawn, removed in EndPlay)
void UA2PlayerEntity::HandlePlayerStateUpdated(AAxPlayerState* PlayerState)
{
	if (PlayerState && MassHandle.IsSet())
	{
		FillPlayerStateFragment(GetPlayerStateFragment(), PlayerState); // 0x145427870 / 0x145441a00
	}
}

// shipping 0x1454418b0 (only caller AVRPawn::BeginPlay 0x1454de082; rcx = pawn->entity +0x928 unchecked, rdx = pawn).
// - The mass subsystem is fetched inline (0x144e5d860); UA2Entity::GetEntityView 0x145425a80 is then really called but its view is unused.
// - pawn vtable +0x7D8 = APawn::IsLocallyControlled. The tag add is FMassEntityManager::AddTagToEntity 0x144745380 with
//   FA2MassLocalPlayerTag::StaticStruct 0x1452ea020, on the raw MassHandle (+0xC8).
// - GetCosmeticsFragment 0x145424af0, then FA2PlayerCosmeticsFragment copy-assign 0x14540e860 from CosmeticsFragmentReplicationOnly (+0x200).
// - The player-state branch is outside the MassHandle check: pawn->PlayerState (+0x2B8), inlined IsA AAxPlayerState, then
//   AddUObject (0x141f91c90) on AAxPlayerState::OnPlayerStateUpdated (+0x368); the handle goes to +0x330.
void UA2PlayerEntity::SetPawn(AVRPawn* InPawn)
{
	pawn = InPawn;
	if (pawn == nullptr)
	{
		return;
	}
	if (MassHandle.IsSet())
	{
		if (UMassEntitySubsystem* MassSubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>())
		{
			GetEntityView(); // shipping makes the call and discards the view
			if (pawn && pawn->IsLocallyControlled())
			{
				MassSubsystem->GetMutableEntityManager().AddTagToEntity(MassHandle, FA2MassLocalPlayerTag::StaticStruct());
			}
			GetCosmeticsFragment() = CosmeticsFragmentReplicationOnly;
		}
	}
	if (AAxPlayerState* PlayerState = Cast<AAxPlayerState>(pawn->GetPlayerState()))
	{
		FillPlayerStateFragment(GetPlayerStateFragment(), PlayerState);
		PlayerStateUpdatedHandle = PlayerState->OnPlayerStateUpdated.AddUObject(this, &UA2PlayerEntity::HandlePlayerStateUpdated);
	}
}

// native thunk 0x1452ef780, impl 0x145436dc0
void UA2PlayerEntity::OnRep_CosmeticsFragment()
{
	if (MassHandle.IsSet())
	{
		GetCosmeticsFragment() = CosmeticsFragmentReplicationOnly;
	}
	if (pawn)
	{
		pawn->OnClientCosmeticsCustomizationUpdated.Broadcast();
	}
}

// native thunk 0x1452f00c0, impl (slot 151) 0x14543fa40
void UA2PlayerEntity::Server_SetCosmeticData_Implementation(const FName& MeshName, const FA2CosmeticMaterialMetadata& Metadata, const FTeamColor& PreferredTeamColor, const FTeamColor& CustomTeamColor)
{
	if (!MassHandle.IsSet())
	{
		return;
	}
	FA2PlayerCosmeticsFragment& Fragment = GetCosmeticsFragment();
	Fragment.CosmeticMeshMetadataName = MeshName;
	Fragment.CosmeticMaterialMetadata = Metadata;
	Fragment.PreferredTeam = PreferredTeamColor;
	Fragment.CustomTeam = CustomTeamColor;
	ApplyCosmeticsFragment(Fragment);
}

// native thunk 0x1452f02f0, impl (slot 149) 0x14543fbc0
void UA2PlayerEntity::Server_SetCurrentColor_Implementation(const FTeamColor& TeamColor, const int8 NewTeamIndex)
{
	if (!MassHandle.IsSet())
	{
		return;
	}
	FA2PlayerCosmeticsFragment& Fragment = GetCosmeticsFragment();
	Fragment.CurrentTeamColor = TeamColor;
	Fragment.TeamIndex = NewTeamIndex;
	ApplyCosmeticsFragment(Fragment);
}

// native thunk 0x1452f0420, impl (slot 150) 0x14543fc30
void UA2PlayerEntity::Server_SetEquippedItems_Implementation(const TArray<FName>& NewEquippedItems)
{
	if (!MassHandle.IsSet())
	{
		return;
	}
	FA2PlayerCosmeticsFragment& Fragment = GetCosmeticsFragment();
	Fragment.EquippedItems = NewEquippedItems;
	ApplyCosmeticsFragment(Fragment);
}

// native thunk 0x1452f04c0, impl (slot 152) 0x14543fd20
void UA2PlayerEntity::Server_SetFrequentData_Implementation(const FReplicatedFrequentData& FrequentData)
{
	FrequentDataReplicationOnly = FrequentData;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerEntity, FrequentDataReplicationOnly, this);
}

// shipping 0x145416000 (mc helper #23). renderer (+0xB8) -> OwnerPrivate (+0x98) read directly, IsA APlayerRenderer (0x145332cf0).
// 0x14541606d..0x1454161f5 = APlayerRenderer::UpdateFloorPlane 0x1454364e0 inlined. Pawn vtable +0x7D8 = IsLocallyControlled.
// LODComponent (+0x328) is not null-checked: 0x1454c3f00 = UA2LODComponent::UpdateLOD(renderer +0x2A8 LODDistance, +0x2AC bLODInView).
// Then UA2Entity::GetEntityView 0x145425a80 (real call) -> FA2PlayerReplicatedDataFragment, GetCosmeticsFragment 0x145424af0, an inlined
// entity view -> FA2PlayerTransformsFragment, and APlayerRenderer::UpdateFromFragments 0x1454146b0 with &pawn->ControllerState (+0x358).
void UA2PlayerEntity::UpdatePlayerRenderer()
{
	if (pawn == nullptr)
	{
		return;
	}
	if (renderer && renderer->GetOwner())
	{
		if (APlayerRenderer* PlayerRenderer = Cast<APlayerRenderer>(renderer->GetOwner()))
		{
			PlayerRenderer->UpdateFloorPlane();
			if (pawn->IsLocallyControlled())
			{
				if (PlayerRenderer->MissedInputCount < pawn->LastMissedInputs)
				{
					PlayerRenderer->MissedInputCount = pawn->LastMissedInputs;
				}
				if (PlayerRenderer->MissedInputBufferCount < pawn->LastMissedInputsCaughtInBuffer)
				{
					PlayerRenderer->MissedInputBufferCount = pawn->LastMissedInputsCaughtInBuffer;
				}
			}
			LODComponent->UpdateLOD(PlayerRenderer->LODDistance, PlayerRenderer->bLODInView);

			const FA2PlayerReplicatedDataFragment& ReplicatedData = GetEntityView().GetFragmentData<FA2PlayerReplicatedDataFragment>();
			FA2PlayerCosmeticsFragment& Cosmetics = GetCosmeticsFragment();
			FMassEntityView TransformsView;
			UMassEntitySubsystem* MassSubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>(); // 0x144e5d860
			if (MassSubsystem && MassHandle.IsSet())
			{
				TransformsView = FMassEntityView(MassSubsystem->GetEntityManager(), MassHandle); // 0x144e5d990 / 0x144740130
			}
			const FA2PlayerTransformsFragment& Transforms = TransformsView.GetFragmentData<FA2PlayerTransformsFragment>();
			PlayerRenderer->UpdateFromFragments(Transforms, ReplicatedData.FrequentData, Cosmetics, &pawn->ControllerState);
		}
	}
}

// shipping 0x145362330 (mc helper #34; name inferred). It lies in ADiscEntity.cpp's code range and its only caller is 0x14541b290, so it is
// file-local here. It passes the disc's five grab overrides to the pawn's tuning setters in this order. ADiscEntity::OnGrabbedCallback
// 0x145374550 inlines the same sequence.
static void ApplyDiscGrabTuning(const ADiscEntity* Disc, AVRPawn* Pawn)
{
	Pawn->SetMaxPawnSpeed(Disc->GrabOverride500);             // 0x145504150 <- +0x500
	Pawn->SetBrakeStrength(Disc->GrabOverride4FC);            // 0x145503760 <- +0x4FC
	Pawn->SetSmallThrusterBeginStrength(Disc->GrabOverride508); // 0x145504210 <- +0x508
	Pawn->SetFloatAC0(Disc->GrabOverride504);                 // 0x1455041b0 <- +0x504
	Pawn->SetMaxGravitySpeed(Disc->GrabOverride4F8);          // 0x1455041e0 <- +0x4F8
}

// shipping 0x145377410 (mc helper #34; name inferred; ADiscEntity.cpp's code range). It passes -1.0f (constant 0x147350034 = 0xBF800000) to
// the same five setters, so each restores its default. ADiscEntity::OnReleasedCallback 0x145374b00 inlines the same sequence.
static void ResetDiscGrabTuning(AVRPawn* Pawn)
{
	if (Pawn)
	{
		Pawn->SetMaxPawnSpeed(-1.f);
		Pawn->SetBrakeStrength(-1.f);
		Pawn->SetSmallThrusterBeginStrength(-1.f);
		Pawn->SetFloatAC0(-1.f);
		Pawn->SetMaxGravitySpeed(-1.f);
	}
}

// shipping 0x14541b290 (mc helper #23). The entity view is built inline (0x144e5d860 / 0x144e5d990 / 0x144740130) and both fragments are
// fetched checked (0x144754ea0) but not used. playersGrabbingPlayer.Num() = +0x300; discGrabChainCheckedPlayers (+0x308): Num = 0 and
// 0x140fb5740(arr, 1) when Max != 1 = Empty(1), then Add(this). Log: LogTemp Display, record 0x14855ef38 (A2PlayerEntity.cpp:615).
void UA2PlayerEntity::UpdateGrabChainDiscDebuff()
{
	if (!MassHandle.IsSet())
	{
		return;
	}
	FMassEntityView View;
	UMassEntitySubsystem* MassSubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (MassSubsystem && MassHandle.IsSet())
	{
		View = FMassEntityView(MassSubsystem->GetEntityManager(), MassHandle);
	}
	View.GetFragmentData<FA2PlayerTransformsFragment>();
	View.GetFragmentData<FA2PlayerReplicatedDataFragment>();

	if (playersGrabbingPlayer.Num() > 0)
	{
		discGrabChainCheckedPlayers.Empty(1);
		discGrabChainCheckedPlayers.Add(this);
		if (ADiscEntity* Disc = FindDiscInGrabChain(this))
		{
			if (!bGrabChainDebuffApplied)
			{
				UE_LOG(LogTemp, Display, TEXT("Found disc in grab chain, applying debuff!"));
				ApplyDiscGrabTuning(Disc, pawn); // 0x145362330 (rcx = Disc, rdx = pawn +0xE8)
				bGrabChainDebuffApplied = true;
			}
			return;
		}
	}
	// Shipping has two copies of this tail (0x14541b404: disc not found, 0x14541b42b: nobody grabbing); both call 0x145377410 and clear +0x318.
	if (bGrabChainDebuffApplied)
	{
		ResetDiscGrabTuning(pawn); // 0x145377410 (rcx = pawn +0xE8; the helper null-checks it)
		bGrabChainDebuffApplied = false;
	}
}

// shipping 0x14544ba30 (mc helper #23): 0x110-byte copy from FrequentDataReplicationOnly (+0xF0), then (float)WorldTime (cvtsd2ss).
void UA2PlayerEntity::CopyReplicatedFrequentDataToFragment(FA2PlayerReplicatedDataFragment& Fragment, double WorldTime) const
{
	Fragment.FrequentData = FrequentDataReplicationOnly;
	Fragment.LastTimeGotRepData = (float)WorldTime;
}

// shipping 0x145430a20 (mc helper #23)
bool UA2PlayerEntity::IsClimbDriven(const FA2PlayerTransformsFragment& Transforms, const FA2PlayerReplicatedDataFragment& RepData)
{
	return RepData.FrequentData.climbingActor != nullptr && !Transforms.localVelocityOverrideActive;
}

// shipping 0x145427c40 (mc helper #23). The clamp is Size() > Amount, then GetSafeNormal() (==1 / >= 1e-8 / zero branches) * Amount.
FVector UA2PlayerEntity::GetReplicatedVelocity(const FA2PlayerTransformsFragment& Transforms, const FA2PlayerReplicatedDataFragment& RepData)
{
	FVector Velocity = RepData.FrequentData.baseVelocity;
	if (Transforms.localVelocityOverrideActive)
	{
		Velocity += Transforms.localVelocityOverrideImpulse;
	}
	if (Transforms.localVelocityClampActive)
	{
		const float ClampAmount = Transforms.localVelocityClampAmount;
		if (Velocity.Size() > ClampAmount)
		{
			Velocity = Velocity.GetSafeNormal() * ClampAmount;
		}
	}
	return Velocity;
}

// shipping 0x14541ae90 (mc helper #23).
// - tackleGeneration (+0xE3) >= clearVelocityOverrideOnGeneration (+0x2F8) is a signed int8 compare (jl 0x14541aecd).
// - Packet age = ServerWorldTime - (fractional * (double)0.0001f + seconds); |ServerWorldTime| <= 1e-8 skips extrapolation.
// - Unknown354/358/35C/bUnknown360 (the transforms fragment's unnamed tail) scale the extrapolation time by speed.
// - 62500 = 250 cm squared. On a climbingActor change, shipping also calls AVRPawn::StaticClass 0x1453480e0 for the old and
//   the new actor (inlined Cast<AVRPawn> whose results are unused); there is no further effect, so nothing is written for it.
void UA2PlayerEntity::UpdateExtrapolatedTransforms(FA2PlayerTransformsFragment& Transforms, const FA2PlayerReplicatedDataFragment& RepData, double ServerWorldTime)
{
	const FReplicatedFrequentData& Data = RepData.FrequentData;
	if (Transforms.localVelocityOverrideActive && Data.tackleGeneration >= Transforms.clearVelocityOverrideOnGeneration)
	{
		Transforms.localVelocityOverrideImpulse = FVector::ZeroVector;
		Transforms.localVelocityOverrideActive = false;
	}

	FVector Position = Data.root.position;
	const FVector Velocity = GetReplicatedVelocity(Transforms, RepData);
	if (FMath::Abs(ServerWorldTime) > 1e-8)
	{
		float SpeedTime = 0.f;
		float ExtrapolationTime = 0.f;
		if (Transforms.bUnknown360)
		{
			const float MaxSpeedTime = Transforms.Unknown354;
			const double PacketAge = ServerWorldTime - ((double)Data.timestamp.fractional * (double)0.0001f + (double)Data.timestamp.seconds);
			const float Scaled = (((float)Velocity.Size() - Transforms.Unknown358) / (Transforms.Unknown35C - Transforms.Unknown358)) * MaxSpeedTime;
			if (Scaled >= 0.f)
			{
				SpeedTime = FMath::Min(Scaled, MaxSpeedTime);
			}
			ExtrapolationTime = (float)PacketAge - (MaxSpeedTime - SpeedTime);
		}
		const double Time = FMath::Min(Transforms.maxExtrapolationTime, ExtrapolationTime);
		Position = Position + Time * Velocity;
	}

	Transforms.repPositionCorrectionNeeded = Position - Transforms.CurrentPawnTrans.GetTranslation();
	if (Transforms.repPositionCorrectionNeeded.SizeSquared() > 62500.0 && !Data.leftClimbing && !Data.rightClimbing)
	{
		Transforms.CurrentPawnTrans.SetTranslation(Position);
		Transforms.repPositionCorrectionNeeded = FVector::ZeroVector;
	}

	if (Transforms.lastGrabbedPlayer != Data.climbingActor)
	{
		Transforms.lastGrabNewPlayerTimer = 0.f;
		Transforms.lastGrabbedPlayer = Data.climbingActor;
	}

	if (Transforms.localVelocityClampActive && Data.baseVelocity.Size() <= Transforms.localVelocityClampAmount)
	{
		Transforms.localVelocityClampActive = false;
	}
}

// shipping 0x145438df0 (mc helper #34; 0x1894 bytes, 3 callers: 0x145431230 plus the two named in APlayerRenderer.cpp's open note for 0x145438df0).
// It is three inlined FTransform::Multiply calls, each with both the negative-scale MultiplyUsingMatrixWithScale path and the fast path.
// Head: FTransform(FRotator) (FRotator::Quaternion 0x141099650, zero translation, unit scale) * CurrentPawnTrans.
void UA2PlayerEntity::UpdateWorldTransforms(FA2PlayerTransformsFragment& Transforms)
{
	Transforms.CurrentHeadTransWorld = FTransform(Transforms.CurrentHMDRotation) * Transforms.CurrentPawnTrans;   // +0x1A0
	Transforms.CurrentLeftHandTransWorld = Transforms.CurrentLeftHandTrans * Transforms.CurrentPawnTrans;       // +0x200
	Transforms.CurrentRightHandTransWorld = Transforms.CurrentRightHandTrans * Transforms.CurrentPawnTrans;     // +0x260
}

// shipping 0x145431230 (mc helper #34). The engine helpers are out-of-line CORE_API calls:
// 0x141099a70 = FMath::RInterpTo, 0x1410783a0 = FMath::QInterpTo<double> (InterpSpeed <= 0 -> Target, two-sided Equals, Slerp),
// 0x1410a4450 = FMath::VInterpTo, 0x14109d8d0 = FQuat::Rotator, 0x141099650 = FRotator::Quaternion. DeltaTime goes in xmm3 and the speed on the stack.
// Each part runs Rotator, VInterpTo, Quaternion(current), Quaternion(target), QInterpTo. The new scale is TTransform's default (1.f, 1.f, 1.f)
// (float constant 0x147362C50). The hands use bodyPartInterpSpeed (+0x344). The pawn interpolates from PrevPawnTrans (just copied from
// CurrentPawnTrans) with playerinterpSpeed (+0x340).
void UA2PlayerEntity::InterpolateRemoteTransforms(FA2PlayerTransformsFragment& Transforms, float DeltaTime, double TimeSeconds, const FA2PlayerReplicatedDataFragment& RepData)
{
	if (TimeSeconds - (double)RepData.LastTimeGotRepData > 1.0) // comisd/ja 0x14543127d
	{
		return;
	}
	const FReplicatedFrequentData& Data = RepData.FrequentData;

	Transforms.PrevPawnTrans = Transforms.CurrentPawnTrans;
	Transforms.CurrentHMDRotation = FMath::RInterpTo(Transforms.CurrentHMDRotation, Data.hmdRotation, DeltaTime, Transforms.bodyPartInterpSpeed);

	const FRotator LeftRotation = Transforms.CurrentLeftHandTrans.Rotator();
	const FVector LeftLocation = FMath::VInterpTo(Transforms.CurrentLeftHandTrans.GetTranslation(), Data.leftHand.position, DeltaTime, Transforms.bodyPartInterpSpeed);
	const FQuat LeftQuat = FMath::QInterpTo(FQuat(LeftRotation), FQuat(Data.leftHand.rotation), DeltaTime, Transforms.bodyPartInterpSpeed);
	Transforms.CurrentLeftHandTrans = FTransform(LeftQuat, LeftLocation);

	const FRotator RightRotation = Transforms.CurrentRightHandTrans.Rotator();
	const FVector RightLocation = FMath::VInterpTo(Transforms.CurrentRightHandTrans.GetTranslation(), Data.rightHand.position, DeltaTime, Transforms.bodyPartInterpSpeed);
	const FQuat RightQuat = FMath::QInterpTo(FQuat(RightRotation), FQuat(Data.rightHand.rotation), DeltaTime, Transforms.bodyPartInterpSpeed);
	Transforms.CurrentRightHandTrans = FTransform(RightQuat, RightLocation);

	const FRotator PawnRotation = Transforms.PrevPawnTrans.Rotator();
	const FVector PawnLocation = FMath::VInterpTo(Transforms.PrevPawnTrans.GetTranslation(), Data.root.position, DeltaTime, Transforms.playerinterpSpeed);
	const FQuat PawnQuat = FMath::QInterpTo(FQuat(PawnRotation), FQuat(Data.root.rotation), DeltaTime, Transforms.playerinterpSpeed);
	Transforms.CurrentPawnTrans = FTransform(PawnQuat, PawnLocation);

	UpdateWorldTransforms(Transforms); // 0x145438df0

	if (Transforms.localVelocityClampActive && Transforms.localVelocityClampDuration + Transforms.localVelocityClampStartTime < TimeSeconds)
	{
		Transforms.localVelocityClampActive = false;
	}
}

// shipping 0x14541ba50 (mc helper #34). The gate is IsClimbDriven 0x145430a20 inlined (negated), plus a once-per-frame check against
// GFrameCounter (0x1496D9500, uint64 compare at +0x338). After the interpolation, the pawn translation is re-derived from PrevPawnTrans +
// replicated velocity * dt, unless a hand is climbing without a velocity override. Without an override, the queued position correction
// (+0x300) is bled in with VInterpTo from FVector::ZeroVector (0x1494BC2E0) at repPositionCorrectionRate (+0x348).
void UA2PlayerEntity::UpdateUnclimbedRemoteTransforms(FA2PlayerTransformsFragment& Transforms, float DeltaTime, double TimeSeconds, const FA2PlayerReplicatedDataFragment& RepData)
{
	if (IsClimbDriven(Transforms, RepData) || Transforms.UpdateRemotePawnTransformsLastFrame >= GFrameCounter)
	{
		return;
	}
	Transforms.UpdateRemotePawnTransformsLastFrame = GFrameCounter;
	if (TimeSeconds - (double)RepData.LastTimeGotRepData > 1.0)
	{
		return;
	}

	InterpolateRemoteTransforms(Transforms, DeltaTime, TimeSeconds, RepData); // 0x145431230
	const FReplicatedFrequentData& Data = RepData.FrequentData;
	const bool bOverrideActive = Transforms.localVelocityOverrideActive;
	const bool bLeftClimbing = !bOverrideActive && Data.leftClimbing;
	const bool bRightClimbing = !bOverrideActive && Data.rightClimbing;
	if (bLeftClimbing || bRightClimbing)
	{
		return;
	}

	FVector NewLocation = Transforms.PrevPawnTrans.GetTranslation() + GetReplicatedVelocity(Transforms, RepData) * DeltaTime; // 0x145427c40
	if (!bOverrideActive && Transforms.repPositionCorrectionNeeded.Size() > 0.0)
	{
		const FVector CorrectionStep = FMath::VInterpTo(FVector::ZeroVector, Transforms.repPositionCorrectionNeeded, DeltaTime, Transforms.repPositionCorrectionRate);
		NewLocation += CorrectionStep;
		Transforms.repPositionCorrectionNeeded -= CorrectionStep;
	}
	Transforms.CurrentPawnTrans.SetTranslation(NewLocation);
}

// shipping 0x14541b480 (mc helper #34). The gate is IsClimbDriven inlined, plus the same once-per-frame / stale-data checks. The climbed
// actor's transform:
// - a climbed AVRPawn (AVRPawn::StaticClass 0x1453480e0; IsA then a second inlined Cast) whose UA2PlayerEntity
//   (FindComponentByClass<UA2PlayerEntity> 0x1454067e0) has a set MassHandle is first updated recursively (0x14541b460, own fragments via the real
//   GetEntityView call 0x145425a80). Then ApplyRemotePawnTransform 0x14541ae00 runs (inlined there) and that pawn's CurrentPawnTrans is used.
// - anything else uses GetActorTransform() (RootComponent +0x1A8 -> ComponentToWorld +0x1D0, else FTransform::Identity 0x1496AD0D0).
// The climbing hand's translation is multiplied by -1.0 (mulsd, constant 0x147352ca8), not negated. With neither hand climbing, shipping
// reads the uninitialized stack vector (0x14541b81d -> 0x14541b857), so HandOffset is left default-constructed (uninitialized) here too.
// Alpha = clamp(lastGrabNewPlayerTimer * multiLerpGrabbingPlayers) (minss 1.0 / maxss 0).
void UA2PlayerEntity::UpdateClimbDrivenRemoteTransforms(FA2PlayerTransformsFragment& Transforms, float DeltaTime, double TimeSeconds, const FA2PlayerReplicatedDataFragment& RepData)
{
	if (!IsClimbDriven(Transforms, RepData) || Transforms.UpdateRemotePawnTransformsLastFrame >= GFrameCounter)
	{
		return;
	}
	Transforms.UpdateRemotePawnTransformsLastFrame = GFrameCounter;
	if (TimeSeconds - (double)RepData.LastTimeGotRepData > 1.0)
	{
		return;
	}

	InterpolateRemoteTransforms(Transforms, DeltaTime, TimeSeconds, RepData); // 0x145431230
	const FReplicatedFrequentData& Data = RepData.FrequentData;
	AActor* ClimbedActor = Data.climbingActor;
	const bool bLeftClimbing = Data.leftClimbing;
	const bool bRightClimbing = Data.rightClimbing;
	if (ClimbedActor == nullptr)
	{
		return;
	}

	UA2PlayerEntity* ClimbedEntity = nullptr;
	if (ClimbedActor->IsA<AVRPawn>())
	{
		ClimbedEntity = Cast<AVRPawn>(ClimbedActor)->FindComponentByClass<UA2PlayerEntity>();
	}
	FTransform ClimbedTransform;
	if (ClimbedEntity && ClimbedEntity->MassHandle.IsSet())
	{
		const FMassEntityView ClimbedView = ClimbedEntity->GetEntityView();
		FA2PlayerTransformsFragment& ClimbedTransforms = ClimbedView.GetFragmentData<FA2PlayerTransformsFragment>();
		const FA2PlayerReplicatedDataFragment& ClimbedRepData = ClimbedView.GetFragmentData<FA2PlayerReplicatedDataFragment>();
		UpdateRemoteTransforms(ClimbedTransforms, DeltaTime, TimeSeconds, ClimbedRepData); // 0x14541b460
		ClimbedEntity->ApplyRemotePawnTransform(TimeSeconds, ClimbedTransforms, ClimbedRepData);
		ClimbedTransform = ClimbedTransforms.CurrentPawnTrans;
	}
	else
	{
		ClimbedTransform = ClimbedActor->GetActorTransform();
	}
	const FVector ClimbedLocation = ClimbedTransform.TransformPosition(Data.localClimbOffset);

	FVector HandOffset;
	if (bLeftClimbing)
	{
		HandOffset = Transforms.CurrentLeftHandTrans.GetTranslation() * -1.0;
	}
	else if (bRightClimbing)
	{
		HandOffset = Transforms.CurrentRightHandTrans.GetTranslation() * -1.0;
	}

	const FVector TargetLocation = ClimbedLocation + Transforms.CurrentPawnTrans.GetRotation().RotateVector(HandOffset);
	const float Alpha = FMath::Clamp(Transforms.lastGrabNewPlayerTimer * Transforms.multiLerpGrabbingPlayers, 0.f, 1.f);
	Transforms.CurrentPawnTrans.SetTranslation(FMath::Lerp(Transforms.PrevPawnTrans.GetTranslation(), TargetLocation, Alpha));
	Transforms.lastGrabNewPlayerTimer += DeltaTime;
}

// shipping 0x145441790 (0x118 bytes): six 16-byte copies Current -> Prev (+0x0 -> +0x60), then the stores, then a tail jump to
// UpdateWorldTransforms 0x145438df0.
void UA2PlayerEntity::SetLocalTransforms(FA2PlayerTransformsFragment& Transforms, const FTransform& PawnTransform, const FTransform& LeftHandTransform,
	const FTransform& RightHandTransform, const FRotator& HMDRotation)
{
	Transforms.PrevPawnTrans = Transforms.CurrentPawnTrans;
	Transforms.CurrentPawnTrans = PawnTransform;          // +0x0
	Transforms.CurrentLeftHandTrans = LeftHandTransform;  // +0xC0
	Transforms.CurrentRightHandTrans = RightHandTransform; // +0x120
	Transforms.CurrentHMDRotation = HMDRotation;          // +0x180
	UpdateWorldTransforms(Transforms);
}

// shipping 0x14541c040 (0x12e bytes). Rotations go through FQuat::Rotator 0x1430fd8d0; positions are the transforms' translations.
void UA2PlayerEntity::WriteTransformsToFrequentData(const FA2PlayerTransformsFragment& Transforms, FReplicatedFrequentData& Data)
{
	Data.root.position = Transforms.CurrentPawnTrans.GetTranslation();           // +0x10 <- +0x20
	Data.root.rotation = Transforms.CurrentPawnTrans.GetRotation().Rotator();    // +0x28 <- +0x0
	Data.hmdRotation = Transforms.CurrentHMDRotation;                             // +0x40 <- +0x180
	Data.leftHand.position = Transforms.CurrentLeftHandTrans.GetTranslation();    // +0x58 <- +0xE0
	Data.leftHand.rotation = Transforms.CurrentLeftHandTrans.GetRotation().Rotator(); // +0x70 <- +0xC0
	Data.rightHand.position = Transforms.CurrentRightHandTrans.GetTranslation();  // +0x88 <- +0x140
	Data.rightHand.rotation = Transforms.CurrentRightHandTrans.GetRotation().Rotator(); // +0xA0 <- +0x120
}

// shipping 0x145440700 (left) / 0x1454412a0 (right), IDA-verified store set: the full world transform (+0x200..+0x25F / +0x260..+0x2BF),
// then only rotation (+0xC0 / +0x120) and translation (+0xE0 / +0x140) of the relative transform; its scale is not written. Rotation =
// Inverse(PawnRot) * WorldRot; translation = PawnRot^-1 (World.T - Pawn.T) * safe reciprocal of the pawn scale (GetRelativeTransform's math).
void UA2PlayerEntity::SetHandWorldTransform(FA2PlayerTransformsFragment& Transforms, bool bLeftHand, const FTransform& WorldTransform)
{
	FTransform& World = bLeftHand ? Transforms.CurrentLeftHandTransWorld : Transforms.CurrentRightHandTransWorld;
	FTransform& Relative = bLeftHand ? Transforms.CurrentLeftHandTrans : Transforms.CurrentRightHandTrans;
	World = WorldTransform;
	const FTransform& Pawn = Transforms.CurrentPawnTrans;
	Relative.SetRotation(Pawn.GetRotation().Inverse() * WorldTransform.GetRotation());
	Relative.SetTranslation(Pawn.InverseTransformPosition(WorldTransform.GetTranslation()));
}

// shipping 0x145413730: entity view inlined, FA2PlayerTransformsFragment (0x1452ea060): +0x2E0 impulse, +0x2C1 = 1, +0x2F8 = 127.
void UA2PlayerEntity::SetLocalVelocityOverride(const FVector& Impulse)
{
	FA2PlayerTransformsFragment& Transforms = GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>();
	Transforms.localVelocityOverrideImpulse = Impulse;
	Transforms.localVelocityOverrideActive = true;
	Transforms.clearVelocityOverrideOnGeneration = 127;
}

// shipping 0x1454135f0: +0x2D8 amount, +0x2C0 = 1, +0x2D0 duration (widened), +0x2C8 = World->TimeSeconds (+0x6C0). LogTemp Display
// (record 0x14855ee68, A2PlayerEntity.cpp:125).
void UA2PlayerEntity::SetLocalVelocityClamp(float Amount, float Duration)
{
	FA2PlayerTransformsFragment& Transforms = GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>();
	const double TimeSeconds = GetWorld()->TimeSeconds;
	UE_LOG(LogTemp, Display, TEXT("Adding local vel clamp of %f, time is %f"), Amount, TimeSeconds);
	Transforms.localVelocityClampAmount = Amount;
	Transforms.localVelocityClampActive = true;
	Transforms.localVelocityClampDuration = Duration;
	Transforms.localVelocityClampStartTime = TimeSeconds;
}

// shipping 0x145427d90: two inlined entity views (FA2PlayerTransformsFragment 0x1452ea060, FA2PlayerReplicatedDataFragment 0x1452ea500),
// then GetReplicatedVelocity 0x145427c40.
FVector UA2PlayerEntity::GetCurrentReplicatedVelocity() const
{
	const FA2PlayerTransformsFragment& Transforms = GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>();
	const FA2PlayerReplicatedDataFragment& RepData = GetEntityView().GetFragmentData<FA2PlayerReplicatedDataFragment>();
	return GetReplicatedVelocity(Transforms, RepData);
}

// shipping 0x14541b460 (mc helper #34): IsClimbDriven 0x145430a20 inlined.
void UA2PlayerEntity::UpdateRemoteTransforms(FA2PlayerTransformsFragment& Transforms, float DeltaTime, double TimeSeconds, const FA2PlayerReplicatedDataFragment& RepData)
{
	if (IsClimbDriven(Transforms, RepData))
	{
		UpdateClimbDrivenRemoteTransforms(Transforms, DeltaTime, TimeSeconds, RepData);
	}
	else
	{
		UpdateUnclimbedRemoteTransforms(Transforms, DeltaTime, TimeSeconds, RepData);
	}
}

// shipping 0x14543fde0
void UA2PlayerEntity::SetRoleColor(FColor Color)
{
	if (!HasValidMassHandle()) // +0xC8 / +0xCC
	{
		return;
	}
	FA2PlayerCosmeticsFragment& Fragment = GetCosmeticsFragment(); // 0x145424af0
	Fragment.RoleColor = Color;                                    // +0xEC
	ApplyCosmeticsFragment(Fragment);                              // 0x14543f960
}

// 0x14543fda0 (caller AVRPawn::Server_ApplyParty 0x145501f70)
void UA2PlayerEntity::SetPartyId(int32 InPartyId)
{
	if (!HasValidMassHandle()) // +0xC8 / +0xCC
	{
		return;
	}
	FA2PlayerCosmeticsFragment& Fragment = GetCosmeticsFragment(); // 0x145424af0
	Fragment.PartyId = InPartyId;                                  // +0xC
	ApplyCosmeticsFragment(Fragment);                              // 0x14543f960
}
