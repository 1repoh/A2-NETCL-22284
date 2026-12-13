// @reconstructed
// NOTE: First pass (IDA DB was unavailable during this pass, so engine helpers were identified from context only).
// NOTE: Done: ctor (subobjects, attachments, defaults), all 14 BlueprintNativeEvent _Implementation bodies (vtable slots 227-240),
// NOTE:   ShowHUD/ShowHUDMesh/ShowHUDWidget, ShowHandRollers, SetHeartBallProxyVisibility, SetPlayerMaterial, DisableAllSoundComponents,
// NOTE:   UpdateLocalHUD (speed/RTT text, missed-input text, boost bar), BeginPlay/EndPlay (main flow).
// NOTE: Left: ApplyCosmeticMeshMetadata internals (ida 0x145414610 -> 0x1454142B0), BindLuauClasses (Luau C API calls),
// NOTE:   BeginPlay cvar/message subscriptions (ida 0x1446B93D0), LOD child register/unregister, the net-debug text block in UpdateLocalHUD,
// NOTE:   FAkAudioDevice calls in ctor/DisableAllSoundComponents, IA2LODChild slot 2 (0x145434d70), GetCosmeticLoadout body (0x145424ae0),
// NOTE:   dtor (0x145333ca0). (First-pass list; see the mc helper #42 notes below for what is still open.)
// NOTE: Findings: RegisterGameObjectNoManager/UnregisterGameObjectNoManager (UA2GameObjectSceneManagerComponent) = sub_1453F3780/sub_145404900;
// NOTE:   UA2VisualEffectsSubsystem AddTrailingComponent/RemoveTrailingComponent impls = sub_14549DE60/sub_1454C05C0.
// NOTE:   Both Left/RightSlidingChangedVFX write the same flag byte (+0xD4E) in shipping.
// NOTE: Done (bin1 #10): push path PushReplicatedState 0x1454152f0, UpdateFromFragments 0x1454146b0, UpdateFloorPlane 0x1454364e0,
// NOTE:   SetNameTag 0x145440d50, static helper 0x145441180. Left (empty bodies at the time): ApplyCosmeticsFragment 0x145448dc0,
// NOTE:   UpdateAnimationInputs 0x145448930, TickStateEffects 0x145447760; fragment math 0x145438df0; controller-state copy; cvar 0x1495df4ec name.
// NOTE: Done (bin1 #11): ApplyCosmeticsFragment 0x145448dc0, UpdateAnimationInputs 0x145448930 (+ static 0x145448470), TickStateEffects
// NOTE:   0x145447760 and its helpers 0x145430d90/0x145430e80/0x14543ca50/0x14543cb40 (slide brake), 0x145441ce0 (hand slap),
// NOTE:   0x145444f30/0x145444fe0 (thrusters); default ctors FReplicatedFrequentData 0x1452ecbb0, FA2PlayerCosmeticsFragment 0x1452ec720,
// NOTE:   FA2PlayerTransformsFragment 0x1452ec840. Left at the time: wearables 0x145413b90, anim submit 0x14537d3c0, local hand rollers
// NOTE:   0x14544a560, remote hand rollers 0x14544b3e0, LOD VFX/trails 0x145446d30, FTeamColor 5-arg ctor 0x14469a890, hand-slap transform.
// NOTE: Done (bin1 #13): wearables ApplyEquippedItems 0x145413b90 (all 9 ItemType cases + slot-clear path), real FTeamColor ctor calls
// NOTE:   in FA2PlayerCosmeticsFragment(), hand-slap spawn transform (FA2VisualEffectsMeshProperties::Transform +0x30), ctor thruster
// NOTE:   SetHiddenInGame(true) (DirtyOnly), BeginPlay roller SetCachedMaxDrawDistance, EndPlay ClearAnimationAttachment.
// NOTE:   Still open after bin1 #13: hand rollers 0x14544a560/0x14544b3e0, LOD VFX 0x145446d30.
// NOTE: Done (mc helper #42): ctor re-verified against 0x14540bab0 (SetRelativeLocation + SetWorldRotation(0,90,0) on NameTagText,
// NOTE:   HUDWidget SetTickMode(Automatic), SetGenerateOverlapEvents/SetCastShadow(false), NoCollision global 0x149a00640, PartyColor,
// NOTE:   bBatchThrusterEffects, cachedCosmetics.timestamp.seconds -1, +0x360..+0x374 floats, +0xD44 -1, ANSI vs TEXT subobject names);
// NOTE:   BeginPlay entity owner + UnregisterSoundComponent; EndPlay UnregisterInstance; ShowHUD* attach rule = KeepRelativeTransform
// NOTE:   (0x149a072b4, the all-zero rule in .bss); GetCosmeticLoadout 0x145424ae0; SetCharacterSceneLODs -> SetInstanceFlags 0x145379110;
// NOTE:   PushReplicatedState -> UA2PlayerEntity::UpdateWorldTransforms 0x145438df0; controller-state copy in UpdateFromFragments;
// NOTE:   net-debug HUD helper 0x145440de0 (empty-text branch); packet-loss colours; IA2LODChild::OnLODUpdated override 0x145434d70 declared.
// NOTE: Open (other owners / clusters): Wwise sound engine naming + unregister (A2Stubs AkAudio has no FAkAudioDevice), config/NetVars
// NOTE:   subscriptions 0x1446b93d0 + 0x1453703d0, UNameTagSubsystem register/unregister 0x1453f3800/0x145404a80, character-scene
// NOTE:   register/unregister 0x1453f2ee0/0x145404200, NetVars teardown 0x1454488c0, chassis apply 0x1454142b0, Luau bindings 0x145419310,
// NOTE:   OnLODUpdated body (UA2LODComponent 0x1454bd7a0/0x1454a7840, UA2AnimationSubsystem 0x1453623c0/0x14536afa0), net-debug FText
// NOTE:   build, hand rollers 0x14544a560/0x14544b3e0, LOD VFX 0x145446d30, cvar 0x1495df4ec.
// NOTE: Done (mc helper #46): name-tag register/unregister (UNameTagSubsystem 0x1453f3800/0x145404a80), character-scene unregister
// NOTE:   (0x145404200) and register via the chassis apply, config reads (UA2Config::GetConfigValuePtr 0x1453703d0) incl. CachedSettingBytes,
// NOTE:   OnLODUpdated 0x145434d70 (UA2LODComponent Detach/ReattachLODChild, UA2AnimationSubsystem DetachFromSocket), AttachBallSockets
// NOTE:   0x145416360, ApplyCosmeticMeshMetadata 0x145414610 + ApplyChassisMetadata 0x1454142b0. 0x1495df4ec is NOT a cvar (see the global).
// NOTE: Open (mc helper #46): NetVars subscribe 0x1446b93d0 / unsubscribe 0x1454488c0 (subscribe wired through A2SubscribeConfigValue),
// NOTE:   ball-socket transform update 0x14543b920 (needs UA2AnimationSubsystem 0x14536ffd0 -> manager 0x14536fc20), net-debug FText,
// NOTE:   hand rollers 0x14544a560/0x14544b3e0, LOD VFX 0x145446d30, Wwise x2, Luau.
// NOTE: (2026-12-07) Done since: Luau bindings 0x145419310 (BindLuauClasses), net-debug FText (0x145449e86..0x14544a446, UNetConnection
// NOTE:   fields mapped), LOD VFX/SFX 0x145446d30 (UpdateLODEffects). The "Open" lists above are historical.
#include "APlayerRenderer.h"
#include "A2LuauClasses.h"
#include "Engine/NetConnection.h"
#include "GameFramework/PlayerController.h"
#include "A2NetVarUtils.h"

#include "AVRPawn.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Engine/World.h"
#include "Engine/CollisionProfile.h"
#include "Engine/DataTable.h"
#include "Engine/StaticMesh.h"
#include "Engine/SkinnedAsset.h"
#include "UA2Entity.h"
#include "UA2GameInstance.h"
#include "Particles/ParticleSystemComponent.h"
#include "UA2AnimationSubsystem.h"
#include "UA2AudioSubsystem.h"
#include "UA2BatchableStaticMeshComponent.h"
#include "UA2CosmeticLoadout.h"
#include "UA2EntityRenderer.h"
#include "UA2GravityComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "UA2LODComponent.h"
#include "UA2CharacterSceneManagerComponent.h"
#include "UA2Config.h"
#include "UNameTagSubsystem.h"
#include "UA2PlayerEntity.h"
#include "UA2SoundComponent.h"
#include "UA2VisualEffectsSubsystem.h"
#include "UASimpleTimelineComponent.h"
#include "UAxTextRenderComponent.h"
#include "UHUDCanvas.h"
#include "AkGameObject.h"
#include "UBasicBoostComponent.h"

namespace
{
	// Shipping checks `!(InternalFlags & Garbage)` on the sound component before posting.
	FORCEINLINE bool IsAliveSoundComponent(const UA2SoundComponent* Comp)
	{
		return Comp != nullptr && IsValid(Comp);
	}

	FORCEINLINE void PostEvent(UA2SoundComponent* Comp, UAkAudioEvent* Event)
	{
		// vtable slot 192 on UAkGameObject (PostAkEvent(Event, 0, {}, {}))
		Comp->PostAkEvent(Event, 0, FOnAkPostEventCallback());
	}

	// Defined with ApplyEquippedItems below (the shared GetWorld -> 0x1453ea8e0 -> FindRow -> GetRow lookup).
	const FA2ItemMetadataBase* FindItemMetadata(const UWorld* World, FName ItemId);
}

// ctor 0x14540bab0 (default ctor: AActor() parent called with no initializer)
APlayerRenderer::APlayerRenderer()
{
	speedometerText = FText::FromString(TEXT("0.00 m/s"));
	handGrabAnimDuration = 0.5f;

	PrimaryActorTick.bCanEverTick = false;
	bReplicates = false;

	// Subobject names: shipping builds these with FName::FName_Ansi (plain "..." literals in the source); RightRoller, LeftRoller,
	// HeartBallProxy, the thruster meshes and the sparks use FName::FName_Wide (TEXT literals).
	entityRenderer = CreateDefaultSubobject<UA2EntityRenderer>("EntityRenderer");
	rootSceneComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	head = CreateDefaultSubobject<USceneComponent>("Head");
	head->bUseAttachParentBound = true;
	lHand = CreateDefaultSubobject<USceneComponent>("LeftHand");
	rHand = CreateDefaultSubobject<USceneComponent>("RightHand");
	lowerBody = CreateDefaultSubobject<USceneComponent>("LowerBody");
	NameTagText = CreateDefaultSubobject<UAxTextRenderComponent>("NameTagText");

	RootComponent = rootSceneComponent;
	head->SetupAttachment(RootComponent);
	lHand->SetupAttachment(RootComponent);
	rHand->SetupAttachment(RootComponent);
	lowerBody->SetupAttachment(RootComponent);
	NameTagText->SetupAttachment(RootComponent);

	// SetRelativeLocation inlined (RelativeRotationCache.RotatorToQuat 0x1420cfa20 + SetRelativeLocationAndRotation(FVector, FQuat)
	// 0x1437ef950 at 0x14540c4ef), location (0, 0, 30).
	NameTagText->SetRelativeLocation(FVector(0.0, 0.0, 30.0));
	// 0x14540c520: USceneComponent::SetWorldRotation(FRotator, false, nullptr, ETeleportType::None) 0x1437f0660 with xmmword_14855E570
	// = (Pitch 0.0, Yaw 90.0) and Roll 0.0 (xorps).
	NameTagText->SetWorldRotation(FRotator(0.0, 90.0, 0.0));
	NameTagText->bShouldRegisterWithTextRendererSubsystem = false;
	// 0x14540c545, right after that byte store: dword -1 at this +0x800 = cachedCosmetics.timestamp.seconds (after the fragment ctor 0x1452ec720 zeroed it), so the
	// first ApplyCosmeticsFragment never matches the cached timestamp.
	cachedCosmetics.timestamp.seconds = -1;

	lTrigTimeline = CreateDefaultSubobject<UASimpleTimelineComponent>("leftTrigTimeline");
	rTrigTimeline = CreateDefaultSubobject<UASimpleTimelineComponent>("rightTrigTimeline");

	hudMeshParent = CreateDefaultSubobject<UStaticMeshComponent>("HUDMeshParent");
	hudMeshParent->SetupAttachment(head);
	HUDWidget = CreateDefaultSubobject<UWidgetComponent>("HUDCanvas");
	HUDWidget->SetupAttachment(head);
	HUDWidget->SetTickMode(ETickMode::Automatic); // 0x1432c54a0 = UWidgetComponent::SetTickMode (dl = 2)

	LeftHandVelocity = FVector::ZeroVector;
	rightHandVelocity = FVector::ZeroVector;

	leftHandSoundComponent = CreateDefaultSubobject<UA2SoundComponent>("LeftHandSoundComponent");
	leftHandSoundComponent->SetupAttachment(lHand);
	leftHandSoundComponent->bUseAttachParentBound = true;
	leftHandSoundComponent->isStationary = false;
	UA2SoundComponent::RegisterWwiseGameObject(leftHandSoundComponent, "playerRenderer_leftHand"); // 0x1451f7410, vtable +0x210

	rightHandSoundComponent = CreateDefaultSubobject<UA2SoundComponent>("RightHandSoundComponent");
	rightHandSoundComponent->SetupAttachment(rHand);
	rightHandSoundComponent->bUseAttachParentBound = true;
	rightHandSoundComponent->isStationary = false;
	UA2SoundComponent::RegisterWwiseGameObject(rightHandSoundComponent, "playerRenderer_rightHand"); // 0x1451f7410, vtable +0x210

	headSoundComponent = CreateDefaultSubobject<UA2SoundComponent>("HeadSoundComponent");
	headSoundComponent->SetupAttachment(head);
	headSoundComponent->bUseAttachParentBound = true;
	headSoundComponent->isStationary = false;
	UA2SoundComponent::RegisterWwiseGameObject(headSoundComponent, "playerRenderer_head"); // 0x1451f7410, vtable +0x210

	lowerBodySoundComponent = CreateDefaultSubobject<UA2SoundComponent>("LowerBodySoundComponent");
	lowerBodySoundComponent->SetupAttachment(lowerBody);
	lowerBodySoundComponent->bUseAttachParentBound = true;
	lowerBodySoundComponent->isStationary = false;
	UA2SoundComponent::RegisterWwiseGameObject(lowerBodySoundComponent, "playerRenderer_lowerBody"); // 0x1451f7410, vtable +0x210

	RightRoller = CreateDefaultSubobject<UA2BatchableStaticMeshComponent>(TEXT("RightRoller"));
	RightRoller->SetVisibility(true, true);
	RightRoller->bUseAttachParentBound = false;
	// vtable +0x738 with qword_149A00640 = UCollisionProfile::NoCollision_ProfileName (static init 0x140e327cd, L"NoCollision").
	RightRoller->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);

	LeftRoller = CreateDefaultSubobject<UA2BatchableStaticMeshComponent>(TEXT("LeftRoller"));
	LeftRoller->SetVisibility(true, true);
	LeftRoller->bUseAttachParentBound = false;
	LeftRoller->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);

	HeartBallProxy = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeartBallProxy"));
	HeartBallProxy->SetVisibility(false, true);
	HeartBallProxy->bUseAttachParentBound = false;
	HeartBallProxy->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);
	HeartBallProxy->SetGenerateOverlapEvents(false); // 0x1437a72b0

	BlinkEnable = true;
	BlinkDuration = FFloatInterval(0.2f, 0.5f);
	BlinkDelay = FFloatInterval(4.0f, 8.0f);
	BlinkDurationCurrent = FMath::FRandRange(BlinkDuration.Min, BlinkDuration.Max);
	BlinkDelayCurrent = FMath::FRandRange(BlinkDelay.Min, BlinkDelay.Max);
	CommsVFXEnable = true;
	CommsVFXTimer = 0.f;
	DefaultCosmeticMeshMetadata = FName("ChassisDefault"); // FName::FName_Ansi
	MaxRenderDistanceInMeters = 1000.f;
	MaxLODForCosmeticUpdate = 2;
	MaxLODForVFXUpdate = 1;
	// PartyColor (+0x97C, 0x14540bd0c) and bBatchThrusterEffects (+0xC60, 0x14540bfab) are member stores in shipping's prologue:
	// dword 0xFF00FFFF (B 0xFF, G 0xFF, R 0x00, A 0xFF) and byte 1. Assigned here because their UPROPERTY declarations carry no initialiser.
	PartyColor = FColor(0, 255, 255, 255);
	bBatchThrusterEffects = true;

	BallHideTransitionTime = 0.167f;
	BallHideDelayAfterCollision = 0.5f;
	BallShowDelayAfterGrip = 0.2f;
	HandSlapImpactMinimumImpulse = 200.f;
	LODAtWhichSFXAreDisabled = 2;
	LODAtWhichVFXAreDisabled = 3;

	LODComponent = CreateDefaultSubobject<UA2LODComponent>("LODComponent");
	LODComponent->LODRadius = 500.f;

	auto SetupThruster = [this](UStaticMeshComponent* Thruster, USceneComponent* Parent)
	{
		Thruster->SetupAttachment(Parent);
		Thruster->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);
		Thruster->SetGenerateOverlapEvents(false); // 0x1437a72b0
		Thruster->SetCastShadow(false);            // 0x1437a65b0
		// 0x14540ce8b/0x14540cf30/0x14540d055/0x14540d0fa: 0x1437ee370(Thruster, true, r8b=1). 0x1437ee370 is
		// SetHiddenInGame(bool, EVisibilityPropagation) (it tests r8b == 2 = Propagate), so 1 = DirtyOnly = bPropagateToChildren false.
		Thruster->SetHiddenInGame(true);
	};

	LeftLocalThrusterMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftLocalThrusterMesh"));
	SetupThruster(LeftLocalThrusterMeshComponent, lHand);
	LeftRemoteThrusterMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftRemoteThrusterMesh"));
	SetupThruster(LeftRemoteThrusterMeshComponent, lHand);

	LeftSlideBrakeSparksComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("LeftSlideBrakeSparks"));
	LeftSlideBrakeSparksComponent->SetupAttachment(lHand);
	LeftSlideBrakeSparksComponent->SetAutoActivate(false);
	LeftSlideBrakeSparksComponent->SetUseAutoManageAttachment(true);

	RightLocalThrusterMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightLocalThrusterMesh"));
	SetupThruster(RightLocalThrusterMeshComponent, rHand);
	RightRemoteThrusterMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightRemoteThrusterMesh"));
	SetupThruster(RightRemoteThrusterMeshComponent, rHand);

	RightSlideBrakeSparksComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("RightSlideBrakeSparks"));
	RightSlideBrakeSparksComponent->SetupAttachment(rHand);
	RightSlideBrakeSparksComponent->SetAutoActivate(false);
	RightSlideBrakeSparksComponent->SetUseAutoManageAttachment(true);

	// Shipping stores -1.0f at +0x360/+0x364 and 1.0f at +0x370/+0x374 here (0x14540d17f..0x14540d1a0): NonReflected_360/364/370/374,
	// set by their header initialisers. The int32 -1 at +0xD44 (prologue, 0x14540c0ec) is NonReflected_D44.

	// 20 empty cosmetic slots
	for (int32 i = 0; i < 20; ++i)
	{
		ItemIdsPerSlot.Add(NAME_None);
		WearableComponentsPerSlot.Add(nullptr);
		SocketsPerSlot.Add(NAME_None);
	}
}

// vtable slot 114, 0x145417460
void APlayerRenderer::BeginPlay()
{
	Super::BeginPlay();

	AnimationSubsystem = GetWorld()->GetSubsystem<UA2AnimationSubsystem>();

	if (entityRenderer->entity != nullptr)
	{
		// entity->OwnerPrivate (+0x98, GetOwner() inlined) read twice: once for AddTickPrerequisiteActor (vtable +0x370), once for the
		// Cast<AVRPawn>.
		AddTickPrerequisiteActor(entityRenderer->entity->GetOwner());
		if (AVRPawn* Pawn = Cast<AVRPawn>(entityRenderer->entity->GetOwner()))
		{
			LinkedPawn = Pawn;
		}

		GetWorld();
		if (LinkedPawn != nullptr)
		{
			const ENetMode NetMode = LinkedPawn->GetNetMode();
			// Shipping: standalone, or (client && autonomous proxy), or IsLocallyControlled() (vtable slot 251)
			isLocalPlayer = NetMode == NM_Standalone
				|| (NetMode == NM_Client && LinkedPawn->GetLocalRole() == ROLE_AutonomousProxy)
				|| LinkedPawn->IsLocallyControlled();
			if (isLocalPlayer)
			{
				LeftRemoteThrusterMeshComponent->DestroyComponent(false);
				RightRemoteThrusterMeshComponent->DestroyComponent(false);
				goto AfterThrusters;
			}
		}
		else
		{
			isLocalPlayer = false;
		}
		LeftLocalThrusterMeshComponent->DestroyComponent(false);
		RightLocalThrusterMeshComponent->DestroyComponent(false);
		DestroyBPComponentsOnRemotePlayers();
	}
AfterThrusters:

	RollerSphereRadius = RightRoller->CalcBounds(RightRoller->GetComponentTransform()).SphereRadius;
	// 0x1454176c8/0x1454176dc (bin1 #13): 0x1437a6340 = UPrimitiveComponent::SetCachedMaxDrawDistance, argument = this +0x5D8.
	LeftRoller->SetCachedMaxDrawDistance(NonReflected_5D8);
	RightRoller->SetCachedMaxDrawDistance(NonReflected_5D8);

	for (UA2BatchableStaticMeshComponent* Roller : { RightRoller.Get(), LeftRoller.Get() })
	{
		if (Roller != nullptr && Roller->IsValidLowLevel()) // 0x14137D210 = UObject::IsValidLowLevel (logs "NULL object")
		{
			Roller->SetHiddenInGame(true, true);
			Roller->SetVisibility(false, true);
			Roller->Deactivate();
		}
	}
	RightRoller->DetachFromComponent(FDetachmentTransformRules::KeepRelativeTransform); // unk_149543BBC = KeepRelativeTransform
	LeftRoller->DetachFromComponent(FDetachmentTransformRules::KeepRelativeTransform);

	UA2Config::GetConfigValuePtr(this, A2ConfigKeys::useComplexMesh); // 0x145417795, result unused in shipping
	// 0x1446b93d0: bool value subscription on config.player.useComplexMesh whose handler is the empty body 0x140f9a450; the handle is not kept
	// (EndPlay drops every subscription of this through UnregisterAll).
	A2SubscribeConfigValue<FNetworkedBool, bool>(this, FName(TEXT("player")), FName(TEXT("useComplexMesh")), GNetVarTypeId_Bool, [](const bool&) {});

	CosmeticLoadout = NewObject<UA2CosmeticLoadout>(this, UA2CosmeticLoadout::StaticClass(), FName(TEXT("A2CosmeticLoadout")));
	ApplyCosmeticMeshMetadata(DefaultCosmeticMeshMetadata, false, false);

	if (isLocalPlayer)
	{
		UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(RightRoller, true);
		UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(LeftRoller, true);
		// 0x14541796f..0x145417c20: each read is followed by its NetVars subscription (below).
		CachedSettingBytes[0] = *UA2Config::GetConfigValuePtr(this, A2ConfigKeys::hideBallWhenHoldingObject); // +0x378
		CachedSettingBytes[1] = *UA2Config::GetConfigValuePtr(this, A2ConfigKeys::hideBallOnGripButton);      // +0x379
		CachedSettingBytes[2] = *UA2Config::GetConfigValuePtr(this, A2ConfigKeys::hideBallWhenNotColliding);  // +0x37A
		CachedSettingBytes[3] = *UA2Config::GetConfigValuePtr(this, A2ConfigKeys::hideBallDuringMagnetHand);  // +0x37B
		// the four config.player subscriptions (keys qword_149C54770/780/778/788), handlers 0x1454404c0 / 0x1454404b0 / 0x1454404d0 / 0x1454404a0:
		// CachedSettingBytes[i] = value; handles not kept.
		static const TCHAR* const HideBallKeys[4] = { TEXT("hideBallWhenHoldingObject"), TEXT("hideBallOnGripButton"), TEXT("hideBallWhenNotColliding"),
			TEXT("hideBallDuringMagnetHand") };
		for (int32 Index = 0; Index < 4; ++Index)
		{
			A2SubscribeConfigValue<FNetworkedBool, bool>(this, FName(TEXT("player")), FName(HideBallKeys[Index]), GNetVarTypeId_Bool,
				[this, Index](const bool& bValue) { CachedSettingBytes[Index] = bValue; });
		}
	}
	else
	{
		if (HUDWidget != nullptr)
		{
			ShowHUDWidget(false);
		}
		if (hudMeshParent != nullptr)
		{
			ShowHUDMesh(false);
		}
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(RightRoller);
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(LeftRoller);
	}

	if (HUDWidget != nullptr && isLocalPlayer)
	{
		hudCanvas = Cast<UHUDCanvas>(HUDWidget->GetUserWidgetObject()); // 0x1432a9370: `mov rax, [rcx+0x660]; ret` (Widget getter)
	}

	if (isLocalPlayer || isLocalPlayerProxy)
	{
		if (NameTagText != nullptr)
		{
			NameTagText->SetHiddenInGame(true, false);
			NameTagText->SetVisibility(false, false);
			NameTagText->DetachFromComponent(FDetachmentTransformRules::KeepRelativeTransform);
			NameTagText->Deactivate();
		}
	}
	else if (UWorld* World = GetWorld()) // 0x145417d36, called once
	{
		if (UNameTagSubsystem* NameTags = World->GetSubsystem<UNameTagSubsystem>()) // 0x1454081f0
		{
			NameTags->RegisterNameTag(NameTagText); // 0x1453f3800 (+0x488)
		}
	}

	if (!isLocalPlayer || isLocalPlayerProxy)
	{
		LODComponent->RegisterChild(this); // 0x1454bebe0 (0x145417dce, LODComponent +0x480 unchecked, IA2LODChild this+0x2A0; mc helper #23)
	}

	if (isLocalPlayer)
	{
		PostEvent(headSoundComponent, HighSpeedWindAudioEvent);
		assignedBodySoundComponent = lowerBodySoundComponent;
	}
	else
	{
		assignedBodySoundComponent = headSoundComponent;
		if (UWorld* World = GetWorld())
		{
			if (UA2AudioSubsystem* Audio = World->GetSubsystem<UA2AudioSubsystem>())
			{
				Audio->UnregisterSoundComponent(lowerBodySoundComponent); // 0x145404120
			}
		}
	}

	if (isLocalPlayerProxy)
	{
		LeftSlideBrakeSparksComponent->DestroyComponent(false);
		RightSlideBrakeSparksComponent->DestroyComponent(false);
	}
}

// vtable slot 115, 0x145421cb0
void APlayerRenderer::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (!isLocalPlayer)
	{
		if (UWorld* World = GetWorld())
		{
			if (UNameTagSubsystem* NameTags = World->GetSubsystem<UNameTagSubsystem>()) // 0x1454081f0
			{
				NameTags->UnregisterNameTag(NameTagText); // 0x145404a80
			}
		}
	}
	// 0x145421cf6: AnimationInstanceId is NOT reset to -1 here (unlike the chassis path 0x1454142b0).
	if (AnimationInstanceId != -1 && AnimationSubsystem != nullptr)
	{
		AnimationSubsystem->UnregisterInstance(AnimationInstanceId, this); // 0x14537c9d0
		bNonReflected_941 = false;                                         // +0x941
	}
	UA2CharacterSceneManagerComponent::UnregisterCharacterNoManager(this); // 0x145404200
	for (int32 i = 0; i < WearableComponentsPerSlot.Num(); ++i)
	{
		// Shipping checks WearableComponentsPerSlot[i] and the matching entry of the array at +0x998 (ItemIdsPerSlot).
		if (WearableComponentsPerSlot[i] != nullptr && !ItemIdsPerSlot[i].IsNone())
		{
			WearableComponentsPerSlot[i]->ClearAnimationAttachment(); // 0x1453e7ac0 (bin1 #13)
			UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(WearableComponentsPerSlot[i]);
			ItemIdsPerSlot[i] = NAME_None;
		}
	}
	UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(HeartBallProxy);
	UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(RightRoller);
	UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(LeftRoller);
	// 0x1454488c0: every NetVars subscription of this is dropped (GetWorld twice; manager override or game-instance subsystem; +0x58 -> +0x80)
	if (GetWorld() != nullptr)
	{
		if (UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem)
		{
			NetVarSystem->SubscriptionRegistry->UnregisterAll(this); // 0x14467be90
		}
	}
	if (!isLocalPlayer || isLocalPlayerProxy)
	{
		LODComponent->UnregisterChild(this); // 0x1454d1c80 (tail jump 0x145421dfe; mc helper #23)
	}
}

// IA2LODChild slot 2, 0x145434d70 (this = IA2LODChild subobject +0x2A0). Called by UA2LODComponent (RegisterChild / UpdateLOD).
void APlayerRenderer::OnLODUpdated(float Distance, bool bInView)
{
	const bool bInRange = Distance < NonReflected_5D8; // comiss against +0x5D8 before the two stores
	bLODInView = bInView;   // +0x2AC
	LODDistance = Distance; // +0x2A8
	// bHeartBallVisible (+0x5DC) is really "hidden by LOD". The four components are head/lHand/rHand/lowerBody (+0x388..+0x3A0).
	if (bInRange && bInView)
	{
		if (bHeartBallVisible)
		{
			LODComponent->ReattachLODChild(head);      // 0x1454bd7a0, LODComponent +0x480 unchecked
			LODComponent->ReattachLODChild(lHand);
			LODComponent->ReattachLODChild(rHand);
			LODComponent->ReattachLODChild(lowerBody);
			if (bHandSlidingVFX) // +0xD4E -> LeftRoller (+0x2D0)
			{
				if (UA2VisualEffectsSubsystem* VFX = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
				{
					VFX->AddTrailingComponent(LeftRoller, SlidingTrailProperties); // +0xBA0
				}
			}
			if (bNonReflected_D4F) // +0xD4F -> RightRoller (+0x2C8)
			{
				if (UA2VisualEffectsSubsystem* VFX = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
				{
					VFX->AddTrailingComponent(RightRoller, SlidingTrailProperties);
				}
			}
			AttachBallSockets(); // 0x145416360
			SnapRollersToSockets(); // 0x14543b920
			UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(HeartBallProxy, true); // 0x1453f3780
			UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(RightRoller, true);
			UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(LeftRoller, true);
			bHeartBallVisible = false;
		}
	}
	else if (!bHeartBallVisible)
	{
		LODComponent->DetachLODChild(head, false); // 0x1454a7840
		LODComponent->DetachLODChild(lHand, true);
		LODComponent->DetachLODChild(rHand, true);
		LODComponent->DetachLODChild(lowerBody, true);
		if (bHandSlidingVFX)
		{
			if (UA2VisualEffectsSubsystem* VFX = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
			{
				VFX->RemoveTrailingComponent(LeftRoller);
			}
		}
		if (bNonReflected_D4F)
		{
			if (UA2VisualEffectsSubsystem* VFX = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
			{
				VFX->RemoveTrailingComponent(RightRoller);
			}
		}
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(HeartBallProxy); // 0x145404900
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(RightRoller);
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(LeftRoller);
		if (bNonReflected_941 && AnimationSubsystem != nullptr && AnimationInstanceId != -1) // +0x941, +0x970, +0x944
		{
			AnimationSubsystem->DetachFromSocket(AnimationInstanceId, FName("HeartBallSocket"), HeartBallProxy); // 0x14536afa0, FName_Ansi
			AnimationSubsystem->DetachFromSocket(AnimationInstanceId, FName("HandRBallSocket"), RightRoller);
			AnimationSubsystem->DetachFromSocket(AnimationInstanceId, FName("HandLBallSocket"), LeftRoller);
			bNonReflected_941 = false;
		}
		bHeartBallVisible = true;
	}
}

// 0x145416360 (mc helper #46). AnimationSubsystem (+0x970) is used unchecked; FMatrix::Identity = 0x1494bc450.
void APlayerRenderer::AttachBallSockets()
{
	if (!bNonReflected_941)
	{
		AnimationSubsystem->AttachToSocket(AnimationInstanceId, FName("HeartBallSocket"), FMatrix::Identity, HeartBallProxy); // 0x1453623c0
		AnimationSubsystem->AttachToSocket(AnimationInstanceId, FName("HandRBallSocket"), FMatrix::Identity, RightRoller);
		AnimationSubsystem->AttachToSocket(AnimationInstanceId, FName("HandLBallSocket"), FMatrix::Identity, LeftRoller);
		bNonReflected_941 = true;
	}
}

// native thunk 0x145334860, impl 0x145414610
void APlayerRenderer::ApplyCosmeticMeshMetadata(FName NewCosmeticMeshMetadataName, bool ForceDirty, bool ForceFirstPerson)
{
	// GetWorld() (vtable +0x188) -> 0x1453ea8e0 -> UDataTable::FindRow 0x145406940 ("", false) -> GetRow 0x145407e50 ("").
	const FA2ItemMetadataBase* Item = FindItemMetadata(GetWorld(), NewCosmeticMeshMetadataName);
	if (Item != nullptr && Item->ItemType == EA2ItemType::ChassisType) // byte +0x20 == 4
	{
		ApplyChassisMetadata(static_cast<const FA2ItemChassisMetadata*>(Item), ForceDirty, ForceFirstPerson); // 0x1454142b0
	}
}

// 0x1454142b0 (mc helper #46)
void APlayerRenderer::ApplyChassisMetadata(const FA2ItemChassisMetadata* Chassis, bool ForceDirty, bool ForceFirstPerson)
{
	if (Chassis == nullptr)
	{
		return;
	}
	bNonReflected_9C8 |= ForceDirty; // +0x9C8
	const bool bFirstPerson = (isLocalPlayer && !isLocalPlayerProxy) || ForceFirstPerson;
	if (!bNonReflected_9C8)
	{
		return;
	}
	// 0x145431f10 on +0x48 (first person) or +0x70 (third person) = TSoftObjectPtr<USkinnedAsset>::LoadSynchronous: its inner 0x141338ec0
	// resolves, then TryLoad (IDA mislabels the folded body as ATemplateSequenceActor::LoadSequence) and resolves again; then Cast.
	// A plain Get() only finds an already-loaded mesh, which returned null here and skipped the whole chassis setup.
	const TSoftObjectPtr<USkinnedAsset>& MeshPtr = bFirstPerson ? Chassis->FirstPersonMesh : Chassis->ThirdPersonMesh;
	CurrentSkinnedMesh = MeshPtr.LoadSynchronous(); // +0x968
	if (CurrentSkinnedMesh == nullptr)
	{
		return;
	}
	UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(HeartBallProxy); // 0x145404900
	UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(RightRoller);
	UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(LeftRoller);
	UA2CharacterSceneManagerComponent::UnregisterCharacterNoManager(this); // 0x145404200
	if (AnimationInstanceId != -1 && AnimationSubsystem != nullptr)
	{
		AnimationSubsystem->UnregisterInstance(AnimationInstanceId, this); // 0x14537c9d0
		bNonReflected_941 = false;
		AnimationInstanceId = -1;
	}
	UA2CharacterSceneManagerComponent::RegisterCharacterNoManager(this, Chassis->LODDistances); // 0x1453f3260, +0xA0
	UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(HeartBallProxy, true); // 0x1453f3780
	UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(RightRoller, true);
	UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(LeftRoller, true);
	if (AnimationSubsystem != nullptr)
	{
		AnimationInstanceId = AnimationSubsystem->RegisterInstance(this, Chassis->AnimAssetName, bFirstPerson); // 0x145376800, +0x98
		// qword_1494BC250 = FVector3f::UpVector (0,0,1), qword_1494BC290 = FVector3f::RightVector (0,1,0).
		AnimationSubsystem->SetInstanceVectors(AnimationInstanceId, this, FVector3f::UpVector, FVector3f::RightVector, true); // 0x145378d80
		// Default inputs built on the stack (0x14541444b..): Head = FMatrix44f::Identity (zmmword_1494BC410); hands = identity rotation
		// rows (.rdata literals 0x1473671A0/B0/E0) with origin rows (30,-30,-30,1) 0x148568F60 / (-30,-30,-30,1) 0x148568F70; FloorPlane =
		// (0, 0, -FLT_MAX, UpVector.Z * -FLT_MAX) (same form as UpdateFloorPlane's default); LocalVelocity = xmmword_1494BC200 (zero);
		// word +0xE0 = 0 (both hand poses).
		FA2AnimationInputs Inputs;
		Inputs.Head = FMatrix44f::Identity;
		Inputs.LeftHand = FMatrix44f(FPlane4f(1.0f, 0.0f, 0.0f, 0.0f), FPlane4f(0.0f, 1.0f, 0.0f, 0.0f), FPlane4f(0.0f, 0.0f, 1.0f, 0.0f),
			FPlane4f(30.0f, -30.0f, -30.0f, 1.0f));
		Inputs.RightHand = FMatrix44f(FPlane4f(1.0f, 0.0f, 0.0f, 0.0f), FPlane4f(0.0f, 1.0f, 0.0f, 0.0f), FPlane4f(0.0f, 0.0f, 1.0f, 0.0f),
			FPlane4f(-30.0f, -30.0f, -30.0f, 1.0f));
		Inputs.FloorPlane = FPlane4f(FVector3f::UpVector, FVector3f(0.f, 0.f, -UE_MAX_FLT));
		Inputs.LocalVelocity = FVector2D::ZeroVector;
		Inputs.LeftHandPose = 0;
		Inputs.RightHandPose = 0;
		AnimationSubsystem->SetAnimationInputs(AnimationInstanceId, this, Inputs); // 0x14537d3c0
	}
	// Wearables (+0x9A8 components, +0x998 item ids, +0x9B8 sockets): re-attach to the new animation instance.
	for (int32 i = 0; i < WearableComponentsPerSlot.Num(); ++i)
	{
		if (WearableComponentsPerSlot[i] != nullptr && !ItemIdsPerSlot[i].IsNone())
		{
			WearableComponentsPerSlot[i]->SetAnimationAttachment(AnimationInstanceId, SocketsPerSlot[i]);
		}
	}
	if (!isLocalPlayerProxy)
	{
		AttachBallSockets(); // 0x145416360
	}
	OnPoseableMeshSkinnedAssetUpdated.Broadcast(!isLocalPlayerProxy); // 0x1448224b0 (+0x5C8)
	bNonReflected_9C8 = false;
}

// native thunk 0x145334a00, impl 0x145419310
void APlayerRenderer::BindLuauClasses(ULuauVM* luauVM, UWorld* world)
{
	// 0x145419310: getGlobal "_G" on luauVM +0x458, LuaBridge beginClass "APlayerRenderer" (0x14540a820), then two static functions on
	// the class table, "GetHeadColor" and "GetHandColor". Both are the same function 0x145405b50 (returns FLinearColor::White, xmmword
	// 0x14735cb50) wrapped by the LuaBridge thunk 0x14540a7f0 (function pointer as upvalue 1, result pushed by 0x14540a5e0). world unused.
	lua_State* L = A2LuauClasses::StateOf(luauVM);
	if (L == nullptr)
	{
		return;
	}
	LuauBinding::EnsureGlobalClassTable(L, "APlayerRenderer");
	lua_getglobal(L, "APlayerRenderer");
	struct FStatic
	{
		static int White(lua_State* S) { LuauBinding::PushLinearColor(S, FLinearColor::White); return 1; } // 0x145405b50 via 0x14540a7f0
	};
	lua_pushcclosure(L, &FStatic::White, "GetHeadColor", 0);
	lua_setfield(L, -2, "GetHeadColor");
	lua_pushcclosure(L, &FStatic::White, "GetHandColor", 0);
	lua_setfield(L, -2, "GetHandColor");
	lua_pop(L, 1);
}

// native thunk 0x145334b50, impl 0x1454216d0
void APlayerRenderer::DisableAllSoundComponents()
{
	if (!bSoundComponentsDisabled)
	{
		// 0x1451f7410, vtable +0x220: unregister head, right hand, left hand and lower body (in that order).
		UA2SoundComponent::UnregisterWwiseGameObject(headSoundComponent);
		UA2SoundComponent::UnregisterWwiseGameObject(rightHandSoundComponent);
		UA2SoundComponent::UnregisterWwiseGameObject(leftHandSoundComponent);
		UA2SoundComponent::UnregisterWwiseGameObject(lowerBodySoundComponent);
		headSoundComponent->DestroyComponent(false);
		leftHandSoundComponent->DestroyComponent(false);
		rightHandSoundComponent->DestroyComponent(false);
		lowerBodySoundComponent->DestroyComponent(false);
		bSoundComponentsDisabled = true;
	}
}

// slot 227, shipping 0x145432800 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::LowerBodyCollisionChanged_Implementation(const bool bIsActive, const float ImpactForce)
{
	if (!IsAliveSoundComponent(assignedBodySoundComponent))
	{
		return;
	}
	bLowerBodyColliding = bIsActive;
	if (bAudioDisabledByLOD)
	{
		return;
	}
	if (bIsActive)
	{
		assignedBodySoundComponent->SetRTPCValue(LowerBodyImpact, ImpactForce, 0, FString());
		PostEvent(assignedBodySoundComponent, PlayerBodyCollideAudioEvent);
		if (!bBodySlideAudioActive)
		{
			bBodySlideAudioActive = true;
			PostEvent(assignedBodySoundComponent, StartPlayerBodySlideAudioEvent);
		}
	}
	else if (bBodySlideAudioActive)
	{
		bBodySlideAudioActive = false;
		PostEvent(assignedBodySoundComponent, StopPlayerBodySlideAudioEvent);
	}
}

// slot 228, shipping 0x14543c9c0 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::RightGrabConveyorChanged_Implementation(const bool bIsOnConveyor, const bool bIsGrindRail)
{
	if (!IsAliveSoundComponent(rightHandSoundComponent))
	{
		return;
	}
	bRightOnConveyor = bIsOnConveyor;
	bRightOnGrindRail = bIsGrindRail;
	if (!bAudioDisabledByLOD)
	{
		if (bIsGrindRail)
		{
			PostEvent(rightHandSoundComponent, bIsOnConveyor ? StartPlayerHandSlideRailAudioEvent : StopPlayerHandSlideRailAudioEvent);
		}
		else
		{
			PostEvent(rightHandSoundComponent, bIsOnConveyor ? StartPlayerConveyorAudioEvent : StopPlayerConveyorAudioEvent);
		}
	}
}

// slot 229, shipping 0x145430d00 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::LeftGrabConveyorChanged_Implementation(const bool bIsOnConveyor, const bool bIsGrindRail)
{
	if (!IsAliveSoundComponent(leftHandSoundComponent))
	{
		return;
	}
	bLeftOnConveyor = bIsOnConveyor;
	bLeftOnGrindRail = bIsGrindRail;
	if (!bAudioDisabledByLOD)
	{
		if (bIsGrindRail)
		{
			PostEvent(leftHandSoundComponent, bIsOnConveyor ? StartPlayerHandSlideRailAudioEvent : StopPlayerHandSlideRailAudioEvent);
		}
		else
		{
			PostEvent(leftHandSoundComponent, bIsOnConveyor ? StartPlayerConveyorAudioEvent : StopPlayerConveyorAudioEvent);
		}
	}
}

// slot 230, shipping 0x145434cb0 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::OnHeadImpact_Implementation(const FVector& ImpactVelocity)
{
	if (!bAudioDisabledByLOD && IsAliveSoundComponent(headSoundComponent))
	{
		headSoundComponent->SetRTPCValue(PlayerHeadImpactSpeed, ImpactVelocity.Size(), 0, FString());
		PostEvent(headSoundComponent, PlayerHeadImpactAudioEvent);
	}
}

// slot 231, shipping 0x14543ce50 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::RightSlidingChangedVFX_Implementation(const bool bIsActive)
{
	if (GetWorld() == nullptr)
	{
		return;
	}
	bHandSlidingVFX = bIsActive;
	if (bIsActive)
	{
		if (!bHeartBallVisible)
		{
			if (UA2VisualEffectsSubsystem* VFX = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
			{
				VFX->AddTrailingComponent(RightRoller, SlidingTrailProperties);
			}
		}
	}
	else
	{
		USceneComponent* Roller = RightRoller;
		if (UA2VisualEffectsSubsystem* VFX = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
		{
			VFX->RemoveTrailingComponent(Roller);
		}
	}
}

// slot 232, shipping 0x145431190 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::LeftSlidingChangedVFX_Implementation(const bool bIsActive)
{
	if (GetWorld() == nullptr)
	{
		return;
	}
	bHandSlidingVFX = bIsActive;
	if (bIsActive)
	{
		if (!bHeartBallVisible)
		{
			if (UA2VisualEffectsSubsystem* VFX = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
			{
				VFX->AddTrailingComponent(LeftRoller, SlidingTrailProperties);
			}
		}
	}
	else
	{
		USceneComponent* Roller = LeftRoller;
		if (UA2VisualEffectsSubsystem* VFX = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
		{
			VFX->RemoveTrailingComponent(Roller);
		}
	}
}

// slot 233, shipping 0x14543cdb0 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::RightSlidingChangedSFX_Implementation(const bool bIsActive)
{
	if (GetWorld() == nullptr)
	{
		return;
	}
	bRightHandSlidingSFX = bIsActive;
	RightHandSlideStartTime = GetWorld()->GetTimeSeconds();
	if (!bAudioDisabledByLOD && IsAliveSoundComponent(rightHandSoundComponent))
	{
		PostEvent(rightHandSoundComponent, bIsActive ? StartHandSlideAudioEvent : StopHandSlideAudioEvent);
	}
}

// slot 234, shipping 0x1454310f0 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::LeftSlidingChangedSFX_Implementation(const bool bIsActive)
{
	if (GetWorld() == nullptr)
	{
		return;
	}
	bLeftHandSlidingSFX = bIsActive;
	LeftHandSlideStartTime = GetWorld()->GetTimeSeconds();
	if (!bAudioDisabledByLOD && IsAliveSoundComponent(leftHandSoundComponent))
	{
		PostEvent(leftHandSoundComponent, bIsActive ? StartHandSlideAudioEvent : StopHandSlideAudioEvent);
	}
}

// slot 235, shipping 0x14543c940 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::RightClimbingChanged_Implementation(const bool bIsActive, const bool bGrabbingPlayer, const bool bTeammate)
{
	if (bIsActive && IsAliveSoundComponent(rightHandSoundComponent) && !bAudioDisabledByLOD)
	{
		if (bGrabbingPlayer)
		{
			PostEvent(rightHandSoundComponent, bTeammate ? PlayerGrabTeammateAudioEvent : PlayerGrabEnemyAudioEvent);
		}
		else
		{
			PostEvent(rightHandSoundComponent, PlayerGrabGeoAudioEvent);
		}
	}
}

// slot 236, shipping 0x145430c80 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::LeftClimbingChanged_Implementation(const bool bIsActive, const bool bGrabbingPlayer, const bool bTeammate)
{
	if (bIsActive && IsAliveSoundComponent(leftHandSoundComponent) && !bAudioDisabledByLOD)
	{
		if (bGrabbingPlayer)
		{
			PostEvent(leftHandSoundComponent, bTeammate ? PlayerGrabTeammateAudioEvent : PlayerGrabEnemyAudioEvent);
		}
		else
		{
			PostEvent(leftHandSoundComponent, PlayerGrabGeoAudioEvent);
		}
	}
}

// slot 237, shipping 0x145419500 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::BrakingChanged_Implementation(const bool bIsActive)
{
	if (bIsActive && !bAudioDisabledByLOD)
	{
		if (IsAliveSoundComponent(leftHandSoundComponent))
		{
			PostEvent(leftHandSoundComponent, PlayerBrakingAudioEvent);
		}
		if (IsAliveSoundComponent(rightHandSoundComponent))
		{
			PostEvent(rightHandSoundComponent, PlayerBrakingAudioEvent);
		}
	}
}

// slot 238, shipping 0x1454192a0 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::BigBoostChanged_Implementation(const bool bIsActive)
{
	if (!IsAliveSoundComponent(headSoundComponent))
	{
		return;
	}
	bBigBoostActive = bIsActive;
	if (!bAudioDisabledByLOD)
	{
		PostEvent(headSoundComponent, bIsActive ? StartPlayerBigBoostAudioEvent : StopPlayerBigBoostAudioEvent);
	}
}

// slot 239, shipping 0x14543cbd0 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::RightSlidePaddlingChanged_Implementation(const bool bIsActive, const FVector& RightHandSpeed, const FVector& RightHandImpulse, const FVector& RightHandOnlySpeed)
{
	if (GetWorld() != nullptr && !bAudioDisabledByLOD && bIsActive && IsAliveSoundComponent(rightHandSoundComponent))
	{
		if (GetWorld()->GetTimeSeconds() - RightHandSlideStartTime >= 0.5)
		{
			rightHandSoundComponent->SetRTPCValue(HandSpeedRelativeToWorld, RightHandSpeed.Size(), 0, FString());
			rightHandSoundComponent->SetRTPCValue(HandImpactImpulse, RightHandImpulse.Size(), 0, FString());
			rightHandSoundComponent->SetRTPCValue(HandSpeedRelativeToPlayer, RightHandOnlySpeed.Size(), 0, FString());
			PostEvent(rightHandSoundComponent, StartPlayerSlidePaddleAudioEvent);
		}
	}
}

// slot 240, shipping 0x145430f10 (BlueprintNativeEvent _Implementation)
void APlayerRenderer::LeftSlidePaddlingChanged_Implementation(const bool bIsActive, const FVector& LeftHandSpeed, const FVector& LeftHandImpulse, const FVector& LeftHandOnlySpeed)
{
	if (GetWorld() != nullptr && !bAudioDisabledByLOD && bIsActive && IsAliveSoundComponent(leftHandSoundComponent))
	{
		if (GetWorld()->GetTimeSeconds() - LeftHandSlideStartTime >= 0.5)
		{
			leftHandSoundComponent->SetRTPCValue(HandSpeedRelativeToWorld, LeftHandSpeed.Size(), 0, FString());
			leftHandSoundComponent->SetRTPCValue(HandImpactImpulse, LeftHandImpulse.Size(), 0, FString());
			leftHandSoundComponent->SetRTPCValue(HandSpeedRelativeToPlayer, LeftHandOnlySpeed.Size(), 0, FString());
			PostEvent(leftHandSoundComponent, StartPlayerSlidePaddleAudioEvent);
		}
	}
}

// native thunk 0x145335ca0, impl 0x145440480
void APlayerRenderer::SetHeartBallProxyVisibility(const bool bNewVisibility) const
{
	if (bNewVisibility)
	{
		UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(HeartBallProxy, true);
	}
	else
	{
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(HeartBallProxy);
	}
}

// native thunk 0x145335dc0, impl 0x1454410a0
void APlayerRenderer::SetPlayerMaterial(const FColor& RoleColor, const FTeamColor& CurrentTeamColor, const int8 TeamIndex, const bool bIsInMyParty)
{
	if (NameTagText != nullptr && !isLocalPlayer && !isLocalPlayerProxy)
	{
		// 0x14383aab0 = UTextRenderComponent::SetTextRenderColor (same identification in AWhitelistDisplay / AKeypadButton).
		if (TeamIndex <= -1)
		{
			NameTagText->SetTextRenderColor(bIsInMyParty ? PartyColor : RoleColor);
		}
		else
		{
			NameTagText->SetTextRenderColor(CurrentTeamColor.Primary);
		}
	}
}

// native thunk 0x1453361d0, impl 0x145441c90
void APlayerRenderer::ShowHandRollers(const bool& bUseComplexMesh)
{
	if (bUseComplexMesh)
	{
		UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(RightRoller, true);
		UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(LeftRoller, true);
	}
	else
	{
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(RightRoller);
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(LeftRoller);
	}
}

// native thunk 0x145336020, impl 0x145441aa0
void APlayerRenderer::ShowHUD(bool bShow)
{
	ShowHUDWidget(bShow);
	ShowHUDMesh(bShow);
}

namespace
{
	// impl shape shared by ShowHUDMesh (0x145441ad0) and ShowHUDWidget (0x145441bb0)
	void ShowHeadAttachedComponent(USceneComponent* Comp, USceneComponent* Head, bool bShow)
	{
		if (Comp != nullptr && Comp->IsValidLowLevel())
		{
			Comp->SetHiddenInGame(!bShow, true);
			Comp->SetVisibility(bShow, true);
			if (bShow)
			{
				Comp->Activate(false);
				// dword_149A072B4 (lea r8 at 0x145441b43) = FAttachmentTransformRules::KeepRelativeTransform: the only all-zero rule, so it
				// sits in .bss while KeepWorld / SnapToTargetNotIncludingScale / SnapToTargetIncludingScale are .data 0x149543BB0/B4/B8.
				Comp->AttachToComponent(Head, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);
				return;
			}
			Comp->Deactivate();
		}
		else if (bShow)
		{
			Comp->AttachToComponent(Head, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);
			return;
		}
		Comp->DetachFromComponent(FDetachmentTransformRules::KeepRelativeTransform);
	}
}

namespace
{
	// 0x145440de0 (file-static in shipping, 2 callers in UpdateLocalHUD; name inferred). Text by value (callee-destroyed copy).
	// NetDebugText = UHUDCanvas +0x328. Visibility byte = (bShow + 1) * 2: SelfHitTestInvisible (4) or Hidden (2), via UWidget vtable +0x2C8;
	// then UTextBlock::SetText (vtable +0x360) with a copy of Text.
	void SetHUDNetDebugText(UHUDCanvas* Canvas, FText Text, bool bShow)
	{
		Canvas->NetDebugText->SetVisibility(bShow ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Hidden);
		Canvas->NetDebugText->SetText(Text);
	}
}

// native thunk 0x1453360b0, impl 0x145441ad0
void APlayerRenderer::ShowHUDMesh(bool bShow)
{
	ShowHeadAttachedComponent(hudMeshParent, head, bShow);
}

// native thunk 0x145336140, impl 0x145441bb0
void APlayerRenderer::ShowHUDWidget(bool bShow)
{
	ShowHeadAttachedComponent(HUDWidget, head, bShow);
}

// native thunk 0x145336270, impl 0x145449740
void APlayerRenderer::UpdateLocalHUD()
{
	if (HUDWidget == nullptr || hudCanvas == nullptr)
	{
		return;
	}

	if (HUDSpeedUpdateTimer >= 0.15000001f)
	{
		HUDSpeedUpdateTimer = 0.f;
		FNumberFormattingOptions SpeedFormat;
		SpeedFormat.MinimumFractionalDigits = 2;
		SpeedFormat.MaximumFractionalDigits = 2;
		const FString SpeedString = FText::AsNumber(LatestFreqData.baseVelocity.Z, &SpeedFormat).ToString();
		const FString PingString = FText::AsNumber(FMath::RoundToInt(LatestFreqData.ping * 1000.f)).ToString();
		const FString HUDString = FString(TEXT("RTT: ")) + PingString + TEXT("ms ") + SpeedString + TEXT(" m/s");
		hudCanvas->speedTextBlock->SetText(FText::FromString(HUDString));
	}
	else
	{
		HUDSpeedUpdateTimer += GetWorld()->DeltaTimeSeconds;
	}

	if (HUDPacketLossUpdateTimer >= 3.0f || MissedInputCount >= 4)
	{
		HUDPacketLossUpdateTimer = 0.f;
		const FText MissedText = FText::Format(
			NSLOCTEXT("MIText", "MIText", "MI: {0} MIB: {1}"),
			FText::AsNumber(MissedInputCount),
			FText::AsNumber(MissedInputBufferCount));

		const int32 Missed = MissedInputCount;
		UHUDCanvas* Canvas = hudCanvas;
		const ESlateVisibility Vis = (Missed >= 0 || MissedInputBufferCount >= 0) ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Hidden;
		Canvas->PacketLossText->SetVisibility(Vis);
		// FSlateColor(FLinearColor) from .rdata literals (not the FLinearColor statics): xmmword_14735CB90 = (1, 0, 0, 1) when Missed >= 4,
		// else xmmword_14735CB50 = (1, 1, 1, 1); UTextBlock::SetColorAndOpacity 0x1432c0f90.
		Canvas->PacketLossText->SetColorAndOpacity(Missed < 4 ? FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f)) : FSlateColor(FLinearColor(1.0f, 0.0f, 0.0f, 1.0f)));
		Canvas->PacketLossText->SetText(MissedText);

		bShowNetDebugText = MissedInputCount >= 4;
		MissedInputCount = -1;
		MissedInputBufferCount = -1;
	}
	else
	{
		HUDPacketLossUpdateTimer += GetWorld()->DeltaTimeSeconds;
	}

	// 0x145449e86..0x14544a446: bShowNetDebugText (+0x8F8) && World->GetFirstPlayerController() (0x14403b600) && World->NetDriver (+0x38)
	if (bShowNetDebugText && GetWorld()->GetFirstPlayerController() != nullptr && GetWorld()->GetNetDriver() != nullptr)
	{
		// PC vtable +0x540 = GetNetConnection. UNetConnection fields: +0x4B4 InBytesPerSecond, +0x4B8 OutBytesPerSecond, +0x4F4 / +0x50C
		// In/OutPacketsLossPercentage.LossPercentage, +0x518 AverageJitterInMS. Rounding as shipping: RoundToInt(bytes * 0.001),
		// RoundToInt(jitter), RoundToInt(loss * 10) * 0.1f. Deviation: shipping does not null-check the connection (a listen server's
		// local controller has none); the text is skipped then.
		if (const UNetConnection* Connection = GetWorld()->GetFirstPlayerController()->GetNetConnection())
		{
			const FText OutBytes = FText::AsNumber(FMath::RoundToInt((float)Connection->OutBytesPerSecond * 0.001f)); // 0x1410a5810
			const FText InBytes = FText::AsNumber(FMath::RoundToInt((float)Connection->InBytesPerSecond * 0.001f));
			const FText Jitter = FText::AsNumber(FMath::RoundToInt(Connection->GetAverageJitterInMS()));
			const FText OutLoss = FText::AsNumber((float)FMath::RoundToInt(Connection->GetOutLossPercentage().GetLossPercentage() * 10.0f) * 0.1f); // 0x1410a5850
			const FText InLoss = FText::AsNumber((float)FMath::RoundToInt(Connection->GetInLossPercentage().GetLossPercentage() * 10.0f) * 0.1f);
			const FText Text = FText::Format(NSLOCTEXT("NetDebugText", "NetDebugText", "InPL: {0}%, OutPL: {1}%, Jitter: {2}ms\nInB/s {3}k, OutB/s {4}k"),
				InLoss, OutLoss, Jitter, InBytes, OutBytes); // 0x14104f020 (ordered arguments)
			SetHUDNetDebugText(hudCanvas, Text, true); // 0x145440de0
		}
	}
	else
	{
		SetHUDNetDebugText(hudCanvas, FText(), false); // 0x14544a468: FText() 0x141039300, then 0x145440de0(hudCanvas, Text, false)
	}

	UHUDCanvas* Canvas = hudCanvas;
	const float BoostPercentage = LatestFreqData.boostPercentage; // movss xmm7, [this +0x7F8] (0x14544a482)
	Canvas->boostMeterBar->SetPercent(BoostPercentage);           // UProgressBar::SetPercent 0x1432c39e0, xmm1 = xmm7
	if (Canvas->boostMeterBar->GetPercent() > 0.33000001f && BoostPercentage < 0.33000001f)
	{
		Canvas->boostMeterBar->SetFillColorAndOpacity(Canvas->RedBoostColor);
	}
	else if (Canvas->boostMeterBar->GetPercent() < 0.33000001f && BoostPercentage > 0.33000001f)
	{
		Canvas->boostMeterBar->SetFillColorAndOpacity(Canvas->BlueBoostColor);
	}
}

// IA2CosmeticInterface slot 2 (0x145424ae0)
UA2CosmeticLoadout* APlayerRenderer::GetCosmeticLoadout()
{
	// 0x145424ae0 (this = IA2CosmeticInterface subobject +0x2B0): `return *(this + 0x6E0)` = CosmeticLoadout (+0x990), no other code.
	return CosmeticLoadout;
}

// 0x145441230 (bin1 #6; only caller UA2CharacterSceneManagerComponent::TickComponent)
void APlayerRenderer::SetCharacterSceneLODs(int32 InNumLODs, int32 InDesiredLOD, int32 InVisibleLOD)
{
	CharacterSceneNumLODs = InNumLODs;
	CharacterSceneDesiredLOD = InDesiredLOD;
	CharacterSceneVisibleLOD = InVisibleLOD;
	if (AnimationInstanceId != -1 && AnimationSubsystem != nullptr)
	{
		// 0x145441260..0x145441296: tail jump to UA2AnimationSubsystem::SetInstanceFlags 0x145379110. Bit 2 is `cmp r9d, 1; cmova`
		// (unsigned: InVisibleLOD is 0 or 1).
		const bool bBelowLastLOD = InDesiredLOD < InNumLODs - 1;
		AnimationSubsystem->SetInstanceFlags(AnimationInstanceId,
			(bBelowLastLOD ? 1 : 0) | (bBelowLastLOD && InVisibleLOD >= 0 ? 2 : 0) | ((uint32)InVisibleLOD > 1u ? 0 : 4));
	}
}

// ---- A2Types.h fragment default ctors (bin1 #11, Theo-approved user-declared form). Defined here because the push path builds them.

// 0x1452ecbb0. Stores (verified in the disassembly): timestamp 0, ping 0; root/leftHand/rightHand: zero-filled then position =
// FVector::ZeroVector (0x1494bc2e0), rotation = FRotator::ZeroRotator (0x1494bc3f8) (FReplicatedTransformData has no out-of-line ctor:
// this is its value-initialisation inlined here); hmdRotation = ZeroRotator; baseVelocity / localClimbOffset = ZeroVector; bytes +0xD0..+0xDF
// and climbingActor 0; dword +0xE0 = 0x00010000 (bCanHoldBall = 1), dword +0xE4 = 0x32FF0000 (headToFloorDistance 0xFF,
// CurrentBigChinDistance 50); boostPercentage 1.0f. All other members keep their header zero initialisers (same values).
FReplicatedFrequentData::FReplicatedFrequentData()
	: bCanHoldBall(true)
	, headToFloorDistance(0xFF)
	, CurrentBigChinDistance(50)
	, boostPercentage(1.0f)
{
	root.position = FVector::ZeroVector;
	root.rotation = FRotator::ZeroRotator;
	hmdRotation = FRotator::ZeroRotator;
	leftHand.position = FVector::ZeroVector;
	leftHand.rotation = FRotator::ZeroRotator;
	rightHand.position = FVector::ZeroVector;
	rightHand.rotation = FRotator::ZeroRotator;
	baseVelocity = FVector::ZeroVector;
	localClimbOffset = FVector::ZeroVector;
}

// 0x1452ec720. Stores: timestamp 0, TeamIndex -1 (byte), PartyId -1, CosmeticMeshMetadataName NAME_None, CosmeticMaterialMetadata via its own
// ctor 0x14535e9b0 (implicit here), EquippedItems empty, RoleColor 0xFFFFFFFF. The three team colours are built by the out-of-line FTeamColor
// ctor 0x14469a890(Primary, Secondary, TeamLogoIndex, TeamName, TeamRowId), with ANSI FName literals (FName::FName_Ansi, FNAME_Add):
//   PreferredTeam / CustomTeam = (FColor 0xFF61697F, FColor 0xFF050506, 0, FName("NoPreference"), NAME_None)
//   CurrentTeamColor           = (FColor 0xFFFFFFFF, FColor 0xFFFFFFFF, 0, FName("Null"), NAME_None)
// (bin1 #13: FTeamColor's 5-arg ctor is now declared in SandboxEngineTypes.h, so the three calls are real.)
FA2PlayerCosmeticsFragment::FA2PlayerCosmeticsFragment()
	: TeamIndex(-1)
	, PartyId(-1)
	, PreferredTeam(FColor(0xFF61697F), FColor(0xFF050506), 0, FName("NoPreference"), NAME_None)
	, CustomTeam(FColor(0xFF61697F), FColor(0xFF050506), 0, FName("NoPreference"), NAME_None)
	, CurrentTeamColor(FColor(0xFFFFFFFF), FColor(0xFFFFFFFF), 0, FName("Null"), NAME_None)
	, RoleColor(255, 255, 255, 255) // dword store 0xFFFFFFFF
{
}

// 0x1452ec840. Stores: 8 FTransforms = identity (FTransform default ctor), CurrentHMDRotation = FRotator::ZeroRotator, word +0x2C0 = 0
// (both bools), localVelocityClampAmount -1.0f (0xBF800000), clearVelocityOverrideOnGeneration 0, lastGrabNewPlayerTimer 0,
// playersGrabbingPlayer empty, UpdateRemotePawnTransformsLastFrame 0, then +0x340.. = 20, 33, 5, 0.5, 4, 0.05, 100, 500 and bool +0x360 = 1
// (verified as immediates 0x41a00000 0x42040000 0x40a00000 0x3f000000 0x40800000 0x3d4ccccd 0x42c80000 0x43fa0000; bin1 #10's "45" and "600"
// were wrong). NOT written by shipping: localVelocityClampStartTime/Duration, localVelocityOverrideImpulse, repPositionCorrectionNeeded,
// lastGrabbedPlayer; they keep the header's zero/default initialisers.
FA2PlayerTransformsFragment::FA2PlayerTransformsFragment()
	: localVelocityClampAmount(-1.0f)
	, playerinterpSpeed(20.0f)
	, bodyPartInterpSpeed(33.0f)
	, repPositionCorrectionRate(5.0f)
	, maxExtrapolationTime(0.5f)
	, multiLerpGrabbingPlayers(4.0f)
	, Unknown354(0.05f)
	, Unknown358(100.0f)
	, Unknown35C(500.0f)
	, bUnknown360(true)
{
	CurrentHMDRotation = FRotator::ZeroRotator;
}

static_assert(STRUCT_OFFSET(FA2PlayerTransformsFragment, multiLerpGrabbingPlayers) == 0x350, "FA2PlayerTransformsFragment +0x350");
static_assert(STRUCT_OFFSET(FA2PlayerTransformsFragment, Unknown354) == 0x354, "FA2PlayerTransformsFragment +0x354");
static_assert(STRUCT_OFFSET(FA2PlayerTransformsFragment, Unknown358) == 0x358, "FA2PlayerTransformsFragment +0x358");
static_assert(STRUCT_OFFSET(FA2PlayerTransformsFragment, Unknown35C) == 0x35C, "FA2PlayerTransformsFragment +0x35C");
static_assert(STRUCT_OFFSET(FA2PlayerTransformsFragment, bUnknown360) == 0x360, "FA2PlayerTransformsFragment +0x360");

// FA2VisualEffectsMeshProperties non-reflected members (bin1 #13; reflection size 0x90 / align 16; reflected 0x00, 0x04, 0x10).
static_assert(STRUCT_OFFSET(FA2VisualEffectsMeshProperties, Unknown08) == 0x08, "FA2VisualEffectsMeshProperties +0x08");
static_assert(STRUCT_OFFSET(FA2VisualEffectsMeshProperties, StaticMeshKey) == 0x10, "FA2VisualEffectsMeshProperties +0x10");
static_assert(STRUCT_OFFSET(FA2VisualEffectsMeshProperties, Transform) == 0x30, "FA2VisualEffectsMeshProperties +0x30");
static_assert(sizeof(FA2VisualEffectsMeshProperties) == 0x90, "FA2VisualEffectsMeshProperties size 0x90");
static_assert(alignof(FA2VisualEffectsMeshProperties) == 0x10, "FA2VisualEffectsMeshProperties align 0x10");
static_assert(sizeof(FA2PlayerTransformsFragment) == 0x370, "FA2PlayerTransformsFragment size 0x370");

// 0x1454152f0 (bin1 #10). Callers: AA2PlayerProxy::Tick 0x14537a848, UA2ReplaySystem::ApplyFrame 0x14548444e, UInstantReplaySubsystem::Tick 0x1454880ef.
void APlayerRenderer::PushReplicatedState(const FReplicatedFrequentData& Data, const FA2PlayerCosmeticsFragment& Cosmetics)
{
	FA2PlayerTransformsFragment Transforms; // 0x1452ec840 (default fragment; its playersGrabbingPlayer array is freed on exit)
	Transforms.PrevPawnTrans = Transforms.CurrentPawnTrans; // copied right after the ctor, before CurrentPawnTrans is written
	Transforms.CurrentHMDRotation = Data.hmdRotation;
	// FTransform(FRotator, FVector): Quaternion() 0x141099650, translation W 0, scale literal (1,1,1) (0x147367330 / 0x1473671c0).
	Transforms.CurrentLeftHandTrans = FTransform(Data.leftHand.rotation, Data.leftHand.position);
	Transforms.CurrentRightHandTrans = FTransform(Data.rightHand.rotation, Data.rightHand.position);
	Transforms.CurrentPawnTrans = FTransform(Data.root.rotation, Data.root.position);
	UA2PlayerEntity::UpdateWorldTransforms(Transforms); // 0x145438df0 (Current{Head,LeftHand,RightHand}TransWorld; mc helper #34)
	UpdateFromFragments(Transforms, Data, Cosmetics, nullptr); // 0x1454146b0
}

// 0x145441180: file-static helper in shipping (no member, unnamed). Sets a relative transform through the _Direct setters
// (no transform update): SetRelativeLocation_Direct 0x1437f0610, SetRelativeRotation_Direct 0x1437f0b90 (Rotation.Rotator() 0x14109d8d0),
// SetRelativeScale3D_Direct 0x1437f0e40.
static void SetRelativeTransformDirect(USceneComponent* Component, const FTransform& Transform)
{
	Component->SetRelativeLocation_Direct(Transform.GetTranslation());
	Component->SetRelativeRotation_Direct(Transform.GetRotation().Rotator());
	Component->SetRelativeScale3D_Direct(Transform.GetScale3D());
}

// Global float 0x1495df4ec (.data, initial value 0x42C80000 = 100.0f), read by UpdateFromFragments as the hand speed limit (x 50.0).
// (mc helper #46) NOT a console variable: a chunked scan of all of .text finds 24 references, all plain loads (movss/mulss), no store
// and no lea (an FAutoConsoleVariableRef would take its address). It is a non-const global shared by several TUs (AVRPawn, UPropHomeComponent,
// dynamic initialisers 0x140f0b820.. multiply it into their own statics), i.e. a constant in practice. Kept file-local (only loads).
static float GA2PlayerRendererMaxHandSpeed = 100.0f;

// 0x1454146b0 (bin1 #10). Callers: PushReplicatedState 0x14541546e (ControllerState = nullptr) and 0x14541632d (0x145416000, entity path).
void APlayerRenderer::UpdateFromFragments(const FA2PlayerTransformsFragment& Transforms, const FReplicatedFrequentData& Data,
	const FA2PlayerCosmeticsFragment& Cosmetics, const FVRControllerState* ControllerState)
{
	GetWorld(); // result unused in shipping
	if (ControllerState != nullptr)
	{
		// 0x1454146fe..0x14541472e: three 16-byte moves + one dword = ControllerState +0xC0..+0xF3 -> currentControllerState +0x6A0..+0x6D3
		// (button bytes, thruster/trigger/grip values, +0xE0 flags, TurnAxis, TurnLeftHandAxis). Head/hand transforms (+0x00..+0xBF) and
		// +0xF4.. are not copied. Reached from UA2PlayerEntity::UpdatePlayerRenderer 0x145416000 (&pawn->ControllerState).
		currentControllerState.bLeftGrip = ControllerState->bLeftGrip;
		currentControllerState.bLeftTrigger = ControllerState->bLeftTrigger;
		currentControllerState.bLeftBrake = ControllerState->bLeftBrake;
		currentControllerState.bLeftThruster = ControllerState->bLeftThruster;
		currentControllerState.bLeftXTouch = ControllerState->bLeftXTouch;
		currentControllerState.bLeftYTouch = ControllerState->bLeftYTouch;
		currentControllerState.bLeftThumbsUp = ControllerState->bLeftThumbsUp;
		currentControllerState.bLeftPoint = ControllerState->bLeftPoint;
		currentControllerState.LeftThrusterValue = ControllerState->LeftThrusterValue;
		currentControllerState.LeftTriggerValue = ControllerState->LeftTriggerValue;
		currentControllerState.LeftGripValue = ControllerState->LeftGripValue;
		currentControllerState.bRightGrip = ControllerState->bRightGrip;
		currentControllerState.bRightTrigger = ControllerState->bRightTrigger;
		currentControllerState.bRightBigBooster = ControllerState->bRightBigBooster;
		currentControllerState.bRightThruster = ControllerState->bRightThruster;
		currentControllerState.bRightATouch = ControllerState->bRightATouch;
		currentControllerState.bRightBTouch = ControllerState->bRightBTouch;
		currentControllerState.bRightThumbsUp = ControllerState->bRightThumbsUp;
		currentControllerState.bRightPoint = ControllerState->bRightPoint;
		currentControllerState.RightThrusterValue = ControllerState->RightThrusterValue;
		currentControllerState.RightTriggerValue = ControllerState->RightTriggerValue;
		currentControllerState.RightGripValue = ControllerState->RightGripValue;
		currentControllerState.bBigBooster = ControllerState->bBigBooster;
		currentControllerState.bBrake = ControllerState->bBrake;
		currentControllerState.TurnAxis = ControllerState->TurnAxis;
		currentControllerState.TurnLeftHandAxis = ControllerState->TurnLeftHandAxis;
	}

	FVector GravityDir(0.0, 0.0, -1.0);
	if (LinkedPawn != nullptr) // +0x960
	{
		GravityDir = LinkedPawn->GravityComponent->GetGravityDir(); // AVRPawn +0x930, impl 0x145370480 (no null check)
	}

	if (!bHeartBallVisible && !isLocalPlayerProxy) // +0x5DC, +0x4D5
	{
		const FVector OldLeftRelative = lHand->GetRelativeLocation();   // +0x390 -> +0x130
		const FVector OldLeftWorld = lHand->GetComponentLocation();     // -> ComponentToWorld translation +0x1F0
		const FVector OldRightRelative = rHand->GetRelativeLocation();  // +0x398
		const FVector OldRightWorld = rHand->GetComponentLocation();
		const double OldTime = (double)LatestFreqData.timestamp.fractional * (double)0.0001f + (double)LatestFreqData.timestamp.seconds;
		const FVector LowerBodyLocation = FVector::ZeroVector + GravityDir * (double)Data.CurrentBigChinDistance; // +0xE7

		// Inlined FTransform::Equals against GetActorTransform() (RootComponent +0x1D0 or FTransform::Identity 0x1496ad0d0), tolerance 1e-8f.
		if (Transforms.CurrentPawnTrans.Equals(GetActorTransform(), UE_SMALL_NUMBER))
		{
			head->SetRelativeLocationAndRotation(FVector::ZeroVector, Transforms.CurrentHMDRotation); // 0x1437f0390
			lHand->SetRelativeTransform(Transforms.CurrentLeftHandTrans);                           // 0x1437f0e90
			rHand->SetRelativeTransform(Transforms.CurrentRightHandTrans);
			lowerBody->SetRelativeLocation(LowerBodyLocation); // inline: RelativeRotationCache.RotatorToQuat 0x1420cfa20 + 0x1437ef950
		}
		else
		{
			SetRelativeTransformDirect(lHand, Transforms.CurrentLeftHandTrans);  // 0x145441180
			SetRelativeTransformDirect(rHand, Transforms.CurrentRightHandTrans);
			head->SetRelativeRotation_Direct(Transforms.CurrentHMDRotation);     // 0x1437f0b90
			lowerBody->SetRelativeLocation_Direct(LowerBodyLocation);           // 0x1437f0610
		}

		const double DeltaTime = (double)Data.timestamp.fractional * (double)0.0001f + (double)Data.timestamp.seconds - OldTime;
		if (DeltaTime <= 0.0 || isLocalPlayerProxy)
		{
			LeftHandVelocity = FVector::ZeroVector;
			rightHandVelocity = FVector::ZeroVector;
			LowerBodyImpactForce = 0.f;
		}
		else
		{
			const FVector BaseVelocityDelta = Data.baseVelocity - PrevBaseVelocity; // +0xB8 - +0x900
			const double MaxHandSpeed = GA2PlayerRendererMaxHandSpeed * 50.0;
			const double InvDeltaTime = 1.0 / DeltaTime;

			LeftHandOnlyVelocity = (lHand->GetRelativeLocation() - OldLeftRelative) * InvDeltaTime;
			LeftHandVelocity = (lHand->GetComponentLocation() - OldLeftWorld) * InvDeltaTime;
			LeftHandImpactImpulse = BaseVelocityDelta - LeftHandOnlyVelocity;
			if (LeftHandVelocity.Size() > MaxHandSpeed)
			{
				LeftHandVelocity = Data.baseVelocity;
				LeftHandImpactImpulse = Data.baseVelocity;
				LeftHandOnlyVelocity = FVector::ZeroVector;
			}

			RightHandOnlyVelocity = (rHand->GetRelativeLocation() - OldRightRelative) * InvDeltaTime;
			rightHandVelocity = (rHand->GetComponentLocation() - OldRightWorld) * InvDeltaTime;
			RightHandImpactImpulse = BaseVelocityDelta - RightHandOnlyVelocity;
			if (rightHandVelocity.Size() > MaxHandSpeed)
			{
				rightHandVelocity = Data.baseVelocity;
				RightHandImpactImpulse = Data.baseVelocity;
				RightHandOnlyVelocity = FVector::ZeroVector;
			}

			// Root velocity along gravity (float store at +0x438).
			LowerBodyImpactForce = (float)(((Transforms.CurrentPawnTrans.GetTranslation() - PrevRootLocation) * InvDeltaTime) | GravityDir);
		}
	}

	SetActorTransform(Transforms.CurrentPawnTrans); // 0x14351b8b0
	ApplyCosmeticsFragment(Cosmetics);              // 0x145448dc0
	if (AnimationInstanceId != -1 && AnimationSubsystem != nullptr) // +0x944, +0x970
	{
		UpdateAnimationInputs(Transforms); // 0x145448930
	}
	LatestFreqData = Data;                                       // 0x110-byte copy to +0x6F0
	PrevBaseVelocity = Data.baseVelocity;                        // +0x900
	PrevRootLocation = Transforms.CurrentPawnTrans.GetTranslation(); // +0x918
	TickStateEffects(GetWorld()->GetDeltaSeconds());             // tail jump 0x145447760 with xmm1 = World +0x6E4
}

// 0x145448dc0 (bin1 #11). Only caller: UpdateFromFragments.
void APlayerRenderer::ApplyCosmeticsFragment(const FA2PlayerCosmeticsFragment& Cosmetics)
{
	// UA2CosmeticLoadout::SetMaterialScalarParameter impl 0x145379120 (no null check on CosmeticLoadout +0x990).
	CosmeticLoadout->SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BlinkValue, BlinkValue);    // +0x4F4
	CosmeticLoadout->SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::CommsValue, CommsVFXTimer); // +0x504
	const bool bInParty = LinkedPawn != nullptr && LinkedPawn->IsInMyParty(); // impl 0x1454efd80

	// Timestamps compared as seconds + fractional * (double)0.0001f (0x147366e60), ucomisd/jne (exact equality).
	const double NewTime = (double)Cosmetics.timestamp.fractional * (double)0.0001f + (double)Cosmetics.timestamp.seconds;
	const double CachedTime = (double)cachedCosmetics.timestamp.fractional * (double)0.0001f + (double)cachedCosmetics.timestamp.seconds;
	if (NewTime == CachedTime && bInParty == bCachedCosmeticsInParty) // +0x978
	{
		return;
	}

	// Inlined body of SetPlayerMaterial impl 0x1454410a0 (same tests, same order: NameTagText, isLocalPlayer, isLocalPlayerProxy,
	// TeamIndex > -1 ? CurrentTeamColor.Primary : bInParty ? PartyColor : RoleColor -> 0x14383aab0).
	SetPlayerMaterial(Cosmetics.RoleColor, Cosmetics.CurrentTeamColor, Cosmetics.TeamIndex, bInParty);

	if (Cosmetics.TeamIndex == -1 && CharacterSceneDesiredLOD <= MaxLODForCosmeticUpdate) // +0x984 <= +0x514
	{
		// SetMaterialVector2Parameter impl 0x145379130: index 1 <- metadata +0x58, index 0 <- metadata +0x48.
		CosmeticLoadout->SetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::NumberAtlasUVOffsets, Cosmetics.CosmeticMaterialMetadata.LogoAtlasUVOffsets);
		CosmeticLoadout->SetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::MaskAtlasUVOffsets, Cosmetics.CosmeticMaterialMetadata.MaskAtlasUVOffsets);
	}

	ApplyEquippedItems(Cosmetics.EquippedItems); // 0x145413b90 (bin1 #13)

	if (Cosmetics.TeamIndex > -1)
	{
		// SetMaterialVector4ParameterWithLinearColor impl 0x145379170; FLinearColor(FColor) inlined (sRGBToLinearTable 0x1494bbde0, A * 1/255).
		CosmeticLoadout->SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param::MaskColor1, FLinearColor(Cosmetics.CurrentTeamColor.Primary));
		CosmeticLoadout->SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param::MaskColor2, FLinearColor(Cosmetics.CurrentTeamColor.Secondary));
		ItemIdsPerSlot[8] = NAME_None; // qword store at data +0x40, no bounds check
	}

	cachedCosmetics = Cosmetics; // 0x14540e860 (copy assignment)
	bCachedCosmeticsInParty = bInParty;
}

namespace
{
	// 0x1453ea8e0 (World -> Cast<UA2GameInstance>(OwningGameInstance +0x1D8) -> ItemCatalogMetadataTable +0x1F0). Same function as the
	// private UA2ItemManager::GetItemCatalogTable and AVRPawn.cpp's file-static copy; duplicated file-static here (bin1 #13) until a
	// shared declaration exists. Shipping has no null check on the world's game instance beyond the Cast.
	UDataTable* GetRendererItemCatalogTable(const UWorld* World)
	{
		UA2GameInstance* GameInstance = World ? Cast<UA2GameInstance>(World->GetGameInstance()) : nullptr;
		return GameInstance ? GameInstance->ItemCatalogMetadataTable.Get() : nullptr;
	}

	// 0x145428250 (file-static in shipping; same reconstruction as AVRPawn.cpp's GetWearableSlotSockets, duplicated here).
	int32 GetRendererWearableSlotSockets(const FA2ItemWearableMetadata& Wearable, TArray<FA2ItemWearableSlotToSocket>& OutSlotSockets)
	{
		OutSlotSockets.Reset();
		for (const FA2ItemMetadataTableRowReference& SlotReference : Wearable.ItemSlotMetadata)
		{
			if (const FA2ItemWearableSlotToSocket* SlotSocket = SlotReference.TableRowHandle.GetRow<FA2ItemWearableSlotToSocket>(TEXT("")))
			{
				OutSlotSockets.Add(*SlotSocket);
			}
		}
		return OutSlotSockets.Num();
	}

	// The lookup inlined twice in 0x145413b90: GetWorld() (vtable +0x188) -> 0x1453ea8e0 -> UDataTable::FindRow 0x145406940
	// (ContextString "" 0x147338a7c, bWarnIfRowMissing false) -> FDataTableRowHandle::GetRow<FA2ItemMetadataBase> 0x145407e50 ("").
	const FA2ItemMetadataBase* FindItemMetadata(const UWorld* World, FName ItemId)
	{
		UDataTable* CatalogTable = GetRendererItemCatalogTable(World);
		if (CatalogTable == nullptr)
		{
			return nullptr;
		}
		const FA2CatalogItemMetadata* CatalogItem = CatalogTable->FindRow<FA2CatalogItemMetadata>(ItemId, TEXT(""), false);
		if (CatalogItem == nullptr)
		{
			return nullptr;
		}
		return CatalogItem->ItemMetadataHandle.TableRowHandle.GetRow<FA2ItemMetadataBase>(TEXT(""));
	}
}

// 0x145413b90 (bin1 #13, 0x1AC insns, pedis 0x145413b90..0x145414281; jump table 0x145414284 over ItemType 1..9).
// CosmeticLoadout +0x990 is used without a null check, as in shipping.
void APlayerRenderer::ApplyEquippedItems(const TArray<FName>& EquippedItems)
{
	for (int32 i = 0; i < EquippedItems.Num(); ++i)
	{
		const FName NewItemId = EquippedItems[i];
		const FName OldItemId = ItemIdsPerSlot[i]; // no bounds check in shipping
		if (NewItemId == OldItemId)
		{
			continue;
		}
		ItemIdsPerSlot[i] = NewItemId;

		const FA2ItemMetadataBase* Item = FindItemMetadata(GetWorld(), NewItemId);
		if (Item == nullptr)
		{
			// 0x145414175: only when the slot was emptied, undo what the OLD item applied.
			if (NewItemId != NAME_None)
			{
				continue;
			}
			const FA2ItemMetadataBase* OldItem = FindItemMetadata(GetWorld(), OldItemId);
			if (OldItem == nullptr)
			{
				continue;
			}
			switch (OldItem->ItemType)
			{
			case EA2ItemType::ChassisPattern:
				// FVector2D::ZeroVector (0x1494bc200)
				CosmeticLoadout->SetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::MaskAtlasUVOffsets, FVector2D::ZeroVector);
				break;
			case EA2ItemType::Wearable:
				WearableComponentsPerSlot[i]->ClearAnimationAttachment(); // 0x1453e7ac0
				UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(WearableComponentsPerSlot[i]);
				break;
			case EA2ItemType::Badge:
				CosmeticLoadout->SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BadgeTextureIndex, 0.0f);
				break;
			default:
				break;
			}
			continue;
		}

		switch (Item->ItemType)
		{
		case EA2ItemType::ColorPreset:
		{
			// SetMaterialVector4Parameter impl 0x145379150. The two colours are copied to the stack once; the rollers' loadouts are
			// fetched through IA2CosmeticInterface (+0x5E0, vtable +0x10) before every call.
			const FA2ItemColorPresetMetadata* Preset = static_cast<const FA2ItemColorPresetMetadata*>(Item);
			const FVector4f PrimaryColor(Preset->PrimaryColor);
			const FVector4f SecondaryColor(Preset->SecondaryColor);
			CosmeticLoadout->SetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor1, PrimaryColor);
			CosmeticLoadout->SetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor2, SecondaryColor);
			IA2CosmeticInterface* RightCosmetics = RightRoller.Get();
			RightCosmetics->GetCosmeticLoadout()->SetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor1, PrimaryColor);
			RightCosmetics->GetCosmeticLoadout()->SetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor2, SecondaryColor);
			IA2CosmeticInterface* LeftCosmetics = LeftRoller.Get();
			LeftCosmetics->GetCosmeticLoadout()->SetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor1, PrimaryColor);
			LeftCosmetics->GetCosmeticLoadout()->SetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor2, SecondaryColor);
			break;
		}
		case EA2ItemType::ChassisType:
			ApplyCosmeticMeshMetadata(NewItemId, false, false); // impl 0x145414610
			break;
		case EA2ItemType::ChassisPattern:
			CosmeticLoadout->SetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::MaskAtlasUVOffsets,
				static_cast<const FA2ItemChassisPatternMetadata*>(Item)->UVOffsets);
			break;
		case EA2ItemType::ChassisEyes:
			CosmeticLoadout->SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::EyesTextureIndex,
				(float)static_cast<const FA2ItemChassisEyesMetadata*>(Item)->TextureArrayEntry.TextureIndex);
			break;
		case EA2ItemType::Badge:
			CosmeticLoadout->SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BadgeTextureIndex,
				(float)static_cast<const FA2ItemBadgeMetadata*>(Item)->TextureArrayEntry.TextureIndex);
			break;
		case EA2ItemType::Wearable:
		{
			const FA2ItemWearableMetadata* Wearable = static_cast<const FA2ItemWearableMetadata*>(Item);
			if (WearableComponentsPerSlot[i] == nullptr && entityRenderer != nullptr && entityRenderer->entity != nullptr)
			{
				// FName(EName 0xCF = NAME_Package) 0x141141fa0, MakeUniqueObjectName 0x14137e1f0, FName::ToString 0x14114d690,
				// FString::Printf 0x140fc8f30 ("A2 Batchable Static Mesh Component - %s" 0x148567750), FName(TCHAR*) 0x14113a300;
				// outer = entity->GetOwner() (OwnerPrivate +0x98); NewObject = AssertIfInConstructor 0x1413726e0 +
				// StaticConstructObject_Internal 0x141385620.
				const FName ComponentName(*FString::Printf(TEXT("A2 Batchable Static Mesh Component - %s"),
					*MakeUniqueObjectName(this, UA2BatchableStaticMeshComponent::StaticClass(), NAME_Package).ToString()));
				WearableComponentsPerSlot[i] = NewObject<UA2BatchableStaticMeshComponent>(entityRenderer->entity->GetOwner(),
					UA2BatchableStaticMeshComponent::StaticClass(), ComponentName);
			}
			if (OldItemId != NAME_None)
			{
				WearableComponentsPerSlot[i]->ClearAnimationAttachment(); // 0x1453e7ac0
				UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(WearableComponentsPerSlot[i]);
				ItemIdsPerSlot[i] = NAME_None;
			}
			TArray<FA2ItemWearableSlotToSocket> SlotSockets;
			if (GetRendererWearableSlotSockets(*Wearable, SlotSockets) != 0)
			{
				for (const FA2ItemWearableSlotToSocket& SlotSocket : SlotSockets)
				{
					// byte compare of ItemSlot with the loop index; every matching entry is applied (no break)
					if ((uint8)SlotSocket.ItemSlot != (uint8)i || WearableComponentsPerSlot[i] == nullptr)
					{
						continue;
					}
					// SetStaticMesh = vtable +0xA68 (result unused); 0x141338ec0 = FSoftObjectPtr::LoadSynchronous (resolve, TryLoad, resolve) + Cast<UStaticMesh>.
					WearableComponentsPerSlot[i]->SetStaticMesh(Cast<UStaticMesh>((isLocalPlayer ? Wearable->FirstPersonMesh : Wearable->ThirdPersonMesh).LoadSynchronous()));
					// StaticMesh read twice (+0x560); UStaticMesh::GetMaterial(0) inlined as 0x143f1f0a0.
					if (WearableComponentsPerSlot[i]->GetStaticMesh() != nullptr
						&& WearableComponentsPerSlot[i]->GetStaticMesh()->GetMaterial(0) != nullptr)
					{
						WearableComponentsPerSlot[i]->SetAnimationAttachment(AnimationInstanceId, SlotSocket.SocketName); // 0x1453dc280
						// UPrimitiveComponent::SetCachedMaxDrawDistance 0x1437a6340; 100.0f at 0x14735002c
						WearableComponentsPerSlot[i]->SetCachedMaxDrawDistance(Wearable->MaxRenderDistanceInMeters * 100.0f);
						UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(WearableComponentsPerSlot[i], false); // 0x1453f3780
						ItemIdsPerSlot[i] = NewItemId;
						SocketsPerSlot[i] = SlotSocket.SocketName;
					}
				}
			}
			break;
		}
		default:
			// Color, ColorPalette, HeartballPattern (and out-of-range types): nothing
			break;
		}
	}
}

namespace
{
	// Parameter block UpdateAnimationInputs builds on its stack for UA2AnimationSubsystem::SetAnimationInputs 0x14537d3c0
	// (layout from 0x145448930). The type now lives with the subsystem (anim helper #1): FA2AnimationInputs.
	using FA2PlayerAnimationInputs = FA2AnimationInputs;
	static_assert(STRUCT_OFFSET(FA2PlayerAnimationInputs, LeftHand) == 0x40, "anim inputs +0x40");
	static_assert(STRUCT_OFFSET(FA2PlayerAnimationInputs, RightHand) == 0x80, "anim inputs +0x80");
	static_assert(STRUCT_OFFSET(FA2PlayerAnimationInputs, FloorPlane) == 0xC0, "anim inputs +0xC0");
	static_assert(STRUCT_OFFSET(FA2PlayerAnimationInputs, LocalVelocity) == 0xD0, "anim inputs +0xD0");
	static_assert(STRUCT_OFFSET(FA2PlayerAnimationInputs, LeftHandPose) == 0xE0, "anim inputs +0xE0");
	static_assert(STRUCT_OFFSET(FA2PlayerAnimationInputs, RightHandPose) == 0xE1, "anim inputs +0xE1");

	// 0x145448470 (file-static in shipping). Rotator taken as three separate T.Rotator() calls (MSVC right-to-left: Roll, Yaw, Pitch;
	// FQuat::Rotator 0x14109d8d0), rows = FRotator3f::RotateVector 0x14109d260 of FVector3f::X/Y/ZAxisVector (0x1494bc2b0/2c0/2d0),
	// origin = (float) translation, M[3][3] = 1.
	FMatrix44f TransformToAnimMatrix(const FTransform& Transform)
	{
		const FRotator3f Rot((float)Transform.Rotator().Pitch, (float)Transform.Rotator().Yaw, (float)Transform.Rotator().Roll);
		return FMatrix44f(Rot.RotateVector(FVector3f::XAxisVector), Rot.RotateVector(FVector3f::YAxisVector),
			Rot.RotateVector(FVector3f::ZAxisVector), FVector3f(Transform.GetTranslation()));
	}

	// Climb event flags (inlined twice in 0x145447760): any climbed actor sets bGrabbingPlayer (both IsA outcomes store 1);
	// bTeammate only when it is an AVRPawn (StaticClass 0x1453480e0) and both team indices (0x1454eb150) match.
	void GetClimbFlags(const AVRPawn* LinkedPawn, bool bClimbing, AActor* ClimbingActor, bool& bGrabbingPlayer, bool& bTeammate)
	{
		bGrabbingPlayer = false;
		bTeammate = false;
		if (bClimbing && ClimbingActor != nullptr)
		{
			bGrabbingPlayer = true;
			if (const AVRPawn* ClimbedPawn = Cast<AVRPawn>(ClimbingActor))
			{
				if (LinkedPawn != nullptr && ClimbedPawn->GetPawnTeamIndex() == LinkedPawn->GetPawnTeamIndex())
				{
					bTeammate = true;
				}
			}
		}
	}
}

// 0x145448930 (bin1 #11). Only caller: UpdateFromFragments (when AnimationInstanceId != -1 && AnimationSubsystem).
void APlayerRenderer::UpdateAnimationInputs(const FA2PlayerTransformsFragment& Transforms)
{
	FA2PlayerAnimationInputs Inputs;
	if (!isLocalPlayerProxy) // +0x4D5
	{
		// Rotator narrowed per component (cvtpd2ps), axes rotated by FRotator3f::RotateVector 0x14109d260, origin FVector3f::ZeroVector
		// (0x1494bc230), then VectorMatrixMultiply 0x1410cc910 with FMatrix44f::Identity (0x1494bc410).
		const FRotator3f HMDRotation(Transforms.CurrentHMDRotation);
		Inputs.Head = FMatrix44f(HMDRotation.RotateVector(FVector3f::XAxisVector), HMDRotation.RotateVector(FVector3f::YAxisVector),
			HMDRotation.RotateVector(FVector3f::ZAxisVector), FVector3f::ZeroVector) * FMatrix44f::Identity;
	}
	else
	{
		Inputs.Head = FMatrix44f::Identity;
	}
	Inputs.LeftHand = TransformToAnimMatrix(Transforms.CurrentLeftHandTrans) * FMatrix44f::Identity;
	Inputs.RightHand = TransformToAnimMatrix(Transforms.CurrentRightHandTrans) * FMatrix44f::Identity;

	// Inlined GetActorTransform() (RootComponent +0x1D0 or FTransform::Identity 0x1496ad0d0).InverseTransformVector(LatestFreqData.baseVelocity):
	// inverse-quat sign masks 0x147362d60/70, SafeScaleReciprocal; only X and Y are kept.
	const FVector LocalVelocity = GetActorTransform().InverseTransformVector(LatestFreqData.baseVelocity);
	Inputs.LocalVelocity = FVector2D(LocalVelocity.X, LocalVelocity.Y);
	Inputs.FloorPlane = FloorPlane;                        // +0x950
	Inputs.LeftHandPose = LatestFreqData.leftHandPose;     // +0x7D4
	Inputs.RightHandPose = LatestFreqData.rightHandPose;   // +0x7D5

	// 0x145448bfe..0x145448d5c: edx = AnimationInstanceId (+0x944), r8 = this, rcx = AnimationSubsystem (+0x970), r9 = &Inputs.
	AnimationSubsystem->SetAnimationInputs(AnimationInstanceId, this, Inputs); // 0x14537d3c0
}

// 0x145447760 (bin1 #11). Tail of UpdateFromFragments (DeltaTime = World->GetDeltaSeconds()).
void APlayerRenderer::TickStateEffects(float DeltaTime)
{
	const FReplicatedFrequentData& Data = LatestFreqData; // +0x6F0

	if (!bAudioDisabledByLOD) // +0xD38
	{
		if (Data.leftClimbing != bPrevLeftClimbing) // +0x7C7 / +0x932
		{
			bool bGrabbingPlayer, bTeammate;
			GetClimbFlags(LinkedPawn, Data.leftClimbing, Data.climbingActor, bGrabbingPlayer, bTeammate);
			LeftClimbingChanged(Data.leftClimbing, bGrabbingPlayer, bTeammate); // event caller 0x1453341e0
			bPrevLeftClimbing = Data.leftClimbing;
		}
		if (Data.rightClimbing != bPrevRightClimbing) // +0x7C8 / +0x933
		{
			bool bGrabbingPlayer, bTeammate;
			GetClimbFlags(LinkedPawn, Data.rightClimbing, Data.climbingActor, bGrabbingPlayer, bTeammate);
			RightClimbingChanged(Data.rightClimbing, bGrabbingPlayer, bTeammate); // 0x145334430
			bPrevRightClimbing = Data.rightClimbing;
		}
		if (Data.leftSliding != bPrevLeftSliding) // +0x7CC / +0x934
		{
			LeftSlidingChangedSFX(Data.leftSliding); // 0x145334310
			LeftSlidingChangedVFX(Data.leftSliding); // 0x145334350
			bPrevLeftSliding = Data.leftSliding;
		}
		if (Data.rightSliding != bPrevRightSliding) // +0x7CD / +0x935
		{
			RightSlidingChangedSFX(Data.rightSliding); // 0x145334560
			RightSlidingChangedVFX(Data.rightSliding); // 0x1453345a0
			bPrevRightSliding = Data.rightSliding;
		}
		if (Data.leftSlideBrake != bPrevLeftSlideBrake) // +0x7CE / +0x936
		{
			UpdateLeftSlideBrakeSFX(Data.leftSlideBrake); // 0x145430d90
			UpdateLeftSlideBrakeVFX(Data.leftSlideBrake); // 0x145430e80
			bPrevLeftSlideBrake = Data.leftSlideBrake;
		}
		if (Data.rightSlideBrake != bPrevRightSlideBrake) // +0x7CF / +0x937
		{
			UpdateRightSlideBrakeSFX(Data.rightSlideBrake); // 0x14543ca50
			UpdateRightSlideBrakeVFX(Data.rightSlideBrake); // 0x14543cb40
			bPrevRightSlideBrake = Data.rightSlideBrake;
		}

		// Hand collision: hand RTPCs + paddle attack/release, then the hand-slap effect above the impulse threshold.
		if (Data.leftColliding != bPrevLeftColliding) // +0x7C9 / +0x938
		{
			const bool bColliding = Data.leftColliding;
			if (!bAudioDisabledByLOD && IsAliveSoundComponent(leftHandSoundComponent))
			{
				leftHandSoundComponent->SetRTPCValue(HandSpeedRelativeToWorld, LeftHandVelocity.Size(), 0, FString());       // +0xB90, +0x3A8
				leftHandSoundComponent->SetRTPCValue(HandImpactImpulse, LeftHandImpactImpulse.Size(), 0, FString());         // +0xB80, +0x408
				leftHandSoundComponent->SetRTPCValue(HandSpeedRelativeToPlayer, LeftHandOnlyVelocity.Size(), 0, FString());  // +0xB88, +0x3D8
				PostEvent(leftHandSoundComponent, bColliding ? PlayerPaddleAttackAudioEvent : PlayerPaddleReleaseAudioEvent); // +0xB68 / +0xB70
			}
			if (bColliding && LeftHandImpactImpulse.Size() > HandSlapImpactMinimumImpulse) // +0xB60
			{
				SpawnHandSlapEffect(false, LeftHandImpactImpulse); // 0x145441ce0
			}
			bPrevLeftColliding = bColliding;
		}
		if (Data.rightColliding != bPrevRightColliding) // +0x7CA / +0x939
		{
			const bool bColliding = Data.rightColliding;
			if (!bAudioDisabledByLOD && IsAliveSoundComponent(rightHandSoundComponent))
			{
				rightHandSoundComponent->SetRTPCValue(HandSpeedRelativeToWorld, rightHandVelocity.Size(), 0, FString());      // +0x3C0
				rightHandSoundComponent->SetRTPCValue(HandImpactImpulse, RightHandImpactImpulse.Size(), 0, FString());        // +0x420
				rightHandSoundComponent->SetRTPCValue(HandSpeedRelativeToPlayer, RightHandOnlyVelocity.Size(), 0, FString()); // +0x3F0
				PostEvent(rightHandSoundComponent, bColliding ? PlayerPaddleAttackAudioEvent : PlayerPaddleReleaseAudioEvent);
			}
			if (bColliding && RightHandImpactImpulse.Size() > HandSlapImpactMinimumImpulse)
			{
				SpawnHandSlapEffect(true, RightHandImpactImpulse);
			}
			bPrevRightColliding = bColliding;
		}
		if (Data.lowerBodyColliding != bPrevLowerBodyColliding) // +0x7CB / +0x93A
		{
			LowerBodyCollisionChanged(Data.lowerBodyColliding, LowerBodyImpactForce); // 0x145334390, +0x438
			bPrevLowerBodyColliding = Data.lowerBodyColliding;
		}

		// "Thrusters empty" RTPC while a thruster is held (no IsValid on the sound components here). BoostComponent = AVRPawn +0x1BE0;
		// IsBoostEconomyEnabled inlined (+0xC8 || +0x298), GetCurrentEnergy impl 0x1454acbc0 compared == 0.f; RTPC name: ANSI "" (0x14733bb60) via FString::FString_Ansi 0x140fbd9e0.
		if (!bSoundComponentsDisabled && LinkedPawn != nullptr && Data.leftThrusterActive) // +0x548, +0x7C1
		{
			UBasicBoostComponent* Boost = LinkedPawn->BoostComponent;
			leftHandSoundComponent->SetRTPCValue(ThrustersEmptyRTPC,
				Boost->IsBoostEconomyEnabled() ? (Boost->GetCurrentEnergy() == 0.f ? 1.0f : 0.f) : 0.f, 0, FString(""));
		}
		if (!bSoundComponentsDisabled && LinkedPawn != nullptr && Data.rightThrusterActive) // +0x7C2
		{
			UBasicBoostComponent* Boost = LinkedPawn->BoostComponent;
			rightHandSoundComponent->SetRTPCValue(ThrustersEmptyRTPC,
				Boost->IsBoostEconomyEnabled() ? (Boost->GetCurrentEnergy() == 0.f ? 1.0f : 0.f) : 0.f, 0, FString(""));
		}

		if (Data.leftThrusterActive != bPrevLeftThrusterActive) // +0x930
		{
			UpdateThrusterSFX(Data.leftThrusterActive, bLeftThrusterSFX, leftHandSoundComponent); // 0x145444f30, +0xD50
			UpdateThrusterVFX(false, Data.leftThrusterActive, bLeftThrusterVFX, LeftLocalThrusterMeshComponent, LeftRemoteThrusterMeshComponent); // 0x145444fe0
			bPrevLeftThrusterActive = Data.leftThrusterActive;
		}
		if (Data.rightThrusterActive != bPrevRightThrusterActive) // +0x931
		{
			UpdateThrusterSFX(Data.rightThrusterActive, bRightThrusterSFX, rightHandSoundComponent);
			UpdateThrusterVFX(true, Data.rightThrusterActive, bRightThrusterVFX, RightLocalThrusterMeshComponent, RightRemoteThrusterMeshComponent);
			bPrevRightThrusterActive = Data.rightThrusterActive;
		}

		if (Data.leftSlidePaddling != bPrevLeftSlidePaddling) // +0x7D0 / +0x93B
		{
			LeftSlidePaddlingChanged(Data.leftSlidePaddling, LeftHandVelocity, LeftHandImpactImpulse, LeftHandOnlyVelocity); // 0x145334280
			bPrevLeftSlidePaddling = Data.leftSlidePaddling;
		}
		if (Data.rightSlidePaddling != bPrevRightSlidePaddling) // +0x7D1 / +0x93C
		{
			RightSlidePaddlingChanged(Data.rightSlidePaddling, rightHandVelocity, RightHandImpactImpulse, RightHandOnlyVelocity); // 0x1453344d0
			bPrevRightSlidePaddling = Data.rightSlidePaddling;
		}
		if (Data.isStunned != bPrevStunned) // +0x7C4 / +0x93D
		{
			StunnedChanged(Data.isStunned); // 0x145334710
			bPrevStunned = Data.isStunned;
		}
		if (Data.isShielding != bPrevShielding) // +0x7C3 / +0x93E
		{
			ShieldingChanged(Data.isShielding); // 0x1453345e0
			bPrevShielding = Data.isShielding;
		}
		if (Data.isBraking != bPrevBraking) // +0x7C5 / +0x940
		{
			BrakingChanged(Data.isBraking); // 0x145334160
			bPrevBraking = Data.isBraking;
		}
		if (Data.isBigBoosting != bPrevBigBoosting) // +0x7C6 / +0x93F
		{
			BigBoostChanged(Data.isBigBoosting); // 0x145334120
			bPrevBigBoosting = Data.isBigBoosting;
		}

		// Player speed RTPC by name (null UAkRtpc, TEXT("RTPC_PlayerSpeed") wide literal 0x148567700 -> FString(const TCHAR*) 0x140fbdbc0).
		if (!bSoundComponentsDisabled)
		{
			const float Speed = Data.baseVelocity.Size();
			headSoundComponent->SetRTPCValue(nullptr, Speed, 0, FString(TEXT("RTPC_PlayerSpeed")));
			leftHandSoundComponent->SetRTPCValue(nullptr, Speed, 0, FString(TEXT("RTPC_PlayerSpeed")));
			rightHandSoundComponent->SetRTPCValue(nullptr, Speed, 0, FString(TEXT("RTPC_PlayerSpeed")));
			if (isLocalPlayer)
			{
				lowerBodySoundComponent->SetRTPCValue(nullptr, Speed, 0, FString(TEXT("RTPC_PlayerSpeed")));
			}
		}
	}

	if (isLocalPlayer && !isLocalPlayerProxy)
	{
		UpdateLocalHUD(); // impl 0x145449740
		UpdateLocalRollers(DeltaTime); // 0x14544a560
	}

	if (CharacterSceneDesiredLOD <= MaxLODForVFXUpdate) // +0x984 <= +0x518
	{
		if (!BlinkEnable)
		{
			BlinkValue = 0.f;
		}
		BlinkDelayCurrent -= DeltaTime;
		if (BlinkDelayCurrent <= 0.f)
		{
			if (BlinkValue < 1.0f)
			{
				BlinkValue = FMath::Clamp(BlinkValue + DeltaTime / BlinkDurationCurrent, 0.f, 1.0f);
			}
			else
			{
				// FRand = (rand() & 0x7FFF) * (1/32767) (0x147366d8c).
				BlinkDurationCurrent = FMath::FRandRange(BlinkDuration.Min, BlinkDuration.Max);
				BlinkValue = 0.f;
				BlinkDelayCurrent = FMath::FRandRange(BlinkDelay.Min, BlinkDelay.Max);
			}
		}
		// +0x504 holds the comms material value (member historically named CommsVFXTimer); 1/255 = 0x147366db4.
		CommsVFXTimer = CommsVFXEnable ? (float)Data.CommsData * (1.0f / 255.0f) : 0.f;

		if (!isLocalPlayer && !bHeartBallVisible && bNonReflected_941) // +0x4D4, +0x5DC, +0x941
		{
			UpdateRemoteRollers(DeltaTime); // 0x14544b3e0
		}
	}

	UpdateLODEffects(); // tail call 0x145446d30
}

// Shared by the roller updates: rotates the roller attached to the animation instance by Delta (world-space rotation vector) and returns the
// new world rotation. GetAttachmentMatrix 0x14536ffd0 (space 0) -> ToQuat, Exp(Delta / 2) (UKismetMathLibrary::Quat_Exp) * that,
// normalised (identity below 1e-8), written back with the attachment's world translation (0x143102150 + 0x14537cf10).
static FQuat SpinAttachedRoller(UA2AnimationSubsystem* AnimationSubsystem, int32 InstanceId, USceneComponent* Roller, const FVector& Delta)
{
	FMatrix Current = FMatrix::Identity; // left untouched by GetAttachmentMatrix when the roller is not attached
	AnimationSubsystem->GetAttachmentMatrix(InstanceId, Roller, 0, Current);
	const FQuat Spin = FQuat(Delta.X * 0.5, Delta.Y * 0.5, Delta.Z * 0.5, 0.0).Exp();
	const FQuat Rotation = (Spin * Current.ToQuat()).GetNormalized();
	FMatrix World = FQuatRotationMatrix(Rotation);
	World.SetOrigin(Current.GetOrigin());
	AnimationSubsystem->SetAttachmentWorldMatrix(InstanceId, Roller, World);
	return Rotation;
}

// 0x14543b920 (called right after AttachBallSockets): once the ball sockets are attached, moves LeftRoller (+0x2D0), RightRoller (+0x2C8)
// and HeartBallProxy (+0x2E0) onto their attachment's world matrix (GetAttachmentMatrix 0x14536ffd0, space 0) with a swept MoveComponent
// (0x1437e5530; IDA mislabels it K2_SetActorRotation): delta to the matrix origin, the matrix rotator (0x1430fd430).
void APlayerRenderer::SnapRollersToSockets()
{
	if (!bNonReflected_941 || AnimationSubsystem == nullptr || AnimationInstanceId == -1)
	{
		return;
	}
	USceneComponent* const Components[] = { LeftRoller, RightRoller, HeartBallProxy };
	for (USceneComponent* Component : Components)
	{
		FMatrix World = FMatrix::Identity;
		AnimationSubsystem->GetAttachmentMatrix(AnimationInstanceId, Component, 0, World);
		Component->MoveComponent(World.GetOrigin() - Component->GetComponentLocation(), World.Rotator(), true);
	}
}
// 0x14544a560 (local player; runs once the rollers are attached to the ball sockets, bNonReflected_941). Per hand (left, then right):
//  - touching (LatestFreqData.left/rightColliding): the roller rolls along the surface. The contact delta (hand start - hand collision) is
//    projected on the contact plane; when the delta is longer than 100 * dt the tangent is clamped to 100 * dt + 10% of the excess. Spin
//    axis = normalize(normal x tangent), rate = |tangent| / RollerSphereRadius capped at 12 pi * dt; the spin vector is kept for coasting.
//  - otherwise the kept spin coasts (x0.92 per update) and the time since contact grows.
//  RollerRotation keeps the roller relative to the hand. The ball shows / hides (BallHideTransitionTime) from grip, holding, contact
//  timing and the four Lua setting bytes; HandballOn / Off are posted on the hand's sound component when it starts showing / stops being
//  fully shown, and the roller's loadout BlinkValue parameter gets 1 - visibility.
void APlayerRenderer::UpdateLocalRollers(float DeltaTime)
{
	if (!bNonReflected_941)
	{
		return;
	}
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		const bool bRight = Hand != 0;
		UA2BatchableStaticMeshComponent* Roller = bRight ? RightRoller : LeftRoller;                  // +0x2C8 / +0x2D0
		USceneComponent* HandComponent = bRight ? rHand : lHand;                                       // +0x398 / +0x390
		const bool bColliding = bRight ? LatestFreqData.rightColliding : LatestFreqData.leftColliding; // +0x7CA / +0x7C9
		const FVector& ContactDelta = bRight ? RightHandContactDelta : LeftHandContactDelta;            // +0x568 / +0x550
		const FVector& ContactNormal = bRight ? RightHandContactNormal : LeftHandContactNormal;          // +0x598 / +0x580
		UA2SoundComponent* Sound = bRight ? rightHandSoundComponent : leftHandSoundComponent;           // +0x528 / +0x520
		const FQuat HandRotation = HandComponent->GetComponentQuat();
		UA2CosmeticLoadout* Loadout = Roller->GetCosmeticLoadout(); // IA2CosmeticInterface (+0x5E0) slot 2
		FVector& Spin = RollerAngularVelocity[Hand];
		float& Visibility = Hand == 0 ? NonReflected_360 : NonReflected_364;      // +0x360 / +0x364
		float& TimeSinceGrip = Hand == 0 ? NonReflected_370 : NonReflected_374;   // +0x370 / +0x374
		float& TimeSinceContact = TimeSinceRollerContact[Hand];                   // +0x368 / +0x36C
		float SinceContact;
		if (bColliding)
		{
			FVector Tangent = ContactDelta - ContactNormal * (ContactDelta | ContactNormal);
			const float DeltaLength = (float)FMath::Sqrt(ContactDelta | ContactDelta);
			const float MaxStep = DeltaTime * 100.0f;
			if (DeltaLength > MaxStep)
			{
				const float Excess = DeltaLength - MaxStep;
				const double Limit = (float)((Excess * 0.1f + DeltaLength) - Excess);
				if (Limit >= 1e-4)
				{
					const double SizeSquared = Tangent.SizeSquared();
					if (SizeSquared > Limit * Limit)
					{
						Tangent *= (1.0 / FMath::Sqrt(SizeSquared)) * Limit;
					}
				}
				else
				{
					Tangent = FVector::ZeroVector;
				}
			}
			FVector Axis = ContactNormal ^ Tangent;
			const double AxisSizeSquared = Axis.SizeSquared();
			if (AxisSizeSquared != 1.0)
			{
				Axis = AxisSizeSquared >= 1e-8 ? Axis * (1.0 / FMath::Sqrt(AxisSizeSquared)) : FVector::ZeroVector;
			}
			const float Rate = (float)Tangent.Size() * (1.0f / RollerSphereRadius); // +0x2D8
			const double Angle = FMath::Min(Rate, DeltaTime * 37.699112f);           // 12 pi rad/s
			Spin = -(Axis * Angle);
			const FQuat Rotation = SpinAttachedRoller(AnimationSubsystem, AnimationInstanceId, Roller, Spin); // +0x970, +0x944
			RollerRotation[Hand] = (HandRotation.Inverse() * Rotation).GetNormalized();
			TimeSinceContact = 0.f;
			SinceContact = 0.f;
		}
		else
		{
			const FQuat Rotation = SpinAttachedRoller(AnimationSubsystem, AnimationInstanceId, Roller, Spin);
			RollerRotation[Hand] = HandRotation.Inverse() * Rotation; // not normalised on this path
			Spin *= 0.92f;
			TimeSinceContact += DeltaTime;
			SinceContact = TimeSinceContact;
		}

		// ball visibility target
		const bool bHolding = bRight ? bRightHandHolding : bLeftHandHolding; // +0x5B0 / +0x5B1
		const float Grip = bRight ? RightGripValue : LeftGripValue;            // +0x5B4 / +0x5B8
		const bool bGripping = Grip > 0.5f;
		if (bGripping)
		{
			TimeSinceGrip = 0.f;
		}
		else
		{
			TimeSinceGrip += DeltaTime;
		}
		float Target = 1.0f;
		const bool bHideWhileGripping = CachedSettingBytes[1] != 0; // +0x379
		const bool bHideAfterContact = CachedSettingBytes[2] != 0;  // +0x37A
		if (bHideWhileGripping && !bColliding)
		{
			if (bGripping || (TimeSinceGrip <= SinceContact && bHideAfterContact)
				|| (Visibility < 0.5f && TimeSinceGrip < BallShowDelayAfterGrip && !bHideAfterContact)) // +0x9D4
			{
				Target = 0.f;
			}
		}
		if (CachedSettingBytes[0] != 0 && bHolding) // +0x378
		{
			Target = 0.f;
		}
		if (bHideAfterContact && !bHideWhileGripping && !bColliding && (SinceContact > BallHideDelayAfterCollision || bGripping)) // +0x9D0
		{
			Target = 0.f;
		}
		if (CachedSettingBytes[3] != 0 && bGripping && (bColliding || Visibility < 0.1f)) // +0x37B
		{
			Target = 0.f;
		}
		const float Previous = Visibility;
		if (Previous < 0.f)
		{
			Visibility = Target; // first update: no fade
		}
		else
		{
			Visibility = FMath::Max(FMath::Min((DeltaTime / BallHideTransitionTime) * (Target > 0.f ? 1.0f : -1.0f) + Previous, 1.0f), 0.0f); // +0x9CC
		}
		if (Previous == 0.f && Target > 0.f)
		{
			Sound->PostAkEvent(HandballOnAudioEvent, 0, FOnAkPostEventCallback()); // vtable +0x600, +0xC50
		}
		else if (Previous == 1.0f && Target < 1.0f)
		{
			Sound->PostAkEvent(HandballOffAudioEvent, 0, FOnAkPostEventCallback()); // +0xC58
		}
		if (Previous != Visibility && Loadout != nullptr) // shipping calls through the loadout unchecked
		{
			Loadout->SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BlinkValue, 1.0f - Visibility);
		}
	}
}

// 0x14544b3e0 (other players, when not showing the heart ball): grip (pose bit 8) hides a hand's ball, contact shows it. At LOD 0 a touching
// hand's roller rolls with the replicated base velocity (axis = normalize(actor up x v * dt), angle = |v * dt| / RollerSphereRadius) and
// the loadout BlinkValue fades toward 1 - visibility over BallHideTransitionTime; at other LODs it is set directly.
void APlayerRenderer::UpdateRemoteRollers(float DeltaTime)
{
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		const bool bRight = Hand != 0;
		UA2BatchableStaticMeshComponent* Roller = bRight ? RightRoller : LeftRoller;
		UA2CosmeticLoadout* Loadout = Roller->GetCosmeticLoadout();
		const uint8 HandPose = bRight ? LatestFreqData.rightHandPose : LatestFreqData.leftHandPose; // +0x7D5 / +0x7D4
		const bool bColliding = bRight ? LatestFreqData.rightColliding : LatestFreqData.leftColliding;
		float& Visibility = Hand == 0 ? NonReflected_360 : NonReflected_364;
		if ((HandPose & 8) != 0)
		{
			Visibility = 0.f;
		}
		else if (bColliding)
		{
			Visibility = 1.0f;
		}
		if (Loadout == nullptr)
		{
			continue;
		}
		if (CharacterSceneVisibleLOD != 0) // +0x988
		{
			Loadout->SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BlinkValue, 1.0f - Visibility);
			continue;
		}
		if (bColliding)
		{
			const FVector Step = PrevBaseVelocity * (double)DeltaTime; // +0x900
			const FQuat ActorRotation = RootComponent != nullptr ? RootComponent->GetComponentQuat() : FQuat::Identity;
			const FVector Up = ActorRotation.GetAxisZ();
			FVector Axis = Up ^ Step;
			const double AxisSizeSquared = Axis.SizeSquared();
			if (AxisSizeSquared != 1.0)
			{
				Axis = AxisSizeSquared >= 1e-8 ? Axis * (1.0 / FMath::Sqrt(AxisSizeSquared)) : FVector::ZeroVector;
			}
			const double Angle = Step.Size() * (1.0 / RollerSphereRadius);
			SpinAttachedRoller(AnimationSubsystem, AnimationInstanceId, Roller, Axis * Angle);
		}
		const float Shown = 1.0f - Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BlinkValue);
		const float Direction = 0.f >= Visibility ? -1.0f : 1.0f;
		const float NewShown = FMath::Max(FMath::Min((DeltaTime / BallHideTransitionTime) * Direction + Shown, 1.0f), 0.0f);
		Loadout->SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BlinkValue, 1.0f - NewShown);
	}
}


// 0x145430d90 (bin1 #11; only caller TickStateEffects).
void APlayerRenderer::UpdateLeftSlideBrakeSFX(bool bActive)
{
	if (IsAliveSoundComponent(leftHandSoundComponent))
	{
		bLeftSlideBrakeSFX = bActive; // +0xD48
		if (!bAudioDisabledByLOD)
		{
			leftHandSoundComponent->SetRTPCValue(PlayerSpeed, LatestFreqData.baseVelocity.Size(), 0, FString()); // +0xB98
			// (&StartPlayerSlideBrakeAudioEvent)[bActive ^ 1]: +0xC38 start / +0xC40 stop.
			PostEvent(leftHandSoundComponent, bActive ? StartPlayerSlideBrakeAudioEvent : StopPlayerSlideBrakeAudioEvent);
		}
	}
}

// 0x14543ca50 (bin1 #11; right-hand twin of 0x145430d90).
void APlayerRenderer::UpdateRightSlideBrakeSFX(bool bActive)
{
	if (IsAliveSoundComponent(rightHandSoundComponent))
	{
		bRightSlideBrakeSFX = bActive; // +0xD4A
		if (!bAudioDisabledByLOD)
		{
			rightHandSoundComponent->SetRTPCValue(PlayerSpeed, LatestFreqData.baseVelocity.Size(), 0, FString());
			PostEvent(rightHandSoundComponent, bActive ? StartPlayerSlideBrakeAudioEvent : StopPlayerSlideBrakeAudioEvent);
		}
	}
}

// 0x145430e80 (bin1 #11). Activate = UActorComponent slot 88 (+0x2C0), Deactivate = slot 89 (+0x2C8);
// FVector::ToOrientationQuat 0x1410a22b0; USceneComponent::SetWorldRotation(const FQuat&, false, nullptr, None) 0x1437f32e0.
void APlayerRenderer::UpdateLeftSlideBrakeVFX(bool bActive)
{
	bLeftSlideBrakeVFX = bActive; // +0xD49
	if (!bVFXDisabledByLOD && !isLocalPlayerProxy) // +0xD39, +0x4D5
	{
		if (bActive)
		{
			LeftSlideBrakeSparksComponent->Activate(false); // +0x9E8
			LeftSlideBrakeSparksComponent->SetWorldRotation(LeftHandImpactImpulse.ToOrientationQuat());
		}
		else
		{
			LeftSlideBrakeSparksComponent->Deactivate();
		}
	}
}

// 0x14543cb40 (bin1 #11; right-hand twin of 0x145430e80).
void APlayerRenderer::UpdateRightSlideBrakeVFX(bool bActive)
{
	bRightSlideBrakeVFX = bActive; // +0xD4B
	if (!bVFXDisabledByLOD && !isLocalPlayerProxy)
	{
		if (bActive)
		{
			RightSlideBrakeSparksComponent->Activate(false); // +0x9F8
			RightSlideBrakeSparksComponent->SetWorldRotation(RightHandImpactImpulse.ToOrientationQuat());
		}
		else
		{
			RightSlideBrakeSparksComponent->Deactivate();
		}
	}
}

// 0x145441ce0 (bin1 #11). Subsystem getter 0x145358600 = UWorld::GetSubsystem<UA2VisualEffectsSubsystem>(World);
// AddMeshEffect impl 0x14549d2b0.
void APlayerRenderer::SpawnHandSlapEffect(bool bRightHand, const FVector& Impulse)
{
	if (UA2VisualEffectsSubsystem* VFX = UWorld::GetSubsystem<UA2VisualEffectsSubsystem>(GetWorld()))
	{
		FA2VisualEffectsMeshProperties Properties = HandSlapMeshEffectProperties; // +0xAD0, 0x90 bytes
		const FVector HandLocation = (bRightHand ? rHand : lHand)->GetComponentLocation(); // ComponentToWorld translation +0x1F0
		// bin1 #13: rotation = FVector::ToOrientationQuat 0x1410a22b0(Impulse), translation = HandLocation (W 0), scale = the MEMBER's
		// InitialScale (re-read from this +0xAD0, not from the copy) splatted to xyz (cvtps2pd/unpcklpd 0x145441e69..0x145441e95).
		Properties.Transform = FTransform(Impulse.ToOrientationQuat(), HandLocation, FVector(HandSlapMeshEffectProperties.InitialScale));
		VFX->AddMeshEffect(Properties);
	}
}

// 0x145444f30 (bin1 #11). Thrust loop sound.
void APlayerRenderer::UpdateThrusterSFX(bool bActive, bool& bStateFlag, UA2SoundComponent* SoundComponent)
{
	GetWorld(); // result unused in shipping
	bStateFlag = bActive;
	if (IsAliveSoundComponent(SoundComponent))
	{
		if (bActive)
		{
			PostEvent(SoundComponent, StartThrustLoopAudioEvent); // +0xC88
		}
		else
		{
			PostEvent(SoundComponent, StopThrustLoopAudioEvent);  // +0xC90
			PostEvent(SoundComponent, ThrustReleaseAudioEvent);   // +0xD28
		}
	}
}

// 0x145444fe0 (bin1 #11). SetHiddenInGame(b) = 0x1437ee370(b, EVisibilityPropagation::DirtyOnly); AddTrailingComponent impl 0x14549de60,
// RemoveTrailingComponent impl 0x1454c05c0, Register/UnregisterGameObjectNoManager 0x1453f3780/0x145404900.
void APlayerRenderer::UpdateThrusterVFX(bool bRightHand, bool bActive, bool& bStateFlag, UStaticMeshComponent* LocalMesh, UStaticMeshComponent* RemoteMesh)
{
	(void)bRightHand; // passed (0/1) but not read in shipping
	GetWorld(); // result unused in shipping
	bStateFlag = bActive;
	UStaticMeshComponent* Mesh = isLocalPlayer ? LocalMesh : RemoteMesh;
	if (!IsValid(Mesh))
	{
		return;
	}
	if (bActive)
	{
		if (bBatchThrusterEffects) // +0xC60
		{
			UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(Mesh, true);
		}
		else
		{
			Mesh->SetHiddenInGame(false);
		}
		if (!isLocalPlayer)
		{
			if (UA2VisualEffectsSubsystem* VFX = UWorld::GetSubsystem<UA2VisualEffectsSubsystem>(GetWorld()))
			{
				VFX->AddTrailingComponent(Mesh, ThrusterTrailProperties); // +0xCA0
			}
		}
	}
	else
	{
		if (bBatchThrusterEffects)
		{
			UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(Mesh);
		}
		else
		{
			Mesh->SetHiddenInGame(true);
		}
		if (!isLocalPlayer)
		{
			if (UA2VisualEffectsSubsystem* VFX = UWorld::GetSubsystem<UA2VisualEffectsSubsystem>(GetWorld()))
			{
				VFX->RemoveTrailingComponent(Mesh);
			}
		}
	}
}

// 0x145440b80 (IDA-verified; caller AVRPawn::UpdateHandCollisions loop 3 at 0x1454fc52e)
void APlayerRenderer::SetHandContact(bool bLeftHand, const FVector& Delta, const FVector& Normal)
{
	if (bLeftHand)
	{
		LeftHandContactDelta = Delta;   // +0x550
		LeftHandContactNormal = Normal; // +0x580
	}
	else
	{
		RightHandContactDelta = Delta;   // +0x568
		RightHandContactNormal = Normal; // +0x598
	}
}

// 0x145440bf0 (IDA-verified). Gate: AnimationInstanceId (+0x944) != -1, AnimationSubsystem (+0x970) and isLocalPlayer (+0x4D4). While a
// hand's ball is showing (+0x360 / +0x364 > 0.7) its grip is capped at 0.735 and its trigger at 0.81 for the animation only; the stored
// grips (read by the roller update) are the raw values. 0x14537d240 copies the four floats into the manager's +0xD4.
void APlayerRenderer::SetHandPoseInputs(float InLeftGrip, float InLeftTrigger, float InRightGrip, float InRightTrigger)
{
	if (AnimationInstanceId == -1 || AnimationSubsystem == nullptr || !isLocalPlayer)
	{
		return;
	}
	float Inputs[4] = { InLeftGrip, InLeftTrigger, InRightGrip, InRightTrigger };
	if (NonReflected_360 > 0.7f)
	{
		Inputs[1] = FMath::Min(InLeftTrigger, 0.81f);
		Inputs[0] = FMath::Min(InLeftGrip, 0.735f);
	}
	if (NonReflected_364 > 0.7f)
	{
		Inputs[3] = FMath::Min(InRightTrigger, 0.81f);
		Inputs[2] = FMath::Min(InRightGrip, 0.735f);
	}
	AnimationSubsystem->SetFirstPersonHandInputs(Inputs); // 0x14537d240
	RightGripValue = InRightGrip; // +0x5B4
	LeftGripValue = InLeftGrip;   // +0x5B8
}

// 0x145440d00 (IDA-verified)
void APlayerRenderer::SetHandsHolding(bool bLeftHolding, bool bRightHolding)
{
	bRightHandHolding = bRightHolding; // +0x5B0
	bLeftHandHolding = bLeftHolding;   // +0x5B1
}

// 0x145440a40 (IDA-verified from the disassembly: dl = left, r8b = right, xmm3 = left force, stack = right force). The RTPC values are
// (float)bCarving and the turn forces, on the left (+0x520) / right (+0x528) hand sound components (0x1452e5b50 = SetRTPCValue).
void APlayerRenderer::SetHandsCarving(bool bLeftCarving, bool bRightCarving, float InLeftTurnForce, float InRightTurnForce)
{
	RightCarvingTurnForce = InRightTurnForce; // +0x5C0
	LeftCarvingTurnForce = InLeftTurnForce;   // +0x5C4
	bRightHandCarving = bRightCarving;        // +0x5BC
	bLeftHandCarving = bLeftCarving;          // +0x5BD
	if (!bSoundComponentsDisabled) // +0x548
	{
		leftHandSoundComponent->SetRTPCValue(nullptr, (float)bLeftCarving, 0, FString(TEXT("RTPC_Player_IsCarving")));
		rightHandSoundComponent->SetRTPCValue(nullptr, (float)bRightCarving, 0, FString(TEXT("RTPC_Player_IsCarving")));
		leftHandSoundComponent->SetRTPCValue(nullptr, InLeftTurnForce, 0, FString(TEXT("RTPC_Player_CarvingTurnForce")));
		rightHandSoundComponent->SetRTPCValue(nullptr, InRightTurnForce, 0, FString(TEXT("RTPC_Player_CarvingTurnForce")));
	}
}

// 0x1454364e0 (bin1 #10). Callers: UA2ReplaySystem::ApplyFrame, UInstantReplaySubsystem::Tick.
void APlayerRenderer::UpdateFloorPlane()
{
	if (entityRenderer->entity != nullptr) // +0x2C0 -> +0xA8, no null check on entityRenderer
	{
		if (LinkedPawn != nullptr) // +0x960
		{
			const FVector Up = GetActorUpVector(); // RootComponent ? GetUpVector 0x1437e1420 : FVector::UpVector (0x1494bc310)
			const float FloorOffset = -(float)LatestFreqData.headToFloorDistance; // +0x7D6
			// TPlane(Base, Normal): XYZ = (float)Up, W = (float)(root + Up * offset) | (float)Up.
			FloorPlane = FPlane4f(FVector3f(LatestFreqData.root.position + Up * FloorOffset), FVector3f(Up));
		}
		else
		{
			// Stored values: X = 0, Y = 0, Z = -FLT_MAX (0x147439500 = 0xFF7FFFFF), W = FVector3f::UpVector.Z (0x1494bc258) * -FLT_MAX.
			FloorPlane = FPlane4f(FVector3f::UpVector, FVector3f(0.f, 0.f, -UE_MAX_FLT));
		}
	}
}

// 0x145440d50 (bin1 #10). Callers: UA2ReplaySystem::ApplyFrame 0x1454844d7, 0x1454f4ab7 (in 0x1454f49e0).
void APlayerRenderer::SetNameTag(FString Name)
{
	if (NameTagText != nullptr) // +0x488
	{
		const FText Text = FText::FromString(Name); // 0x1410502c0 (copying overload)
		// UTextRenderComponent::Text (+0x518) compared with FText::EqualTo 0x14104d7b0 (ETextComparisonLevel::Default).
		if (!isLocalPlayer && !isLocalPlayerProxy && !NameTagText->Text.EqualTo(Text))
		{
			NameTagText->SetText(Text); // UTextRenderComponent::SetText 0x14382e450
		}
	}
}

// 0x145446d30 (tail-called by TickStateEffects). +0x980 CharacterSceneNumLODs, +0x988 CharacterSceneVisibleLOD, +0xD38/+0xD39 the
// disabled flags, +0xD3C/+0xD40 the thresholds, +0xD48..+0xD59 the "effect currently active" flags kept by the individual updaters.
// Shipping quirks kept: when the VFX get disabled only the RIGHT thruster meshes (+0xC78/+0xC80) are hidden (gated on the right thruster
// flag +0xD53), and the left slide-brake sparks are deactivated on the left slide-brake SFX flag (+0xD48), the right ones on the right
// VFX flag (+0xD4B).
void APlayerRenderer::UpdateLODEffects()
{
	const int32 NumLODs = CharacterSceneNumLODs;
	const int32 VisibleLOD = CharacterSceneVisibleLOD;
	if (bShowLODDebug && NonReflected_D44 != VisibleLOD && GetWorld() != nullptr) // +0xD5A, +0xD44 (the debug output is compiled out)
	{
		NonReflected_D44 = VisibleLOD;
		GetWorld();
	}

	// ---- SFX ----
	if (bAudioDisabledByLOD)
	{
		if (VisibleLOD < LODAtWhichSFXAreDisabled && VisibleLOD != -1)
		{
			bAudioDisabledByLOD = false;
			if (bLeftThrusterSFX)  { UpdateThrusterSFX(true, bLeftThrusterSFX, leftHandSoundComponent); }   // +0xD50 (inlined 0x145444f30)
			if (bRightThrusterSFX) { UpdateThrusterSFX(true, bRightThrusterSFX, rightHandSoundComponent); } // +0xD51
			if (bLeftSlideBrakeSFX)  { UpdateLeftSlideBrakeSFX(true); }  // +0xD48 (inlined 0x145430d90)
			if (bRightSlideBrakeSFX) { UpdateRightSlideBrakeSFX(true); } // +0xD4A
			if (bLeftHandSlidingSFX)  { LeftSlidingChangedSFX(true); }   // +0xD4C, event caller 0x145334310
			if (bRightHandSlidingSFX) { RightSlidingChangedSFX(true); }  // +0xD4D, 0x145334560
			if (bLowerBodyColliding) // +0xD54
			{
				bBodySlideAudioActive = true; // +0xA98
				if (assignedBodySoundComponent != nullptr)
				{
					PostEvent(assignedBodySoundComponent, StartPlayerBodySlideAudioEvent); // +0xAB8
				}
			}
			LeftGrabConveyorChanged(bLeftOnConveyor, bLeftOnGrindRail);    // 0x145334230 (+0xD55, +0xD56)
			RightGrabConveyorChanged(bRightOnConveyor, bRightOnGrindRail); // 0x145334480 (+0xD57, +0xD58)
			if (bBigBoostActive) { BigBoostChanged(true); }               // +0xD59, 0x145334120
		}
	}
	else if (NumLODs > 1 && VisibleLOD >= LODAtWhichSFXAreDisabled)
	{
		bAudioDisabledByLOD = true;
		if (bLeftThrusterSFX && leftHandSoundComponent != nullptr)       { PostEvent(leftHandSoundComponent, StopThrustLoopAudioEvent); }         // +0xC90
		if (bRightThrusterSFX && rightHandSoundComponent != nullptr)     { PostEvent(rightHandSoundComponent, StopThrustLoopAudioEvent); }
		if (bLeftSlideBrakeSFX && leftHandSoundComponent != nullptr)     { PostEvent(leftHandSoundComponent, StopPlayerSlideBrakeAudioEvent); }   // +0xC40
		if (bRightSlideBrakeSFX && rightHandSoundComponent != nullptr)   { PostEvent(rightHandSoundComponent, StopPlayerSlideBrakeAudioEvent); }
		if (bLeftHandSlidingSFX && leftHandSoundComponent != nullptr)    { PostEvent(leftHandSoundComponent, StopHandSlideAudioEvent); }          // +0xC30
		if (bRightHandSlidingSFX && rightHandSoundComponent != nullptr)  { PostEvent(rightHandSoundComponent, StopHandSlideAudioEvent); }
		if (bLowerBodyColliding && bBodySlideAudioActive)
		{
			bBodySlideAudioActive = false;
			if (assignedBodySoundComponent != nullptr)
			{
				PostEvent(assignedBodySoundComponent, StopPlayerBodySlideAudioEvent); // +0xAC0
			}
		}
		if (leftHandSoundComponent != nullptr)
		{
			PostEvent(leftHandSoundComponent, StopPlayerHandSlideRailAudioEvent); // +0xA70
			PostEvent(leftHandSoundComponent, StopPlayerConveyorAudioEvent);      // +0xA60
		}
		if (rightHandSoundComponent != nullptr)
		{
			PostEvent(rightHandSoundComponent, StopPlayerHandSlideRailAudioEvent);
			PostEvent(rightHandSoundComponent, StopPlayerConveyorAudioEvent);
		}
		if (bBigBoostActive && headSoundComponent != nullptr)
		{
			PostEvent(headSoundComponent, StopPlayerBigBoostAudioEvent); // +0x9E0
		}
	}

	// ---- VFX ----
	if (bVFXDisabledByLOD)
	{
		if (VisibleLOD >= LODAtWhichVFXAreDisabled || VisibleLOD == -1)
		{
			return;
		}
		bVFXDisabledByLOD = false;
		if (bLeftThrusterVFX)  { UpdateThrusterVFX(false, true, bLeftThrusterVFX, LeftLocalThrusterMeshComponent, LeftRemoteThrusterMeshComponent); }    // +0xD52
		if (bRightThrusterVFX) { UpdateThrusterVFX(true, true, bRightThrusterVFX, RightLocalThrusterMeshComponent, RightRemoteThrusterMeshComponent); } // +0xD53
		if (bHandSlidingVFX)    { LeftSlidingChangedVFX(true); }  // +0xD4E, 0x145334350
		if (bNonReflected_D4F)  { RightSlidingChangedVFX(true); } // +0xD4F, 0x1453345a0
		if (bLeftSlideBrakeVFX)  { UpdateLeftSlideBrakeVFX(true); }  // +0xD49 (inlined 0x145430e80)
		if (bRightSlideBrakeVFX) { UpdateRightSlideBrakeVFX(true); } // +0xD4B
		return;
	}
	if (NumLODs > 1 && VisibleLOD >= LODAtWhichVFXAreDisabled)
	{
		bVFXDisabledByLOD = true;
		if (bRightThrusterVFX)
		{
			for (UStaticMeshComponent* Mesh : { RightLocalThrusterMeshComponent.Get(), RightRemoteThrusterMeshComponent.Get() }) // +0xC78, +0xC80
			{
				if (!IsValid(Mesh))
				{
					continue;
				}
				if (bBatchThrusterEffects)
				{
					UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(Mesh); // 0x145404900
				}
				else
				{
					Mesh->SetHiddenInGame(true);
				}
				if (!isLocalPlayer)
				{
					if (UA2VisualEffectsSubsystem* VFX = UWorld::GetSubsystem<UA2VisualEffectsSubsystem>(GetWorld()))
					{
						VFX->RemoveTrailingComponent(Mesh); // 0x1454c05c0
					}
				}
			}
		}
		if (bHandSlidingVFX)
		{
			if (UA2VisualEffectsSubsystem* VFX = UWorld::GetSubsystem<UA2VisualEffectsSubsystem>(GetWorld()))
			{
				VFX->RemoveTrailingComponent(LeftRoller); // +0x2D0
			}
		}
		if (bNonReflected_D4F)
		{
			if (UA2VisualEffectsSubsystem* VFX = UWorld::GetSubsystem<UA2VisualEffectsSubsystem>(GetWorld()))
			{
				VFX->RemoveTrailingComponent(RightRoller); // +0x2C8
			}
		}
		if (bLeftSlideBrakeSFX && !isLocalPlayerProxy)
		{
			LeftSlideBrakeSparksComponent->Deactivate(); // +0x9E8 vtable slot 89
		}
		if (bRightSlideBrakeVFX && !isLocalPlayerProxy)
		{
			RightSlideBrakeSparksComponent->Deactivate(); // +0x9F8
		}
	}
}
