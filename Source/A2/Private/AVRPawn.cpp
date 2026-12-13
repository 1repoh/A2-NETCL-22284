// @reconstructed
// NOTE: AVRPawn (A2 VR player pawn). Reconstructed from IDA: A2__AVRPawn.c (UFUNCTION thunks/impls) and virtuals/A2__AVRPawn.c (ctor + virtual slots).
// NOTE: RPC _Implementation bodies come from the game-virtual slots 271..338 (mapped via the exec thunks' vtable calls).
// NOTE: Many UA2Config-backed tuning values are stored in shipping as pointers into UA2Config's value storage (GetWorldSubsystem_UA2Config + offset);
// NOTE:   session 6 replaced the unknown config names with the shipping key globals (A2ConfigKeys::*).
// NOTE: BeginPlay prefix (progression subsystems, PushOffSpeedCurve, VFX LocalVRPawn) reconstructed offline from disasm (pedis).
// NOTE: Verified/identified (session 2): 0x1454DB9F0 = PlayControllerHaptics (APlayerController::SetHapticsByValue unless ActiveHapticEffect_<hand> is set);
// NOTE:   0x1453EE890 = IsLocalPlayerPawn (standalone || client autonomous proxy || IsLocallyControlled), NOT plain IsLocallyControlled;
// NOTE:   0x1454C93B0 = grabber init (UGrabComponent::Pawn/HandScene); BeginPlay remote-pawn branch done (+0x458 = DestroyComponent, +0x2D0 = SetActive).
// NOTE:   ITicketHolder slots 2,5,7,8,29,31,36 are now overridden directly by the Client_* UFUNCTIONs (forwarders removed).
// NOTE: Session 3 (helper #3): BeginPlay local-pawn branch + common tail done from the regenerated virtuals decomp + pedis (regrab destroy,
// NOTE:   headLocal hidden, NetEvents bridge adoption (0x1446568c0 inlined), Server_RequestWorldTime + looping timer (+0xD58 = 1.5s, 0x1455018D0),
// NOTE:   ambient PostAkEvent, 5x DetachFromComponent(KeepWorld = 0x149543BC0), "Offline Player" (Server_SetPlayerName caller 0x14534c7d0),
// NOTE:   random cosmetics (RandHelper(10)/RandHelper(1)), PlayersByWorld, offline ball sim LocalPlayer, Vivox id, SetActorTickEnabled, store inventory load).
// NOTE:   Server_AttemptTakeOwnership / Server_HitProp done (log text verified with logrec, VRPawn.cpp:9801-9848). 0x14543C900 = ownership-claim revert.
// NOTE:   ResetHandCollisions (0x145501900) done; the per-hand state it resets is modelled as FA2PawnHandContactState/FA2PawnHandAuxState (offset-named).
// NOTE: Session 4 (helper #4): UA2PhysicsSync friend wired (OnRep_Data / ApplyServerData); ApplyCosmeticMaterialData 0x1454DD5C0;
// NOTE:   GrantItemBundle 0x1454F0650; LocalEquipItemByIdInternal 0x1454F0E00 (+ wearable slot helper 0x145428250 file-static);
// NOTE:   IsCosmeticMaterialMetadataUnchanged 0x1454EFC70; RefreshOnlineInventory. Persistence write = UA2PersistenceSubsystem::SaveData
// NOTE:   (0x14543D5A0, undeclared by its owner). Ctor UA2Config keys: scratchpad\pawn4\ctor_cfg_table.tsv (applied in session 6).
// NOTE:   Movement 0x145507980 / climb 0x14550AE20: decomps in scratchpad\pawn4\j2.c.
// NOTE: Session 6 (helper #6): ctor UA2Config stores applied (85 entries, read through the shipping key globals A2ConfigKeys::* (A2ConfigSchema.h));
// NOTE:   guessed members renamed to their config keys (+0x9A0/9B8/9BC/9EC/AB8/BA0/EA8/1C89); +0x1C88 bSlidingAllowed declared.
// NOTE: Session 7 (pawn helper #7): movement update 0x145507980 = UpdateLocalMovement (wired in Tick) reconstructed with full control flow;
// NOTE:   callees done: ApplySmoothQuatTurn 0x1454FDCF0 (+0x1C51 = bSkipSmoothQuatTurn, input = TurnAxis.X), GetClimbHandLocalDistance 0x1454E5EB0,
// NOTE:   ApplySpeedDecay 0x1454E7030, IsSButtonWidget 0x1454EF940. Stubs at the time: UpdateRotation 0x1454FEB70, UpdateThrusters 0x1454FD130,
// NOTE:   UpdateBigBooster 0x1454F6150, UpdateGrabBoost 0x1454F7710, UpdateClimbing 0x1454F6C50, UpdateHandCollisions 0x1454F7FC0,
// NOTE:   UpdateHandTransforms 0x145503B30, PostMovementUpdate 0x14550C890 (current state: see the mc #40 line below). Other-class callees were
// NOTE:   open then (entity/fragments/renderer/0x1454BD4B0/0x1454BCC10/0x1454D1D90). pawn #8: the 5 tiny UGrabComponent/UA2GravityComponent bodies moved to their owners and are now
// NOTE:   member calls (IsClimbing/IsHolding/IsHoldingChannel15Object/GetHandLocation, GetGravityImpulse); AVRPawnMovementCalls keeps only
// NOTE:   AVRPawn file-local globals/helpers (deadzone 0x1495DFB18, range 0x1495DF4EC, IsSButtonWidget 0x1454EF940, inlined touch-UI buffer).
// NOTE:   0x1454e2000 = settings persistence load request (flag +0x1ED8, handles +0x1EC0/+0x1EC8, LogA2Persistence), not movement.
// NOTE: Mass fragment access goes through UA2Entity::GetEntityView 0x145425A80 / HasValidMassHandle 0x14542CE10 (pawn #8 swapped the old FMassEntityView approximation).
// NOTE: pawn #8: UpdateHandCollisions 0x1454F7FC0 PARTIAL: prologue, root-move averaging, root-hit dispatch and tail are real; the safeMoveUtil call
// NOTE:   (0x1454C1800 FSafeMoveUtil::SafeMoveUpdatedComponent, A2Types.h) and loops 1-3 were open then (all done since, see mc #50/#54/#58). New members: GetHandCollisionTransform
// NOTE:   0x1454E9D70, GetHandTransform 0x1454EA060, GetFragment{Left,Right}HandTrans[World] 0x1454EA830/EBFF0/EA890/EC050, GetCurrentHMDRotation 0x1454EA1B0;
// NOTE:   Bodies open then: HandleRootCollisionHit 0x1454EF430, UpdateSoccerChin 0x1454E0920, UpdateSoccerChinLowerBody 0x1454EE540, PostHandCollisionUpdate 0x1454E8A10.
// NOTE: pawn #9: the root move is REAL: safeMoveUtil.SafeMoveUpdatedComponent 0x1454C1800 (FSafeMoveUtil now reconstructed, FSafeMoveUtil.cpp) is
// NOTE:   called at 0x1454F9741, and the ctor binds the three move utils (Init 0x1454C9350 at 0x1454DA0EB/11D/14F). Loops 1-3 of 0x1454F7FC0 were still open then (done later),
// NOTE:   so the hand-contact correction is always zero. Entity null guards in GetCosmeticsFragment/GetTransformsFragment removed (rule 3a, cites inline).
// NOTE: pawn #10: loop 1 of 0x1454F7FC0 is REAL (per hand: sweep velocity, UpdateHandContactState 0x14550C020, contact snapshot,
// NOTE:   SweepHandCollision 0x1454F18F0 -> UpdateHandContact 0x1454EEA60, magnet side assist 0x1454F1280, paddle-release push-off
// NOTE:   0x1454E12F0 + SetVelocity, contact-normal correction into HandCorrection), so hand contact now corrects the root move.
// NOTE:   Open then (done since, mc #50/#54/#58): the sweep's sliding sub-path (FSafeMoveUtil helpers undeclared), IsHandPaddling 0x1454EDF10 and
// NOTE:   IsHandCarving 0x1454EC8F0 stubs (false), and the two AVRPlayerController velocity reads in IsHandMovingAlongSurface (zero).
// NOTE:   The push-off reads the +0x720/+0x760 velocity samplers: Init 0x1454B12C0 (ctor), writer AddSample 0x1454D1D90 (after loop 2)
// NOTE:   and reader GetAverage 0x1454ABFD0 are real, so the push-off sees real hand-move history.
// NOTE:   Per-hand blocks are now arrays HandContacts[2] / HandAux[2] with GrabReset*/FloatHistory moved inside (offset asserts here).
// NOTE: mc #40: climbed-pawn refresh in UpdateLocalMovement (UA2PlayerEntity::UpdateRemoteTransforms / ApplyRemotePawnTransform); level-editor
// NOTE:   possession 0x145502070 + EndPlay unregister (ULevelEditorMinimalSubsystem); spectator take-ownership -> USpectatorManager::TakeOwnership
// NOTE:   0x1454aa300 (added there); HandleRootCollisionHit 0x1454EF430 (OnHeadImpact pawn + renderer events); UpdateSoccerChinLowerBody 0x1454EE540
// NOTE:   + ComputeSlidingFriction 0x1454E06F0; PostHandCollisionUpdate 0x1454E8A10; the six hand samplers +0x7A0..+0x8E0 (ctor + 4 writes in
// NOTE:   UpdateLocalMovement); UpdateHandTransforms 0x145503B30 (scene part); BasicBoost bBoostEconomyEnabled / HeartCore SetExcluded writes;
// NOTE:   GetTicketManagers registry; DisableGrabbingInternal IsHolding;
// NOTE:   name tag SetNameTag; speed-lines Add/RemoveSpeedLiningComponent.
// NOTE: mc #43: UpdateThrusters 0x1454FD130, UpdateBigBooster 0x1454F6150 (+ GetFragmentHeadTransWorld 0x1454EA210), UpdateGrabBoost
// NOTE:   0x1454F7710, UpdateSoccerChin 0x1454E0920 (+ FindSoccerChinFloorHit 0x1454EC0F0) real; UpdateClimbing 0x1454F6C50 (+ DecayPushOffMomentum
// NOTE:   0x1454FE010, IsGrabbingPawn 0x1454EC890) real except ComputeGrabOffset (private) and the entity velocity getter 0x145427D90;
// NOTE:   PostMovementUpdate 0x14550C890 part 1 real, index-socket part needs UA2AnimationSubsystem 0x145371690 (undeclared). ATeamChangeActor
// NOTE:   bInteriorCheckEnabled writes (friend AVRPawn); GetTicketManagers at 0x1454E4470 / 0x145502720. Open: UpdateRotation 0x1454FEB70,
// NOTE:   IsHandPaddling / IsHandCarving (AVRPlayerController 0x145510660 / 0x145510350 undeclared), UpdateHandCollisions loops 2-3.
// NOTE:   ITicketHolder slots 11,15,16,20,21,25,32-35 overridden (thunks 0x14534b7b0..0x14534bbd0, see the ITicketHolder block).
// NOTE: mc #50: UpdateRotation 0x1454FEB70 real (all 10 rotationMode cases; + hand push helper 0x14550BC40), UpdateHandCollisions
// NOTE:   loop 2 real (+ UpdateStuckHandRecovery 0x1454EF050), UpdateClimbing ClimbGrabOffset via ComputeGrabOffset (friend AVRPawn),
// NOTE:   IsHandPaddling 0x1454EDF10 real, IsHandMovingAlongSurface controller reads wired (GetThrowVelocity / GetHandAcceleration).
// NOTE: mc #54: UpdateHandCollisions push-off / gravity section real (+ UpdateFrictionClimb 0x1454DC060, sampler GetLatest 0x1454AF330),
// NOTE:   loop 3 skeleton (grab reset, climb grace, non-sliding push-off; solver / 0x1454DC350 / 0x145440B80 / 0x1454FC780 open then),
// NOTE:   IsHandCarving 0x1454EC8F0 real.
// NOTE: mc #58: loop-3 sliding solver 0x1454fac74..0x1454fc463 real (from the disassembly; + ComputeSurfaceFrictionStrength 0x1454DCEE0),
// NOTE:   contact haptics UpdateHandContactHaptics 0x1454FC780 real (args + Perlin noise from the disassembly), palm stop
// NOTE:   UpdatePalmStop 0x1454DC350 real (+ ComputePalmStopFactor 0x1454DFEA0). The renderer call 0x145440B80 (APlayerRenderer::SetHandContact) is wired in loop 3.
#include "AVRPawn.h"
#include "A2LuauClasses.h"
#include "Engine/CollisionProfile.h"
#include "UAxHeadlessClientController.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "UA2EntityRenderer.h"
#include "APlayerRenderer.h"
#include "AA2ToolBase.h"
#include "AA2GameModeBase.h"
#include "GameFramework/PlayerState.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/WidgetInteractionComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "MassEntitySubsystem.h"
#include "MassEntityView.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "UGrabbableSocketComponent.h"
#include "UA2PlayerEntity.h"
#include "UA2GravityComponent.h"
#include "UA2HeartCoreComponent.h"
#include "UA2LODComponent.h"
#include "UA2OutOfBoundsComponent.h"
#include "UA2PlayerQuestComponent.h"
#include "UA2SoundComponent.h"
#include "UBallSpawnerComponent.h"
#include "UBasicBoostComponent.h"
#include "UNetEventsBridge.h"
#include "UNetVarsBridge.h"
#include "UHUDIndicatorComponent.h"
#include "UTeamChangeComponent.h"
#include "ATeamChangeActor.h"
#include "ADiscEntity.h"
#include "AModuleSlot.h"
#include "UModuleState.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "A2NetVarUtils.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "ATicketManager.h"
#include "AVRPlayerController.h"
#include "ASpectatorCameraManagerPawn.h"
#include "A2LoadingPlayer.h"
#include "AArenaSignUpDrone.h"
#include "USandboxStatsLuauAPI.h"
#include "UA2PhysicsSync.h"
#include "UAxTextRenderComponent.h"
#include "APartyBoxActor.h"
#include "UA2PartySubsystem.h"
#include "UA2TransitionSubsystem.h"
#include "USandboxStatsStore.h"
#include "AA2DiscInteractionDebug.h"
#include "ABallSimManager.h"
#include "UA2ItemManager.h"
#include "Kismet/KismetMathLibrary.h"
#include "AkGameplayStatics.h"
#include "AkAudioEvent.h"
#include "UA2PersistenceSubsystem.h"
#include "UA2VOIPSubsystem.h"
#include "UA2Config.h"
#include "A2ConfigSchema.h"
#include "Kismet/GameplayStatics.h"
#include "JsonObjectConverter.h"
#include "HAL/IConsoleManager.h"
#include "UServerProgression.h"
#include "UClientProgression.h"
#include "UA2VisualEffectsSubsystem.h"
#include "Curves/CurveFloat.h"
#include "UObject/Package.h"
#include "UNetEventsManager.h"
#include "UOfflineBallSimSubsystem.h"
#include "UA2StoreSubsystem.h"
#include "UA2AuthSubsystem.h"
#include "IXRTrackingSystem.h"
#include "Components/TextRenderComponent.h"
#include "UA2GameInstance.h"
#include "USpectatorManager.h"
#include "AAxPlayerState.h"
#include "ALevelEditorPawn.h"
#include "ULevelEditorMinimalSubsystem.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Engine/DataTable.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Blueprint/UserWidget.h"
#include "UA2AnimationSubsystem.h"
#include "CoreGlobals.h"

AVRPawn* AVRPawn::LocalInstance = nullptr;
AVRPawn::FOnAnyPawnArenaSlotEvent AVRPawn::OnAnyPlayerEnteredArena;
AVRPawn::FOnAnyPawnArenaSlotEvent AVRPawn::OnAnyPlayerLeftArena;

// vtable slot 62, shipping 0x1454ea900
void AVRPawn::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AVRPawn, storedName);
	DOREPLIFETIME(AVRPawn, storedNameDecoration);
	DOREPLIFETIME(AVRPawn, rightLaserActive);
	DOREPLIFETIME(AVRPawn, leftLaserActive);
	DOREPLIFETIME(AVRPawn, PlayerIndex);
	DOREPLIFETIME(AVRPawn, OwningController);
	DOREPLIFETIME(AVRPawn, GameModeSlot);
	DOREPLIFETIME(AVRPawn, SlotID);
	DOREPLIFETIME(AVRPawn, PawnCurrentTicket);
	DOREPLIFETIME(AVRPawn, bHeartCoreProxyVisible);
	DOREPLIFETIME(AVRPawn, VivoxParticipantID);
}

// ---------------------------------------------------------------------------------------------
// Constructor (shipping 0x1454d7950; uses FObjectInitializer::Get())
// ---------------------------------------------------------------------------------------------

AVRPawn::AVRPawn()
{
	// ctor 0x1454d7950 (0x307c bytes; audited 2026-12-07 from the constant stores to [rsi+X] before the first CreateDefaultSubobject):
	// every declared member's default matches (in-class initialisers in AVRPawn.h or the stores below). Stores to undeclared bytes with no
	// reader in this reconstruction: +0xCD8 1800.0, +0xCDC 4*pi, +0xCE0 9*pi, +0x1AD8 1000.0, +0x1ADC 500.0, +0x1AE0 500.0, +0x1AE4 1400.0,
	// +0x1B40 -1, +0x1B8C -1.0, +0x1C8C 0.05, +0x1C90 0.3, two 0x18-byte blocks at +0x1120/+0x1138 (11, 11, flag bit 0 cleared).
	// Reflected struct members whose shipping defaults differ from the struct defaults (they matter for the cooked CDO deltas):
	LocalFreqData.bCanHoldBall = true;             // dword +0x10E0 = 0x00010000
	LocalFreqData.headToFloorDistance = 0xFF;      // dword +0x10E4 = 0x32FF0000
	LocalFreqData.CurrentBigChinDistance = 50;
	LocalFreqData.boostPercentage = 1.0f;          // +0x1108
	SettingsAndSafetyData.AnnouncerVolume = 1.0f;  // +0x1E88
	SettingsAndSafetyData.MusicVolume = 1.0f;      // +0x1E8C
	SettingsAndSafetyData.bMuteMicrophone = false; // +0x1E90
	SettingsAndSafetyData.SoundEffectsVolume = 1.0f; // +0x1E94
	SettingsAndSafetyData.VOIPVolume = 1.0f;       // +0x1E98
	SpeedLinesProperties.AccumulatedVelocity = 0.f;                          // +0x1EE0
	SpeedLinesProperties.AccumulatedVelocityLossInterpolationSpeed = 225.0f; // +0x1EE4
	SpeedLinesProperties.AccumulatedVelocityMaximum = 400.0f;                // +0x1EE8
	SpeedLinesProperties.CircleLocationRadius = 50.0f;                       // +0x1EEC
	SpeedLinesProperties.FastLinesSpawnPeriod = 0.1f;                        // +0x1EF0
	SpeedLinesProperties.LifeSpanRange = FVector2D((double)0.3f, (double)0.4f); // +0x1F28
	SpeedLinesProperties.LinesSpawnPeriod = 0.2f;                            // +0x1F38
	SpeedLinesProperties.MinimumVelocityForSpeedLines = 600.0f;              // +0x1F3C
	SpeedLinesProperties.ScaleRange = FVector2D(6.0, 12.0);                  // +0x1F40
	SpeedLinesProperties.Scale = FVector2D((double)6.4f, (double)0.09f);     // +0x1F50
	SpeedLinesProperties.TargetDistance = 100.0f;                            // +0x1F80
	SpeedLinesProperties.VelocityForLines = 950.0f;                          // +0x1F88
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	NetUpdateFrequency = 45.0f;
	NetCullDistanceSquared = 10000000000.0f;
	// 0x14351E480: bit 0x10 at +0x60 + push-model dirty of AActor replication index 0 (bReplicateMovement) = SetReplicatingMovement.
	SetReplicatingMovement(false);
	bOnlyRelevantToOwner = false;

	// reflected defaults (ctor constant stores)
	LeftUITouchingBufferMaxDistanceIn = 4.0f;
	RightUITouchingBufferMaxDistanceIn = 4.0f;
	TouchUIBufferCancelDistance = 20.0f;
	originalSmallThrusterBeginStrength = 400.0f;
	chargeBoostHapticFactor = 0.3f;
	PreviousBrakeStrength = 700.0f;
	defaultRotationMode = (ERotationMode)9;
	rotationMode = (ERotationMode)9;
	smoothTurnSpeed = 300.0f;
	SmoothQuatTurnSpeed = 5.0f;
	ReorientTurnSpeedDampener = 0.001f;
	manualReorientScale = 0.35f;
	smoothReorientationSpeed = 300.0f;
	// 0x1454d7fc3..0x1454d7ff6: +0xA30 0.3, qword +0xA34 = 0x40A00000 (LerpIn 5.0, LerpOut 0), +0xA3C 10.0, +0xA40 0.5, +0xA44 0.05,
	// +0xA48 = r13b (zero register).
	HandReorientationParams.ReorientationScale = 0.3f;
	HandReorientationParams.LerpIn = 5.0f;
	HandReorientationParams.LerpOut = 0.0f;
	HandReorientationParams.LerpOutRangeDegrees = 10.0f;
	HandReorientationParams.MinHorizontalSwimHandSpeed = 0.5f;
	HandReorientationParams.LingerTime = 0.05f;
	HandReorientationParams.bRequireSurfaceContact = false;
	bEnableSoccerChin = true;
	grabBoostHandVelForActive = 300.0f;
	grabBoostVelClamp = 350.0f;
	grabBoostLoseForwardVel = 0.7f;
	grabBoostDrainImpulsedStrengthRate = 10.0f;
	grabBoostClampIncrease = 200.0f;
	grabBoostSpeedLimit = 1000.0f;
	bDebugBoostEnabled = true; // shipping stores WORD 0x0100 at +0xC40 (bDoDebugMovement = false, +0xC41 = true)
	shouldClampSpeedOnGrabbed = true;
	clampSpeedOnGrabbed = 1000.0f;
	MaxPawnSpeed = -1.0f;
	highFiveMinSpeed = 15.0f;
	highFiveMaxEffectSpeed = 30.0f;
	highFiveDelay = 0.75f;
	QueuedRotationMode = (ERotationMode)9; // shipping stores WORD 0x0900 at +0x1C20
	PlayerIndex = 1;
	PawnCurrentTicket = -1;
	bRandomizeColors = true;   // shipping stores WORD 0x0101 at +0x1E58
	bRandomizeLogoAtlas = true; // +0x1E59 (high byte of that WORD)
	grabBoostMaxCharges = 2;    // +0xAC4 (0x1454d7950 constant store)
	bHeartCoreProxyVisible = true;
	bSlidingAllowed = true; // shipping byte +0x1C88 = 1

	// UA2Config values (85 stores in the shipping ctor: pointers into the value block, or value copies)
	MaxThrusterSpeed = *A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::maxThrusterSpeed); // +0x9A0, offset global 0x149C54D58
	CfgMaxBigBoosterSpeed = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::maxBigBoosterSpeed); // +0x9A8, offset global 0x149C54D54
	SmallThrusterBeginStrength = *A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::smallThrusterBeginStrength); // +0x9B0, offset global 0x149C54D3C
	SmallThrusterEndStrength = *A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::smallThrusterEndStrength); // +0x9B8, offset global 0x149C54D40
	SmallThrusterDeAccelAngleStartCos = FMath::Cos(FMath::DegreesToRadians(*A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::smallThrusterDeAccelAngleStart))); // +0x9BC, offset global 0x149C54D34 (shipping cosf(deg * 0.017453292))
	CfgSmallThrusterDeAccelMaxStrength = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::smallThrusterDeAccelMaxStrength); // +0x9C0, offset global 0x149C54D38
	CfgSmallThrusterBeginSpeedFalloff = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::smallThrusterBeginSpeedFalloff); // +0x9C8, offset global 0x149C54D44
	CfgSmallThrusterEndSpeedFalloff = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::smallThrusterEndSpeedFalloff); // +0x9D0, offset global 0x149C54D48
	CfgBigBoosterStrength = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::bigBoosterStrength); // +0x9D8, offset global 0x149C54D4C
	CfgChargeBoostStrength = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::chargeBoostStrength); // +0x9E0, offset global 0x149C54D50
	BrakeStrength = *A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::brakeStrength); // +0x9EC, offset global 0x149C54D1C
	CfgHighSpeedBrakeStrength = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::highSpeedBrakeStrength); // +0x9F0, offset global 0x149C54D20
	CfgBrakeHighSpeedThreshold = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::brakeHighSpeedThreshold); // +0x9F8, offset global 0x149C54D24
	CfgPushOffAlwaysAdds = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::pushOffAlwaysAdds); // +0xA08, offset global 0x149C54D28
	CfgPushOffMomentumProjects = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::pushOffMomentumProjects); // +0xA10, offset global 0x149C54D2C
	CfgHeadBounceRestitution = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::headBounceRestitution); // +0xA50, offset global 0x149C54E0C
	CfgHeadBounceFriction = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::headBounceFriction); // +0xA58, offset global 0x149C54E10
	CfgPushOffWindowInSecs = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::pushOffWindowInSecs); // +0xA68, offset global 0x149C54E14
	CfgInitialPushOffMaxSpeedDelta = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::initialPushOffMaxSpeedDelta); // +0xA70, offset global 0x149C54E18
	CfgEnableChargeBoost = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableChargeBoost); // +0xA78, offset global 0x149C54D94
	CfgChargeBoostStunnerDuration = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::chargeBoostStunnerDuration); // +0xA80, offset global 0x149C54D98
	CfgEnableThrustersCausesDeAccel = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableThrustersCausesDeAccel); // +0xA88, offset global 0x149C54D68
	CfgEnableThrustersCancelGravity = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableThrustersCancelGravity); // +0xA90, offset global 0x149C54D6C
	CfgEnableUpDirThrustersCancelGravity = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableUpDirThrustersCancelGravity); // +0xA98, offset global 0x149C54D70
	CfgEnableThrustersFixedVerticalAccel = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableThrustersFixedVerticalAccel); // +0xAA0, offset global 0x149C54D74
	CfgEnableBoost = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableBoost); // +0xAB0, offset global 0x149C54D78
	bEnableBrake = *A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableBrake); // +0xAB8, offset global 0x149C54D7C
	CfgEnableHockeyStop = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableHockeyStop); // +0xB60, offset global 0x149C54DA4
	CfgEnablePalmStop = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enablePalmStop); // +0xB68, offset global 0x149C54DA8
	CfgEnablePalmCollisionOffset = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enablePalmCollisionOffset); // +0xB70, offset global 0x149C54DAC
	CfgPalmStopActivatesOnPaddle = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::palmStopActivatesOnPaddle); // +0xB78, offset global 0x149C54DB0
	CfgEnableEasyPaddleSpeedGain = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableEasyPaddleSpeedGain); // +0xB80, offset global 0x149C54DB4
	CfgGrabIncreasesFriction = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::grabIncreasesFriction); // +0xB88, offset global 0x149C54DB8
	CfgEnableMagnetHands = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableMagnetHands); // +0xB90, offset global 0x149C54DBC
	CfgSlidingRechargesBoost = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::slidingRechargesBoost); // +0xB98, offset global 0x149C54E80
	CfgSpeedLines = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::speedLines); // +0xBA0, offset global 0x149C54E7C
	CfgPushOffRechargesBoost = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::pushOffRechargesBoost); // +0xBA8, offset global 0x149C54E84
	CfgPushOffRechargeBoostRate = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::pushOffRechargeBoostRate); // +0xBB0, offset global 0x149C54E8C
	CfgDoTackleballSpeedDecay = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::doTackleballSpeedDecay); // +0xBB8, offset global 0x149C54E90
	CfgDoSpeedDecay = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::doSpeedDecay); // +0xBC0, offset global 0x149C54E94
	CfgSlidingPreventsDecay = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::slidingPreventsDecay); // +0xBC8, offset global 0x149C54E98
	CfgTimeToStartDecay = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::timeToStartDecay); // +0xBD0, offset global 0x149C54E9C
	CfgSpeedDecayStart = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::speedDecayStart); // +0xBD8, offset global 0x149C54EA0
	CfgSpeedDecayEnd = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::speedDecayEnd); // +0xBE0, offset global 0x149C54EA4
	CfgSpeedDecayStartRate = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::speedDecayStartRate); // +0xBE8, offset global 0x149C54EA8
	CfgSpeedDecayEndRate = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::speedDecayEndRate); // +0xBF0, offset global 0x149C54EAC
	CfgBigBoosterOnHand = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::bigBoosterOnHand); // +0xC00, offset global 0x149C54D60
	CfgDiscInteractionDebug = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::discInteractionDebug); // +0xC08, offset global 0x149C54EB0
	CfgClientPredictedHits = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::clientPredictedHits); // +0xC10, offset global 0x149C54EB4
	CfgBigChinDistance = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::bigChinDistance); // +0xC18, offset global 0x149C54EB8
	CfgEnableStaticGrabbing = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableStaticGrabbing); // +0xC68, offset global 0x149C54D84
	CfgEnableEdgeOnlyStaticGrabbing = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableEdgeOnlyStaticGrabbing); // +0xC70, offset global 0x149C54D88
	CfgEnablePunch = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enablePunch); // +0xC78, offset global 0x149C54D8C
	CfgEnableHandPropBounce = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableHandPropBounce); // +0xC80, offset global 0x149C54D90
	CfgMagnetBallUsesGrip = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::magnetBallUsesGrip); // +0xC88, offset global 0x149C54EC0
	CfgCanHold = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::canHold); // +0xC90, offset global 0x149C54F34
	CfgEnableMagnetBall = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableMagnetBall); // +0xC98, offset global 0x149C54EBC
	CfgMagnetBallStrength = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::magnetBallStrength); // +0xCA0, offset global 0x149C54EC4
	CfgEnableBallControlHandling = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableBallControlHandling); // +0xCA8, offset global 0x149C54DC0
	CfgEnableBallPaddleHandling = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableBallPaddleHandling); // +0xCB0, offset global 0x149C54DC8
	CfgEnableBallPhysicsHandling = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableBallPhysicsHandling); // +0xCB8, offset global 0x149C54DC4
	CfgEnableBallDragAfterHit = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableBallDragAfterHit); // +0xCC0, offset global 0x149C54DE0
	CfgEnableBallDragAlwaysOn = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableBallDragAlwaysOn); // +0xCC8, offset global 0x149C54DE4
	CfgEnableBallDragSpinBounces = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableBallDragSpinBounces); // +0xCD0, offset global 0x149C54DE8
	CfgCanMagnetHandStopAnySurface = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::canMagnetHandStopAnySurface); // +0xCE8, offset global 0x149C54ECC
	CfgCanTackleInitiator = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::canTackleInitiator); // +0xCF0, offset global 0x149C54E5C
	CfgEnableLaserPointers = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableLaserPointers); // +0xD28, offset global 0x149C54E3C
	CfgPushOffMomentumGainCooldown = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::pushOffMomentumGainCooldown); // +0xE78, offset global 0x149C54E1C
	CfgPushOffMomentumBounce = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::pushOffMomentumBounce); // +0xE80, offset global 0x149C54E20
	CfgSlideOnlyChecksImpactAngle = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::slideOnlyChecksImpactAngle); // +0xE90, offset global 0x149C54E4C
	CfgTransferMomentumOnGrab = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::transferMomentumOnGrab); // +0xE98, offset global 0x149C54E48
	CfgTransferMomentumStrength = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::transferMomentumStrength); // +0xEA0, offset global 0x149C54E60
	CfgStunOnTackle = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::stunOnTackle); // +0xEA8, offset global 0x149C54E50
	CfgStunSelfOnTackle = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::stunSelfOnTackle); // +0xEB0, offset global 0x149C54E54
	CfgTackleEnemyTeamOnly = A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::tackleEnemyTeamOnly); // +0xEB8, offset global 0x149C54E58
	CfgTackleMinSpeed = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::tackleMinSpeed); // +0xEC0, offset global 0x149C54E64
	CfgTackleMinDropSpeed = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::tackleMinDropSpeed); // +0xEC8, offset global 0x149C54E68
	CfgMinVelForSlide = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::minVelForSlide); // +0x11E0, offset global 0x149C54E28
	CfgHandsNoSlideImpactAngle = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::handsNoSlideImpactAngle); // +0x11E8, offset global 0x149C54E24
	CfgSlidingNormalForceMin = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::slidingNormalForceMin); // +0x11F0, offset global 0x149C54E2C
	CfgSlidingNormalForceMax = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::slidingNormalForceMax); // +0x11F8, offset global 0x149C54E30
	CfgSlidingFrictionStrength = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::slidingFrictionStrength); // +0x1200, offset global 0x149C54E34
	CfgTackleDisableGrabTime = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::tackleDisableGrabTime); // +0x1C68, offset global 0x149C54E6C
	CfgTackleAnchorTackleSpeed = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::tackleAnchorTackleSpeed); // +0x1C70, offset global 0x149C54E70
	bEnableThrusters = *A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableThrusters); // +0x1C89, offset global 0x149C54D64

	// root sphere
	rootCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	rootCollision->InitSphereRadius(10.0f);
	// ACharacter-capsule pattern (0x1454d7c..): vtable +0x738 SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName (global
	// 0x149A00660 = NAME_Pawn), true); byte +0x283 = CanCharacterStepUpOn = ECB_No; 0x1437F10E0 SetShouldUpdatePhysicsVolume(true);
	// 0x1437279B0 SetCanEverAffectNavigation(false).
	rootCollision->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName, true);
	rootCollision->CanCharacterStepUpOn = ECB_No;
	rootCollision->SetShouldUpdatePhysicsVolume(true);
	rootCollision->SetCanEverAffectNavigation(false);
	RootComponent = rootCollision;

	// Head / hands: bit 0x20 at +0x191 = bUseAttachParentBound (next to bShouldUpdatePhysicsVolume 0x04, the bit 0x1437F10E0 writes).
	headLocal = CreateDefaultSubobject<USceneComponent>(TEXT("Head"));
	headLocal->bUseAttachParentBound = true;
	headLocal->SetupAttachment(rootCollision);
	LeftHandLocal = CreateDefaultSubobject<USceneComponent>(TEXT("LeftHand"));
	LeftHandLocal->bUseAttachParentBound = true;
	LeftHandLocal->SetupAttachment(rootCollision);
	RightHandLocal = CreateDefaultSubobject<USceneComponent>(TEXT("RightHand"));
	RightHandLocal->bUseAttachParentBound = true;
	RightHandLocal->SetupAttachment(rootCollision);

	// Hand spheres: radius = .rdata constant 0x1495DFA98 (3.65f); Pawn profile; SetGenerateOverlapEvents(false) (0x1437A72B0); bit 0x40 at
	// +0x25A = bReturnMaterialOnMove (two bits after bGenerateOverlapEvents 0x08); CanCharacterStepUpOn = ECB_No; physics volume / nav as root.
	// Shipping order differs per hand (left sets bReturnMaterialOnMove before CanCharacterStepUpOn); the end state is the same.
	rightHandCollision = CreateDefaultSubobject<USphereComponent>(TEXT("RightHandCollision"));
	rightHandCollision->InitSphereRadius(3.65f);
	rightHandCollision->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName, true);
	rightHandCollision->SetGenerateOverlapEvents(false);
	rightHandCollision->CanCharacterStepUpOn = ECB_No;
	rightHandCollision->SetShouldUpdatePhysicsVolume(true);
	rightHandCollision->SetCanEverAffectNavigation(false);
	rightHandCollision->bReturnMaterialOnMove = true;
	rightHandCollision->OnComponentBeginOverlap.AddDynamic(this, &AVRPawn::OnRightHandBeginOverlap);
	leftHandCollision = CreateDefaultSubobject<USphereComponent>(TEXT("LeftHandCollision"));
	leftHandCollision->InitSphereRadius(3.65f);
	leftHandCollision->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName, true);
	leftHandCollision->SetGenerateOverlapEvents(false);
	leftHandCollision->bReturnMaterialOnMove = true;
	leftHandCollision->CanCharacterStepUpOn = ECB_No;
	leftHandCollision->SetShouldUpdatePhysicsVolume(true);
	leftHandCollision->SetCanEverAffectNavigation(false);
	leftHandCollision->OnComponentBeginOverlap.AddDynamic(this, &AVRPawn::OnLeftHandBeginOverlap);

	// UI spheres: SetGenerateOverlapEvents(true) (0x1437A72B0) on all four; the hover pair also SetAutoActivate(false)
	// (UActorComponent vtable +0x2E0) after attaching.
	RightUICollision = CreateDefaultSubobject<USphereComponent>(TEXT("Right UI Collision"));
	RightUICollision->InitSphereRadius(2.35f);
	RightUICollision->SetCollisionProfileName(FName(TEXT("OverlapOnlyUI")), true);
	RightUICollision->SetGenerateOverlapEvents(true);
	RightUICollision->SetupAttachment(rootCollision);
	LeftUICollision = CreateDefaultSubobject<USphereComponent>(TEXT("Left UI Collision"));
	LeftUICollision->InitSphereRadius(2.35f);
	LeftUICollision->SetCollisionProfileName(FName(TEXT("OverlapOnlyUI")), true);
	LeftUICollision->SetGenerateOverlapEvents(true);
	LeftUICollision->SetupAttachment(rootCollision);
	RightUIHoverCollision = CreateDefaultSubobject<USphereComponent>(TEXT("Right UI Hover Collision"));
	RightUIHoverCollision->InitSphereRadius(5.0f);
	RightUIHoverCollision->SetCollisionProfileName(FName(TEXT("OverlapOnlyUI")), true);
	RightUIHoverCollision->SetGenerateOverlapEvents(true);
	RightUIHoverCollision->SetupAttachment(rootCollision);
	RightUIHoverCollision->SetAutoActivate(false);
	LeftUIHoverCollision = CreateDefaultSubobject<USphereComponent>(TEXT("Left UI Hover Collision"));
	LeftUIHoverCollision->InitSphereRadius(5.0f);
	LeftUIHoverCollision->SetCollisionProfileName(FName(TEXT("OverlapOnlyUI")), true);
	LeftUIHoverCollision->SetGenerateOverlapEvents(true);
	LeftUIHoverCollision->SetupAttachment(rootCollision);
	LeftUIHoverCollision->SetAutoActivate(false);

	WidgetInteractionComponentL = CreateDefaultSubobject<UWidgetInteractionComponent>(TEXT("LeftWidgetInteractionComponent"));
	WidgetInteractionComponentL->SetupAttachment(LeftUICollision);
	WidgetInteractionComponentL->bShowDebug = false; // shipping byte +0x260 = 0
	WidgetInteractionComponentL->SetAutoActivate(false); // vtable +0x2E0
	WidgetInteractionComponentR = CreateDefaultSubobject<UWidgetInteractionComponent>(TEXT("RightWidgetInteractionComponent"));
	WidgetInteractionComponentR->SetupAttachment(RightUICollision);
	WidgetInteractionComponentR->bShowDebug = false;
	WidgetInteractionComponentR->SetAutoActivate(false);

	regrabHeadCollision = CreateDefaultSubobject<USphereComponent>(TEXT("RegrabHeadCollision"));
	regrabHeadCollision->SetupAttachment(rootCollision);
	regrabHeadCollision->SetGenerateOverlapEvents(false); // 0x1437A72B0
	regrabGrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>(TEXT("RegrabGrabbableComponent"));
	regrabGrabbableComponent->SetupAttachment(regrabHeadCollision);
	regrabGrabbableComponent->bIsClimbable = true;

	LeftGrabber = CreateDefaultSubobject<UGrabComponent>(TEXT("LeftGrabber"));
	RightGrabber = CreateDefaultSubobject<UGrabComponent>(TEXT("RightGrabber"));
	VelocitySampler720.Init(10); // 0x1454B12C0 at 0x1454d9c98
	VelocitySampler760.Init(10); // 0x1454d9ca7
	for (int32 Hand = 0; Hand < 2; ++Hand) // loop 0x1454d9cb0 (r15 = this + 0x7A0, += 0x40)
	{
		HandWorldVelocitySamplers[Hand].Init(10);    // r15 + 0x80
		HandRelativeVelocitySamplers[Hand].Init(10); // r15
		HandPalmVelocitySamplers[Hand].Init(10);     // r15 + 0x100
	}

	heartBallSpawner = CreateDefaultSubobject<UBallSpawnerComponent>(TEXT("HeartBallSpawner"));
	heartBallSpawner->SetupAttachment(rootCollision);
	HeartCoreComponent = CreateDefaultSubobject<UA2HeartCoreComponent>(TEXT("HeartCore"));
	HeartCoreComponent->SetupAttachment(rootCollision);
	HeartCoreSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("HeartCoreSound"));
	HeartCoreSoundComponent->SetupAttachment(HeartCoreComponent);
	HeartCoreComponent->SoundComponent = HeartCoreSoundComponent;

	GravityComponent = CreateDefaultSubobject<UA2GravityComponent>(TEXT("Gravity"));
	netVarsBridge = CreateDefaultSubobject<UNetVarsBridge>(TEXT("NetVarsBridge"));
	netEventsBridge = CreateDefaultSubobject<UNetEventsBridge>(TEXT("Net Events Bridge"));
	BoostComponent = CreateDefaultSubobject<UBasicBoostComponent>(TEXT("BoostComponent"));
	entity = CreateDefaultSubobject<UA2PlayerEntity>(TEXT("Entity"));
	OutOfBoundsComponent = CreateDefaultSubobject<UA2OutOfBoundsComponent>(TEXT("OutOfBoundsComponent"));
	WidgetInteractionComponent = CreateDefaultSubobject<UWidgetInteractionComponent>(TEXT("WidgetInteractionComponent"));
	WidgetInteractionComponent->SetupAttachment(rootCollision);
	WidgetInteractionComponent->bShowDebug = false;
	WidgetInteractionComponent->SetAutoActivate(false); // vtable +0x2E0
	InteractionCursorRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Interaction Cursor"));
	InteractionCursorRoot->SetupAttachment(WidgetInteractionComponent);
	// 0x1454DA0EB / 0x1454DA11D / 0x1454DA14F: FSafeMoveUtil::Init(MOVECOMP_NoFlags, component) (edx = 0)
	safeMoveUtil.Init(MOVECOMP_NoFlags, rootCollision);
	leftHandMoveUtil.Init(MOVECOMP_NoFlags, leftHandCollision);
	rightHandMoveUtil.Init(MOVECOMP_NoFlags, rightHandCollision);

	PushOffMomentum = FVector::ZeroVector;
	PawnVelocity = FVector::ZeroVector;
	// +0xCF8 / +0xCFC = .rdata constant 0x1495DFAAC (6600.0f)
	FrictionClimbFrictionStrength = 6600.0f;
	FrictionClimbGripFrictionStrength = 6600.0f;
	StrongFrictionClimbImpactSurfaceAngleThreshold = -0.70710677f;
	WeakFrictionClimbImpactSurfaceAngleThreshold = -0.25881907f;
	FrictionClimbTimeLimitStrong = 0.25f;
	FrictionClimbTimeLimitWeakening = 1.0f;
	FrictionClimbSlipDuration = 1.0f;

	ambientSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("ambientSoundComponent"));
	ambientSoundComponent->SetupAttachment(headLocal);
	UA2SoundComponent::RegisterWwiseGameObject(ambientSoundComponent, "VRPawn_ambientSoundComponent"); // 0x1451f7410, vtable +0x210

	static ConstructorHelpers::FObjectFinder<UAkAudioEvent> AmbienceEvent(TEXT("/Script/AkAudio.AkAudioEvent'/Game/WwiseAudio/Events/Environmental_Events/Play_Main2DAmbience.Play_Main2DAmbience'"));
	playAmbienceSoundEvent = AmbienceEvent.Object;
	static ConstructorHelpers::FObjectFinder<UAkAudioEvent> UIGripBrokenEvent(TEXT("/Script/AkAudio.AkAudioEvent'/Game/WwiseAudio/Events/UI_Events/Play_UI_GripBroken.Play_UI_GripBroken'"));
	playUIGripBrokenEvent = UIGripBrokenEvent.Object;
	static ConstructorHelpers::FObjectFinder<UAkAudioEvent> SFXGripBrokenEvent(TEXT("/Script/AkAudio.AkAudioEvent'/Game/WwiseAudio/Events/Player_Locomotion_Events/Play_Player_GripBroken.Play_Player_GripBroken'"));
	playSFXGripBrokenEvent = SFXGripBrokenEvent.Object;

	LODComponent = CreateDefaultSubobject<UA2LODComponent>(TEXT("LODComponent"));
	LODComponent->bManualLOD = true; // shipping byte +0xA8 = 1
	LeftHandRechargeSoundAK = CreateDefaultSubobject<UA2SoundComponent>(TEXT("LeftHandRechargeSoundAK"));
	LeftHandRechargeSoundAK->SetupAttachment(LeftHandLocal);
	LeftHandRechargeSoundAK->bAutoActivate = false; // bit 0x04 at +0x92 (the bit UActorComponent::SetAutoActivate writes), inline clear
	RightHandRechargeSoundAK = CreateDefaultSubobject<UA2SoundComponent>(TEXT("RightHandRechargeSoundAK"));
	RightHandRechargeSoundAK->SetupAttachment(RightHandLocal);
	RightHandRechargeSoundAK->bAutoActivate = false;

	if (IConsoleManager::Get().FindConsoleObject(TEXT("a2.DoDebugDiscMovement")) == nullptr)
	{
		// Lambda delegate (instance vtable 0x148577B80) capturing this; its Execute (slot 11, 0x1454e8060) calls 0x14534C260 = the UHT
		// caller of Server_DoDebugDiscMovement (FindFunctionChecked + ProcessEvent).
		IConsoleManager::Get().RegisterConsoleCommand(TEXT("a2.DoDebugDiscMovement"), TEXT("simulates random disc movement for prediction testing (disabled in shipping)"),
			FConsoleCommandDelegate::CreateLambda([this]() { Server_DoDebugDiscMovement(); }), ECVF_Default);
	}

	PlayerQuestComponent = CreateDefaultSubobject<UA2PlayerQuestComponent>(TEXT("PlayerQuestComponent"));

	// ItemSlots: 20 empty slots
	for (int32 Index = 0; Index < 20; ++Index)
	{
		ItemSlots.Slots.Add(NAME_None);
	}
}

// shipping log category byte_1496D89F8 = LogTemp

TMap<int32, AVRPawn*> AVRPawn::LocalPawnByWorld;
TMap<int32, TMap<int32, AVRPawn*>> AVRPawn::PlayersByWorld;

// shipping: inlined in every static lookup (GetPlayer, GetPlayerByID, GetLocalInstanceWithWorld, ...)
int32 AVRPawn::GetWorldInstanceKey(const UWorld* World)
{
	if (World != nullptr && World->WorldType != EWorldType::Editor)
	{
		if (World->WorldType == EWorldType::EditorPreview)
		{
			return -11;
		}
		// shipping reads World->OwningGameInstance->WorldContext directly
		const UGameInstance* GameInstance = World->GetGameInstance();
		const FWorldContext* Context = GameInstance ? GameInstance->GetWorldContext() : nullptr;
		if (Context != nullptr)
		{
			switch (Context->WorldType)
			{
			case EWorldType::Game:
				return -2;
			case EWorldType::Editor:
				return -1;
			case EWorldType::PIE:
				return Context->PIEInstance;
			default:
				break;
			}
		}
	}
	return -10;
}

// shipping FTeamColor ctor 0x14469A890 called with these constants
FTeamColor AVRPawn::MakeNoPreferenceTeamColor()
{
	FTeamColor Color;
	Color.Primary = FColor(0x61, 0x69, 0x7F, 0xFF);
	Color.Secondary = FColor(0x05, 0x05, 0x06, 0xFF);
	Color.TeamLogoIndex = 0;
	Color.TeamName = FName("NoPreference");
	Color.TeamRowId = NAME_None;
	return Color;
}

// shipping: sub_145425A80(entity) builds an entity view, sub_144754EA0(view, FA2PlayerCosmeticsFragment::StaticStruct()) returns the fragment
FA2PlayerCosmeticsFragment* AVRPawn::GetCosmeticsFragment() const
{
	// entity->GetEntityView() 0x145425A80 + GetFragmentData 0x144754EA0 (StaticStruct 0x1452EA4C0), inlined in shipping with no null
	// check (0x1454E9990 derefs straight through). Callers that guard do it themselves (0x1454EB150, 0x1454EAED0). pawn #9: guard removed.
	return &entity->GetEntityView().GetFragmentData<FA2PlayerCosmeticsFragment>();
}

// shipping sub_1454EB150 (31 callers)
int8 AVRPawn::GetTeamIndexInternal() const
{
	GetWorld();
	if (entity == nullptr)
	{
		return -1;
	}
	const FA2PlayerCosmeticsFragment* Fragment = GetCosmeticsFragment();
	int8 Result = Fragment->TeamIndex; // +0x08 read directly at 0x1454EB191 (no fragment null check)
	if (Result == -1 && CurrentTeamIndex != -1)
	{
		return CurrentTeamIndex;
	}
	return Result;
}

// shipping sub_1454E71C0
void AVRPawn::DisableGrabbingInternal(float Time)
{
	GrabDisabledTimer = FMath::Max(Time, GrabDisabledTimer);
	// IsHolding 0x1454B31A0, then the ForceRelease impl 0x1454ABEB0 (dl = 0, r8b = 1); no null checks on the two grabbers.
	if (LeftGrabber->IsHolding())
	{
		LeftGrabber->ForceRelease(false, true);
	}
	if (RightGrabber->IsHolding())
	{
		RightGrabber->ForceRelease(false, true);
	}
	if (CurrentClimber != nullptr)
	{
		CurrentClimber->ForceRelease(false, true);
	}
	RegrabCooldown = RegrabCooldownDefault;
	HandContacts[0].bGrabResetPending = true;            // +0x14A8
	HandContacts[0].GrabResetVector = FVector::ZeroVector; // +0x1490
	HandContacts[1].bGrabResetPending = true;            // +0x1728
	HandContacts[1].GrabResetVector = FVector::ZeroVector; // +0x1710
}

// native thunk 0x14534d450
// impl 0x1454dbc20
void AVRPawn::AddImpulse(const FVector& move, bool bAddToPushOffMomentum)
{
	PendingImpulse += move;
	if (bAddToPushOffMomentum && PushOffTimer > 0.f)
	{
		PushOffMomentum += move;
		PushOffTimer = 0.f;
	}
}

// native thunk 0x14534d6b0
// impl 0x1454dc010
void AVRPawn::AddTicketSystemCooldown(float seconds)
{
	const float Time = (float)GetWorld()->TimeSeconds + seconds;
	waitCheckTime = Time;
	waitRequestTime = Time;
}

// native thunk 0x14534d730
// impl 0x1454dd7a0
void AVRPawn::AttemptTakeOwnershipProp(AActor* actor, AActor* previousOwner, double lastSeenTimestamp, bool isHolding, bool isLeftHandHolding)
{
	Server_AttemptTakeOwnership(actor, previousOwner, lastSeenTimestamp, isHolding, isLeftHandHolding, GetWorld()->TimeSeconds + ServerTimeOffset);
}

// native thunk 0x14534dc10
// impl sub_1454E08C0
void AVRPawn::ChangeCollisionType(FName newType)
{
	rootCollision->SetCollisionProfileName(newType, true);
	rightHandCollision->SetCollisionProfileName(newType, true);
	leftHandCollision->SetCollisionProfileName(newType, true);
}

// native thunk 0x14534dca0
// impl 0x1454e17e0
void AVRPawn::ClearTeam()
{
	if (this != nullptr)
	{
		const FTeamColor NoPreference = MakeNoPreferenceTeamColor();
		CurrentTeamIndex = -1;
		if (entity != nullptr)
		{
			// 0x1454401E0 = UA2PlayerEntity::SetCurrentColor (local fragment write + Server_SetCurrentColor)
			entity->SetCurrentColor(NoPreference, -1);
		}
		OnClientCosmeticsCustomizationUpdated.Broadcast();
	}
}

// native thunk 0x14534dcc0
// impl 0x1454e18b0
bool AVRPawn::ClientEquipItemById(FName InItemId, EA2ItemSlot InItemSlot)
{
	if (!LocalEquipItemByIdInternal(InItemId, InItemSlot)) // shipping sub_1454F0E00
	{
		return false;
	}
	// 0x145440270 = UA2PlayerEntity::SetEquippedItems (local fragment write + Server_SetEquippedItems)
	entity->SetEquippedItems(ItemSlots.Slots);
	return true;
}

static UDataTable* GetPawnItemCatalogTable(const UWorld* World);
static int32 GetWearableSlotSockets(const FA2ItemWearableMetadata& Wearable, TArray<FA2ItemWearableSlotToSocket>& OutSlotSockets);

// shipping sub_1454F0E00
bool AVRPawn::LocalEquipItemByIdInternal(FName InItemId, EA2ItemSlot InItemSlot)
{
	bool bEquipped = false;
	FA2ItemState* State = ItemCatalog.Catalog.Find(InItemId); // sub_1454EA300
	if (State == nullptr)
	{
		return false;
	}
	if (!State->SupportedSlots.Contains(InItemSlot)) // sub_145430BF0
	{
		return false;
	}
	// shipping sub_145424AA0: GetWorld() -> item catalog table -> FindRow<FA2CatalogItemMetadata>(InItemId, TEXT(""), false)
	UDataTable* CatalogTable = GetPawnItemCatalogTable(GetWorld());
	const FA2CatalogItemMetadata* CatalogItem = CatalogTable ? CatalogTable->FindRow<FA2CatalogItemMetadata>(InItemId, TEXT(""), false) : nullptr;
	if (CatalogItem == nullptr)
	{
		return false;
	}
	// shipping sub_145407E50 == FDataTableRowHandle::GetRow<FA2ItemMetadataBase>
	const FA2ItemMetadataBase* ItemMetadata = CatalogItem->ItemMetadataHandle.TableRowHandle.GetRow<FA2ItemMetadataBase>(TEXT(""));
	if (ItemMetadata == nullptr)
	{
		return false;
	}
	// unequip whatever is in the slot (sub_1454F11B0), put the item there, mark it equipped (sub_145440260)
	auto EquipInSlot = [this, State, InItemId, &bEquipped](EA2ItemSlot Slot)
	{
		LocalUnequipItemById(ItemSlots.Slots[(uint8)Slot]);
		ItemSlots.Slots[(uint8)Slot] = InItemId;
		State->bIsEquipped = true;
		bEquipped = true;
	};
	switch (ItemMetadata->ItemType)
	{
	case EA2ItemType::Color:
	case EA2ItemType::Team:
		EquipInSlot(InItemSlot);
		break;
	case EA2ItemType::ColorPalette:
		EquipInSlot(EA2ItemSlot::ColorPalette);
		break;
	case EA2ItemType::ColorPreset:
		EquipInSlot(EA2ItemSlot::ColorPreset);
		break;
	case EA2ItemType::ChassisType:
		EquipInSlot(EA2ItemSlot::Chassis);
		break;
	case EA2ItemType::ChassisPattern:
		EquipInSlot(EA2ItemSlot::ChassisPattern);
		break;
	case EA2ItemType::ChassisEyes:
		EquipInSlot(EA2ItemSlot::ChassisEyes);
		break;
	case EA2ItemType::Wearable:
	{
		// the type was checked above, so the row is a FA2ItemWearableMetadata
		TArray<FA2ItemWearableSlotToSocket> SlotSockets;
		if (GetWearableSlotSockets(*static_cast<const FA2ItemWearableMetadata*>(ItemMetadata), SlotSockets) != 0)
		{
			for (const FA2ItemWearableSlotToSocket& SlotSocket : SlotSockets)
			{
				if (SlotSocket.ItemSlot == InItemSlot)
				{
					EquipInSlot(InItemSlot);
				}
			}
		}
		break;
	}
	case EA2ItemType::Badge:
		EquipInSlot(EA2ItemSlot::Badge);
		break;
	default:
		break;
	}
	bItemSlotsDirty = true; // shipping sets +0x2072 whenever the item metadata was found, even for unhandled types
	return bEquipped;
}

// native thunk 0x14534dd90
// impl 0x1454e2100
void AVRPawn::ClientSetCosmeticCustomTeamColor(const FTeamColor& NewCustomColor)
{
	if (this != nullptr)
	{
		FTeamColor& Custom = CosmeticData.CustomTeamColor;
		if (Custom.Primary != NewCustomColor.Primary || Custom.Secondary != NewCustomColor.Secondary || Custom.TeamLogoIndex != NewCustomColor.TeamLogoIndex
			|| Custom.TeamName != NewCustomColor.TeamName || Custom.TeamRowId != NewCustomColor.TeamRowId)
		{
			Custom = NewCustomColor;
			// 0x145440040 = UA2PlayerEntity::SetCosmeticData (local fragment write + Server_SetCosmeticData)
			entity->SetCosmeticData(CosmeticData.MeshNameMetadata, CosmeticData.MaterialMetadata, CosmeticData.PreferredTeamColor, CosmeticData.CustomTeamColor);
			OnClientCosmeticsCustomizationUpdated.Broadcast();
		}
	}
}

// native thunk 0x14534dea0
// impl 0x1454e21b0
void AVRPawn::ClientSetCosmeticMaterialMetadata(const FA2CosmeticMaterialMetadata& NewCosmeticMaterialMetadata)
{
	// 0x1454EFC70 = IsCosmeticMaterialMetadataUnchanged (IDA-verified: colors + UV offsets, TeamLogoIndex not compared); true -> skip
	if (this != nullptr && !IsCosmeticMaterialMetadataUnchanged(NewCosmeticMaterialMetadata))
	{
		FA2CosmeticMaterialMetadata& Meta = CosmeticData.MaterialMetadata;
		Meta.BaseColor = NewCosmeticMaterialMetadata.BaseColor;
		Meta.MaskColor1 = NewCosmeticMaterialMetadata.MaskColor1;
		Meta.MaskColor2 = NewCosmeticMaterialMetadata.MaskColor2;
		Meta.MaskColor3 = NewCosmeticMaterialMetadata.MaskColor3;
		Meta.MaskAtlasUVOffsets = NewCosmeticMaterialMetadata.MaskAtlasUVOffsets;
		Meta.LogoAtlasUVOffsets = NewCosmeticMaterialMetadata.LogoAtlasUVOffsets;
		Meta.TeamLogoIndex = NewCosmeticMaterialMetadata.TeamLogoIndex;
		entity->SetCosmeticData(CosmeticData.MeshNameMetadata, CosmeticData.MaterialMetadata, CosmeticData.PreferredTeamColor, CosmeticData.CustomTeamColor);
		OnClientCosmeticsCustomizationUpdated.Broadcast();
	}
}

// shipping sub_1454EFC70 (takes &CosmeticData): exact compare of the four colors and both atlas offsets (TeamLogoIndex is not compared)
bool AVRPawn::IsCosmeticMaterialMetadataUnchanged(const FA2CosmeticMaterialMetadata& NewMetadata) const
{
	const FA2CosmeticMaterialMetadata& Meta = CosmeticData.MaterialMetadata;
	return NewMetadata.BaseColor == Meta.BaseColor
		&& NewMetadata.MaskColor1 == Meta.MaskColor1
		&& NewMetadata.MaskColor2 == Meta.MaskColor2
		&& NewMetadata.MaskColor3 == Meta.MaskColor3
		&& NewMetadata.MaskAtlasUVOffsets == Meta.MaskAtlasUVOffsets
		&& NewMetadata.LogoAtlasUVOffsets == Meta.LogoAtlasUVOffsets;
}

// shipping sub_1453EA8E0: World -> UA2GameInstance::ItemCatalogMetadataTable (same as the private UA2ItemManager::GetItemCatalogTable)
static UDataTable* GetPawnItemCatalogTable(const UWorld* World)
{
	UA2GameInstance* GameInstance = World ? Cast<UA2GameInstance>(World->GetGameInstance()) : nullptr;
	return GameInstance ? GameInstance->ItemCatalogMetadataTable.Get() : nullptr;
}

// shipping sub_145428250 (an item-manager helper, file-static here): resolve every ItemSlotMetadata handle of a wearable into its
// FA2ItemWearableSlotToSocket row; returns the number of rows found.
static int32 GetWearableSlotSockets(const FA2ItemWearableMetadata& Wearable, TArray<FA2ItemWearableSlotToSocket>& OutSlotSockets)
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

// shipping sub_1454DD5C0 (BeginPlay, local pawn)
void AVRPawn::ApplyCosmeticMaterialData()
{
	// shipping sub_1453EA330: World -> UA2GameInstance::CosmeticMaterialMetadataTable
	UA2GameInstance* GameInstance = Cast<UA2GameInstance>(GetWorld()->GetGameInstance());
	UDataTable* MaterialTable = GameInstance ? GameInstance->CosmeticMaterialMetadataTable.Get() : nullptr;
	if (MaterialTable == nullptr)
	{
		return;
	}
	// UDataTable::FindRow is inlined in shipping (only the "no RowStruct" error is logged, so bWarnIfRowMissing = false)
	const FA2CosmeticMaterialMetadata* Row = MaterialTable->FindRow<FA2CosmeticMaterialMetadata>(CosmeticData.PreferredTeamColor.TeamName,
		TEXT("AVRPawn::ApplyCosmeticMaterialData"), false);
	if (Row != nullptr && !IsCosmeticMaterialMetadataUnchanged(*Row))
	{
		CosmeticData.MaterialMetadata = *Row;
	}
}

// shipping sub_1454F0650 (BeginPlay, local pawn: "BundleDefaultInventory" without equip, then "BundleDefaultEquippedItems" with equip).
// Every catalog/metadata lookup is an inlined UDataTable::FindRow / FDataTableRowHandle::GetRow with an empty context string.
void AVRPawn::GrantItemBundle(FName BundleId, bool bEquip)
{
	UDataTable* CatalogTable = GetPawnItemCatalogTable(GetWorld());
	if (CatalogTable == nullptr)
	{
		return;
	}
	const FA2CatalogItemMetadata* BundleItem = CatalogTable->FindRow<FA2CatalogItemMetadata>(BundleId, TEXT(""), false);
	if (BundleItem == nullptr)
	{
		return;
	}
	const FA2OnlineBundleMetadata* Bundle = BundleItem->ItemMetadataHandle.TableRowHandle.GetRow<FA2OnlineBundleMetadata>(TEXT(""));
	if (Bundle == nullptr)
	{
		return;
	}
	for (const FA2ItemMetadataTableRowReference& BundleEntry : Bundle->CatalogItems)
	{
		const FName ItemId = BundleEntry.TableRowHandle.RowName;
		const FA2CatalogItemMetadata* CatalogItem = BundleEntry.TableRowHandle.GetRow<FA2CatalogItemMetadata>(TEXT(""));
		if (CatalogItem == nullptr || AddItemToInventoryById(ItemId) == 0)
		{
			continue;
		}
		const FA2ItemState* State = ItemCatalog.Catalog.Find(ItemId); // sub_1454EA300
		const FDataTableRowHandle& ItemHandle = CatalogItem->ItemMetadataHandle.TableRowHandle;
		const FA2ItemMetadataBase* ItemMetadata = ItemHandle.GetRow<FA2ItemMetadataBase>(TEXT(""));
		if (ItemMetadata == nullptr)
		{
			continue;
		}
		bool bHasSlot = false;
		EA2ItemSlot Slot = EA2ItemSlot::Chassis;
		switch (ItemMetadata->ItemType)
		{
		case EA2ItemType::ColorPreset:
			if (ItemHandle.GetRow<FA2ItemColorPresetMetadata>(TEXT("")) != nullptr && bEquip)
			{
				Slot = EA2ItemSlot::ColorPreset;
				bHasSlot = true;
			}
			break;
		case EA2ItemType::ChassisType:
			if (ItemHandle.GetRow<FA2ItemChassisMetadata>(TEXT("")) != nullptr && bEquip)
			{
				Slot = EA2ItemSlot::Chassis;
				bHasSlot = true;
			}
			break;
		case EA2ItemType::ChassisPattern:
			if (ItemHandle.GetRow<FA2ItemChassisPatternMetadata>(TEXT("")) != nullptr && bEquip)
			{
				Slot = EA2ItemSlot::ChassisPattern;
				bHasSlot = true;
			}
			break;
		case EA2ItemType::ChassisEyes:
			if (ItemHandle.GetRow<FA2ItemChassisEyesMetadata>(TEXT("")) != nullptr && bEquip)
			{
				Slot = EA2ItemSlot::ChassisEyes;
				bHasSlot = true;
			}
			break;
		case EA2ItemType::Wearable:
			if (ItemHandle.GetRow<FA2ItemWearableMetadata>(TEXT("")) != nullptr)
			{
				// sub_145430BF0 == State->SupportedSlots.Contains(Slot); first supported of Head, Face, BackRight
				if (State->SupportedSlots.Contains(EA2ItemSlot::Head))
				{
					Slot = EA2ItemSlot::Head;
					bHasSlot = bEquip;
				}
				else if (State->SupportedSlots.Contains(EA2ItemSlot::Face))
				{
					Slot = EA2ItemSlot::Face;
					bHasSlot = bEquip;
				}
				else if (State->SupportedSlots.Contains(EA2ItemSlot::BackRight))
				{
					Slot = EA2ItemSlot::BackRight;
					bHasSlot = bEquip;
				}
			}
			break;
		case EA2ItemType::Badge:
			if (ItemHandle.GetRow<FA2ItemBadgeMetadata>(TEXT("")) != nullptr && bEquip)
			{
				Slot = EA2ItemSlot::Badge;
				bHasSlot = true;
			}
			break;
		default:
			break;
		}
		if (bHasSlot && LocalEquipItemByIdInternal(ItemId, Slot))
		{
			// 0x145440270 = UA2PlayerEntity::SetEquippedItems (local fragment write + Server_SetEquippedItems)
			entity->SetEquippedItems(ItemSlots.Slots);
		}
	}
}

// native thunk 0x14534df40
// impl 0x1454e2280
void AVRPawn::ClientSetCosmeticMeshMetadataByName(const FName& NewCosmeticMeshMetadataName)
{
	if (this != nullptr && CosmeticData.MeshNameMetadata != NewCosmeticMeshMetadataName)
	{
		CosmeticData.MeshNameMetadata = NewCosmeticMeshMetadataName;
		entity->SetCosmeticData(CosmeticData.MeshNameMetadata, CosmeticData.MaterialMetadata, CosmeticData.PreferredTeamColor, CosmeticData.CustomTeamColor);
		OnClientCosmeticsCustomizationUpdated.Broadcast();
	}
}

// native thunk 0x14534dfe0
// impl 0x1454e22e0
void AVRPawn::ClientSetCosmeticPreferredTeamColor(const FTeamColor& NewPreferredColor)
{
	if (this != nullptr)
	{
		FTeamColor& Preferred = CosmeticData.PreferredTeamColor;
		if (Preferred.Primary != NewPreferredColor.Primary || Preferred.Secondary != NewPreferredColor.Secondary || Preferred.TeamLogoIndex != NewPreferredColor.TeamLogoIndex
			|| Preferred.TeamName != NewPreferredColor.TeamName || Preferred.TeamRowId != NewPreferredColor.TeamRowId)
		{
			Preferred = NewPreferredColor;
			entity->SetCosmeticData(CosmeticData.MeshNameMetadata, CosmeticData.MaterialMetadata, CosmeticData.PreferredTeamColor, CosmeticData.CustomTeamColor);
			OnClientCosmeticsCustomizationUpdated.Broadcast();
		}
	}
}

// native thunk 0x14534e0f0
// impl 0x1454e2390
bool AVRPawn::ClientUnequipItemById(FName InItemId)
{
	if (!LocalUnequipItemById(InItemId))
	{
		return false;
	}
	entity->SetEquippedItems(ItemSlots.Slots);
	return true;
}

// native thunk 0x14534e190
// impl 0x1454e23d0
bool AVRPawn::ClientUnequipItemBySlot(EA2ItemSlot InItemSlot)
{
	// shipping calls the same helper as LocalUnequipItemById (sub_1454F11B0) with the item id at the slot
	if (!LocalUnequipItemBySlot(InItemSlot))
	{
		return false;
	}
	entity->SetEquippedItems(ItemSlots.Slots);
	return true;
}

// native thunk 0x14534f960
// impl sub_1454E71C0
void AVRPawn::DisableGrabbingFor(float time)
{
	DisableGrabbingInternal(time);
}

// native thunk 0x14534f9e0
// impl 0x1454e7350
void AVRPawn::DoTackle(const FVector& momentumTransferImpulse, bool forceRelease)
{
	PawnVelocity += momentumTransferImpulse;
	PushOffMomentum = PawnVelocity;
	if (CfgStunOnTackle && *CfgStunOnTackle) // shipping dereferences unconditionally (set in ctor)
	{
		if (momentumTransferImpulse.Size() > 0.0 && forceRelease)
		{
			DisableGrabbingInternal(0.f);
		}
	}
	OnPlayerTackled(momentumTransferImpulse, forceRelease);
}

// native thunk 0x14534fad0
// impl 0x1454e2f20 (also vtable slot 271 = Client_EmitStatEvent_Implementation, identical body)
void AVRPawn::EmitStatEventFromLocalClient(const FString& String, int32 I)
{
	// world subsystem lookup 0x144684a20, unchecked; RecordEvent 0x14468b500
	GetWorld()->GetSubsystem<USandboxStatsStore>()->RecordEvent(String, I);
}

void AVRPawn::Client_EmitStatEvent_Implementation(const FString& String, int32 I)
{
	EmitStatEventFromLocalClient(String, I);
}

// native thunk 0x145355220
// impl 0x1454e3740 (also vtable slot 272 = Client_SetQuestCompleted_Implementation)
void AVRPawn::SetQuestCompletedFromLocalClient(const FString& String)
{
	// world subsystem lookup 0x144684a20, unchecked; 0x14468b470 parses String as the quest FGuid and sends Server_SetProgress(Guid, 0xFF)
	GetWorld()->GetSubsystem<USandboxStatsStore>()->SetQuestCompleted(String);
}

void AVRPawn::Client_SetQuestCompleted_Implementation(const FString& String)
{
	SetQuestCompletedFromLocalClient(String);
}

// native thunk 0x14534fbb0
// impl 0x1454e84b0
void AVRPawn::FinishLoadingScreen()
{
	if (GEngine != nullptr) // qword_149A35970
	{
		if (UA2TransitionSubsystem* Transition = GEngine->GetEngineSubsystem<UA2TransitionSubsystem>()) // 0x1453cf740
		{
			Transition->PullUpGame(); // 0x1453f2530
		}
	}
}

// native thunk 0x14534fcf0
// impl 0x1454e9a60
double AVRPawn::GetDiffFromServerTime(double timestamp) const
{
	return GetWorld()->TimeSeconds + ServerTimeOffset - timestamp;
}

// native thunk 0x14534fd90 (inline)
bool AVRPawn::GetEnableSoccerChin() const
{
	return bEnableSoccerChin;
}

// native thunk 0x1453500a0 (inline)
UA2GravityComponent* AVRPawn::GetGravityComponent() const
{
	return GravityComponent;
}

// native thunk 0x1453500c0 (inline)
FVector AVRPawn::GetHeadLocation() const
{
	return HeadLocation;
}

// native thunk 0x145350120 (inline)
bool AVRPawn::GetInTransitionZone() const
{
	return bInTransitionZone;
}

// native thunk 0x1453503c0 (inline)
UGrabComponent* AVRPawn::GetLeftGrabber() const
{
	return LeftGrabber;
}

// native thunk 0x145350bb0 (inline)
UGrabComponent* AVRPawn::GetRightGrabber() const
{
	return RightGrabber;
}

// native thunk 0x1453503e0 (inline)
AVRPawn* AVRPawn::GetLocalInstance()
{
	return LocalInstance;
}

// native thunk 0x145350400
// impl sub_1454EAC60
AVRPawn* AVRPawn::GetLocalInstanceWithWorld(UWorld* World)
{
	if (LocalPawnByWorld.Num() == 0)
	{
		return nullptr;
	}
	AVRPawn** Found = LocalPawnByWorld.Find(GetWorldInstanceKey(World));
	return Found ? *Found : nullptr;
}

// native thunk 0x145350490
// impl sub_1454EAD60 (23 callers)
AVRPawn* AVRPawn::GetLocalPlayer(UWorld* World)
{
	// shipping sub_14403B600 == UWorld::GetFirstPlayerController()
	APlayerController* Controller = World->GetFirstPlayerController();
	if (Controller == nullptr)
	{
		// shipping 0x1454ead7a: skips the log when (World+0x13D & 0x20) is set (assumed bIsTearingDown); no null check on World
		if (!World->bIsTearingDown)
		{
			UE_LOG(LogTemp, Error, TEXT("GetLocalPlayer -- Controller was invalid"));
		}
		return nullptr;
	}
	if (!Controller->IsA<AVRPlayerController>())
	{
		return nullptr;
	}
	APawn* ControlledPawn = Controller->GetPawn();
	if (ControlledPawn == nullptr)
	{
		return nullptr;
	}
	if (AVRPawn* VRPawn = Cast<AVRPawn>(ControlledPawn))
	{
		return VRPawn;
	}
	if (ControlledPawn->IsA<ASpectatorCameraManagerPawn>())
	{
		return nullptr;
	}
	if (A2LoadingPlayer* LoadingPlayer = Cast<A2LoadingPlayer>(ControlledPawn))
	{
		return Cast<AVRPawn>(LoadingPlayer->TargetPlayer);
	}
	return nullptr;
}

// native thunk 0x145350520
// impl 0x1454eae90
int32 AVRPawn::GetLocalPlayerIndex(UWorld* World)
{
	if (GetLocalInstanceWithWorld(World) != nullptr)
	{
		return GetLocalInstanceWithWorld(World)->PlayerIndex;
	}
	return -1;
}

// native thunk 0x1453505b0
// impl sub_1454EAD60 (same helper as GetLocalPlayer, called with the context object)
AVRPawn* AVRPawn::GetLocalVRPawn(UObject* WorldContextObject)
{
	return GetLocalPlayer(WorldContextObject ? WorldContextObject->GetWorld() : nullptr);
}

// native thunk 0x1453506a0 (inline)
int32 AVRPawn::GetPawnCurrentTicket()
{
	return PawnCurrentTicket;
}

// native thunk 0x145350910 (inline)
int32 AVRPawn::GetPlayerIndex() const
{
	return PlayerIndex;
}

// native thunk 0x145350a40 (inline)
FString AVRPawn::GetPlayerNameDecorated()
{
	return storedNameDecorated;
}

// native thunk 0x145350a70 (inline)
FString AVRPawn::GetPlayerNameDecoration()
{
	return storedNameDecoration;
}

// native thunk 0x145350c60 (inline)
FString AVRPawn::GetStoredName()
{
	return storedName;
}

// native thunk 0x145350bd0
// impl 0x1454ec0b0
double AVRPawn::GetServerWorldTime() const
{
	return GetWorld()->TimeSeconds + ServerTimeOffset;
}

// native thunk 0x145350c00
// impl 0x1454ec0e0
double AVRPawn::GetServerWorldTimeDelta() const
{
	return ServerTimeOffset;
}

// native thunk 0x145350e60 (inline)
FVector AVRPawn::GetVRPawnVelocity() const
{
	return PawnVelocity;
}

// native thunk 0x145350710
// impl sub_1454EB150
int8 AVRPawn::GetPawnTeamIndex() const
{
	return GetTeamIndexInternal();
}

// native thunk 0x145350740
// impl sub_1454EB150
int32 AVRPawn::GetPawnTeamIndexBlueprint()
{
	return GetTeamIndexInternal();
}

// native thunk 0x14534fc50
// impl 0x1454e9990
FA2CosmeticMaterialMetadata AVRPawn::GetCosmeticMaterialMetadata() const
{
	// shipping dereferences the fragment without a null check
	return GetCosmeticsFragment()->CosmeticMaterialMetadata;
}

// native thunk 0x145350650
// impl 0x1454eaed0
FTeamColor AVRPawn::GetPawnCurrentTeamColor()
{
	if (entity != nullptr)
	{
		return GetCosmeticsFragment()->CurrentTeamColor;
	}
	UE_LOG(LogTemp, Warning, TEXT("Entity was null in AVRPawn::GetPawnCurrentTeamColor"));
	return MakeNoPreferenceTeamColor();
}

// native thunk 0x14534ffc0
// impl 0x1454e9cd0
bool AVRPawn::GetEquippedItemIdAtSlot(EA2ItemSlot InItemSlot, FName& OutItemId) const
{
	if (entity == nullptr)
	{
		return false;
	}
	const int32 SlotIndex = (int32)InItemSlot;
	if (SlotIndex >= GetCosmeticsFragment()->EquippedItems.Num())
	{
		return false;
	}
	OutItemId = GetCosmeticsFragment()->EquippedItems[SlotIndex];
	return true;
}

// native thunk 0x14534feb0
// impl 0x1454e9b70
bool AVRPawn::GetEquippedItemAtSlot(EA2ItemSlot InItemSlot, FA2ItemState& OutItem) const
{
	const FName ItemId = ItemSlots.Slots[(uint8)InItemSlot];
	if (ItemId.IsNone())
	{
		return false;
	}
	const FA2ItemState* Found = ItemCatalog.Catalog.Find(ItemId);
	if (Found == nullptr)
	{
		return false;
	}
	OutItem = *Found;
	return true;
}

// native thunk 0x145351330
// impl 0x1454efe00
bool AVRPawn::IsItemEquippedAtSlot(EA2ItemSlot InItemSlot) const
{
	return !ItemSlots.Slots[(uint8)InItemSlot].IsNone();
}

// native thunk 0x145350d90
// impl 0x1454ec720
void AVRPawn::GetTicketManagerAndClearTeam(const bool bPawnBeingDestroyed, const bool bResetPawnCollision)
{
	// 0x1454ec743..0x1454ec7ea: iterates a copy of the per-world registry entry (ATicketManager::GetTicketManagers 0x144723380).
	for (ATicketManager* TicketManager : ATicketManager::GetTicketManagers(GetWorld()))
	{
		if (TicketManager->ModuleSlot == GameModeSlot) // +0x328 == +0x1D18
		{
			TScriptInterface<ITicketHolder> Holder(this);
			// shipping sub_1447240B0 (args: holder, true, true, bPawnBeingDestroyed, bResetPawnCollision) == ATicketManager::HandleClearTeam
			TicketManager->HandleClearTeam(Holder, true, true, bPawnBeingDestroyed, bResetPawnCollision);
		}
	}
}

// native thunk 0x145350f10
// impl sub_1454EC8E0
void AVRPawn::GripBroken(bool isLeftHand)
{
	gripBroken.Broadcast(isLeftHand);
}

// native thunk 0x1453511b0
// impl 0x1454ee9e0
void AVRPawn::HandleGamemodeBegun()
{
	BoostComponent->bBoostEconomyEnabled = true; // +0x1BE0 -> +0xC8, no null check (0x1454ee9f0)
	if (heartBallSpawner != nullptr)
	{
		heartBallSpawner->ResetHeartBall_Server(); // 0x14530e460
	}
	if (HeartCoreComponent != nullptr)
	{
		HeartCoreComponent->SetExcluded(true); // tail jump 0x1454c6be0 (dl = 1)
	}
}

// native thunk 0x145350b80
// impl sub_1454EBF90 (36 callers)
APlayerRenderer* AVRPawn::GetRenderer() const
{
	if (entity == nullptr || entity->renderer == nullptr)
	{
		return nullptr;
	}
	// shipping reads UA2EntityRenderer+0x98 (component owner)
	return Cast<APlayerRenderer>(entity->renderer->GetOwner());
}

// native thunk 0x1453500f0
// impl sub_1454EA270
UStaticMeshComponent* AVRPawn::GetHeartBallProxy() const
{
	APlayerRenderer* Renderer = GetRenderer();
	return Renderer ? Renderer->HeartBallProxy.Get() : nullptr;
}

// native thunk 0x145350770
// impl 0x1454eb2c0
AVRPawn* AVRPawn::GetPlayer(UObject* WorldContextObject, int32 id)
{
	return GetPlayerByID(WorldContextObject->GetWorld(), id);
}

// native thunk 0x145350840
// impl sub_1454EB5E0 (17 callers)
AVRPawn* AVRPawn::GetPlayerByID(UWorld* world, int32 id)
{
	const int32 Key = GetWorldInstanceKey(world);
	if (PlayersByWorld.Num() == 0)
	{
		return nullptr;
	}
	const TMap<int32, AVRPawn*>* Players = PlayersByWorld.Find(Key);
	if (Players == nullptr)
	{
		return nullptr;
	}
	// shipping copies the per-world map before the lookup
	TMap<int32, AVRPawn*> PlayersCopy = *Players;
	AVRPawn** Found = PlayersCopy.Find(id);
	return Found ? *Found : nullptr;
}

// native thunk 0x145350930
// impl 0x1454eb8f0
FString AVRPawn::GetPlayerName(UWorld* World, int32 ID)
{
	const TMap<int32, AVRPawn*>* Players = PlayersByWorld.Find(GetWorldInstanceKey(World));
	AVRPawn* const* Found = Players ? Players->Find(ID) : nullptr;
	if (Found == nullptr)
	{
		return FString(TEXT("None"));
	}
	return (*Found)->storedName;
}

// native thunk 0x145350aa0
// impl 0x1454ebc50
FVector AVRPawn::GetPositionByID(UWorld* world, int32 id)
{
	// Same world-key / PlayersByWorld lookup as GetPlayerByID (inlined in shipping); found: entity (+0x928) -> GetLatestData (thunk body
	// 0x1452ef230 inlined) -> root.position (+0x10); missing: zero.
	if (AVRPawn* Player = GetPlayerByID(world, id))
	{
		return Player->entity->GetLatestData().root.position;
	}
	return FVector::ZeroVector;
}

// native thunk 0x145350c90
// impl 0x1454ec400
int32 AVRPawn::GetTeamIndexByID(UWorld* world, int32 id)
{
	if (AVRPawn* Player = GetPlayerByID(world, id))
	{
		return Player->GetTeamIndexInternal();
	}
	return -1; // 0x1454ec640: mov eax, -1 when the id is not registered
}

// impl 0x145501f40 (non-UFUNCTION; tail call 0x141e33770 = UEPushModelPrivate::MarkPropertyDirty, RepIndex 0x17)
void AVRPawn::SetVivoxParticipantID(const FString& NewParticipantID)
{
	VivoxParticipantID = NewParticipantID;
	MARK_PROPERTY_DIRTY_FROM_NAME(AVRPawn, VivoxParticipantID, this);
}

// ---------------------------------------------------------------------------------------------
// RPC implementations (bodies are the game virtual slots called by the exec thunks)
// ---------------------------------------------------------------------------------------------

// native thunk 0x1434a7180 -> vtable slot 273 (sub_1454E2F60)
void AVRPawn::Client_GrabHeartBall_Implementation()
{
	// shipping tail-jumps to UA2HeartCoreComponent::HandleHeartBallSpawned 0x1454b0ab0 (HeartCoreComponent +0x11B0 unchecked, HeartBall +0x1E60).
	HeartCoreComponent->HandleHeartBallSpawned(HeartBall);
}


// 0x145504020
void AVRPawn::SetHeartCoreProxyVisible(bool bVisible)
{
	if (bHeartCoreProxyVisible != bVisible) // +0x1E68
	{
		bHeartCoreProxyVisible = bVisible;
		if (APlayerRenderer* Renderer = GetRenderer())
		{
			Renderer->SetHeartBallProxyVisibility(bVisible); // impl called directly (IDA: SetHeartBallProxyVisibility_Implementation)
		}
		Server_SetHeartCoreProxyVisibility(bVisible); // 0x14534c6e0
	}
}

// native thunk 0x145354600 -> vtable slot 274 (sub_145503380)
void AVRPawn::Server_SpawnHeartBall_Implementation(const FVector& Location)
{
	if (ADiscEntity* Ball = heartBallSpawner->SpawnHeartBall(Location))
	{
		HeartBall = Ball;
		Client_GrabHeartBall();
	}
}

// native thunk 0x145353f20 -> vtable slot 275 (sub_145503150)
void AVRPawn::Server_SetHeartCoreProxyVisibility_Implementation(const bool bIsVisible)
{
	bHeartCoreProxyVisible = bIsVisible;
	// shipping sub_141E33770(this, ClassRepIndex, 22): push-model dirty mark
	MARK_PROPERTY_DIRTY_FROM_NAME(AVRPawn, bHeartCoreProxyVisible, this);
}

// native thunk 0x1453538d0 -> vtable slot 276 (sub_145502A90)
void AVRPawn::Server_KillHeartBall_Implementation()
{
	if (HeartBall != nullptr && IsValid(HeartBall))
	{
		HeartBall->Destroy();
	}
}

// native thunk 0x1436bc330 -> vtable slot 277 (sub_1454E3050)
void AVRPawn::Client_OnHeartBallReset_Implementation()
{
	HeartCoreComponent->HandleHeartBallReset(); // 0x1454ba620
}

// native thunk 0x1453532b0 -> vtable slot 278 (sub_145501F70)
void AVRPawn::Server_ApplyParty_Implementation(APartyBoxActor* PartyBox)
{
	// World subsystem collection +0x838 lookup, no null checks (PartyBox and the subsystem are dereferenced unchecked).
	UA2PartySubsystem* PartySubsystem = GetWorld()->GetSubsystem<UA2PartySubsystem>();
	const int32 PartyId = PartySubsystem->NextPartyId++; // +0x30
	for (AVRPawn* Pawn : PartyBox->ImpactedPawns) // +0x2F8
	{
		if (Pawn != nullptr && Pawn->entity != nullptr) // entity +0x928
		{
			Pawn->entity->SetPartyId(PartyId); // 0x14543fda0
		}
	}
	// category byte_1496D89F8 = LogTemp, Warning
	UE_LOG(LogTemp, Warning, TEXT("Party created on the server with id %d and %d players"), PartyId, PartyBox->ImpactedPawns.Num());
}

// native thunk 0x14534ea00 -> vtable slot 279 (sub_1454E30A0)
void AVRPawn::Client_ReportOtherPlayer_Implementation(const FString& PlayerReportingMothershipID, const FString& PlayerBeingReportedMothershipID, const uint8& Category)
{
	// TODO(mothership 0x1454E30A0, vtable slot 279; exec thunk 0x14534ea00): IOnlineSubsystem::Get("MOTHERSHIP") -> GetFriendsInterface(), cast to the
	// Mothership friends class -> its report-player call. Sends: reporter user id and reported user id (both built from the mothership id
	// strings PlayerReportingMothershipID / PlayerBeingReportedMothershipID), Category (uint8), metadata "meta" = "{}". Completion
	// callback / endpoint path not yet decoded (re-check 0x1454E30A0 once IDA is free). Logs (LogA2AuthSubsystem):
	//  "Could not get Mothership subsystem--is there something off with initialization?" (Log),
	//  "Could not get Mothership subsystem Friends interface" (Error), "Could not cast Mothership subsystem Friends interface" (Error).
	// Not implemented yet: needs the OnlineSubsystemMothership plugin/backend client (user has a 1:1 backend; plugin to be added).
}

// native thunk 0x145353c30 -> vtable slot 280 (sub_145502DD0)
void AVRPawn::Server_ReportOtherPlayer_Implementation(AVRPawn* PlayerBeingReported, const uint8& Category)
{
	if (PlayerBeingReported != nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Reported %s"), *PlayerBeingReported->vrController->mothershipId);
		Client_ReportOtherPlayer(vrController->mothershipId, PlayerBeingReported->vrController->mothershipId, Category);
	}
}

// native thunk 0x145354180 -> vtable slot 281 (AVRPawn::SetPawnCurrentTicket)
void AVRPawn::Server_SetPawnCurrentTicket_Implementation(const int32 CurrentTicket)
{
	PawnCurrentTicket = CurrentTicket;
}

// native thunk 0x1453550f0
// impl 0x1455031a0
void AVRPawn::SetPawnCurrentTicket(int32 CurrentTicket)
{
	PawnCurrentTicket = CurrentTicket;
}

// native thunk 0x144d59c70 -> vtable slot 282 (sub_1455026A0)
void AVRPawn::Server_ClearPawnTeam_Implementation()
{
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_Client)
	{
		GetTicketManagerAndClearTeam(false, true);
	}
}

// native thunk 0x14534f750 -> vtable slot 283 (identical body to SetColorAndTeamIndex, 0x1454e4e10)
void AVRPawn::Client_UpdateTeamColors_Implementation(const FTeamColor& TeamColor, int8 TeamIndex)
{
	SetColorAndTeamIndex(TeamColor, TeamIndex);
}

// native thunk 0x145354a30
// impl 0x1454e4e10
void AVRPawn::SetColorAndTeamIndex(const FTeamColor& NewCurrentColor, const int8 NewTeamIndex)
{
	if (this != nullptr)
	{
		CurrentTeamIndex = NewTeamIndex;
		if (entity != nullptr)
		{
			// 0x1454401E0 = UA2PlayerEntity::SetCurrentColor (local fragment write + Server_SetCurrentColor)
			entity->SetCurrentColor(NewCurrentColor, NewTeamIndex);
		}
		OnClientCosmeticsCustomizationUpdated.Broadcast();
	}
}

// native thunk 0x14534e260 -> vtable slot 284 (sub_1454E2C10)
void AVRPawn::Client_ArenaSignUpAlertReceived_Implementation(bool bDroneIncluded, const FVector& ArenaSignUpActorLocation, TSubclassOf<AArenaSignUpDrone> DroneClass)
{
	if (bArenaSignUpAlertReceived)
	{
		return;
	}
	bArenaSignUpAlertReceived = true;
	ArenaSignUpReadyAlert();
	if (!bDroneIncluded)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	UWorld* World = GetWorld();

	const FVector RootLocation = RootComponent ? RootComponent->GetComponentLocation() : FVector::ZeroVector;
	const FVector GravityDir = GravityComponent->GetGravityDir();
	const FVector Forward = RootComponent ? RootComponent->GetForwardVector() : FVector::ForwardVector;
	const FVector SpawnLocation = RootLocation - GravityDir * 4000.0 + Forward * 4000.0;

	AArenaSignUpDrone* Drone = World->SpawnActor<AArenaSignUpDrone>(DroneClass.Get(), SpawnLocation, FRotator::ZeroRotator, SpawnParams);
	// shipping writes through the cast result without a null check
	Drone->bShouldAttachToFace = true;
	Drone->DroneTargetLocation = ArenaSignUpActorLocation;
}

// native thunk 0x14534efc0 -> vtable slot 285 (sub_1454E38F0)
void AVRPawn::Client_TeamClearSuccess_Implementation(bool bResetCurrentTicket, bool bFireSuccessEvent, bool bResetCollisionType)
{
	ClearTeam();
	if (bResetCurrentTicket)
	{
		PawnCurrentTicket = -1;
	}

	if (GameModeSlot != nullptr && GameModeSlot->bShouldUpdateBallIndicatorsWhenPlayerJoinsTeam && IsLocallyControlled())
	{
		for (int32 Index = 0; GameModeSlot != nullptr && Index < GameModeSlot->DiscEntities.Num(); ++Index)
		{
			ADiscEntity* Disc = Cast<ADiscEntity>(GameModeSlot->DiscEntities[Index]);
			if (Disc == nullptr)
			{
				continue;
			}
			UHUDIndicatorComponent* Indicator = Disc->FindComponentByClass<UHUDIndicatorComponent>();
			if (Indicator == nullptr)
			{
				continue;
			}
			if (!Disc->bIsPersonalBall || (Disc->PlayerWhoSpawnedThisBall != nullptr && Disc->PlayerWhoSpawnedThisBall != this))
			{
				// shipping: folded call (named _DeleteExceptionPtr in the DB) on the indicator component
				Indicator->RemoveWidgetsFromLocalPlayer();
				Disc->SetVisibilityOfDiscComponents(false);
			}
			currentDiscEntity = Disc;
		}
	}

	if (bFireSuccessEvent)
	{
		TeamClearSuccess();
	}

	if (bResetCollisionType)
	{
		const FName PawnProfile(TEXT("Pawn"));
		rootCollision->SetCollisionProfileName(PawnProfile, true);
		rightHandCollision->SetCollisionProfileName(PawnProfile, true);
		leftHandCollision->SetCollisionProfileName(PawnProfile, true);
	}

	CurrentTicketManager = nullptr;
	currentDiscEntity = nullptr;

	if (TeamChangeComponents.Num() != 0)
	{
		int32 PlayersInSlot = 0;
		for (ATeamChangeActor* TeamChanger : TeamChangeComponents)
		{
			if (TeamChanger == nullptr)
			{
				continue;
			}
			UTeamChangeComponent* TeamChange = TeamChanger->TeamChangeComp;
			// shipping 0x1454e3b37: IsValidLowLevel (0x14137d210); 0x1454e3b4e compares ULuauBehavior::ModuleSlot (+0x448) with GameModeSlot
			if (TeamChange != nullptr && TeamChange->IsValidLowLevel() && TeamChange->ModuleSlot == GameModeSlot)
			{
				TeamChanger->bInteriorCheckEnabled = false; // +0x2BF (0x1454e3b57, bpl = 0)
				TeamChange->UpdateClientsideComponents(); // body 0x1453ca930 (reads +0x2BF)
				TeamChanger->SetActorTickEnabled(true); // vtable +0x480, dl = 1 (0x1454e3b6b)
				PlayersInSlot += TeamChange->TeamSize;
			}
		}
		if (PlayersInSlot == 1)
		{
			LastPlayerLeftArena.Broadcast(GameModeSlot->SlotID);
		}
	}

	if (GameModeSlot != nullptr)
	{
		if (UModuleState* State = GameModeSlot->ModuleState)
		{
			State->OnGameStarted.RemoveDynamic(this, &AVRPawn::HandleGamemodeBegun);
			GameModeSlot->ModuleState->OnGameStopped.RemoveDynamic(this, &AVRPawn::HandleGamemodeStopped);

			// 0x1454e3ee8..0x1454e3f24
			BoostComponent->bBoostEconomyEnabled = false;
			if (HeartCoreComponent != nullptr)
			{
				HeartCoreComponent->SetExcluded(false); // 0x1454c6be0
			}
			BoostComponent->bBoostEconomyEnabled = true;
			BoostComponent->SetEnergy(0.f, false); // 0x1454c48d0
			GameModeSlot = nullptr;

			const FString DefaultZone(TEXT("Default_Zone"));
			OnPlayerLeftArenaNative.Broadcast(DefaultZone);
			OnAnyPlayerLeftArena.Broadcast(this, DefaultZone);
			Server_NotifyPlayerLeftArena(FString(TEXT("Default_Zone")));
		}
	}
}

// native thunk 0x14534f680 -> vtable slot 286 (sub_1454E4C00)
void AVRPawn::Client_UpdateTeamChangeComponents_Implementation(bool onTeam, int32 teamIndex)
{
	for (ATeamChangeActor* TeamChanger : TeamChangeComponents)
	{
		if (TeamChanger == nullptr)
		{
			continue;
		}
		if (TeamChanger->TeamChangeComp->TeamIndex == teamIndex)
		{
			if (TeamChanger->WelcomeText != nullptr)
			{
				TeamChanger->WelcomeText->SetText(FText::FromString(FString(TEXT("Get in\n")) + storedName + TEXT("!"))); // UTextRenderComponent::SetText 0x14382e450, storedName +0x1150
				TeamChanger->WelcomeText->SetVisibility(onTeam, true);
				TeamChanger->WelcomeText->SetHiddenInGame(!onTeam, true);
			}
			if (TeamChanger->TeamSizeText != nullptr)
			{
				TeamChanger->TeamSizeText->SetVisibility(!onTeam, true);
				TeamChanger->TeamSizeText->SetHiddenInGame(onTeam, true);
			}
		}
		else if (!onTeam)
		{
			if (TeamChanger->WelcomeText != nullptr)
			{
				TeamChanger->WelcomeText->SetVisibility(false, true);
				TeamChanger->WelcomeText->SetHiddenInGame(true, true);
			}
			if (TeamChanger->TeamSizeText != nullptr)
			{
				TeamChanger->TeamSizeText->SetVisibility(true, true);
				TeamChanger->TeamSizeText->SetHiddenInGame(false, true);
			}
		}
	}
}

// native thunk 0x1436bc310 -> vtable slot 287 (sub_1454E4AC0)
void AVRPawn::Client_TicketGiveFailure_Implementation()
{
	TicketGiveFailure.Broadcast();
}

// native thunk 0x14534f410 -> vtable slot 288 (sub_1454E4AD0)
void AVRPawn::Client_TicketGiveSuccess_Implementation(int32 CurrentTicket, bool bSilent)
{
	PawnCurrentTicket = CurrentTicket;
	if (!bSilent)
	{
		TicketGiveSuccess.Broadcast();
	}
}

// native thunk 0x14534f0e0 -> vtable slot 289 (sub_1454E4130)
void AVRPawn::Client_TicketCheckFailure_Implementation(int8 TeamIndex, const FString& TeamChangeSlotID, AModuleSlot* Slot)
{
	if (GetTeamIndexInternal() != -1)
	{
		return;
	}
	const FVector MyLocation = RootComponent ? RootComponent->GetComponentLocation() : FVector::ZeroVector;
	ATeamChangeActor* Closest = nullptr;
	for (ATeamChangeActor* TeamChanger : TeamChangeComponents)
	{
		UTeamChangeComponent* TeamChange = TeamChanger->TeamChangeComp;
		if (TeamChange->TeamChangeSlot != Slot || TeamChange->TeamIndex != TeamIndex)
		{
			continue;
		}
		// only team changers whose blocker collider the root collision ignores: +0x328 is UPrimitiveComponent::MoveIgnoreComponents
		// (confirmed: IgnoreComponentWhenMoving_Implementation 0x14379c5d0 and ClearMoveIgnoreComponents operate on +0x328)
		if (!rootCollision->GetMoveIgnoreComponents().Contains(TeamChanger->BlockerCollider))
		{
			continue;
		}
		if (Closest == nullptr)
		{
			Closest = TeamChanger;
		}
		const FVector CandidateLocation = TeamChanger->GetRootComponent() ? TeamChanger->GetActorLocation() : FVector::ZeroVector;
		const FVector ClosestLocation = Closest->GetRootComponent() ? Closest->GetActorLocation() : FVector::ZeroVector;
		if (FVector::Dist(MyLocation, ClosestLocation) > FVector::Dist(MyLocation, CandidateLocation))
		{
			Closest = TeamChanger;
		}
	}
	if (Closest != nullptr)
	{
		DisableGrabbingInternal(0.f);
		SetActorLocation(Closest->TeamClearerCollider->GetComponentLocation(), false, nullptr, ETeleportType::ResetPhysics);
		UPrimitiveComponent* Blocker = Closest->BlockerCollider;
		rootCollision->IgnoreComponentWhenMoving(Blocker, false);
		rightHandCollision->IgnoreComponentWhenMoving(Blocker, false);
		leftHandCollision->IgnoreComponentWhenMoving(Blocker, false);
	}
}


// Inlined twice in Client_TicketCheckSuccess 0x1454e4470: ModuleState->GameRunningRef's bool node (record +0x08 -> node, value +0x38).
static bool ReadModuleStateGameRunning(const UModuleState* State)
{
	const FNetVarRef& Ref = State->GameRunningRef; // +0x608
	if (Ref.Holder == nullptr) // +0x640 (see the deviation note at the call site)
	{
		return false;
	}
	const FNetVarId& Id = Ref.Id;
	const FNetworkedVariable* Node = (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
	return static_cast<const FNetworkedBool*>(Node)->Value;
}

// native thunk 0x14534f210 -> vtable slot 290 (sub_1454E4470)
void AVRPawn::Client_TicketCheckSuccess_Implementation(int32 CurrentTicket, const FTeamColor& TeamColor, int8 TeamIndex, AModuleSlot* Slot, bool bSilent)
{
	bQueueTimerActive = false;
	CurrentTeamIndex = TeamIndex;
	if (entity != nullptr)
	{
		entity->SetCurrentColor(TeamColor, TeamIndex); // 0x1454401E0 = UA2PlayerEntity::SetCurrentColor (local fragment write + Server_SetCurrentColor)
	}
	OnClientCosmeticsCustomizationUpdated.Broadcast();
	GameModeSlot = Slot;
	PawnCurrentTicket = CurrentTicket;

	const FName TeamPawnProfile(TEXT("TeamPawn"));
	rootCollision->SetCollisionProfileName(TeamPawnProfile, true);
	rightHandCollision->SetCollisionProfileName(TeamPawnProfile, true);
	leftHandCollision->SetCollisionProfileName(TeamPawnProfile, true);

	if (Slot != nullptr && Slot->bShouldUpdateBallIndicatorsWhenPlayerJoinsTeam)
	{
		UpdateAllBallIndicatorsInGamemode(true);
	}
	if (!bSilent)
	{
		TicketCheckSuccess();
	}

	CurrentTicketManager = nullptr;
	// 0x1454e4579: copy of the per-world registry (ATicketManager::GetTicketManagers 0x144723380); null entries skipped (0x1454e4594).
	for (ATicketManager* TicketManager : ATicketManager::GetTicketManagers(GetWorld()))
	{
		if (TicketManager != nullptr && TicketManager->GetWorld() == GetWorld() && TicketManager->ModuleSlot == Slot)
		{
			CurrentTicketManager = TicketManager;
			break;
		}
	}

	int32 PlayersInSlot = 0;
	for (ATeamChangeActor* TeamChanger : TeamChangeComponents)
	{
		if (TeamChanger->TeamChangeComp->TeamChangeSlot == Slot)
		{
			UPrimitiveComponent* Blocker = TeamChanger->BlockerCollider;
			rootCollision->IgnoreComponentWhenMoving(Blocker, true);
			rightHandCollision->IgnoreComponentWhenMoving(Blocker, true);
			leftHandCollision->IgnoreComponentWhenMoving(Blocker, true);
			TeamChanger->bInteriorCheckEnabled = true; // +0x2BF (0x1454e4658)
			TeamChanger->SetActorTickEnabled(true); // vtable +0x480, dl = 1 (0x1454e4660)
			PlayersInSlot += TeamChanger->TeamChangeComp->TeamSize;
		}
	}
	if (PlayersInSlot == 0)
	{
		InitialPlayerEnteredArena.Broadcast(GameModeSlot->SlotID);
	}

	OnPlayerEnteredArenaNative.Broadcast(GameModeSlot->SlotID);
	OnAnyPlayerEnteredArena.Broadcast(this, GameModeSlot->SlotID);
	Server_NotifyPlayerEnteredArena(GameModeSlot->SlotID);

	if (GameModeSlot != nullptr && GameModeSlot->ModuleState != nullptr)
	{
		UModuleState* State = GameModeSlot->ModuleState;
		State->OnGameStarted.AddUniqueDynamic(this, &AVRPawn::HandleGamemodeBegun);
		GameModeSlot->ModuleState->OnGameStopped.AddUniqueDynamic(this, &AVRPawn::HandleGamemodeStopped);

		// 0x1454e4964..0x1454e49a4: inline read of the bool node behind ModuleState->GameRunningRef (+0x608): record table StoreData +
		// (Local.PoolSelect ? 0x198 : 0x1B0), [Local.Index] -> node -> byte +0x38. Not GetIsGameRunning 0x1446dc6e0 (that checks the ref first).
		// Deviation: shipping reads without a validity check; an unbound ref (Holder +0x640 null, e.g. offline before the module data binds)
		// is treated as "not running" instead of dereferencing a null store.
		const bool bGameRunningOnJoin = ReadModuleStateGameRunning(State);
		if (bGameRunningOnJoin)
		{
			BoostComponent->bBoostEconomyEnabled = true; // 0x1454e49ad
			if (heartBallSpawner != nullptr)
			{
				heartBallSpawner->ResetHeartBall_Server(); // 0x14530e460
			}
			if (HeartCoreComponent != nullptr)
			{
				HeartCoreComponent->SetExcluded(true); // 0x1454c6be0
			}
		}
		// 0x1454e49d8..0x1454e4a2f: inlined TMap find of key 2 (pair stride 0xB8, value at +8), result written unchecked.
		BoostComponent->ZoneBoostEconomyConfigs.FindChecked(EA2PlayerZoneType::Arena).bEnabled = false;
		BoostComponent->SetEnergy(0.f, false); // 0x1454c48d0
		// 0x1454e4a45..0x1454e4a8e: the same node read, guarded by GameModeSlot, ModuleState and the ref's holder (+0x640).
		const bool bGameRunningRefSetAndFalse = GameModeSlot != nullptr && GameModeSlot->ModuleState != nullptr
			&& GameModeSlot->ModuleState->GameRunningRef.Holder != nullptr && !ReadModuleStateGameRunning(GameModeSlot->ModuleState);
		if (bGameRunningRefSetAndFalse)
		{
			BoostComponent->bBoostEconomyEnabled = false; // 0x1454e4a97
		}
	}
}

// native thunk 0x145353680 -> vtable slot 291 (sub_145502700)
void AVRPawn::Server_HandleQueueTimerEnded_Implementation()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		GetTicketManagerAndClearTeam(false, true);
	}
}

// native thunk 0x1453536a0 -> vtable slot 292 (sub_145502720)
void AVRPawn::Server_HandleVerifiedTimerEnded_Implementation()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		// 0x14550274d: ATicketManager::GetTicketManagers 0x144723380; null entries skipped (0x145502775).
		for (ATicketManager* TicketManager : ATicketManager::GetTicketManagers(GetWorld()))
		{
			if (TicketManager != nullptr)
			{
				TScriptInterface<ITicketHolder> Holder(this);
				TicketManager->RemovePawnFromVerifiedTicketHolders(Holder);
			}
		}
	}
}

// native thunk 0x14534e9e0 -> vtable slot 293 (sub_1454E3060)
void AVRPawn::Client_QueueReady_Implementation()
{
	if (!notifiedQueueReady)
	{
		QueueReady.Broadcast();
	}
	notifiedQueueReady = true;
}

// native thunk 0x1436c0a10 -> vtable slot 294 (sub_1454E3770)
void AVRPawn::Client_SetQueueTimer_Implementation(bool value)
{
	bQueueTimerActive = value;
}

// native thunk 0x14534ee10 -> vtable slot 295 (sub_1454E3780)
void AVRPawn::Client_SetVerifiedTimer_Implementation(bool value)
{
	bVerifiedTimerActive = value;
}

// native thunk 0x14394d9a0 -> vtable slot 296 (sub_1454E37E0)
void AVRPawn::Client_StartVerifiedTimer_Implementation()
{
	if (!bVerifiedTimerActive)
	{
		bVerifiedTimerActive = true;
		const float Now = (float)GetWorld()->TimeSeconds;
		VerifiedTimerStartTime = Now;
		VerifiedTimerEndTime = Now + 15.0f;
	}
}

// native thunk 0x14393e5a0 -> vtable slot 297 (sub_1454E3790)
void AVRPawn::Client_StartQueueTimer_Implementation()
{
	if (!bQueueTimerActive)
	{
		bQueueTimerActive = true;
		const float Now = (float)GetWorld()->TimeSeconds;
		QueueTimerStartTime = Now;
		QueueTimerEndTime = Now + 20.0f;
	}
}

// native thunk 0x145354050 -> vtable slot 298 (sub_145503180)
void AVRPawn::Server_SetPawnCurrentGameModeSlot_Implementation(AModuleSlot* newGameModeSlot)
{
	GameModeSlot = newGameModeSlot;
}

// native thunk 0x1453540e0 -> vtable slot 299 (sub_145503190)
void AVRPawn::Server_SetPawnCurrentSlotID_Implementation(const FString& currentSlotID)
{
	SlotID = currentSlotID;
}

// native thunk 0x145353990 -> vtable slot 300 (sub_145502B00)
void AVRPawn::Server_NotifyPlayerLeftArena_Implementation(const FString& NewSlotID)
{
	OnPlayerLeftArenaNative.Broadcast(NewSlotID);
	OnAnyPlayerLeftArena.Broadcast(this, NewSlotID);
}

// native thunk 0x1453538f0 -> vtable slot 301 (sub_145502AC0)
void AVRPawn::Server_NotifyPlayerEnteredArena_Implementation(const FString& NewSlotID)
{
	OnPlayerEnteredArenaNative.Broadcast(NewSlotID);
	OnAnyPlayerEnteredArena.Broadcast(this, NewSlotID);
}

// native thunk 0x145354350 -> vtable slot 302 (sub_145503230)
void AVRPawn::Server_SocketGrabbable_Implementation(UGrabbableSocketComponent* Socket, UGrabbableComponent* GrabbableComponent)
{
	if (Socket != nullptr)
	{
		Socket->Multicast_DropOnSocket(GrabbableComponent);
	}
}

// native thunk 0x145354420 -> vtable slot 303 (sub_145503250)
void AVRPawn::Server_SpawnBall_Implementation(TSubclassOf<ADiscEntity> BallClass, const FVector& Location, const FVector& StartingVelocity, const FVector& AngularVelocity)
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
	ADiscEntity* Ball = GetWorld()->SpawnActor<ADiscEntity>(BallClass.Get(), Location, FRotator::ZeroRotator, SpawnParams);
	if (Ball != nullptr)
	{
		Ball->SetVelocity(StartingVelocity); // 0x145378B30 = ADiscEntity::SetVelocity impl
		Ball->SetAngularVelocity(AngularVelocity);
	}
}

// native thunk 0x1453530d0 -> vtable slot 304 (sub_145501F20)
void AVRPawn::ServerBroadcastThrown_Implementation(UGrabbableComponent* grabbableComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity, bool bIsLeftHand)
{
	UGrabComponent* Grabber = bIsLeftHand ? LeftGrabber : RightGrabber;
	if (grabbableComponent != nullptr)
	{
		grabbableComponent->OnThrown.Broadcast(Grabber, throwVelocity, throwAngularVelocity);
	}
}

// native thunk 0x145353000 -> vtable slot 305 (sub_145501F00)
void AVRPawn::ServerBroadcastReleased_Implementation(UGrabbableComponent* grabbableComponent, bool bIsLeftHand)
{
	UGrabComponent* Grabber = bIsLeftHand ? LeftGrabber : RightGrabber;
	if (grabbableComponent != nullptr)
	{
		grabbableComponent->OnReleased.Broadcast(Grabber);
	}
}

// native thunk 0x145352f30 -> vtable slot 306 (sub_145501EE0)
void AVRPawn::ServerBroadcastGrabbed_Implementation(UGrabbableComponent* grabbableComponent, bool bIsLeftHand)
{
	UGrabComponent* Grabber = bIsLeftHand ? LeftGrabber : RightGrabber;
	if (grabbableComponent != nullptr)
	{
		grabbableComponent->OnGrabbed.Broadcast(Grabber);
	}
}

// native thunk 0x14534e950 -> vtable slot 307 (sub_1454E3030)
void AVRPawn::Client_OnClimbedByOther_Implementation(AActor* actor)
{
	if (actor != nullptr && shouldClampSpeedOnGrabbed)
	{
		ClampPawnSpeed(clampSpeedOnGrabbed); // tail jmp 0x1454E11A0 with +0xD4C (mc helper #34, pedis 0x1454e3030)
	}
}

// shipping 0x1454e11a0 (mc helper #34, pedis). |PawnVelocity (+0xDF0) + PendingImpulse (+0xE08)| (sqrt of the squared sum) compared with
// the widened MaxSpeed; GetSafeNormal is the inline one (== 1 / < (double)1e-8f / InvSqrt branches; constant 0x147357438).
void AVRPawn::ClampPawnSpeed(float MaxSpeed)
{
	const FVector TotalVelocity = PawnVelocity + PendingImpulse;
	if (TotalVelocity.Size() > MaxSpeed)
	{
		PendingImpulse += TotalVelocity.GetSafeNormal() * MaxSpeed - TotalVelocity;
	}
}

// shipping 0x145504150 (mc helper #34): stores first; comiss/jae = value >= 0 -> tail jmp ClampPawnSpeed 0x1454e11a0.
void AVRPawn::SetMaxPawnSpeed(float NewMaxPawnSpeed)
{
	MaxPawnSpeed = NewMaxPawnSpeed;
	if (NewMaxPawnSpeed >= 0.f)
	{
		ClampPawnSpeed(NewMaxPawnSpeed);
	}
}

// shipping 0x145503760 (mc helper #34)
void AVRPawn::SetBrakeStrength(float NewBrakeStrength)
{
	if (NewBrakeStrength >= 0.f)
	{
		BrakeStrength = NewBrakeStrength;
	}
	else
	{
		BrakeStrength = PreviousBrakeStrength;
	}
}

// shipping 0x145504210 (mc helper #34)
void AVRPawn::SetSmallThrusterBeginStrength(float NewStrength)
{
	if (NewStrength >= 0.f)
	{
		SmallThrusterBeginStrength = NewStrength;
	}
	else
	{
		SmallThrusterBeginStrength = originalSmallThrusterBeginStrength;
	}
}

// shipping 0x1455041b0 (mc helper #34)
void AVRPawn::SetFloatAC0(float NewValue)
{
	if (NewValue >= 0.f)
	{
		FloatAC0 = NewValue;
	}
	else
	{
		FloatAC0 = DefaultFloatAC0;
	}
}

// shipping 0x1455041e0 (mc helper #34)
void AVRPawn::SetMaxGravitySpeed(float NewMaxGravitySpeed)
{
	if (NewMaxGravitySpeed >= 0.f)
	{
		MaxGravitySpeed = NewMaxGravitySpeed;
	}
	else
	{
		MaxGravitySpeed = DefaultMaxGravitySpeed;
	}
}

// native thunk 0x14534e4c0 -> vtable slot 308 (sub_1454E2EF0)
void AVRPawn::Client_DoTackle_Implementation(const FVector& momentumTransferImpulse, bool forceRelease, int8 tackleGeneration)
{
	DoTackle(momentumTransferImpulse, forceRelease);
	LastTackleGeneration = tackleGeneration;
}

// native thunk 0x14534f5b0 -> vtable slot 309 (sub_1454E4BF0)
void AVRPawn::Client_UpdatePersonalBallIndicator_Implementation(bool bEnable, ADiscEntity* Ball)
{
	if (Ball != nullptr)
	{
		Ball->SetVisibilityOfDiscComponents(bEnable);
	}
}

// native thunk 0x14534f4e0 -> vtable slot 310 (AVRPawn::UpdateBallIndicators)
void AVRPawn::Client_UpdateBallIndicators_Implementation(bool bEnable, ADiscEntity* Ball)
{
	UpdateBallIndicators(bEnable, Ball);
}

// native thunk 0x1453561e0
// impl 0x1454e4af0
void AVRPawn::UpdateBallIndicators(bool bEnable, ADiscEntity* Ball)
{
	if (Ball == nullptr || GameModeSlot == nullptr)
	{
		return;
	}
	UHUDIndicatorComponent* Indicator = Ball->FindComponentByClass<UHUDIndicatorComponent>();
	if (Indicator == nullptr)
	{
		return;
	}
	if (bEnable && GameModeSlot->DiscEntities.Contains(Ball))
	{
		Indicator->AddWidgetsToLocalPlayer();
	}
	else
	{
		Indicator->RemoveWidgetsFromLocalPlayer();
		bEnable = false;
	}
	Ball->SetVisibilityOfDiscComponents(bEnable);
	currentDiscEntity = Ball;
}

// native thunk 0x14534e7e0 -> vtable slot 311 (sub_1454E2FB0)
void AVRPawn::Client_OnClimbActorResponse_Implementation(AActor* grabbedActor, bool predictedTackleToGrabbed, bool appliedTackleToGrabbed, int8 expectedTackleGeneration)
{
	if (grabbedActor != nullptr && grabbedActor->IsA<AVRPawn>() && predictedTackleToGrabbed)
	{
		// 0x1454067E0 = FindComponentByClass<UA2PlayerEntity> (not null-checked in shipping), then the UA2PlayerEntity member 0x14544BC70
		// (not declared by its owner, so written out here): a rejected tackle, or one the replicated tackle generation already covers, drops
		// the local velocity override; otherwise the override is cleared once that generation arrives.
		UA2PlayerEntity* GrabbedEntity = grabbedActor->FindComponentByClass<UA2PlayerEntity>();
		FMassEntityView EntityView = GrabbedEntity->GetEntityView();
		FA2PlayerTransformsFragment& Transforms = EntityView.GetFragmentData<FA2PlayerTransformsFragment>();        // 0x1452ea060
		const FA2PlayerReplicatedDataFragment& RepData = EntityView.GetFragmentData<FA2PlayerReplicatedDataFragment>(); // 0x1452ea500
		if (!appliedTackleToGrabbed || RepData.FrequentData.tackleGeneration >= expectedTackleGeneration)
		{
			Transforms.localVelocityOverrideImpulse = FVector::ZeroVector; // +0x2E0
			Transforms.localVelocityOverrideActive = false;               // +0x2C1
		}
		else
		{
			Transforms.clearVelocityOverrideOnGeneration = expectedTackleGeneration; // +0x2F8
		}
	}
}

// native thunk 0x145353660 -> vtable slot 313 (sub_1455026E0)
void AVRPawn::Server_DoDebugDiscMovement_Implementation()
{
	UE_LOG(LogTemp, Error, TEXT("Debug Disc Movement is not enabled in shipping builds!"));
}

// native thunk 0x14534e3d0 -> vtable slot 317 (sub_1454E2EC0 -> sub_1454E7290)
void AVRPawn::Client_DoSeparation_Implementation(AVRPawn* separatingFrom, const FVector& separationVector)
{
	DisableGrabbingInternal(0.25f);
	const FVector Impulse = separationVector * 50.0;
	PendingImpulse += Impulse;
	PushOffMomentum += Impulse;
}

// native thunk 0x145354760 -> vtable slot 318 (sub_145503670)
void AVRPawn::Server_ToolTaken_Implementation(AA2ToolBase* Tool)
{
	if (Tool != nullptr)
	{
		Tool->Server_ToolTaken();
	}
}

// native thunk 0x1453547f0 -> vtable slot 319 (sub_145503680)
void AVRPawn::Server_ToolTriggerAction_Implementation(AA2ToolBase* Tool, AVRPawn* OwnerPawn, UGrabComponent* Grabber, bool ActionState, EControllerHand Hand)
{
	if (Tool != nullptr)
	{
		Tool->Multicast_TriggerAction(OwnerPawn, Grabber, ActionState, Hand);
	}
}

// native thunk 0x14534ec .. -> vtable slot 321 (sub_1454E34D0)
void AVRPawn::Client_ReportRollbackAvgWorstRemainingTime_Implementation(double AvgWorstRemainingTime)
{
	if (BallSimManager == nullptr || BallSimManager->LocalSimIndex < 0) // +0x480
	{
		return;
	}
	const float Diff = (float)(AvgWorstRemainingTime - TargetRollbackRemainingTime);
	double OffsetDelta;
	if (FMath::Abs(Diff) > 0.05f)
	{
		UE_LOG(LogTemp, Display, TEXT("RBDEBUG: Doing large shift to sim offset, Diff: %f"), Diff);
		OffsetDelta = -Diff;
	}
	else
	{
		OffsetDelta = (Diff > 0.f) ? -0.0015874285714285714 : 0.0015874285714285714;
	}
	BallSimManager->OffsetSimulationTime(BallSimManager->LocalSimIndex, OffsetDelta); // 0x145459e90
}

// native thunk 0x14534e6f0 -> vtable slot 323 (empty in shipping)
void AVRPawn::Client_ExitLoadingScreen_Implementation()
{
}

// native thunk 0x143cba450 -> vtable slot 324 (sub_145502F80)
void AVRPawn::Server_RequestExitLoadingScreen_Implementation()
{
	// shipping sub_14391E110 == UWorld::GetAuthGameMode()
	AA2GameModeBase* GameMode = Cast<AA2GameModeBase>(GetWorld()->GetAuthGameMode());
	GameMode->ExitLoadingPawn(Cast<APlayerController>(Controller));
}

// native thunk 0x145353fb0 -> vtable slot 325 (sub_145503170)
void AVRPawn::Server_SetOptimizedPathToFollow_Implementation(const TArray<FVector_NetQuantize>& NewPathToFollow)
{
	// shipping ignores NewPathToFollow: the server rebuilds the path from its own out-of-bounds history (+0x1F90, 0x1453F5350)
	OutOfBoundsComponent->UpdateRecoveryPath();
}

// native thunk 0x14534f880 -> vtable slot 326 (sub_1454E4E50)
void AVRPawn::Client_UpdateWorldTime_Implementation(double clientTimestamp, double serverTimestamp)
{
	double RoundTrip = GetWorld()->TimeSeconds - clientTimestamp;
	RoundTripSamples.Add(RoundTrip);
	if (RoundTripSamples.Num() == 10)
	{
		TArray<double> Sorted = RoundTripSamples;
		Sorted.Sort(); // 0x1439fd340 (shared ascending TLess IntroSort)
		// average of the 8 middle samples (drop min and max)
		double Sum = 0.0;
		for (int32 Index = 1; Index < 9; ++Index)
		{
			Sum += Sorted[Index];
		}
		RoundTrip = Sum * 0.125;
		RoundTripSamples.RemoveAt(0);
	}

	const double PreviousOffset = ServerTimeOffset;
	double NewOffset = serverTimestamp - clientTimestamp - RoundTrip * 0.5;
	const double Diff = NewOffset - PreviousOffset;
	const double AbsDiff = FMath::Abs(Diff);
	if (AbsDiff <= 0.1)
	{
		if (AbsDiff <= 0.03)
		{
			if (Diff * Diff >= 0.00000000999999993922529)
			{
				NewOffset = FMath::Max(FMath::Min(Diff, 0.001000000047497451), -0.001000000047497451) + PreviousOffset;
			}
			ServerTimeOffset = NewOffset;
		}
		else
		{
			if (Diff * Diff >= 0.00000000999999993922529)
			{
				NewOffset = FMath::Max(FMath::Min(Diff, 0.009999999776482582), -0.009999999776482582) + PreviousOffset;
			}
			ServerTimeOffset = NewOffset;
			UE_LOG(LogTemp, Display, TEXT("medium adjustment needed for serverWorldTimeDelta, is now %f"), NewOffset);
		}
	}
	else
	{
		ServerTimeOffset = NewOffset;
		UE_LOG(LogTemp, Display, TEXT("Large adjustment needed for serverWorldTimeDelta, is now %f"), NewOffset);
	}

	AverageRoundTripTime = (float)RoundTrip;
	if (BallSimManager == nullptr || BallSimManager->LocalSimIndex < 0) // +0x1B38, +0x480
	{
		LastMissedInputs = -1;
		LastMissedInputsCaughtInBuffer = -1;
	}
}

// native thunk 0x145353d00 -> vtable slot 327 (sub_145503010)
void AVRPawn::Server_RequestWorldTime_Implementation(double clientTimestamp)
{
	Client_UpdateWorldTime(clientTimestamp, GetWorld()->TimeSeconds);
}

// native thunk 0x1453542b0 -> vtable slot 328 (sub_1455031B0)
void AVRPawn::Server_SetPlayerNameDecoration_Implementation(const FString& nameDecoration)
{
	storedNameDecoration = nameDecoration;
	OnRep_StoredName();
}

// native thunk 0x145354210 -> vtable slot 329 (sub_1455031E0)
void AVRPawn::Server_SetPlayerName_Implementation(const FString& name)
{
	storedName = name;
	OnRep_StoredName();
	if (APlayerState* State = GetPlayerState())
	{
		State->SetPlayerName(name);
	}
}

// shipping sub_14543C900 (a UA2PhysicsSync-side helper in shipping; a private static of AVRPawn here because UA2PhysicsSync does not
// declare it): drop a rejected local ownership claim: force-release the hand holding the prop, clear the local-claim time and
// re-apply the replicated state.
void AVRPawn::RevertPhysicsSyncOwnershipClaim(UA2PhysicsSync* Sync)
{
	if (UGrabComponent* HoldingGrabber = Sync->grabbableComp->Grabber)
	{
		HoldingGrabber->ForceRelease(true, true); // 0x1454abeb0
	}
	Sync->LocalOwnerPingOverride = -1.f;
	Sync->OnRep_Data(); // 0x145436e20 (UA2PhysicsSync friends AVRPawn)
}

// native thunk 0x14534eea0 -> vtable slot 330 (sub_1454E3830)
void AVRPawn::Client_TakeOwnership_Response_Implementation(AActor* actor, bool success, bool isLeftHand)
{
	if (actor != nullptr)
	{
		UA2PhysicsSync* Sync = actor->FindComponentByClass<UA2PhysicsSync>();
		actor->FindComponentByClass<UGrabbableComponent>();
		if (!success && Sync != nullptr)
		{
			RevertPhysicsSyncOwnershipClaim(Sync); // shipping sub_14543C900
		}
	}
}

// native thunk 0x14534e710 -> vtable slot 332 (sub_1454E2F80)
void AVRPawn::Client_HitProp_Response_Implementation(AActor* actor, bool success)
{
	if (actor != nullptr && !success)
	{
		// shipping sub_1453801A0(actor) returns the actor's UA2PhysicsSync
		if (UA2PhysicsSync* Sync = actor->FindComponentByClass<UA2PhysicsSync>())
		{
			RevertPhysicsSyncOwnershipClaim(Sync); // shipping sub_14543C900
		}
	}
}

// native thunk 0x145353340 -> vtable slot 331 (sub_145502360)
void AVRPawn::Server_AttemptTakeOwnership_Implementation(AActor* actor, AActor* previousOwner, double lastSeenTimestamp, bool isHolding, bool isLeftHandHeld, double timestamp)
{
	if (actor == nullptr)
	{
		return;
	}
	UGrabbableComponent* Grabbable = actor->FindComponentByClass<UGrabbableComponent>();
	UA2PhysicsSync* Sync = actor->FindComponentByClass<UA2PhysicsSync>();
	if (Grabbable == nullptr || Sync == nullptr)
	{
		return;
	}
	const double SyncTimestamp = Sync->PhysicsSyncRepData.timestamp;
	const bool bSyncHeld = Sync->PhysicsSyncRepData.isHolding; // steal immunity applies while the current owner holds it
	AActor* CurrentOwner = Sync->PhysicsSyncRepData.owningActor;
	// Debug events are gated by a UA2Config bool (shipping dereferences +0xC08 unconditionally)
	const bool bDebugEvents = CfgDiscInteractionDebug != nullptr && *CfgDiscInteractionDebug;
	auto SendDebugEvent = [&](const TCHAR* Reason)
	{
		Multicast_DiscInteractionEvent(Grabbable->GetComponentLocation(), storedName, SyncTimestamp, lastSeenTimestamp, FString(Reason));
	};

	bool bSuccess = false;
	if (CurrentOwner == this)
	{
		UE_LOG(LogTemp, Display, TEXT("approved ownership for disc because you already own it"));
		if (bDebugEvents)
		{
			SendDebugEvent(TEXT("Y: already own"));
		}
		bSuccess = true;
	}
	else if (CurrentOwner != previousOwner)
	{
		UE_LOG(LogTemp, Display, TEXT("Denied ownership for disc because of not matching the previous owner"));
		if (bDebugEvents)
		{
			SendDebugEvent(TEXT("N: diff owner"));
		}
	}
	else if (lastSeenTimestamp < Sync->LastOwnershipTimestamp)
	{
		UE_LOG(LogTemp, Display, TEXT("Denied ownership for disc because of outdated timestamp"));
		if (bDebugEvents)
		{
			SendDebugEvent(TEXT("N: outdated ts"));
		}
	}
	else if (bSyncHeld && GetWorld()->TimeSeconds - Sync->OwnershipChangeWorldTime < 0.5)
	{
		UE_LOG(LogTemp, Display, TEXT("Denied ownership because of steal immunity"));
		if (bDebugEvents)
		{
			SendDebugEvent(TEXT("N: steal immunity"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Display, TEXT("approved ownership for disc"));
		Sync->SetOwnershipData(this, isHolding, isLeftHandHeld, timestamp); // shipping 0x1454410f0
		bSuccess = true;
	}
	Client_TakeOwnership_Response(actor, bSuccess, isLeftHandHeld);
}

// native thunk 0x1453536c0 -> vtable slot 333 (sub_1455027F0)
void AVRPawn::Server_HitProp_Implementation(AActor* actor, AActor* previousOwner, double lastSeenTimestamp, double timestamp, const FVector& position, const FVector& force)
{
	if (actor == nullptr)
	{
		return;
	}
	UA2PhysicsSync* Sync = actor->FindComponentByClass<UA2PhysicsSync>();
	if (Sync == nullptr || Sync->bAllowAuthorityOverride)
	{
		return;
	}
	const double SyncTimestamp = Sync->PhysicsSyncRepData.timestamp;
	AActor* CurrentOwner = Sync->PhysicsSyncRepData.owningActor;
	if (CurrentOwner == this)
	{
		if (force.SizeSquared() > 40000.0)
		{
			Sync->RecordOwnershipTimestamp(); // 0x1454137F0
		}
		return;
	}
	const TCHAR* Reason = nullptr;
	if (CurrentOwner != previousOwner)
	{
		Reason = TEXT("diff owner");
	}
	else if (lastSeenTimestamp < Sync->LastOwnershipTimestamp)
	{
		Reason = TEXT("outdated ts");
	}
	else
	{
		Client_HitProp_Response(actor, true);
		Sync->SetOwnershipData(this, false, false, timestamp); // shipping 0x1454410f0
		return;
	}
	if (CfgDiscInteractionDebug != nullptr && *CfgDiscInteractionDebug)
	{
		Multicast_DiscInteractionEvent(actor->GetActorLocation(), storedName, SyncTimestamp, lastSeenTimestamp, FString(Reason));
	}
	Client_HitProp_Response(actor, false);
}

// ---------------------------------------------------------------------------------------------
// Misc UFUNCTIONs (second half of A2__AVRPawn.c)
// ---------------------------------------------------------------------------------------------

FA2PlayerTransformsFragment* AVRPawn::GetTransformsFragment() const
{
	// shipping (inlined at its call sites) entity->HasValidMassHandle() 0x14542CE10 + GetEntityView() 0x145425A80 + GetFragmentData 0x144754EA0.
	// No entity null check in shipping: HasValidMassHandle is called on entity directly (0x1454EA220, 0x1454EFFA5). pawn #9: guard removed.
	// nullptr = this helper's "no handle" result; each shipping site substitutes its own fallback there.
	if (!entity->HasValidMassHandle())
	{
		return nullptr;
	}
	return &entity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>();
}

// shipping 0x1454ea1b0 (name inferred; pawn helper #8, requested by bin1 #12 via Theo)
const FRotator& AVRPawn::GetCurrentHMDRotation() const
{
	// entity (+0x928): HasValidMassHandle 0x14542ce10, GetEntityView 0x145425a80, GetFragmentData 0x144754ea0 (StaticStruct 0x1452ea060)
	if (entity->HasValidMassHandle())
	{
		return entity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>().CurrentHMDRotation; // +0x180
	}
	return FRotator::ZeroRotator; // 0x1494bc3f8
}

// native thunk 0x1453511d0
// impl 0x1454eea30
void AVRPawn::HandleGamemodeStopped()
{
	BoostComponent->bBoostEconomyEnabled = false; // +0x1BE0 -> +0xC8, no null check (0x1454eea37)
	if (HeartCoreComponent != nullptr)
	{
		HeartCoreComponent->SetExcluded(false); // tail jump 0x1454c6be0 (edx = 0)
	}
}

// native thunk 0x1453511f0
// impl 0x1454ef700
void AVRPawn::HandleSpawnPointOverride()
{
	// shipping sub_14137D210 == AActor::HasAuthority
	if (!HasAuthority() || bHasAlreadyBeenTeleportedToOverriddenSpawn)
	{
		return;
	}
	// config.spawnPointSettings (A2ConfigSchema), read through 0x1452dda20.
	uint8* Values = UA2Config::GetConfigValues(this);
	bHasAlreadyBeenTeleportedToOverriddenSpawn = true; // +0x350
	if (*A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::overrideSpawnPoint))
	{
		const FVector OverrideLocation(
			*A2ConfigValuePtr<const float>(Values, A2ConfigKeys::overriddenSpawnLocationX),
			*A2ConfigValuePtr<const float>(Values, A2ConfigKeys::overriddenSpawnLocationY),
			*A2ConfigValuePtr<const float>(Values, A2ConfigKeys::overriddenSpawnLocationZ));
		SetVelocity(FVector::ZeroVector, false);
		const FRotator OverrideRotation(
			*A2ConfigValuePtr<const float>(Values, A2ConfigKeys::overriddenSpawnRotationPitch),
			*A2ConfigValuePtr<const float>(Values, A2ConfigKeys::overriddenSpawnRotationYaw),
			*A2ConfigValuePtr<const float>(Values, A2ConfigKeys::overriddenSpawnRotationRoll));
		TeleportTo(OverrideLocation, OverrideRotation, false, true); // vtable +0x5C8
	}
}

// native thunk 0x145351210
// impl 0x1454efad0
bool AVRPawn::IsCameraAlignedWithVector(const FVector& Vector, float DesiredDot)
{
	const FVector Direction = Vector.GetSafeNormal();
	const FVector CameraForward = vrController ? vrController->vrCamera->GetForwardVector() : FVector::ZeroVector;
	return FVector::DotProduct(CameraForward, Direction) >= DesiredDot;
}

// native thunk 0x145351300
// impl 0x1454efd80
bool AVRPawn::IsInMyParty() const
{
	AVRPawn* LocalPawn = GetLocalVRPawn(GetWorld());
	if (LocalPawn == nullptr)
	{
		return false;
	}
	// shipping 0x145427630 (UA2PlayerEntity): entity Mass handle set (Index and SerialNumber non-zero) ? FA2PlayerCosmeticsFragment::PartyId : -1
	auto GetPartyId = [](const AVRPawn* Pawn) -> int32
	{
		const FA2PlayerCosmeticsFragment* Cosmetics = (Pawn->entity != nullptr && Pawn->entity->MassHandle.Index != 0 && Pawn->entity->MassHandle.SerialNumber != 0)
			? Pawn->GetCosmeticsFragment() : nullptr;
		return Cosmetics != nullptr ? Cosmetics->PartyId : -1;
	};
	const int32 MyPartyId = GetPartyId(this);
	const int32 LocalPartyId = GetPartyId(LocalPawn);
	return LocalPartyId == MyPartyId && MyPartyId != -1;
}

// native thunk 0x1453513c0
// impl 0x1454eff70
bool AVRPawn::IsPointNearCenterOfCamera(const FVector& Position, float DesiredDot)
{
	// pawn #10 (pedis 0x1454eff70..): the no-handle fallback is the static 0x1496AD0F0 = FTransform::Identity's translation
	// (all zero); the camera forward is vrController ? vrCamera->GetForwardVector() (0x143791400) : FVector::ZeroVector
	// (0x1494BC2E0, verified 0x1454f00b4..); the dot product is narrowed to float (cvtpd2ps) before the compare.
	const FA2PlayerTransformsFragment* Transforms = GetTransformsFragment();
	const FVector HeadWorld = Transforms ? Transforms->CurrentHeadTransWorld.GetLocation() : FTransform::Identity.GetLocation();
	const FVector Direction = (Position - HeadWorld).GetSafeNormal();
	const FVector CameraForward = vrController ? vrController->vrCamera->GetForwardVector() : FVector::ZeroVector;
	const float Dot = (float)FVector::DotProduct(CameraForward, Direction);
	return Dot >= DesiredDot;
}

// native thunk 0x1453514d0
// impl sub_1454F11B0 (14 callers)
bool AVRPawn::LocalUnequipItemById(FName InItemId)
{
	for (int32 Index = 0; Index < ItemSlots.Slots.Num(); ++Index)
	{
		if (!ItemSlots.Slots[Index].IsNone() && ItemSlots.Slots[Index] == InItemId)
		{
			// shipping sub_1454EA300 == ItemCatalog.Catalog.Find, sub_145440260 == FA2ItemState::bIsEquipped setter
			FA2ItemState* State = ItemCatalog.Catalog.Find(InItemId);
			State->bIsEquipped = false;
			ItemSlots.Slots[Index] = NAME_None;
			bItemSlotsDirty = true;
			return true;
		}
	}
	return false;
}

// native thunk 0x145351570
// impl 0x1454f1260
bool AVRPawn::LocalUnequipItemBySlot(EA2ItemSlot InItemSlot)
{
	return LocalUnequipItemById(ItemSlots.Slots[(uint8)InItemSlot]);
}

// native thunk 0x145352330
// impl 0x1454f49a0
void AVRPawn::OnRep_HeartCoreProxyVisibility() const
{
	// shipping sub_1454EBF90 == GetRenderer
	if (APlayerRenderer* Renderer = const_cast<AVRPawn*>(this)->GetRenderer())
	{
		Renderer->SetHeartBallProxyVisibility(bHeartCoreProxyVisible);
	}
}

// native thunk 0x145352370
// impl sub_1454F49E0 (6 callers)
void AVRPawn::OnRep_StoredName()
{
	// shipping sub_140FC2CF0: FString concatenation of storedName and storedNameDecoration
	storedNameDecorated = storedName + storedNameDecoration;
	// 0x1454f4a60..0x1454f4ab7: entity (+0x928) read without a null check. A null renderer (+0xB8) skips the call entirely
	// (jz 0x1454f4a71 -> 0x1454f4abc); a null owner (+0x98) or a failed Cast<APlayerRenderer> (0x145332CF0) still calls
	// SetNameTag 0x145440D50 with this = null (xor ebx, ebx at 0x1454f4aa2), as written below.
	if (UA2EntityRenderer* EntityRenderer = entity->renderer)
	{
		APlayerRenderer* Renderer = Cast<APlayerRenderer>(EntityRenderer->GetOwner());
		Renderer->SetNameTag(storedNameDecorated);
	}
	if (APlayerState* State = GetPlayerState())
	{
		State->SetPlayerName(storedName);
	}
}

// native thunk 0x145352390
// impl 0x1454f4af0
void AVRPawn::OnRep_StoredNameDecoration()
{
	OnRep_StoredName();
}

// native thunk 0x145352b90
// impl 0x1454f5790
void AVRPawn::PlayerConfigNetVarsChanged()
{
	// Every value is a UA2Config read (sub_14529DA20 = config value block + offset global + 1).
	uint8* Cfg = UA2Config::GetConfigValues(this);
	auto CfgBool = [Cfg](const FA2ConfigKey& Key) { return *A2ConfigValuePtr<const bool>(Cfg, Key); };
	auto CfgFloat = [Cfg](const FA2ConfigKey& Key) { return *A2ConfigValuePtr<const float>(Cfg, Key); };

	GravityComponent->DefaultPlayerGravity = CfgFloat(A2ConfigKeys::defaultPlayerGravity); // +0x930 -> +0xB4 (0x149C54D18)
	GravityComponent->UpdateTotalGravity();
	bEnableThrusters = CfgBool(A2ConfigKeys::enableThrusters);                   // +0x1C89 (54D64)
	SmallThrusterEndStrength = CfgFloat(A2ConfigKeys::smallThrusterEndStrength); // +0x9B8 (54D40)
	MaxThrusterSpeed = CfgFloat(A2ConfigKeys::maxThrusterSpeed);                 // +0x9A0 (54D58)
	bEnableBrake = CfgBool(A2ConfigKeys::enableBrake);                           // +0xAB8 (54D7C)
	PreviousBrakeStrength = BrakeStrength;                                       // +0xA00 = +0x9EC
	SmallThrusterDeAccelAngleStartCos = FMath::Cos(SmallThrusterDeAccelAngleStartCos * 0.017453292f); // shipping takes cos of the member itself (0x1454f5838)
	BrakeStrength = CfgFloat(A2ConfigKeys::brakeStrength);                       // +0x9EC (54D1C)
	SmallThrusterBeginStrength = CfgFloat(A2ConfigKeys::smallThrusterBeginStrength); // +0x9B0 (54D3C)
	originalSmallThrusterBeginStrength = SmallThrusterBeginStrength;             // +0x9B4
	if (LeftGrabber != nullptr)
	{
		LeftGrabber->bRequireGrabLineOfSight = *CfgEnableEdgeOnlyStaticGrabbing; // 0x1454A9B70: grabber +0x198 = *(+0xC70)
	}
	if (RightGrabber != nullptr)
	{
		RightGrabber->bRequireGrabLineOfSight = *CfgEnableEdgeOnlyStaticGrabbing;
	}
	if (IsLocallyControlled()) // vtable +0x7D8
	{
		const bool bWasHandCollisionEnabled = enableHandCollision;
		enableHandCollision = CfgBool(A2ConfigKeys::enableHandCollision); // +0xA60 (54E38)
		if (!bWasHandCollisionEnabled && enableHandCollision)
		{
			ResetHandCollisions(); // 0x145501900
		}
		bEnableTouchUI = CfgBool(A2ConfigKeys::EnableTouchUI); // +0x952 (54F30)
	}
	shouldClampSpeedOnGrabbed = CfgBool(A2ConfigKeys::shouldClampSpeedOnGrabbed); // +0xD48 (54E74)
	clampSpeedOnGrabbed = CfgFloat(A2ConfigKeys::clampSpeedOnGrabbed);             // +0xD4C (54E78)
	enableGrabBoost = CfgBool(A2ConfigKeys::enableGrabBoost);                     // +0xB5C (54D9C)
	FrictionClimbFrictionStrength = CfgFloat(A2ConfigKeys::FrictionClimbFrictionStrength);         // +0xCF8 (54F20)
	FrictionClimbGripFrictionStrength = CfgFloat(A2ConfigKeys::FrictionClimbGripFrictionStrength); // +0xCFC (54F24)
	StrongFrictionClimbImpactSurfaceAngleThreshold = -FMath::Cos(CfgFloat(A2ConfigKeys::StrongFrictionClimbImpactSurfaceAngleThreshold) * 0.017453292f); // +0xD00 (54F28)
	WeakFrictionClimbImpactSurfaceAngleThreshold = -FMath::Cos(CfgFloat(A2ConfigKeys::WeakFrictionClimbImpactSurfaceAngleThreshold) * 0.017453292f);     // +0xD04 (54F2C)
	RollbackInputOffset = FMath::RoundToInt(CfgFloat(A2ConfigKeys::rollbackInputOffset)); // +0xD1C; offset global 0x149C54ED0 (schema name as decoded)
	if (PushOffSpeedCurve != nullptr) // +0xD20
	{
		FRichCurve& Curve = PushOffSpeedCurve->FloatCurve; // +0x30
		Curve.Reset(); // 0x14387A430
		const FKeyHandle K1 = Curve.AddKey(CfgFloat(A2ConfigKeys::pushOffSpeedKey1), CfgFloat(A2ConfigKeys::pushOffSpeedValue1)); // 0x14385D800
		const FKeyHandle K2 = Curve.AddKey(CfgFloat(A2ConfigKeys::pushOffSpeedKey2), CfgFloat(A2ConfigKeys::pushOffSpeedValue2));
		const FKeyHandle K3 = Curve.AddKey(CfgFloat(A2ConfigKeys::pushOffSpeedKey3), CfgFloat(A2ConfigKeys::pushOffSpeedValue3));
		const FKeyHandle K4 = Curve.AddKey(CfgFloat(A2ConfigKeys::pushOffSpeedKey4), CfgFloat(A2ConfigKeys::pushOffSpeedValue4));
		Curve.SetKeyInterpMode(K1, RCIM_Linear); // 0x14387E410: key byte +0 (InterpMode) = 0, then AutoSetTangents
		Curve.SetKeyInterpMode(K2, RCIM_Linear);
		Curve.SetKeyInterpMode(K3, RCIM_Linear);
		Curve.SetKeyInterpMode(K4, RCIM_Linear);
	}
	if (bDoDebugMovement)
	{
		BoostComponent->bBoostEconomyEnabled = false; // +0x1BE0 -> +0xC8
		bEnableThrusters = true;
		SmallThrusterBeginStrength = 800.0f;
		SmallThrusterEndStrength = 800.0f;
		MaxThrusterSpeed = 800.0f;
		bEnableBrake = true;
		BrakeStrength = 1500.0f;
	}
}

// native thunk 0x145352bd0 (inline)
void AVRPawn::ReEnableDebugBoost()
{
	// impl 0x1454fdff0: +0xC41 = 1, then BoostComponent +0xC8 = 0 (no null check)
	bDebugBoostEnabled = true;
	BoostComponent->bBoostEconomyEnabled = false;
}

// native thunk 0x145356130 (inline)
void AVRPawn::TurnOffAndDisableDebugBoost()
{
	// impl 0x14550ba70: word store clears +0xC40/+0xC41, then BoostComponent +0xC8 = 1 (no null check)
	bDoDebugMovement = false;
	bDebugBoostEnabled = false;
	BoostComponent->bBoostEconomyEnabled = true;
}

// native thunk 0x145352bf0
// impl 0x1454fe6f0
void AVRPawn::RefreshOnlineInventory()
{
	// shipping 0x1454284F0 = World -> GameInstance->GetSubsystem<UA2StoreSubsystem>()
	UGameInstance* GameInstance = GetWorld()->GetGameInstance();
	if (UA2StoreSubsystem* Store = GameInstance ? GameInstance->GetSubsystem<UA2StoreSubsystem>() : nullptr)
	{
		Store->StartLoadingPlayerInventory(); // 0x145442F30
	}
}

// native thunk 0x145352c30
// impl 0x1454fe730
void AVRPawn::ReleaseMagnetHands(bool bLeftHand, bool bRightHand, bool bStartDisableMagnetHandsTimer)
{
	if (bStartDisableMagnetHandsTimer)
	{
		RegrabCooldown = RegrabCooldownDefault;
	}
	if (bLeftHand)
	{
		HandContacts[0].bGrabResetPending = true;
		HandContacts[0].GrabResetVector = FVector::ZeroVector;
	}
	if (bRightHand)
	{
		HandContacts[1].bGrabResetPending = true;
		HandContacts[1].GrabResetVector = FVector::ZeroVector;
	}
}

// shared tail of RemoveItemFromInventoryById / ByGameplayTag (inlined in shipping)
static bool RemoveOneItemFromCatalog(AVRPawn* Pawn, FName ItemId)
{
	FA2ItemState* State = Pawn->ItemCatalog.Catalog.Find(ItemId);
	if (State == nullptr)
	{
		return false;
	}
	// shipping sub_1454138C0(State, -1): Count = Max(Count - 1, 0)
	State->Count = FMath::Max(State->Count - 1, 0);
	if (State->Count == 0)
	{
		if (State->bIsEquipped)
		{
			Pawn->LocalUnequipItemById(ItemId);
		}
		// shipping sub_1454FE7A0 == TMap::Remove
		Pawn->ItemCatalog.Catalog.Remove(ItemId);
	}
	return true;
}

// native thunk 0x145352d60
// impl 0x1454fe900
bool AVRPawn::RemoveItemFromInventoryByGameplayTag(EA2ItemType InItemType, const FGameplayTag& InGameplayTag)
{
	TArray<FName> ItemIds;
	UA2ItemManager::GetAllCatalogItemsOfTypeThatMatchGameplayTag(this, InItemType, InGameplayTag, ItemIds);
	for (const FName& ItemId : ItemIds)
	{
		RemoveOneItemFromCatalog(this, ItemId);
	}
	return ItemIds.Num() > 0;
}

// native thunk 0x145352e30
// impl 0x1454fea70
bool AVRPawn::RemoveItemFromInventoryById(FName InItemId)
{
	return RemoveOneItemFromCatalog(this, InItemId);
}

// native thunk 0x145352ef0 (inline)
void AVRPawn::ResetRotationMode()
{
	if (rotationMode != defaultRotationMode)
	{
		bQueuedToUpdateRotationMode = true;
		QueuedRotationMode = defaultRotationMode;
	}
}

// native thunk 0x145355340 (inline)
void AVRPawn::SetRotationMode(ERotationMode newRotationMode, bool bSetAsDefault, bool bSetRotationModeAfterNextTouch)
{
	if (rotationMode != newRotationMode)
	{
		if (bSetRotationModeAfterNextTouch)
		{
			bQueuedToUpdateRotationMode = true;
			QueuedRotationMode = newRotationMode;
		}
		else
		{
			bQueuedToUpdateRotationMode = false;
			rotationMode = newRotationMode;
			if (bSetAsDefault)
			{
				defaultRotationMode = newRotationMode;
			}
		}
	}
}

// native thunk 0x145354b80 (inline)
void AVRPawn::SetEnableSoccerChin(bool bNewEnableSoccerChin)
{
	bEnableSoccerChin = bNewEnableSoccerChin;
}

// native thunk 0x145354c10 (inline)
void AVRPawn::SetHandReorientationParams(const FHandReorientationParams& newParams)
{
	HandReorientationParams = newParams;
}

// native thunk 0x145354ce0 (inline)
void AVRPawn::SetHeartBall(ADiscEntity* Ball)
{
	HeartBall = Ball;
}

// native thunk 0x145354d70
// impl 0x145504070 (shipping sub_14379C3D0 == UPrimitiveComponent::IgnoreActorWhenMoving)
void AVRPawn::SetIgnoreActorWhileMoving(AActor* Actor, bool shouldIgnore)
{
	rootCollision->IgnoreActorWhenMoving(Actor, shouldIgnore);
	rightHandCollision->IgnoreActorWhenMoving(Actor, shouldIgnore);
	leftHandCollision->IgnoreActorWhenMoving(Actor, shouldIgnore);
}

// native thunk 0x145354e40
// impl sub_1455040D0 (7 callers; sub_14379C5D0 == UPrimitiveComponent::IgnoreComponentWhenMoving)
void AVRPawn::SetIgnoreComponentWhileMoving(UPrimitiveComponent* mesh, bool shouldIgnore)
{
	rootCollision->IgnoreComponentWhenMoving(mesh, shouldIgnore);
	rightHandCollision->IgnoreComponentWhenMoving(mesh, shouldIgnore);
	leftHandCollision->IgnoreComponentWhenMoving(mesh, shouldIgnore);
}

// native thunk 0x145354f10 (inline)
void AVRPawn::SetInTransitionZone(bool bNewInTransitionZone)
{
	bInTransitionZone = bNewInTransitionZone;
}

// native thunk 0x145355070 (inline)
void AVRPawn::SetManualReorientationScale(float newManualReorientationScale)
{
	manualReorientScale = newManualReorientationScale;
}

// native thunk 0x1453552c0 (inline)
void AVRPawn::SetReorientationSpeed(float newReorientationSpeed)
{
	smoothReorientationSpeed = newReorientationSpeed;
}

// native thunk 0x145355180
// impl 0x145504170
void AVRPawn::SetPlayerNameDecoration(const FString& InNameDecoration)
{
	Server_SetPlayerNameDecoration(InNameDecoration);
	storedNameDecoration = InNameDecoration;
	OnRep_StoredName();
}

// native thunk 0x145355480
// impl sub_145504240 (14 callers)
void AVRPawn::SetVelocity(const FVector& vel, bool ignoreLimit)
{
	FVector NewVelocity = vel;
	if (MaxPawnSpeed >= 0.f && !ignoreLimit)
	{
		double Speed = NewVelocity.Size();
		if (Speed > MaxPawnSpeed)
		{
			Speed = FMath::Min((float)MaxPawnSpeed, (float)Speed);
		}
		NewVelocity = NewVelocity.GetSafeNormal() * Speed;
	}
	PawnVelocity = NewVelocity;
	if (ignoreLimit)
	{
		PushOffMomentum = NewVelocity;
	}
}

// native thunk 0x145355570
// impl 0x145504370
void AVRPawn::SetWasWaiting(bool isWaiting)
{
	bWasWaiting = isWaiting;
}

// native thunk 0x145355600
// impl 0x14550b340
void AVRPawn::SpawnTestBall()
{
	const FRotator Rotation = RootComponent ? RootComponent->GetComponentRotation() : FRotator::ZeroRotator;
	// shipping sub_14109D330: rotate the unit X axis by the root rotation
	const FVector Forward = Rotation.RotateVector(FVector(1.0, 0.0, 0.0));
	rand();
	rand();
	rand();
	const FVector Velocity = Forward * 600.0;
	const FVector RootLocation = RootComponent ? RootComponent->GetComponentLocation() : FVector::ZeroVector;
	const FVector SpawnLocation(Forward.X * 150.0 + RootLocation.X, Forward.Y * 150.0 + RootLocation.Y - 50.0, Forward.Z * 150.0 + RootLocation.Z);
	// shipping sub_14534C980 == Server_SpawnBall RPC stub
	Server_SpawnBall(TestBallType, SpawnLocation, Velocity, FVector::ZeroVector);
}

// native thunk 0x145356150
// impl 0x14550bad0
void AVRPawn::UpdateAllBallIndicatorsInGamemode(bool bEnable)
{
	if (!IsLocallyControlled() || GameModeSlot == nullptr || GameModeSlot->DiscEntities.Num() == 0)
	{
		return;
	}
	for (int32 Index = 0; Index < GameModeSlot->DiscEntities.Num(); ++Index)
	{
		ADiscEntity* Disc = Cast<ADiscEntity>(GameModeSlot->DiscEntities[Index]);
		if (Disc == nullptr)
		{
			continue;
		}
		UHUDIndicatorComponent* Indicator = Disc->FindComponentByClass<UHUDIndicatorComponent>();
		if (Indicator == nullptr)
		{
			continue;
		}
		if (bEnable)
		{
			Indicator->AddWidgetsToLocalPlayer();
			Disc->SetVisibilityOfDiscComponents(bEnable);
		}
		else if (!Disc->bIsPersonalBall || (Disc->PlayerWhoSpawnedThisBall != nullptr && Disc->PlayerWhoSpawnedThisBall != this))
		{
			Indicator->RemoveWidgetsFromLocalPlayer();
			Disc->SetVisibilityOfDiscComponents(false);
		}
		currentDiscEntity = Disc;
	}
}

// ---------------------------------------------------------------------------------------------
// Inventory / cosmetics queries
// ---------------------------------------------------------------------------------------------

// shared body of AddItemToInventoryById / ByGameplayTag (inlined twice in shipping)
static int32 AddOneItemToCatalog(AVRPawn* Pawn, FName ItemId)
{
	if (FA2ItemState* State = Pawn->ItemCatalog.Catalog.Find(ItemId))
	{
		// ItemFlags bit 0: stackable (shipping sub_1454138C0(State, 1) == Count = Max(Count + 1, 0))
		if ((State->ItemFlags & 1) != 0)
		{
			State->Count = FMath::Max(State->Count + 1, 0);
		}
		return State->Count;
	}
	FA2ItemState NewState;
	const bool bInitialized = UA2ItemManager::InitItemState(NewState, Pawn->GetWorld(), ItemId); // 0x14542ce30 (context = the world)
	if (bInitialized)
	{
		// shipping sub_1454D4020 == TMap::Emplace
		Pawn->ItemCatalog.Catalog.Add(ItemId, NewState);
		return 1;
	}
	// shipping returns an uninitialized register here
	return 0;
}

// native thunk 0x14534d540
// impl 0x1454dbcc0
int32 AVRPawn::AddItemToInventoryByGameplayTag(EA2ItemType InItemType, const FGameplayTag& InGameplayTag)
{
	TArray<FName> ItemIds;
	UA2ItemManager::GetAllCatalogItemsOfTypeThatMatchGameplayTag(this, InItemType, InGameplayTag, ItemIds);
	for (const FName& ItemId : ItemIds)
	{
		AddOneItemToCatalog(this, ItemId);
	}
	return ItemIds.Num();
}

// native thunk 0x14534d610
// impl 0x1454dbe90
int32 AVRPawn::AddItemToInventoryById(FName InItemId)
{
	return AddOneItemToCatalog(this, InItemId);
}

// native thunk 0x14534fbd0 (inline; shipping sub_143791400 == USceneComponent::GetForwardVector)
FVector AVRPawn::GetCameraForward()
{
	if (vrController != nullptr)
	{
		return vrController->vrCamera->GetForwardVector();
	}
	return FVector::ZeroVector;
}

// native thunk 0x14534fcb0
// impl 0x1454e99d0
FLinearColor AVRPawn::GetCurrentPlayerColor()
{
	FLinearColor Result(1.0f, 1.0f, 1.0f, 1.0f);
	FA2ItemState Item;
	if (GetEquippedItemAtSlot((EA2ItemSlot)8, Item))
	{
		// 0x145424c30, read as a colour preset without a type check (as in shipping)
		const FA2ItemColorPresetMetadata* Preset = static_cast<const FA2ItemColorPresetMetadata*>(UA2ItemManager::FindItemMetadataForState(Item));
		if (Preset != nullptr)
		{
			Result = Preset->PrimaryColor;
		}
	}
	return Result;
}

// native thunk 0x14534fdb0
// impl 0x1454e9aa0
bool AVRPawn::GetEquippedColorPreset(FLinearColor& OutPrimaryColor, FLinearColor& OutSecondaryColor) const
{
	FA2ItemState Item;
	if (GetEquippedItemAtSlot((EA2ItemSlot)8, Item))
	{
		// 0x145424c30, read as a colour preset without a type check (as in shipping)
		const FA2ItemColorPresetMetadata* Preset = static_cast<const FA2ItemColorPresetMetadata*>(UA2ItemManager::FindItemMetadataForState(Item));
		if (Preset != nullptr)
		{
			OutPrimaryColor = Preset->PrimaryColor;
			OutSecondaryColor = Preset->SecondaryColor;
			return true;
		}
	}
	return false;
}

// native thunk 0x145350140
// impl 0x1454ea3b0
int32 AVRPawn::GetItemsFromInventoryBySlot(EA2ItemSlot InItemSlot, TArray<FA2ItemState>& OutItems) const
{
	for (const TPair<FName, FA2ItemState>& Pair : ItemCatalog.Catalog)
	{
		// shipping sub_145430BF0 == SupportedSlots.Contains
		if (Pair.Value.SupportedSlots.Contains(InItemSlot))
		{
			OutItems.Add(Pair.Value);
		}
	}
	return OutItems.Num();
}

// native thunk 0x145350280
// impl 0x1454ea5f0
int32 AVRPawn::GetItemsFromInventoryByType(EA2ItemType InItemType, TArray<FA2ItemState>& OutItems) const
{
	for (const TPair<FName, FA2ItemState>& Pair : ItemCatalog.Catalog)
	{
		if (Pair.Value.ItemType == InItemType)
		{
			OutItems.Add(Pair.Value);
		}
	}
	return OutItems.Num();
}

// native thunk 0x1453506c0
// impl 0x1454eafa0
FTeamColor AVRPawn::GetPawnPreferredTeam() const
{
	const int32 PreferredTeamSlot = 18;
	if (entity != nullptr && GetCosmeticsFragment()->EquippedItems.Num() > PreferredTeamSlot)
	{
		const FName ItemId = GetCosmeticsFragment()->EquippedItems[PreferredTeamSlot];
		// 0x145424ca0, read as team metadata without a type check (as in shipping)
		const FA2ItemTeamMetadata* TeamMetadata = static_cast<const FA2ItemTeamMetadata*>(UA2ItemManager::FindItemMetadata(this, ItemId));
		if (TeamMetadata != nullptr)
		{
			// FTeamColor builder 0x1446fa890 (Primary, Secondary, logo index, team name, row id)
			FTeamColor Color;
			Color.Primary = UKismetMathLibrary::Conv_LinearColorToColor(TeamMetadata->PrimaryColor);     // +0x48
			Color.Secondary = UKismetMathLibrary::Conv_LinearColorToColor(TeamMetadata->SecondaryColor); // +0x58
			Color.TeamLogoIndex = TeamMetadata->TextureArrayEntry.TextureIndex;                       // +0x90
			Color.TeamName = FName(*TeamMetadata->DisplayName);                                     // +0x10 (FName(len, str))
			Color.TeamRowId = ItemId;
			return Color;
		}
		UE_LOG(LogTemp, Warning, TEXT("Equipped item at PreferredTeam slot is not of type FA2ItemTeamMetadata."));
	}
	return MakeNoPreferenceTeamColor();
}

// ---------------------------------------------------------------------------------------------
// Remaining RPC bodies (vtable slots 312..338) and trivial handlers
// ---------------------------------------------------------------------------------------------

// native thunk 0x145353a30 -> vtable slot 312 (sub_145502B40)
void AVRPawn::Server_OnClimbActor_Implementation(AActor* grabbedActor, bool success, bool predictedSeparation, bool predictedTackle, bool predictedTackleInitiator, bool predictedForceRelease)
{
	if (grabbedActor == nullptr || grabbedActor == this)
	{
		return;
	}
	int8 TackleGeneration = 0;
	bool bAppliedTackleToGrabbed = false;
	if (AVRPawn* Other = Cast<AVRPawn>(grabbedActor))
	{
		bool bSeparate = false;
		FVector SeparationVector = FVector::ZeroVector;
		bool bTackle = false;
		bool bTackleOther = false;
		FVector TackleImpulse = FVector::ZeroVector;
		bool bForceRelease = false;
		ResolveClimbOnPlayer(Other, bSeparate, SeparationVector, bTackle, bTackleOther, TackleImpulse, bForceRelease); // 0x14550AE20

		if (bSeparate)
		{
			if (!predictedSeparation)
			{
				Client_DoSeparation(Other, SeparationVector);
			}
			Other->Client_DoSeparation(this, -SeparationVector);
		}
		if (bTackle)
		{
			bool bOtherWay = true;
			if (bTackleOther)
			{
				if ((!predictedTackle || !predictedTackleInitiator) && IsTackleGenerationCurrent())
				{
					++LastTackleGeneration;
					Client_DoTackle(-TackleImpulse, bForceRelease, LastTackleGeneration);
				}
				bOtherWay = false;
			}
			if (bOtherWay && predictedTackle && !predictedTackleInitiator)
			{
				if (Other->IsTackleGenerationCurrent())
				{
					++Other->LastTackleGeneration;
					Other->Client_DoTackle(TackleImpulse, bForceRelease, Other->LastTackleGeneration);
				}
				bAppliedTackleToGrabbed = true;
				TackleGeneration = Other->LastTackleGeneration;
			}
		}
		Other->Client_OnClimbedByOther(this);
	}
	const bool bPredictedTackleToGrabbed = predictedTackle && !predictedTackleInitiator;
	Client_OnClimbActorResponse(grabbedActor, bPredictedTackleToGrabbed, bAppliedTackleToGrabbed, TackleGeneration);
}

// native thunk 0x145353d90 -> vtable slot 314 (sub_145503050)
void AVRPawn::Server_SendPhysicsPropData_Implementation(AActor* actor, const FReplicatedPhysicsObjectData& data)
{
	if (actor == nullptr)
	{
		return;
	}
	UA2PhysicsSync* Sync = actor->FindComponentByClass<UA2PhysicsSync>();
	if (Sync != nullptr && Sync->PhysicsSyncRepData.owningActor == this)
	{
		Sync->ApplyServerData(data); // 0x145415B30 (UA2PhysicsSync friends AVRPawn)
	}
}

// native thunk 0x1453535d0 -> vtable slot 315 (sub_1455022C0)
void AVRPawn::Server_AttemptTakeOwnershipOfSpectatorManager_Implementation(AVRPlayerController* avrPlayerController)
{
	if (avrPlayerController != nullptr)
	{
		// World +0x838 subsystem collection, USpectatorManager::StaticClass 0x1453414D0, then 0x1454AA300 (rdx = controller).
		GetWorld()->GetSubsystem<USpectatorManager>()->TakeOwnership(avrPlayerController);
	}
}

namespace AVRPawnLevelEditor
{
	// Shared out-of-line helper 0x1453ea4e0 (7 callers; owner not identified): the world's game instance as UA2GameInstance.
	static UA2GameInstance* GetA2GameInstance(UWorld* World)
	{
		if (World == nullptr)
		{
			return nullptr;
		}
		return Cast<UA2GameInstance>(World->GetGameInstance());
	}
}

// native thunk 0x145353540 -> vtable slot 316 (sub_145502070)
void AVRPawn::Server_AttemptTakeOwnershipOfLevelEditor_Implementation(AVRPlayerController* avrPlayerController)
{
	if (avrPlayerController == nullptr)
	{
		return;
	}
	if (avrPlayerController->Player == nullptr) // APlayerController +0x338
	{
		return;
	}
	if (Cast<ALevelEditorPawn>(avrPlayerController->GetPawn()) != nullptr) // +0x2D8, ALevelEditorPawn::StaticClass 0x1452D5B90
	{
		return;
	}
	FActorSpawnParameters SpawnParams;
	SpawnParams.Instigator = avrPlayerController->GetInstigator(); // 0x143507C30 (+0x190)
	// 0x1453EA4E0 = Cast<UA2GameInstance>(World->OwningGameInstance), result used without a null check; +0x1F8 = LevelEditorPawn.
	const TSubclassOf<APawn> LevelEditorPawnClass = AVRPawnLevelEditor::GetA2GameInstance(GetWorld())->LevelEditorPawn;
	// *TSubclassOf (IsChildOf APawn::StaticClass 0x143C95D80), then Cast<UBlueprintGeneratedClass> (0x14369E720); UWorld::SpawnActor
	// 0x143ABC570 (Class, nullptr, nullptr, SpawnParams); the result is used unchecked (shipping CastChecked = static cast).
	ALevelEditorPawn* NewPawn = GetWorld()->SpawnActor<ALevelEditorPawn>(Cast<UBlueprintGeneratedClass>(*LevelEditorPawnClass), SpawnParams);
	NewPawn->VRPawn = avrPlayerController->GetPawn(); // +0x3C8 = controller +0x2D8
	avrPlayerController->Possess(NewPawn); // 0x1438303D0
	// AAxPlayerState::StaticClass 0x1452F35B0; the UHT caller 0x1452F59C0 is reached with the cast result unchecked.
	Cast<AAxPlayerState>(avrPlayerController->PlayerState)->SetPresenceString(FString(TEXT("Level Editing")));
	GetWorld()->GetSubsystem<ULevelEditorMinimalSubsystem>()->RegisterPlayer(this, NewPawn); // 0x1452D6EE0 -> 0x1452D6B90
}

// native thunk 0x14534ebd0 -> vtable slot 320 (sub_1454E35B0)
void AVRPawn::Client_SendServerSimResults_Implementation(const FBallSimState& State, const TArray<uint8>& Players, const TArray<FBallSimPlayerInputs>& Inputs, int8 MissedInputs, int8 MissedInputsCaughtInBuffer)
{
	if (BallSimManager == nullptr || BallSimManager->LocalSimIndex < 0) // +0x480
	{
		return;
	}
	LastMissedInputs = MissedInputs;
	LastMissedInputsCaughtInBuffer = MissedInputsCaughtInBuffer;
	for (int32 Index = 0; Index < Inputs.Num(); ++Index)
	{
		bool bAlreadyHadInput = false;
		BallSimManager->AddPlayerInput(BallSimManager->LocalSimIndex, Players[Index], Inputs[Index], true, bAlreadyHadInput); // 0x1454599b0
	}
	BallSimManager->SetPendingServerState(BallSimManager->LocalSimIndex, State); // 0x145477a90
}

// native thunk 0x145351640 -> vtable slot 322 (sub_1454F3720)
void AVRPawn::Multicast_DiscInteractionEvent_Implementation(const FVector& pos, const FString& initiatedPlayer, double lastTimestamp, double newTimestamp, const FString& reason)
{
	FActorSpawnParameters SpawnParams;
	UClass* DebugClass = discInteractionDebugClass.Get();
	AA2DiscInteractionDebug* Debug = Cast<AA2DiscInteractionDebug>(GetWorld()->SpawnActor(DebugClass, nullptr, nullptr, SpawnParams));
	// shipping dereferences the result without a null check
	Debug->SetActorLocation(pos, false, nullptr, ETeleportType::None);
	Debug->SetLifeSpan(15.0f); // vtable +0x3F8, xmm1 = 15.0f (0x1473C7078)
	// 0x14536b250(Debug, initiatedPlayer, lastTimestamp, newTimestamp, reason): the timestamps are not read; text = player + "\n" + reason
	// (each through FText::FromString / ToString), then UTextRenderComponent::SetText (0x14382e450) on Debug->text (+0x2A0).
	Debug->text->SetText(FText::FromString(FText::FromString(initiatedPlayer).ToString() + TEXT("\n") + FText::FromString(reason).ToString()));
}

// native thunk 0x145354680 -> vtable slot 334 (sub_1455033D0)
void AVRPawn::Server_SubmitInputs_Implementation(const TArray<FBallSimPlayerInputs>& Inputs, int32 SimIndex)
{
	if (BallSimManager == nullptr)
	{
		return;
	}
	++SubmittedInputsThisSecond; // +0x1B7C
	int32 MinFrame = MAX_int32;
	int32 NumAccepted = 0;
	for (int32 Index = 0; Index < Inputs.Num(); ++Index)
	{
		FBallSimPlayerInputs Input = Inputs[Index];
		if (Index != Inputs.Num() - 1)
		{
			Input.bMissedInputCaughtInBuffer = true; // every input but the newest was resent from the client's buffer
		}
		bool bAlreadyHadInput = false;
		BallSimManager->AddPlayerInput(SimIndex, PlayerIndex, Input, false, bAlreadyHadInput); // 0x1454599b0
		if (!bAlreadyHadInput)
		{
			++NumAccepted;
			MinFrame = FMath::Min(MinFrame, Input.CommandFrame);
		}
	}
	if (NumAccepted > 0 && RollbackSampleDelay <= RollbackReportTimer) // +0x1B5C / +0x1B78
	{
		const int32 SimFrame = BallSimManager->GetSimulationFrame(SimIndex); // 0x145465650
		RollbackRemainingTimeSamples.Add((float)((double)(MinFrame - SimFrame - 1) * 0.011112));
	}
}

// shipping 0x1454e8da0 (called by ABallSimManager::StepSimulation 0x145464630 for locally controlled players)
void AVRPawn::GenerateBallSimInput(int32 SimIndex, int32 Frame, bool bLastSubStep)
{
	static constexpr float VelocityWindow = 0.022222223f; // dword 0x14A577FDC (two 90 Hz frames)
	FBallSimPlayerInputs Input;
	Input.Head.Rotation.CompressedValue = ABallSimManager::CompressQuat(FQuat::Identity);
	Input.LeftHand.Rotation.CompressedValue = Input.Head.Rotation.CompressedValue;
	Input.RightHand.Rotation.CompressedValue = Input.Head.Rotation.CompressedValue;
	Input.BodyRot.CompressedValue = Input.Head.Rotation.CompressedValue;

	const FTransform& LeftHand = GetFragmentLeftHandTransWorld();   // fragment +0x200
	const FTransform& RightHand = GetFragmentRightHandTransWorld(); // fragment +0x260
	const FTransform& Head = GetFragmentHeadTransWorld();           // fragment +0x1A0

	// Hand contact points sit 1.5 back, 2 inward and 4 down from the hand transform.
	Input.LeftHand.Position = LeftHand.GetTranslation() + LeftHand.GetRotation().RotateVector(FVector(-1.5, -2.0, -4.0));
	Input.LeftHand.Rotation.CompressedValue = ABallSimManager::CompressQuat(LeftHand.GetRotation());
	Input.LeftHand.Velocity = HandPalmVelocitySamplers[0].GetTimeWeightedAverage(VelocityWindow); // +0x8A0
	Input.LeftHand.InstantVelocity = HandPalmVelocitySamplers[0].GetLatest();
	Input.RightHand.Position = RightHand.GetTranslation() + RightHand.GetRotation().RotateVector(FVector(-1.5, 2.0, -4.0));
	Input.RightHand.Rotation.CompressedValue = ABallSimManager::CompressQuat(RightHand.GetRotation());
	Input.RightHand.Velocity = HandPalmVelocitySamplers[1].GetTimeWeightedAverage(VelocityWindow); // +0x8E0
	Input.RightHand.InstantVelocity = HandPalmVelocitySamplers[1].GetLatest();

	Input.Head.Position = GetActorLocation(); // RootComponent ComponentToWorld translation (zero without a root)
	Input.Head.Rotation.CompressedValue = ABallSimManager::CompressQuat(Head.GetRotation());
	Input.Head.Velocity = VelocitySampler720.GetTimeWeightedAverage(VelocityWindow);
	Input.Head.InstantVelocity = VelocitySampler720.GetLatest();

	// Body: the renderer's ChestColliderSocket (UA2AnimationSubsystem 0x145371690, space 1) placed by the actor transform.
	FMatrix ChestMatrix = FMatrix::Identity;
	// Deviation: shipping passes the renderer's instance id unchecked; before the chassis is applied it is -1 (range-checked in this build).
	UA2AnimationSubsystem* AnimationSubsystem = GetWorld()->GetSubsystem<UA2AnimationSubsystem>(); // 0x1453cfff0
	const APlayerRenderer* BodyRenderer = GetRenderer();
	if (AnimationSubsystem != nullptr && BodyRenderer != nullptr && BodyRenderer->AnimationInstanceId != -1)
	{
		AnimationSubsystem->GetSocketMatrix(BodyRenderer->AnimationInstanceId, FName(TEXT("ChestColliderSocket")), 1, ChestMatrix); // renderer +0x944
	}
	ChestMatrix.RemoveScaling(); // 0x14109be20
	const FTransform ActorTransform = GetActorTransform(); // RootComponent +0x1D0 (identity without a root)
	Input.BodyPos = ActorTransform.TransformPosition(ChestMatrix.GetOrigin());
	Input.BodyRot.CompressedValue = ABallSimManager::CompressQuat(ActorTransform.GetRotation() * ChestMatrix.ToQuat());

	Input.HMDVelocity = VelocitySampler760.GetTimeWeightedAverage(VelocityWindow);
	Input.BaseVelocity = PawnVelocity; // +0xDF0
	if (RollbackInputOffset != 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("BallSim: input frame offset %d"), RollbackInputOffset);
	}
	Input.bMissedInputCaughtInBuffer = false;
	Input.bMissedInput = false;
	Input.CommandFrame = Frame + RollbackInputOffset;

	if (!IsValid(BallSimManager))
	{
		UE_LOG(LogTemp, Warning, TEXT("BallSim: pawn has no BallSimManager, looking it up"));
		BallSimManager = Cast<ABallSimManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ABallSimManager::StaticClass())); // 0x14391cb10
	}
	bool bAlreadyHadInput = false;
	BallSimManager->AddPlayerInput(SimIndex, PlayerIndex, Input, false, bAlreadyHadInput); // 0x1454599b0 (no null check in shipping)

	if (SimIndex >= 0)
	{
		if ((double)BallSimInputBuffer.Num() > MaxBufferedBallSimInputs - 1.0)
		{
			BallSimInputBuffer.RemoveAt(0);
		}
		BallSimInputBuffer.Add(Input);
	}
	if (bLastSubStep)
	{
		Server_SubmitInputs(BallSimInputBuffer, SimIndex); // 0x14534ca90
	}
}

// native thunk 0x1453549a0 -> vtable slot 335 (sub_1455036C0)
void AVRPawn::Server_UpdateDiscLastTouchedPosition_Implementation(AActor* Actor)
{
	if (ADiscEntity* Disc = Cast<ADiscEntity>(Actor))
	{
		Disc->networkedReleasePosition = Disc->GetRootComponent() ? Disc->GetRootComponent()->GetComponentLocation() : FVector::ZeroVector;
	}
}

// native thunk 0x145354fa0 -> vtable slot 336 (sub_145504130)
void AVRPawn::SetLaserActive_Implementation(bool state, bool isLeft)
{
	if (isLeft)
	{
		leftLaserActive = state;
	}
	else
	{
		rightLaserActive = state;
	}
}

// native thunk 0x14534db40 -> vtable slot 337 (sub_1454DFE90)
void AVRPawn::BroadcastHighFive_Implementation(const FVector& position, float relativeSpeed) const
{
	OnHighFive.Broadcast(position, relativeSpeed);
}

// native thunk 0x145352350 (inline)
void AVRPawn::OnRep_LasersActive()
{
	FLaserStateUpdatedForBlueprint.Broadcast();
}

// native thunk 0x1452e3e80 (empty in shipping)
void AVRPawn::OnRep_VivoxParticipantID()
{
}

// native thunk 0x145351a90 (empty in shipping; shared with OnRightHandBeginOverlap)
void AVRPawn::OnLeftHandBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
}

// native thunk 0x145351a90 (empty in shipping)
void AVRPawn::OnRightHandBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
}

// shipping sub_1454EFC20: LastTackleGeneration <= the entity's replicated tackleGeneration
// (fragment StaticStruct 0x1452ea500 inferred to be FA2PlayerReplicatedDataFragment: the only fragment with FReplicatedFrequentData at +0)
bool AVRPawn::IsTackleGenerationCurrent() const
{
	// pedis 0x1454efc20 (pawn #8): entity->GetEntityView() 0x145425a80, GetFragmentData 0x144754ea0; no handle or null checks.
	return LastTackleGeneration <= entity->GetEntityView().GetFragmentData<FA2PlayerReplicatedDataFragment>().FrequentData.tackleGeneration; // +0x1C87 <= +0xE3
}

// ---------------------------------------------------------------------------------------------
// Controller change + touch-UI overlap handlers
// ---------------------------------------------------------------------------------------------

static bool IsLocalPlayerPawn(const APawn* Pawn);

// native thunk 0x145351960
// impl 0x1454f38d0
void AVRPawn::OnControllerChanged(APawn* pawn, AController* oldController, AController* newController)
{
	if (oldController != nullptr)
	{
		RemoveTickPrerequisiteActor(oldController);
	}
	if (newController == nullptr)
	{
		return;
	}
	if (AVRPlayerController* VRController = Cast<AVRPlayerController>(newController))
	{
		vrController = VRController;
		LocalInstance = nullptr;
	}
	else
	{
		vrController = nullptr;
	}
	// 0x1434F6070 = AActor::AttachToActor(newController -> this, rules at 0x149543BB8 = {SnapToTarget x3, bWeld false}, NAME_None)
	newController->AttachToActor(this, FAttachmentTransformRules::SnapToTargetIncludingScale, NAME_None);
	AddTickPrerequisiteActor(newController);

	if (IsLocalPlayerPawn(pawn) && vrController != nullptr)
	{
		LocalPawnByWorld.Add(GetWorldInstanceKey(GetWorld()), this);
		LocalInstance = this;
		OnProperLocalBegin(); // 0x1454F46D0
	}
}

// 0x1454DB9F0 (non-UFUNCTION): plays a haptic value on the hand unless a haptic feedback effect is already active there
void AVRPawn::PlayControllerHaptics(EControllerHand Hand, float Frequency, float Amplitude)
{
	const TSharedPtr<FActiveHapticFeedbackEffect>& ActiveEffect = (Hand != EControllerHand::Left) ? vrController->ActiveHapticEffect_Right : vrController->ActiveHapticEffect_Left;
	if (!ActiveEffect.IsValid())
	{
		vrController->SetHapticsByValue(Frequency, Amplitude, Hand);
	}
}

// shipping 0x1453EE890 (game helper, also used outside AVRPawn): standalone, or an autonomous proxy on a client, or locally controlled.
// (shipping also reads Actor+0x150 into a discarded local first; not reconstructed)
static bool IsLocalPlayerPawn(const APawn* Pawn)
{
	if (Pawn == nullptr)
	{
		return false;
	}
	if (Pawn->GetNetMode() == NM_Standalone)
	{
		return true;
	}
	if (Pawn->GetNetMode() == NM_Client && Pawn->GetLocalRole() == ROLE_AutonomousProxy)
	{
		return true;
	}
	return Pawn->IsLocallyControlled();
}

namespace AVRPawnTouchUI
{
	static const FName LeftMouseButtonName(TEXT("LeftMouseButton"));
	/** shipping: OtherComp->GetCollisionObjectType() (vtable +0x5A0) == 18 */
	static constexpr ECollisionChannel TouchUIChannel = (ECollisionChannel)18;
	/** shipping SetTimer rate for the double-click guard (float at 0x147366DEC) */
	static constexpr float DoubleClickDelay = 0.1f;

	static bool IsTimerIdle(FTimerManager& TimerManager, FTimerHandle Handle)
	{
		// shipping sub_143FC0870 == FTimerManager::FindTimer; status byte 2 == ETimerStatus::Paused? (treated as idle)
		return !TimerManager.TimerExists(Handle) || TimerManager.IsTimerPaused(Handle);
	}

	/** Read access to the protected UWidgetInteractionComponent::LastWidgetPath (UE 5.4 +0x280; shipping 0x145352C00 returns its address). */
	struct FWidgetInteractionAccess : public UWidgetInteractionComponent
	{
		static const FWeakWidgetPath& LastPath(UWidgetInteractionComponent* Component)
		{
			return static_cast<FWidgetInteractionAccess*>(Component)->LastWidgetPath;
		}
	};
}

// Shared body of OnLeftUIBeginOverlap / OnRightUIBeginOverlap (two copies in shipping)
static void TouchUIBeginOverlap(AVRPawn* Pawn, bool bRight, UPrimitiveComponent* OtherComp)
{
	using namespace AVRPawnTouchUI;
	if (OtherComp->GetCollisionObjectType() != TouchUIChannel)
	{
		return;
	}
	FTimerManager& TimerManager = Pawn->GetWorldTimerManager();
	FTimerHandle& DoubleClickTimer = bRight ? Pawn->TouchUIDoubleClickDelayTimerR : Pawn->TouchUIDoubleClickDelayTimerL;
	if (!IsTimerIdle(TimerManager, DoubleClickTimer))
	{
		return;
	}
	bool& bBufferEnabled = bRight ? Pawn->RightUITouchingBufferEnabled : Pawn->LeftUITouchingBufferEnabled;
	if (bBufferEnabled)
	{
		return;
	}
	UWidgetInteractionComponent* Interaction = bRight ? Pawn->WidgetInteractionComponentR : Pawn->WidgetInteractionComponentL;
	USphereComponent* UICollision = bRight ? Pawn->RightUICollision : Pawn->LeftUICollision;
	FVector& PlaneNormal = bRight ? Pawn->RightUITouchingPlaneNormal : Pawn->LeftUITouchingPlaneNormal;
	FVector& PlanePoint = bRight ? Pawn->RightUITouchingPlanePoint : Pawn->LeftUITouchingPlanePoint;
	bool& bWasOnWidget = bRight ? Pawn->bWasRInteractorOnWidget : Pawn->bWasLInteractorOnWidget;

	auto SweepTouchPlane = [&]()
	{
		PlaneNormal = OtherComp->GetForwardVector();
		const float ScaledRadius = UICollision->GetScaledSphereRadius();
		const FVector Start = UICollision->GetComponentLocation() + PlaneNormal * ScaledRadius;
		FHitResult Hit;
		// 0x1455045A0(Pawn, Hit, channel 18, Start, -PlaneNormal, ScaledRadius * 3, EDrawDebugTrace::None): LineTraceSingleForObjects
		// (0x143A24CF0) from Start along the direction, object type ConvertToObjectType(18), ignoring the pawn, bTraceComplex / bIgnoreSelf.
		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
		ObjectTypes.Add(UEngineTypes::ConvertToObjectType(TouchUIChannel));
		TArray<AActor*> ActorsToIgnore;
		ActorsToIgnore.Add(Pawn);
		const bool bHit = UKismetSystemLibrary::LineTraceSingleForObjects(Pawn->GetWorld(), Start, Start + (-PlaneNormal) * (double)(ScaledRadius * 3.0f),
			ObjectTypes, true, ActorsToIgnore, EDrawDebugTrace::None, Hit, true, FLinearColor::Red, FLinearColor::Green, 5.0f);
		if (bHit)
		{
			PlanePoint = Hit.Location;
		}
		return Start;
	};

	if (!Interaction->IsOverInteractableWidget() || !Interaction->IsOverFocusableWidget())
	{
		// not over a widget: start the touch buffer
		Pawn->PlayControllerHaptics(bRight ? EControllerHand::Right : EControllerHand::Left, 1.0f, 0.1f);
		(bRight ? Pawn->RightTouchWidgetPath : Pawn->LeftTouchWidgetPath) = FWeakWidgetPath(FWidgetPath()); // 0x141427BB0 / 0x141427580 / 0x14159FE80
		bWasOnWidget = false;
		Interaction->PressPointerKey(FKey(LeftMouseButtonName));
		TimerManager.SetTimer(DoubleClickTimer, FTimerDelegate(), DoubleClickDelay, false);
		SweepTouchPlane();
		bBufferEnabled = true;
		return;
	}

	bWasOnWidget = true;
	// 0x145352C00 returns Interaction + 0x280 = UWidgetInteractionComponent::LastWidgetPath (protected); copied by 0x1454DABD0.
	(bRight ? Pawn->RightTouchWidgetPath : Pawn->LeftTouchWidgetPath) = AVRPawnTouchUI::FWidgetInteractionAccess::LastPath(Interaction);
	if (Pawn->bTouchUIClickOnOverlap)
	{
		UAkGameplayStatics::PostEventAtLocation(Pawn->TouchUISoundOnClick, UICollision->GetComponentLocation(), FRotator::ZeroRotator, Pawn);
		Interaction->PressPointerKey(FKey(LeftMouseButtonName));
		Interaction->ReleasePointerKey(FKey(LeftMouseButtonName));
		Pawn->PlayControllerHaptics(bRight ? EControllerHand::Right : EControllerHand::Left, 1.0f, 1.0f);
		TimerManager.SetTimer(DoubleClickTimer, FTimerDelegate(), DoubleClickDelay, false);
	}
	else
	{
		SweepTouchPlane();
		bBufferEnabled = true;
		// shipping passes the sweep start as the orientation argument
		UAkGameplayStatics::PostEventAtLocation(Pawn->TouchUISoundOnPress, UICollision->GetComponentLocation(), FRotator::ZeroRotator, Pawn);
		Interaction->PressPointerKey(FKey(LeftMouseButtonName));
		Pawn->PlayControllerHaptics(bRight ? EControllerHand::Right : EControllerHand::Left, 1.0f, 1.0f);
	}
}

// Shared body of OnLeftUIEndOverlap / OnRightUIEndOverlap
static void TouchUIEndOverlap(AVRPawn* Pawn, bool bRight, UPrimitiveComponent* OtherComp)
{
	using namespace AVRPawnTouchUI;
	if (OtherComp->GetCollisionObjectType() != TouchUIChannel)
	{
		return;
	}
	bool& bWasOnWidget = bRight ? Pawn->bWasRInteractorOnWidget : Pawn->bWasLInteractorOnWidget;
	if (Pawn->bTouchUIClickOnOverlap)
	{
		bWasOnWidget = false;
		return;
	}
	const bool bBufferEnabled = bRight ? Pawn->RightUITouchingBufferEnabled : Pawn->LeftUITouchingBufferEnabled;
	if (bBufferEnabled)
	{
		return;
	}
	FTimerManager& TimerManager = Pawn->GetWorldTimerManager();
	FTimerHandle& DoubleClickTimer = bRight ? Pawn->TouchUIDoubleClickDelayTimerR : Pawn->TouchUIDoubleClickDelayTimerL;
	if (!IsTimerIdle(TimerManager, DoubleClickTimer))
	{
		return;
	}
	UWidgetInteractionComponent* Interaction = bRight ? Pawn->WidgetInteractionComponentR : Pawn->WidgetInteractionComponentL;
	USphereComponent* UICollision = bRight ? Pawn->RightUICollision : Pawn->LeftUICollision;
	UAkAudioEvent* Sound = (Interaction->IsOverInteractableWidget() && Interaction->IsOverFocusableWidget()) ? Pawn->TouchUISoundOnClick : Pawn->TouchUISoundOnRelease;
	UAkGameplayStatics::PostEventAtLocation(Sound, UICollision->GetComponentLocation(), FRotator::ZeroRotator, Pawn);
	Interaction->ReleasePointerKey(FKey(LeftMouseButtonName));
	Pawn->PlayControllerHaptics(bRight ? EControllerHand::Right : EControllerHand::Left, 1.0f, bWasOnWidget ? 0.2f : 0.1f);
	bWasOnWidget = false;
	(bRight ? Pawn->RightTouchWidgetPath : Pawn->LeftTouchWidgetPath) = FWeakWidgetPath(FWidgetPath()); // 0x141427BB0 / 0x141427580 / 0x14159FE80
	TimerManager.SetTimer(DoubleClickTimer, FTimerDelegate(), DoubleClickDelay, false);
}

// Shared body of OnLeftUIHoverBeginOverlap / OnRightUIHoverBeginOverlap
static void TouchUIHoverBeginOverlap(AVRPawn* Pawn, bool bRight, UPrimitiveComponent* OtherComp)
{
	if (OtherComp->GetCollisionObjectType() != AVRPawnTouchUI::TouchUIChannel)
	{
		return;
	}
	UWidgetInteractionComponent* Interaction = bRight ? Pawn->WidgetInteractionComponentR : Pawn->WidgetInteractionComponentL;
	// shipping sub_1410A22B0 == FVector::Rotation, sub_1437F32E0 == USceneComponent::SetWorldRotation
	const FVector Facing = -OtherComp->GetForwardVector();
	Interaction->SetWorldRotation(Facing.Rotation(), false, nullptr, ETeleportType::None);
}

// native thunk -> impl 0x1454f3a40
void AVRPawn::OnLeftUIBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	TouchUIBeginOverlap(this, false, OtherComp);
}

// native thunk 0x145351f50 -> impl 0x1454f4360
void AVRPawn::OnLeftUIEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	TouchUIEndOverlap(this, false, OtherComp);
}

// impl 0x1454f4640
void AVRPawn::OnLeftUIHoverBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	TouchUIHoverBeginOverlap(this, false, OtherComp);
}

// impl 0x1454f4b00
void AVRPawn::OnRightUIBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	TouchUIBeginOverlap(this, true, OtherComp);
}

// impl 0x1454f5420
void AVRPawn::OnRightUIEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	TouchUIEndOverlap(this, true, OtherComp);
}

// impl 0x1454f5700
void AVRPawn::OnRightUIHoverBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	TouchUIHoverBeginOverlap(this, true, OtherComp);
}

// ---------------------------------------------------------------------------------------------
// Persistent data writes (throttled through timers)
// ---------------------------------------------------------------------------------------------

// shipping log category byte at 0x149C5CAE8 (initializer near 0x140f09926)
DEFINE_LOG_CATEGORY_STATIC(LogA2Persistence, Log, All);
// persistence keys (static FStrings qword_149C5D238 / qword_149C5D248)
static const FString SettingsAndSafetyPersistenceKey(TEXT("safety_and_settings"));
static const FString InventoryPersistenceKey(TEXT("player_inventory"));
// LogA2Progression (shipping global 0x149C08A98): shared category declared in AAProgressionTypes.h (consolidated by the SandboxEngine helper)

// shipping sub_1454E2430 (also called from Tick)
void AVRPawn::WriteInventoryPersistentData()
{
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetGameInstance() == nullptr)
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("AVRPawn::ClientWriteInventoryPersistentData: Failed to write, invalid world, or game instance."));
		return;
	}
	UA2PersistenceSubsystem* Persistence = GetGameInstance()->GetSubsystem<UA2PersistenceSubsystem>();
	if (Persistence == nullptr)
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("AVRPawn::ClientWriteInventoryPersistentData: Failed to write, unable to get persistence subsystem."));
		return;
	}
	FString JsonData;
	// shipping sub_141FAC1B0 == FJsonObjectConverter::UStructToJsonObjectString
	const bool bConverted = FJsonObjectConverter::UStructToJsonObjectString(FA2ItemSlots::StaticStruct(), &ItemSlots, JsonData, 0, 0, 0, nullptr, true);
	if (bConverted)
	{
		Persistence->SaveData(0, InventoryPersistenceKey, JsonData); // 0x14543d5a0
	}
	else
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("AVRPawn::ClientWriteInventoryPersistentData: Failed to write, unable to convert object to JSON."));
	}
}

// shipping sub_1454E2820
void AVRPawn::WriteSettingsAndSafetyPersistentData()
{
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetGameInstance() == nullptr)
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("AVRPawn::ClientWriteSettingsAndSafetyPersistentData: Failed to write, invalid world, or game instance."));
		return;
	}
	UA2PersistenceSubsystem* Persistence = GetGameInstance()->GetSubsystem<UA2PersistenceSubsystem>();
	if (Persistence == nullptr)
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("AVRPawn::ClientWriteSettingsAndSafetyPersistentData: Failed to write, unable to get persistence subsystem."));
		return;
	}
	FString JsonData;
	const bool bConverted = FJsonObjectConverter::UStructToJsonObjectString(FA2SettingsAndSafety::StaticStruct(), &SettingsAndSafetyData, JsonData, 0, 0, 0, nullptr, true);
	if (bConverted)
	{
		Persistence->SaveData(0, SettingsAndSafetyPersistenceKey, JsonData); // 0x14543d5a0
	}
	else
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("AVRPawn::ClientWriteSettingsAndSafetyPersistentData: Failed to write, unable to convert object to JSON."));
	}
}

// native thunk -> impl 0x1454e2570
void AVRPawn::ClientWriteInventoryPersistentDataThrottled()
{
	if (GetWorld() == nullptr)
	{
		return;
	}
	// rate: float 5.0 at 0x147388294
	GetWorld()->GetTimerManager().SetTimer(InventoryWriteTimer, FTimerDelegate::CreateUObject(this, &AVRPawn::WriteInventoryPersistentData), 5.0f, false);
}

// native thunk -> impl 0x1454e2960
void AVRPawn::ClientWriteSettingsAndSafetyPersistentDataThrottled()
{
	if (GetWorld() == nullptr)
	{
		return;
	}
	GetWorldTimerManager().SetTimer(SettingsWriteTimer, FTimerDelegate::CreateUObject(this, &AVRPawn::WriteSettingsAndSafetyPersistentData), 5.0f, false);
}

// shipping 0x1454e2000 (0xfb bytes; name from its UE_LOG record 0x148576DD8, VRPawn.cpp:11288; mc helper #54 from pedis).
// Caller: AVRPlayerController::OnLoginFlowComplete. Same shape as the inventory load request in Tick.
void AVRPawn::ClientReadSettingsAndSafetyPersistentData()
{
	if (bSettingsAndSafetyLoadRequested) // +0x1ED8
	{
		return;
	}
	UA2PersistenceSubsystem* Persistence = GetGameInstance()->GetSubsystem<UA2PersistenceSubsystem>(); // 0x143506B50, 0x145450BC0
	if (Persistence != nullptr)
	{
		bSettingsAndSafetyLoadRequested = true;
		// AddUObject 0x1454d39d0 / 0x1453ce3f0 on the subsystem's native delegates, then the load (tail jump 0x145431940)
		SettingsLoadSucceededHandle = Persistence->OnLoadSucceeded.AddUObject(this, &AVRPawn::ClientPersistenceSubsystemOnLoadSettingsAndSafety); // +0x30 -> +0x1EC0
		SettingsLoadFailedHandle = Persistence->OnLoadFailed.AddUObject(this, &AVRPawn::ClientPersistenceSubsystemOnLoadSettingsAndSafetyFailed); // +0x48 -> +0x1EC8
		Persistence->LoadData(0, SettingsAndSafetyPersistenceKey);
	}
	else
	{
		UE_LOG(LogA2Persistence, Error, TEXT("AVRPawn::ClientReadSettingsAndSafetyPersistentData: unable to get subsystem."));
	}
}


// shipping 0x1454e1bf0
void AVRPawn::ClientPersistenceSubsystemOnLoadSettingsAndSafety(FString UserId, FString KeyName, FString JsonData)
{
	if (KeyName != SettingsAndSafetyPersistenceKey) // case-insensitive compare
	{
		return;
	}
	// 0x1454d5660 = FJsonObjectConverter::JsonObjectStringToUStruct<FA2SettingsAndSafety> (logs its own parse errors)
	if (FJsonObjectConverter::JsonObjectStringToUStruct(JsonData, &SettingsAndSafetyData, 0, 0))
	{
		UAkGameplayStatics::SetRTPCValue(AnnouncerVolumeRTPC, SettingsAndSafetyData.AnnouncerVolume, 0, nullptr, NAME_None);       // +0x1EA0
		UAkGameplayStatics::SetRTPCValue(MusicVolumeRTPC, SettingsAndSafetyData.MusicVolume, 0, nullptr, NAME_None);               // +0x1EA8
		UAkGameplayStatics::SetRTPCValue(SoundEffectsVolumeRTPC, SettingsAndSafetyData.SoundEffectsVolume, 0, nullptr, NAME_None); // +0x1EB0
		UAkGameplayStatics::SetRTPCValue(VOIPVolumeRTPC, SettingsAndSafetyData.VOIPVolume, 0, nullptr, NAME_None);                 // +0x1EB8
		if (UA2VOIPSubsystem* VOIP = GetGameInstance()->GetSubsystem<UA2VOIPSubsystem>()) // game instance +0x100 collection
		{
			VOIP->MuteInput(SettingsAndSafetyData.bMuteMicrophone); // +0x1E90
		}
		OnSettingsAndSafetyUpdated.Broadcast(SettingsAndSafetyData); // 0x14534ad40
	}
	else
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("AVRPawn::ClientPersistenceSubsystemOnLoadSettingsAndSafety: Unable to parse settings and safety."));
	}
	if (UA2PersistenceSubsystem* Persistence = GetGameInstance()->GetSubsystem<UA2PersistenceSubsystem>()) // 0x145450bc0
	{
		if (SettingsLoadSucceededHandle.IsValid())
		{
			Persistence->OnLoadSucceeded.Remove(SettingsLoadSucceededHandle); // 0x14304d760
		}
		if (SettingsLoadFailedHandle.IsValid())
		{
			Persistence->OnLoadFailed.Remove(SettingsLoadFailedHandle);
		}
		bSettingsAndSafetyLoadRequested = false; // +0x1ED8
	}
	else
	{
		UE_LOG(LogA2Progression, Warning, TEXT("AVRPawn::ClientPersistenceSubsystemOnLoadSettingsAndSafety: Unable to get persistence subsystem."));
	}
}

// shipping 0x1454e1ed0
void AVRPawn::ClientPersistenceSubsystemOnLoadSettingsAndSafetyFailed(uint8 Code, const FString& KeyName)
{
	if (KeyName != SettingsAndSafetyPersistenceKey)
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("AVRPawn::ClientPersistenceSubsystemOnLoadSettingsAndSafetyFailed: failed with other key %s."), *KeyName);
		return;
	}
	if (UA2PersistenceSubsystem* Persistence = GetGameInstance()->GetSubsystem<UA2PersistenceSubsystem>())
	{
		if (SettingsLoadSucceededHandle.IsValid())
		{
			Persistence->OnLoadSucceeded.Remove(SettingsLoadSucceededHandle);
		}
		if (SettingsLoadFailedHandle.IsValid())
		{
			Persistence->OnLoadFailed.Remove(SettingsLoadFailedHandle);
		}
		bSettingsAndSafetyLoadRequested = false;
		UE_LOG(LogA2Progression, Warning, TEXT("AVRPawn::ClientPersistenceSubsystemOnLoadSettingsAndSafetyFailed: Code %d."), Code);
	}
	else
	{
		UE_LOG(LogA2Progression, Warning, TEXT("AVRPawn::ClientPersistenceSubsystemOnLoadSettingsAndSafetyFailed: Unable to get persistence subsystem."));
	}
}

// shipping 0x1454e18f0
void AVRPawn::ClientPersistenceSubsystemOnLoadInventory(FString UserId, FString KeyName, FString JsonData)
{
	if (KeyName != InventoryPersistenceKey)
	{
		return;
	}
	FA2ItemSlots LoadedSlots;
	if (FJsonObjectConverter::JsonObjectStringToUStruct(JsonData, &LoadedSlots, 0, 0)) // 0x1454d5460
	{
		for (int32 SlotIndex = 0; SlotIndex < LoadedSlots.Slots.Num(); ++SlotIndex)
		{
			if (LocalEquipItemByIdInternal(LoadedSlots.Slots[SlotIndex], (EA2ItemSlot)SlotIndex)) // 0x1454f0e00
			{
				entity->SetEquippedItems(ItemSlots.Slots); // 0x145440270 (entity +0x928, ItemSlots +0x2038), unchecked
			}
		}
	}
	else
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("AVRPawn::ClientPersistenceSubsystemOnLoadInventory: Unable to parse inventory."));
	}
	if (UA2PersistenceSubsystem* Persistence = GetGameInstance()->GetSubsystem<UA2PersistenceSubsystem>())
	{
		if (InventoryLoadSucceededHandle.IsValid())
		{
			Persistence->OnLoadSucceeded.Remove(InventoryLoadSucceededHandle);
		}
		if (InventoryLoadFailedHandle.IsValid())
		{
			Persistence->OnLoadFailed.Remove(InventoryLoadFailedHandle);
		}
		bInventoryLoadRequested = false; // word +0x2070 = 0x0100
		bInventoryLoaded = true;         // +0x2071
	}
	else
	{
		UE_LOG(LogA2Progression, Warning, TEXT("AVRPawn::ClientPersistenceSubsystemOnLoadInventory: Unable to get persistence subsystem."));
	}
}

// shipping 0x1454e1ac0
void AVRPawn::ClientPersistenceSubsystemOnLoadInventoryFailed(uint8 Code, const FString& KeyName)
{
	if (KeyName != InventoryPersistenceKey)
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("AVRPawn::ClientPersistenceSubsystemOnLoadInventoryFailed: failed with other key %s."), *KeyName);
		return;
	}
	if (UA2PersistenceSubsystem* Persistence = GetGameInstance()->GetSubsystem<UA2PersistenceSubsystem>())
	{
		if (InventoryLoadSucceededHandle.IsValid())
		{
			Persistence->OnLoadSucceeded.Remove(InventoryLoadSucceededHandle);
		}
		if (InventoryLoadFailedHandle.IsValid())
		{
			Persistence->OnLoadFailed.Remove(InventoryLoadFailedHandle);
		}
		bInventoryLoadRequested = false; // +0x2070 (bInventoryLoaded stays false, so Tick asks again)
		UE_LOG(LogA2Progression, Warning, TEXT("AVRPawn::ClientPersistenceSubsystemOnLoadInventoryFailed: Code %d."), Code);
	}
	else
	{
		UE_LOG(LogA2Progression, Warning, TEXT("AVRPawn::ClientPersistenceSubsystemOnLoadInventoryFailed: Unable to get persistence subsystem."));
	}
}

// native thunk 0x14534d980
// impl 0x1454df600
void AVRPawn::BindLuauClasses(ULuauVM* luauVM, UWorld* world)
{
	// impl 0x1454df600: _G.VRPawn. Instance members: "playerIndex" (+0x1C22), "currentVelocity" / "currentPosition" (getters), "GetColor",
	// "GetRenderer" (UFUNCTION). Static functions on the class table, closed over the world: GetLocalPlayer, GetPlayerByID,
	// GetVelocityByID, GetPositionByID, GetLocalVelocity, GetLocalPosition, GetTeamIndexByID.
	A2LuauClasses::ByteProperty("playerIndex", &AVRPawn::PlayerIndex);
	LuauBinding::RegisterNativeProperty(AVRPawn::StaticClass(), "currentVelocity",
		[](lua_State* L, UObject* Self) { LuauBinding::PushVector(L, static_cast<AVRPawn*>(Self)->GetVRPawnVelocity()); return 1; });
	LuauBinding::RegisterNativeProperty(AVRPawn::StaticClass(), "currentPosition",
		[](lua_State* L, UObject* Self) { LuauBinding::PushVector(L, static_cast<AVRPawn*>(Self)->GetActorLocation()); return 1; });
	LuauBinding::RegisterNativeMethod(AVRPawn::StaticClass(), "GetColor",
		[](lua_State* L, UObject* Self) { LuauBinding::PushLinearColor(L, static_cast<AVRPawn*>(Self)->GetCurrentPlayerColor()); return 1; });
	lua_State* L = A2LuauClasses::StateOf(luauVM);
	if (L == nullptr)
	{
		return;
	}
	LuauBinding::EnsureGlobalClassTable(L, "VRPawn");
	lua_getglobal(L, "VRPawn");
	struct FStatic
	{
		static UWorld* World(lua_State* S) { return static_cast<UWorld*>(lua_tolightuserdata(S, lua_upvalueindex(1))); }
		static int32 Id(lua_State* S) { return (int32)luaL_checknumber(S, lua_gettop(S)); } // called with "." or ":"
		static int LocalPlayer(lua_State* S) { LuauBinding::PushObject(S, AVRPawn::GetLocalPlayer(World(S))); return 1; }
		static int PlayerByID(lua_State* S) { LuauBinding::PushObject(S, AVRPawn::GetPlayerByID(World(S), Id(S))); return 1; }
		static int VelocityByID(lua_State* S) { AVRPawn* P = AVRPawn::GetPlayerByID(World(S), Id(S)); LuauBinding::PushVector(S, P ? P->GetVRPawnVelocity() : FVector::ZeroVector); return 1; }
		static int PositionByID(lua_State* S) { LuauBinding::PushVector(S, AVRPawn::GetPositionByID(World(S), Id(S))); return 1; }
		static int LocalVelocity(lua_State* S) { AVRPawn* P = AVRPawn::GetLocalPlayer(World(S)); LuauBinding::PushVector(S, P ? P->GetVRPawnVelocity() : FVector::ZeroVector); return 1; }
		static int LocalPosition(lua_State* S) { AVRPawn* P = AVRPawn::GetLocalPlayer(World(S)); LuauBinding::PushVector(S, P ? P->GetActorLocation() : FVector::ZeroVector); return 1; }
		static int TeamIndexByID(lua_State* S) { lua_pushnumber(S, AVRPawn::GetTeamIndexByID(World(S), Id(S))); return 1; }
	};
	const TPair<const char*, lua_CFunction> Functions[] = {
		{ "GetLocalPlayer", &FStatic::LocalPlayer }, { "GetPlayerByID", &FStatic::PlayerByID }, { "GetVelocityByID", &FStatic::VelocityByID },
		{ "GetPositionByID", &FStatic::PositionByID }, { "GetLocalVelocity", &FStatic::LocalVelocity }, { "GetLocalPosition", &FStatic::LocalPosition },
		{ "GetTeamIndexByID", &FStatic::TeamIndexByID } };
	for (const TPair<const char*, lua_CFunction>& Function : Functions)
	{
		lua_pushlightuserdata(L, world);
		lua_pushcclosure(L, Function.Value, Function.Key, 1);
		lua_setfield(L, -2, Function.Key);
	}
	lua_pop(L, 1);
}

// ---------------------------------------------------------------------------------------------
// Engine virtual overrides
// ---------------------------------------------------------------------------------------------

// vtable slot 114 (0x1454dde50, size 0x17ab)
void AVRPawn::BeginPlay()
{
	if (!bSkipNetVarsSubscriptions)
	{
		if (GetLocalRole() == ROLE_Authority)
		{
			if (UServerProgression* ServerProgression = GetWorld()->GetSubsystem<UServerProgression>())
			{
				ServerProgression->PawnMapping.Add(this, PlayerQuestComponent);
			}
			else
			{
				UE_LOG(LogA2Progression, Error, TEXT("AVRPawn::BeginPlay unable to get server progression to add itself to the pawn mapping."));
			}
		}
		if (IsLocallyControlled())
		{
			if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
			{
				ClientProgression->SetPlayerQuestComponent(PlayerQuestComponent); // shipping 0x144690FF0 (AAProgression owner's setter)
			}
			else
			{
				UE_LOG(LogA2Progression, Error, TEXT("AVRPawn::BeginPlay unable to get ClientProgression, can't set player quest component."));
			}
		}
	}
	if (IsLocallyControlled())
	{
		PushOffSpeedCurve = NewObject<UCurveFloat>(GetTransientPackage());
		PushOffSpeedCurve->FloatCurve.AddKey(0.f, 500.f);
		if (UA2VisualEffectsSubsystem* VisualEffects = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
		{
			VisualEffects->LocalVRPawn = this;
		}
	}
	entity->SetPawn(this); // shipping 0x1454418B0 at 0x1454DE082 (entity +0x928 passed unchecked)
	Super::BeginPlay(); // shipping sub_143C83CE0(this) = APawn::BeginPlay (APawn vtable slot 114, verified)
	// Deviation: the out-of-bounds component broadcasts the starting zone from its own BeginPlay, before the pawn blueprint binds
	// OnActiveZoneTypeChanged to the boost component, so the boost economy never learned it (no free boost on an empty gauge in the
	// station). The starting zone is handed over here, after the blueprint ran.
	if (BoostComponent != nullptr && OutOfBoundsComponent != nullptr)
	{
		BoostComponent->HandleBoostZoneChanged(OutOfBoundsComponent->ActiveZoneType);
	}

	ReceiveControllerChangedDelegate.AddDynamic(this, &AVRPawn::OnControllerChanged);
	if (Controller != nullptr)
	{
		OnControllerChanged(this, nullptr, Controller);
	}
	// shipping 0x1454C93B0 (UGrabComponent init, inlined setter pair)
	LeftGrabber->Pawn = this;
	LeftGrabber->HandScene = LeftHandLocal;
	RightGrabber->Pawn = this;
	RightGrabber->HandScene = RightHandLocal;

	rotationMode = defaultRotationMode;
	SlideRechargeTimers.Reset();
	SlideRechargeTimers.Add(0.f);
	SlideRechargeTimers.Add(0.f);
	GrabBoostChargesRemaining = grabBoostMaxCharges;

	// shipping sub_14391CB10 == UGameplayStatics::GetActorOfClass
	if (AActor* FoundBallSimManager = UGameplayStatics::GetActorOfClass(GetWorld(), ABallSimManager::StaticClass()))
	{
		BallSimManager = Cast<ABallSimManager>(FoundBallSimManager); // shipping only writes the member when an actor was found
	}

	if (!bSkipNetVarsSubscriptions)
	{
		// config.player (FNames 0x149C545F0 "config" / 0x149C545F8 "player"): subscribe (0x1446b90a0 on Holder +0x30), run once, release the
		// path ref, then move the handle into +0xEE0 (same order as UA2FeatureFlagSubsystem::BindToWorld).
		PlayerConfigSubscription = [this]()
		{
			FNetVarRef PlayerConfigRef = FNetVarRef::FindOrAddObject(UNetVarsManager::Get(GetWorld())->netVarSystem->GetRootRef(),
				FName(TEXT("config")), FName(TEXT("player"))); // 0x145358380
			FNetVarSubscriptionHandle Handle = PlayerConfigRef.Holder->SubscriptionManager->Subscribe(PlayerConfigRef, this, &AVRPawn::PlayerConfigNetVarsChanged);
			PlayerConfigNetVarsChanged();
			return Handle;
		}();
	}
	// 0x1454de3a0: a FindLeaf("Test") on the NetVars root whose result is only released at the end of BeginPlay (no other use)
	const TOptional<FNetVarRef> TestRef = UNetVarsManager::Get(GetWorld())->netVarSystem->GetRootRef().FindLeaf(FName(TEXT("Test")), false); // 0x14463fe20

	if (!IsLocallyControlled())
	{
		// shipping also calls the UNetVarsManager getter here (sub_144664960) and discards the result
		netEventsBridge->myManager = GetWorld()->GetSubsystem<UNetEventsManager>();
		UWorld* World = GetWorld();
		if (World != nullptr && World->GetNetMode() == NM_Client)
		{
			rootCollision->SetActive(false, false);
			rootCollision->SetGenerateOverlapEvents(false);
			rootCollision->BodyInstance.SetInstanceNotifyRBCollision(false);
			// 0x143CACDF0 = FBodyInstance::SetPhysicsDisabled (ExecuteWrite on ActorHandle +0x160; identified through its engine caller, the
			// USkeletalMeshComponent::SetAllBodiesBelowPhysicsDisabled lambda 0x143e998c0).
			rootCollision->BodyInstance.SetPhysicsDisabled(true);
			// Shipping then clears bit 0x08 at +0x192 = USceneComponent::bWantsOnUpdateTransform (protected in UE 5.4, not writable here).
			rootCollision->SetShouldUpdatePhysicsVolume(false); // 0x1437F10E0
		}
		HeartCoreComponent->DestroyComponent(false);
		leftHandCollision->SetActive(false, false);
		rightHandCollision->SetActive(false, false);
		leftHandCollision->SetGenerateOverlapEvents(false);
		rightHandCollision->SetGenerateOverlapEvents(false);
		LeftUICollision->DestroyComponent(false);
		RightUICollision->DestroyComponent(false);
		LeftUIHoverCollision->DestroyComponent(false);
		RightUIHoverCollision->DestroyComponent(false);
		BoostComponent->SetActive(false, false);
		BoostComponent->SetComponentTickEnabled(false);
		InteractionCursorRoot->DestroyComponent(false);
		WidgetInteractionComponent->DestroyComponent(false);
		WidgetInteractionComponentL->DestroyComponent(false);
		WidgetInteractionComponentR->DestroyComponent(false);
		ambientSoundComponent->DestroyComponent(false);
		LeftHandRechargeSoundAK->DestroyComponent(false);
		RightHandRechargeSoundAK->DestroyComponent(false);
		headLocal->DestroyComponent(false);
		LeftHandLocal->DestroyComponent(false);
		RightHandLocal->DestroyComponent(false);
		OnRep_StoredName(); // shipping sub_1454F49E0
		if (GetLocalRole() != ROLE_Authority && OutOfBoundsComponent != nullptr)
		{
			OutOfBoundsComponent->DestroyComponent(false);
		}
	}
	else
	{
		if (!bSkipNetVarsSubscriptions)
		{
			// config.spawnPointSettings (0x149C545F0 / 0x149C54CD0); handle moved into +0xF00 (0x1446c3b90) after the first run
			SpawnPointSubscription = [this]()
			{
				FNetVarRef SpawnPointRef = FNetVarRef::FindOrAddObject(UNetVarsManager::Get(GetWorld())->netVarSystem->GetRootRef(),
					FName(TEXT("config")), FName(TEXT("spawnPointSettings"))); // 0x145358380
				FNetVarSubscriptionHandle Handle = SpawnPointRef.Holder->SubscriptionManager->Subscribe(SpawnPointRef, this, &AVRPawn::HandleSpawnPointOverride);
				HandleSpawnPointOverride();
				return Handle;
			}();
		}
		regrabGrabbableComponent->DestroyComponent(false);
		regrabHeadCollision->DestroyComponent(false);
		headLocal->SetVisibility(false); // shipping 0x1437f2740(headLocal, false, EVisibilityPropagation::DirtyOnly)

		// shipping also calls the UNetVarsManager getter here (sub_144664960) and discards the result
		netEventsBridge->myManager = GetWorld()->GetSubsystem<UNetEventsManager>();
		// shipping 0x1446568c0 (UNetEventsManager helper, inlined here because it is not declared on UNetEventsManager yet):
		// a non-authority manager adopts this pawn's bridge as its local bridge and moves the client-events flag over to it.
		// (0x1446568c0 is not declared on UNetEventsManager, so its body is written out here; behaviour identical.)
		if (UNetEventsManager* NetEventsManager = netEventsBridge->myManager)
		{
			if (!NetEventsManager->bHasAuthority)
			{
				if (NetEventsManager->myBridge != nullptr)
				{
					NetEventsManager->myBridge->bClientEventsEnabled = false;
				}
				NetEventsManager->myBridge = netEventsBridge;
				netEventsBridge->bClientEventsEnabled = true;
			}
		}

		Server_RequestWorldTime(GetWorld()->TimeSeconds);
		if (WorldTimeRequestInterval > 0.f)
		{
			FTimerHandle WorldTimeRequestTimer; // shipping keeps the handle in a local
			GetWorld()->GetTimerManager().SetTimer(WorldTimeRequestTimer, FTimerDelegate::CreateUObject(this, &AVRPawn::RequestWorldTime),
				WorldTimeRequestInterval, true, -1.0f);
		}

		ambientSoundComponent->PostAkEvent(playAmbienceSoundEvent, 0, FOnAkPostEventCallback()); // UAkGameObject vtable +0x600
		WidgetInteractionComponent->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);   // 0x149543BC0
		WidgetInteractionComponentL->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		LeftUIHoverCollision->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		WidgetInteractionComponentR->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		RightUIHoverCollision->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

		if (GetLocalRole() == ROLE_Authority)
		{
			Server_SetPlayerName(FString(TEXT("Offline Player"))); // shipping RPC caller 0x14534c7d0
		}

		ApplyCosmeticMaterialData(); // shipping sub_1454DD5C0

		if (bRandomizeColors)
		{
			CosmeticData.MaterialMetadata.BaseColor = FLinearColor::MakeRandomColor(); // shipping sub_141092170
			CosmeticData.MaterialMetadata.MaskColor1 = FLinearColor::MakeRandomColor();
			CosmeticData.MaterialMetadata.MaskColor2 = FLinearColor::MakeRandomColor();
			CosmeticData.MaterialMetadata.MaskColor3 = FLinearColor::MakeRandomColor();
		}
		if (bRandomizeLogoAtlas)
		{
			// MSVC evaluates the arguments right to left: the first rand() goes to Y (as in shipping)
			CosmeticData.MaterialMetadata.LogoAtlasUVOffsets = FVector2D(FMath::RandHelper(10), FMath::RandHelper(10));
		}
		if (bRandomizeMaskAtlas)
		{
			CosmeticData.MaterialMetadata.MaskAtlasUVOffsets = FVector2D(FMath::RandHelper(1), FMath::RandHelper(1));
		}
		CosmeticData.PreferredTeamColor = MakeNoPreferenceTeamColor();
		// 0x145440040 = UA2PlayerEntity::SetCosmeticData (local fragment write + Server_SetCosmeticData)
		entity->SetCosmeticData(CosmeticData.MeshNameMetadata, CosmeticData.MaterialMetadata, CosmeticData.PreferredTeamColor, CosmeticData.CustomTeamColor);
		OnClientCosmeticsCustomizationUpdated.Broadcast(); // shipping sub_143232340

		RightUICollision->OnComponentBeginOverlap.AddDynamic(this, &AVRPawn::OnRightUIBeginOverlap);
		RightUICollision->OnComponentEndOverlap.AddDynamic(this, &AVRPawn::OnRightUIEndOverlap);
		LeftUICollision->OnComponentBeginOverlap.AddDynamic(this, &AVRPawn::OnLeftUIBeginOverlap);
		LeftUICollision->OnComponentEndOverlap.AddDynamic(this, &AVRPawn::OnLeftUIEndOverlap);
		LeftUIHoverCollision->OnComponentBeginOverlap.AddDynamic(this, &AVRPawn::OnLeftUIHoverBeginOverlap);
		RightUIHoverCollision->OnComponentBeginOverlap.AddDynamic(this, &AVRPawn::OnRightUIHoverBeginOverlap);

		if (CfgSpeedLines != nullptr && *CfgSpeedLines)
		{
			if (UA2VisualEffectsSubsystem* VisualEffects = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>())
			{
				VisualEffects->AddSpeedLiningComponent(this, SpeedLinesProperties); // 0x14549DA10 (r8 = this + 0x1EE0), 0x1454dee17
			}
		}
	}

	// common tail (the remote branch joins here in shipping)
	for (FA2PawnFloatSampleHistory* History : { &HandAux[1].FloatHistory, &HandAux[0].FloatHistory })
	{
		History->MaxSamples = 7;
		History->Samples.Reset();
	}
	for (FA2PawnFloatSampleHistory* History : { &HandAux[1].FloatHistory, &HandAux[0].FloatHistory })
	{
		check(History->MaxSamples >= 0);
		History->Samples.Reset(History->MaxSamples);
		for (int32 i = 0; i < History->MaxSamples; ++i)
		{
			History->Samples.Add(0.f);
		}
	}
	if (IsLocallyControlled())
	{
		ResetHandCollisions();
	}

	PlayersByWorld.FindOrAdd(GetWorldInstanceKey(GetWorld())).Add(PlayerIndex, this);

	if (IsLocallyControlled())
	{
		if (UGameInstance* GameInstance = GetGameInstance())
		{
			if (UOfflineBallSimSubsystem* OfflineBallSim = GameInstance->GetSubsystem<UOfflineBallSimSubsystem>()) // shipping sub_1453D01F0
			{
				// shipping sub_14547B6E0: LocalPlayer = this, then sub_14547AD70(OfflineBallSim)
				OfflineBallSim->LocalPlayer = this;
				OfflineBallSim->RefreshOfflineSimulation(); // 0x14547ad70
			}
		}
	}

	if (GetLocalRole() == ROLE_Authority && !bSkipNetVarsSubscriptions)
	{
		if (vrController != nullptr && vrController->VivoxParticipantId.Len() > 0)
		{
			SetVivoxParticipantID(vrController->VivoxParticipantId); // inlined in shipping (assign + push-model dirty, rep index 23)
		}
	}

	SetActorTickEnabled(IsLocallyControlled());

	if (IsLocallyControlled())
	{
		// shipping sub_1454284F0(GetWorld()): the world's game-instance UA2StoreSubsystem
		UGameInstance* StoreGameInstance = GetWorld()->GetGameInstance();
		if (UA2StoreSubsystem* Store = StoreGameInstance ? StoreGameInstance->GetSubsystem<UA2StoreSubsystem>() : nullptr)
		{
			// NOTE (blocked on UA2StoreSubsystem, another owner): shipping AddUObject(this, 0x1454FE720) (0x1453CE3F0) on the store's native multicast at
			//   +0x68 (one bool: inventory load succeeded), which that header does not declare yet. The handler runs 0x1454FE400 on success: for each
			//   store inventory entry, AddItemToInventoryById when its count > 0, a count update on the matching item, RemoveItemFromInventoryById at 0,
			//   then +0x2073 = true and a refresh of +0x1F98. The handle is kept in a local (never removed).
		}
		if (UA2StoreSubsystem* Store = StoreGameInstance ? StoreGameInstance->GetSubsystem<UA2StoreSubsystem>() : nullptr)
		{
			Store->StartLoadingPlayerInventory(); // shipping sub_145442F30
		}
		GrantItemBundle(FName(TEXT("BundleDefaultInventory")), false);    // shipping sub_1454F0650
		GrantItemBundle(FName(TEXT("BundleDefaultEquippedItems")), true); // shipping sub_1454F0650
	}
	// (TestRef's destructor releases the "Test" lookup here, 0x144675a60)
}

// shipping 0x1455018D0 (looping timer target)
void AVRPawn::RequestWorldTime()
{
	Server_RequestWorldTime(GetWorld()->TimeSeconds);
}

// shipping 0x145501900
void AVRPawn::ResetHandCollisions()
{
	if (IsLocallyControlled())
	{
		const FVector HeadWorldLocation = headLocal->GetComponentLocation();
		rightHandCollision->SetWorldLocation(HeadWorldLocation); // sub_1437F29C0(comp, loc, false, nullptr, None)
		leftHandCollision->SetWorldLocation(HeadWorldLocation);

		// per-hand state reset (field meanings unknown until the movement update 0x145507980 is reconstructed; the 24-byte
		// constant 0x1494BC2E0 the vectors are reset to is all zeros = FVector::ZeroVector)
		auto ResetHand = [](FA2PawnHandContactState& Contact, FA2PawnHandAuxState& Aux)
		{
			Contact.Hit = FHitResult();
			Contact.PreviousHit = FHitResult();
			Contact.bColliding = false; // shipping: one dword store over +0x1F0..+0x1F3
			Contact.bSliding = false;
			Contact.bSlidePaddling = false;
			Contact.bCarving = false;
			Contact.Qword1F8 = 0;
			Contact.PreviousHit.bBlockingHit = false; // bit 0 of block +0x1A5
			Contact.Vector228 = FVector::ZeroVector;
			Contact.ContactTime = 0.f;
			Contact.Vector260 = FVector::ZeroVector;
			Aux.Byte00 = false;
			Aux.Qword40 = 0;
			Aux.Qword48 = 0;
			Aux.Qword28 = 0;
			Aux.Qword30 = 0;
			Aux.Int38 = 0;
			Aux.Qword50 = 0;
			Aux.Int70 = 0;
			Aux.Byte90 = false;
			Aux.Vector78 = FVector::ZeroVector;
		};
		ResetHand(HandContacts[0], HandAux[0]); // +0x1288 / +0x18D0
		ResetHand(HandContacts[1], HandAux[1]); // +0x1508 / +0x1968
		Qword1AC0 = 0;
		Qword1AC8 = 0;
		lastGrabbablePropWhacked = nullptr; // +0x18C8
	}
}

// vtable slot 115 (0x1454e7b00)
void AVRPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	OnBeforeDestroy.Broadcast();
	if (GetWorld() != nullptr)
	{
		GetWorld()->GetSubsystem<ULevelEditorMinimalSubsystem>()->UnregisterPawn(this); // 0x1452D6EE0 -> 0x1452D6C40
	}
	if (vrController != nullptr)
	{
		if (LocalInstance == this)
		{
			LocalInstance = nullptr;
		}
		if (GetLocalInstanceWithWorld(GetWorld()) == this)
		{
			LocalPawnByWorld.Remove(GetWorldInstanceKey(GetWorld()));
		}
	}
	const int32 WorldKey = GetWorldInstanceKey(GetWorld());
	if (TMap<int32, AVRPawn*>* Players = PlayersByWorld.Find(WorldKey))
	{
		if (Players->Contains(PlayerIndex))
		{
			Players->Remove(PlayerIndex);
			if (Players->Num() == 0)
			{
				PlayersByWorld.Remove(WorldKey);
			}
		}
	}

	ReceiveControllerChangedDelegate.RemoveDynamic(this, &AVRPawn::OnControllerChanged);

	UWorld* World = GetWorld();
	const bool bIsClient = World != nullptr && World->GetNetMode() == NM_Client;
	if (!bIsClient && EndPlayReason == EEndPlayReason::Destroyed)
	{
		if (PersonalBallSpawner != nullptr && IsValid(PersonalBallSpawner))
		{
			PersonalBallSpawner->KillPersonalBall(PlayerIndex); // 0x1453A3AF0 (+0x1C18, +0x1C22)
			PersonalBallSpawner = nullptr;
		}
		if (HeartBall != nullptr && IsValid(HeartBall))
		{
			HeartBall->Destroy();
			HeartBall = nullptr;
		}
		GetTicketManagerAndClearTeam(false, true);
	}
	if (EndPlayReason != EEndPlayReason::Quit && !bSkipNetVarsSubscriptions)
	{
		A2UnsubscribeNetVar(this, PlayerConfigSubscription); // 0x145404b90, copy of +0xEE0
		if (IsLocallyControlled()) // vtable +0x7D8
		{
			A2UnsubscribeNetVar(this, SpawnPointSubscription); // copy of +0xF00
		}
	}
	if (CfgSpeedLines != nullptr && *CfgSpeedLines && IsLocallyControlled() && GetWorld() != nullptr)
	{
		if (UA2VisualEffectsSubsystem* VisualEffects = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>()) // 0x145358600
		{
			VisualEffects->RemoveSpeedLiningComponent(this); // 0x1454C0110
		}
	}
	Super::EndPlay(EndPlayReason);
}

// vtable slot 158 (0x14550b710)
void AVRPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (IsLocallyControlled())
	{
		if (bQueueTimerActive && QueueTimerEndTime < GetWorld()->TimeSeconds)
		{
			Server_HandleQueueTimerEnded();
		}
		UpdateLocalMovement(ControllerState, ControllerHeadDelta, DeltaSeconds); // shipping 0x145507980
		HeadLocation = headLocal->GetComponentLocation();
	}

	if (GetLocalRole() == ROLE_Authority)
	{
		const int32 SampleCount = RollbackRemainingTimeSamples.Num();
		RollbackReportTimer += DeltaSeconds;
		if (SampleCount > RollbackReportMinSamples && RollbackReportTimer > RollbackReportInterval)
		{
			RollbackReportTimer = 0.f;
			float Sum = 0.f;
			for (float Sample : RollbackRemainingTimeSamples)
			{
				Sum += (Sample >= 0.f) ? Sample * 0.75f : Sample;
			}
			// 0x14550b8e3..0x14550b8f1: xmm1 = Sum / (float)SampleCount, widened to double for the RPC
			Client_ReportRollbackAvgWorstRemainingTime(Sum / SampleCount);
			RollbackRemainingTimeSamples.Reset();
		}
		SubmittedInputsTimer += DeltaSeconds;
		if (SubmittedInputsTimer >= 1.0f)
		{
			SubmittedInputsThisSecond = 0;
			SubmittedInputsTimer = 0.f;
		}
	}

	if (IsLocalPlayerPawn(this) && bInventoryPersistenceEnabled)
	{
		if (bInventoryLoaded)
		{
			if (bItemSlotsDirty)
			{
				WriteInventoryPersistentData();
				bItemSlotsDirty = false;
			}
		}
		else if (!bInventoryLoadRequested)
		{
			UA2PersistenceSubsystem* Persistence = GetGameInstance()->GetSubsystem<UA2PersistenceSubsystem>();
			if (Persistence != nullptr)
			{
				bInventoryLoadRequested = true;
				InventoryLoadSucceededHandle = Persistence->OnLoadSucceeded.AddUObject(this, &AVRPawn::ClientPersistenceSubsystemOnLoadInventory); // +0x2058
				InventoryLoadFailedHandle = Persistence->OnLoadFailed.AddUObject(this, &AVRPawn::ClientPersistenceSubsystemOnLoadInventoryFailed); // +0x2060
				Persistence->LoadData(0, InventoryPersistenceKey); // 0x145431940
			}
			else
			{
				UE_LOG(LogA2Persistence, Error, TEXT("AVRPawn::ClientReadInventoryPersistentData: unable to get subsystem."));
			}
		}
	}
}

// vtable slot 160 (0x1454efe50)
bool AVRPawn::IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const
{
	if (const AVRPlayerController* ViewerController = Cast<AVRPlayerController>(RealViewer))
	{
		if (APawn* ViewerPawn = ViewerController->GetPawn())
		{
			if (AVRPawn* ViewerVRPawn = Cast<AVRPawn>(ViewerPawn))
			{
				if (ViewerVRPawn->IsLocallyControlled() || ViewerVRPawn->GameModeSlot == GameModeSlot)
				{
					return true;
				}
			}
			if (ViewerPawn->IsA<ASpectatorCameraManagerPawn>() || ViewerPawn->IsA<A2LoadingPlayer>())
			{
				return true;
			}
		}
	}
	// shipping sub_14350CA60(this, SrcLocation)
	return IsWithinNetRelevancyDistance(SrcLocation);
}

// vtable slot 186 (0x14550b5f0)
void AVRPawn::TeleportSucceeded(bool bIsATest)
{
	if (IsLocallyControlled())
	{
		ResetHandCollisions(); // shipping sub_145501900
	}
	Super::TeleportSucceeded(bIsATest);
}

// vtable slot 247 (0x1454f3890)
void AVRPawn::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();
	SetActorTickEnabled(IsLocallyControlled());
}

// vtable slot 251 (0x1454efe20)
bool AVRPawn::IsLocallyControlled() const
{
	if (Controller == nullptr && OwningController != nullptr)
	{
		return OwningController->IsLocalController();
	}
	return Super::IsLocallyControlled();
}

// ---------------------------------------------------------------------------------------------
// ITicketHolder overrides (shipping ITicketHolder secondary vtable 0x14854d568 at AVRPawn+0x348).
// In shipping the interface slots are filled directly by the UHT-generated RPC callers / AVRPawn functions;
// Slots 2,5,7,8,29,31,36 are those Client_* UHT callers themselves (ITicketHolder uses the same names), so no forwarders here.
// ---------------------------------------------------------------------------------------------

// slot 10 (0x14534b850 -> sub_1454EB150, GetPawnTeamIndex body)
int8 AVRPawn::GetTicketTeamIndex() const
{
	return GetTeamIndexInternal();
}

// slot 12 (0x14534b770)
int32 AVRPawn::GetCurrentTicket() const
{
	return PawnCurrentTicket;
}

// slot 18 (0x14534b890): copy of storedName
FString AVRPawn::GetTicketHolderName() const
{
	return storedName;
}

// slot 13 (0x14534ba90 -> SetPawnCurrentTicket)
void AVRPawn::SetCurrentTicket(int32 Ticket)
{
	SetPawnCurrentTicket(Ticket);
}

// slot 14 (0x14534bac0): writes CurrentTeamIndex (+0x1D78)
void AVRPawn::SetTicketTeamIndex(uint8 TeamIndex)
{
	CurrentTeamIndex = (int8)TeamIndex;
}

// slot 22 (0x14534bc50)
void AVRPawn::SetArenaSignUpAlertReceived(bool bReceived)
{
	bArenaSignUpAlertReceived = bReceived;
}

// slot 23 (0x14534b9c0)
bool AVRPawn::GetArenaSignUpAlertReceived() const
{
	return bArenaSignUpAlertReceived;
}

// slot 27 (0x14534ba30)
void AVRPawn::SetTicketModuleSlot(AModuleSlot* Slot)
{
	GameModeSlot = Slot;
}

// mc #43: slots 11, 15, 16, 20, 21, 25, 32-35 (interface slots added by mc #45; thunks decompiled, scratchpad\mc43	h.c).
// slot 11 (0x14534b7b0): GetPawnPreferredTeam body 0x1454eafa0
FTeamColor AVRPawn::GetTicketPreferredTeam() const
{
	return GetPawnPreferredTeam();
}

// slot 15 (0x14534ba00 -> SetColorAndTeamIndex body 0x1454e4e10)
void AVRPawn::SetTicketTeamColor(const FTeamColor& TeamColor, int8 TeamIndex)
{
	SetColorAndTeamIndex(TeamColor, TeamIndex);
}

// slot 16 (0x14534bc20 -> SetWasWaiting body 0x145504370)
void AVRPawn::SetTicketWasWaiting(bool bWaiting)
{
	SetWasWaiting(bWaiting);
}

// slot 20 (0x14534bc80): copy of SlotID (+0x1D80)
FString AVRPawn::GetTicketSlotID() const
{
	return SlotID;
}

// slot 21 (0x14534bcf0): bWasWaiting (+0x1D61)
bool AVRPawn::GetTicketWasWaiting() const
{
	return bWasWaiting;
}

// slot 25 (0x14534b680): GameModeSlot (+0x1D18)
AModuleSlot* AVRPawn::GetTicketModuleSlot() const
{
	return GameModeSlot;
}

// slot 32 (0x14534ae70 -> ChangeCollisionType body 0x1454e08c0)
void AVRPawn::SetTicketCollisionType(FName CollisionType)
{
	ChangeCollisionType(CollisionType);
}

// slot 33 (0x14534b650 -> DisableGrabbingFor body 0x1454e71c0)
void AVRPawn::DisableTicketHolderGrabbing(float Time)
{
	DisableGrabbingFor(Time);
}

// slot 34 (0x14534b6c0): virtual GetGravityDirection() (vtable +0x788, APawn slot 241)
FVector AVRPawn::GetTicketHolderGravityDirection() const
{
	return GetGravityDirection();
}

// slot 35 (0x14534bbd0): SetVelocity(copy, bIgnoreLimit) (0x145504240)
void AVRPawn::SetTicketHolderVelocity(FVector Velocity, bool bIgnoreLimit)
{
	SetVelocity(Velocity, bIgnoreLimit);
}

// impl 0x1454dbb40 (non-UFUNCTION; called by AVRPlayerController::Tick)
void AVRPawn::SetControllerState(const FVRControllerState& State, const FVector& HeadDelta)
{
	if (IsLocallyControlled())
	{
		ControllerState = State;
		ControllerHeadDelta = HeadDelta;
		if (HeadlessClientController != nullptr)
		{
			ControllerState = HeadlessClientController->ControllerState; // 0x14549ffa0: 0x110-byte copy from +0x58 (scripted input wins)
		}
	}
}



// ============================================================================================================================
// Local movement update (shipping 0x145507980) and its AVRPawn callees. Reconstructed by pawn helper #7.
// ============================================================================================================================

// AVRPawn file-local globals and helpers used by the movement update (the former other-class copies are now member calls:
// UGrabComponent::IsClimbing/IsHolding/IsHoldingChannel15Object/GetHandLocation, UA2GravityComponent::GetGravityImpulse).
namespace AVRPawnMovementCalls
{
	/** shipping global float 0x1495DFB18 (.data, initial 0.5): smooth quat turn input deadzone. */
	static float SmoothQuatTurnDeadzone = 0.5f;
	/** shipping global float 0x1495DF4EC (.data, initial 100.0): lastMomentumTransferPlayer is dropped beyond twice this distance. */
	static float MomentumTransferRange = 100.0f;
	/** shipping .data FVectors read by GetHandCollisionTransform 0x1454E9D70 (initial values from the exe). */
	static FVector RightHandCollisionOffset(-3.0, 2.0, -2.0);  // 0x1495DFAB8
	static FVector LeftHandCollisionOffset(-3.0, -2.0, -2.0);  // 0x1495DFAD0
	static FVector LeftPalmCollisionOffset(-3.1, -3.0, -4.4);  // 0x1495DFAE8
	static FVector RightPalmCollisionOffset(-3.1, 3.0, -4.4);  // 0x1495DFB00
	/** shipping global byte 0x149C5D260 (.bss, 0; also read at 0x145503bad / 0x14550c5d2 / 0x14550c764; writer not identified). */
	static bool bForcePalmCollisionOffset = false;

	// Hand-collision globals (pawn #10; values from the exe, dynamic initialisers decoded with pedis).
	/** 0x1495DFA98 (3.65): hand collision sphere radius (palm offset length in loop 1, sweep palm test). */
	static float HandSphereRadius = 3.65f;
	/** 0x1495DFA9C (0.0823333): velocity sampler window for the paddle-release push-off. */
	static float PushOffSampleWindow = 0.0823333f;
	/** 0x1495DFB34 (1.0): divisor of the palm rotational velocity in loop 1. */
	static float HandRotVelDivisor = 1.0f;
	/** 0x1495DFB20 (1.0): scale of the along/perpendicular paddle correction terms in loop 1. */
	static float PaddleCorrectionScale = 1.0f;
	/** 0x1495DFA80 (0.70710677): new-normal threshold in UpdateHandContact / sweep palm test. */
	static float HandNewNormalCos = 0.70710677f;
	/** 0x1495DFAAC (6600.0): FrictionStrength with grab friction / high-friction materials. */
	static float GrabFrictionStrength = 6600.0f;
	/** 0x1495DFA94 (4.5): IsHandMovingAlongSurface angular speed threshold. */
	static float HandAngularSpeedThreshold = 4.5f;
	/** 0x1495DFA88 (45.0): IsHandSlideAllowed surface angle limit. */
	static float HandSlideMaxSurfaceAngle = 45.0f;
	/** 0x1495DFB1C (byte, 1): UpdateHandContactState keeps paddling instead of clearing bSliding when tangential speed is high. */
	static bool bPaddleKeepsSliding = true;
	/** 0x149C5D261 (.bss byte, 0; writer not identified): IsHandMovingAlongSurface always true. */
	static bool bForceHandMovingAlongSurface = false;
	/** 0x149C5D263 (.bss byte, 0; only reference is the read at 0x1454fa6ad, writer not identified; name inferred): UpdateHandCollisions
	 *  applies the loop-1 push-off velocity again after the root move when no hand is touching. */
	static bool bPushOffWithoutHandContact = false;
	// UpdateHandCollisions loop 3 globals (mc helper #54; values read from the exe with pedis; names inferred).
	/** 0x1495DFAA8 (190.0): grab reset: minimum root speed for the "fast" normal-speed test. */
	static float HandGrabResetMinSpeed = 190.0f;
	/** 0x149C5D25C (.bss float, 0; only reference is the read at 0x1454fa651, writer not identified): grab reset normal speed when fast. */
	static float HandGrabResetFastNormalSpeed = 0.0f;
	/** 0x1495DFAA4 (140.0): grab reset normal speed. */
	static float HandGrabResetNormalSpeed = 140.0f;
	/** 0x1495DFAB0 (20.0): grab reset: distance the hand moved since GrabResetVector was taken. */
	static float HandGrabResetDistance = 20.0f;
	/** 0x1495DFAA0 (1.1): scale of the root velocity fed to ComputePushOffVelocity when a colliding hand is not sliding. */
	static float HandReleasePushOffScale = 1.1f;
	/** 0x1495DFB30 (byte, 1): loop 3 runs the per-hand contact haptics 0x1454FC780 when a controller is present. */
	static bool bHandContactHaptics = true;
	/** .bss floats set by dynamic initialisers from MomentumTransferRange (0x1495DF4EC = 100): */
	static float HandSlideTangentialSpeedMax = MomentumTransferRange * 0.05f; // 0x149C5D1B4 (init 0x140f0bdc0)
	static float HandMoveAlongSpeedA = MomentumTransferRange * 9.0f;         // 0x149C5D1C4 (init 0x140f0b820)
	static float HandMoveLinearSpeed = MomentumTransferRange * 3.0f;         // 0x149C5D1D4 (init 0x140f0b840)
	static float HandMoveTangentSpeed = MomentumTransferRange * 3.0f;        // 0x149C5D230 (init 0x140f0b860)

	// shipping 0x1454EF940 (AVRPawn file-local): is the widget (or its parent) an SButton. Takes the pinned pointer by value.
	static bool IsSButtonWidget(TSharedPtr<SWidget> Widget)
	{
		if (Widget.IsValid())
		{
			if (Widget->GetType() == FName(TEXT("SButton")))
			{
				return true;
			}
			bool bParentIsButton = false;
			if (Widget->IsParentValid())
			{
				bParentIsButton = Widget->GetParentWidget()->GetType() == FName(TEXT("SButton"));
			}
			return bParentIsButton;
		}
		return false;
	}

	// Touch-UI buffer release check; shipping inlines this twice in 0x145507980 (left at +0x628.., right at +0x688..).
	static void UpdateTouchUIBuffer(AVRPawn* Pawn, bool bRight)
	{
		bool& bBufferEnabled = bRight ? Pawn->RightUITouchingBufferEnabled : Pawn->LeftUITouchingBufferEnabled;
		if (!bBufferEnabled)
		{
			return;
		}
		USphereComponent* UICollision = bRight ? Pawn->RightUICollision : Pawn->LeftUICollision;
		UWidgetInteractionComponent* Interaction = bRight ? Pawn->WidgetInteractionComponentR : Pawn->WidgetInteractionComponentL;
		const FVector& PlaneNormal = bRight ? Pawn->RightUITouchingPlaneNormal : Pawn->LeftUITouchingPlaneNormal;
		const FVector& PlanePoint = bRight ? Pawn->RightUITouchingPlanePoint : Pawn->LeftUITouchingPlanePoint;
		const float MaxDistanceOut = bRight ? Pawn->RightUITouchingBufferMaxDistanceOut : Pawn->LeftUITouchingBufferMaxDistanceOut;
		const float MaxDistanceIn = bRight ? Pawn->RightUITouchingBufferMaxDistanceIn : Pawn->LeftUITouchingBufferMaxDistanceIn;
		bool& bWasOnWidget = bRight ? Pawn->bWasRInteractorOnWidget : Pawn->bWasLInteractorOnWidget;
		const EControllerHand Hand = bRight ? EControllerHand::Right : EControllerHand::Left;

		// keep the interaction pointer on the touch plane, half a collision radius in front of it
		const FVector CollisionLocation = UICollision->GetComponentLocation();
		const double PlaneDot = (CollisionLocation - PlanePoint) | PlaneNormal;
		const float PlaneDistance = (float)PlaneDot;
		const float HalfRadius = UICollision->GetScaledSphereRadius() * 0.5f;
		Interaction->SetWorldLocation(CollisionLocation - PlaneNormal * PlaneDot + PlaneNormal * HalfRadius);

		const float ScaledRadius = UICollision->GetScaledSphereRadius();
		if (PlaneDistance - ScaledRadius > MaxDistanceOut || ScaledRadius + PlaneDistance < -MaxDistanceIn)
		{
			bBufferEnabled = false;
			if (bWasOnWidget)
			{
				Pawn->PlayControllerHaptics(Hand, 1.0f, 1.0f);
				const FVector SoundLocation = UICollision->GetComponentLocation();
				// shipping passes the location bytes as the orientation argument too
				UAkGameplayStatics::PostEventAtLocation(Pawn->TouchUISoundOnClick, SoundLocation, FRotator(SoundLocation.X, SoundLocation.Y, SoundLocation.Z), Pawn);
				FWeakWidgetPath& WidgetPath = bRight ? Pawn->RightTouchWidgetPath : Pawn->LeftTouchWidgetPath;
				bool bOverButton = false;
				if (FVector::Dist(PlanePoint, Interaction->GetComponentLocation()) < Pawn->TouchUIBufferCancelDistance && WidgetPath.Widgets.Num() > 0)
				{
					TWeakPtr<SWidget> LastWidget = WidgetPath.Widgets.Last();
					bOverButton = IsSButtonWidget(LastWidget.Pin());
				}
				if (bOverButton)
				{
					const float SnapDistance = UICollision->GetScaledSphereRadius() * 0.5f;
					Interaction->SetWorldLocation(PlaneNormal * SnapDistance + PlanePoint);
					Interaction->TickComponent(0.01f, LEVELTICK_All, nullptr); // vtable +0x3C8, constant 0x147352C9C
				}
			}
			else
			{
				Pawn->PlayControllerHaptics(Hand, 1.0f, 0.2f); // amplitude 0x14738828C
				const FVector SoundLocation = UICollision->GetComponentLocation();
				UAkGameplayStatics::PostEventAtLocation(Pawn->TouchUISoundOnRelease, SoundLocation, FRotator(SoundLocation.X, SoundLocation.Y, SoundLocation.Z), Pawn);
			}
			Interaction->ReleasePointerKey(FKey(FName(TEXT("LeftMouseButton")))); // vtable +0x5F8
			bWasOnWidget = false;
			FTimerHandle& DoubleClickTimer = bRight ? Pawn->TouchUIDoubleClickDelayTimerR : Pawn->TouchUIDoubleClickDelayTimerL;
			Pawn->GetWorldTimerManager().SetTimer(DoubleClickTimer, FTimerDelegate(), AVRPawnTouchUI::DoubleClickDelay, false, -1.0f);
		}
	}
}

// shipping 0x145507980
void AVRPawn::UpdateLocalMovement(FVRControllerState State, FVector HeadDelta, float DeltaSeconds)
{
	using namespace AVRPawnMovementCalls;

	// climbing on another actor: refresh that pawn's entity transforms first
	AActor* ClimbedActor = nullptr;
	UGrabComponent* ClimbGrabber = nullptr;
	if (LeftGrabber != nullptr && LeftGrabber->IsClimbing())
	{
		ClimbGrabber = LeftGrabber;
	}
	else if (RightGrabber != nullptr && RightGrabber->IsClimbing())
	{
		ClimbGrabber = RightGrabber;
	}
	if (ClimbGrabber != nullptr)
	{
		ClimbedActor = ClimbGrabber->currentGrabbable->GetOwner();
		if (ClimbedActor != nullptr && ClimbedActor->IsA<AVRPawn>())
		{
			UA2PlayerEntity* ClimbedEntity = ClimbedActor->FindComponentByClass<UA2PlayerEntity>(); // vtable +0x6F0
			// 0x145507aed..0x145507b72: two GetEntityView 0x145425A80 + GetFragmentData 0x144754EA0 reads (StaticStruct 0x1452EA060 /
			// 0x1452EA500), no null checks on the entity; then UpdateRemoteTransforms 0x14541B460 (rdi, xmm1 = DeltaSeconds, xmm2 = World
			// TimeSeconds, r9) and ApplyRemotePawnTransform 0x14541AE00 (rsi, xmm1 = TimeSeconds re-read through GetWorld(), r8, r9).
			FA2PlayerTransformsFragment& ClimbedTransforms = ClimbedEntity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>();
			FA2PlayerReplicatedDataFragment& ClimbedRepData = ClimbedEntity->GetEntityView().GetFragmentData<FA2PlayerReplicatedDataFragment>();
			UA2PlayerEntity::UpdateRemoteTransforms(ClimbedTransforms, DeltaSeconds, GetWorld()->TimeSeconds, ClimbedRepData);
			ClimbedEntity->ApplyRemotePawnTransform(GetWorld()->TimeSeconds, ClimbedTransforms, ClimbedRepData);
		}
	}

	float SavedBigChinDistance = 0.f;
	bInMovementUpdate = true;
	{
		FScopedMovementUpdate HeadMovementScope(headLocal, EScopedUpdate::DeferredUpdates, true);
		FScopedMovementUpdate LeftHandMovementScope(LeftHandLocal, EScopedUpdate::DeferredUpdates, true);
		FScopedMovementUpdate RightHandMovementScope(RightHandLocal, EScopedUpdate::DeferredUpdates, true);

		HeadWorldLocationBeforeUpdate = headLocal->GetComponentLocation();
		const FQuat OldHeadQuat = headLocal->GetComponentRotation().Quaternion();
		headLocal->SetRelativeLocationAndRotation(FVector::ZeroVector, State.HeadRotation);
		LeftHandLocal->SetRelativeLocationAndRotation(State.LeftHandLocation, State.LeftHandRotation);
		RightHandLocal->SetRelativeLocationAndRotation(State.RightHandLocation, State.RightHandRotation);
		const FQuat NewHeadQuat = headLocal->GetComponentRotation().Quaternion();
		HeadRotationDelta = NewHeadQuat * OldHeadQuat.Inverse();

		(void)GetWorld(); // shipping calls GetWorld() here and ignores the result

		Float1CA8 -= DeltaSeconds * Float1CBC;
		if (Float1CA8 < 0.f)
		{
			Float1CA8 = 0.f;
		}
		if (Float1CA8 > Float1CB4)
		{
			Float1CA8 = Float1CB4;
		}

		if (LeftGrabber != nullptr && !LeftGrabber->IsHoldingChannel15Object())
		{
			LeftGrabber->ProcessRelease(!State.bLeftGrip); // impl 0x1454BD460
		}
		if (RightGrabber != nullptr && !RightGrabber->IsHoldingChannel15Object())
		{
			RightGrabber->ProcessRelease(!State.bRightGrip);
		}

		// gravity (impl 0x145370480 = GetGravityDir)
		const FVector GravityDir = GravityComponent->GetGravityDir();
		if (!GravityDir.IsNearlyZero(UE_KINDA_SMALL_NUMBER))
		{
			const float SpeedAlongGravity = GravityDir | (PawnVelocity + PendingImpulse);
			if (SpeedAlongGravity < MaxGravitySpeed)
			{
				const FVector GravityAccel = GravityComponent->GetGravityImpulse(DeltaSeconds);
				PendingImpulse += GravityAccel;
				if (bLowerBodyColliding)
				{
					const FVector FloorNormal = LowerBodyHit.ImpactNormal;
					const float FloorFacing = -(GravityComponent->GetGravityDir() | FloorNormal);
					if (FMath::Abs(1.0 - FloorFacing) <= UE_SMALL_NUMBER)
					{
						if (!PendingImpulse.IsNearlyZero(UE_KINDA_SMALL_NUMBER))
						{
							PendingImpulse -= GravityAccel;
							if (PendingImpulse.IsNearlyZero(UE_KINDA_SMALL_NUMBER))
							{
								PendingImpulse = FVector::ZeroVector;
							}
						}
					}
					else
					{
						const float AccelIntoFloor = FloorNormal | GravityAccel;
						PendingImpulse -= FloorNormal * AccelIntoFloor;
					}
				}
			}
		}

		// rotation: a queued rotation mode is applied only once in contact with something
		if (!bQueuedToUpdateRotationMode)
		{
			UpdateRotation(State, DeltaSeconds);
		}
		else if ((bLowerBodyColliding || ClimbedActor != nullptr || HandContacts[0].bColliding || HandContacts[1].bColliding)
			&& rotationMode != QueuedRotationMode)
		{
			bQueuedToUpdateRotationMode = false;
			rotationMode = QueuedRotationMode;
			UpdateRotation(State, DeltaSeconds);
		}

		if (!bSkipSmoothQuatTurn)
		{
			ApplySmoothQuatTurn(State.TurnAxis.X, DeltaSeconds);
		}

		if (!bClimbing)
		{
			if (!State.bBrake)
			{
				if (bEnableThrusters && (BoostComponent->ThrusterDisablingComponents.Num() == 0 || bDoDebugMovement))
				{
					UpdateThrusters(State.LeftThrusterValue, State.RightThrusterValue, DeltaSeconds);
				}
				if (*CfgEnableBoost)
				{
					UpdateBigBooster(State.bBigBooster, DeltaSeconds);
				}
			}
			if (bEnableBrake && State.bBrake)
			{
				const FVector BrakedVelocity = FMath::VInterpConstantTo(PawnVelocity + PendingImpulse, FVector::ZeroVector, DeltaSeconds, BrakeStrength); // 0x1410A4350
				SetVelocity(BrakedVelocity, false); // impl 0x145504240
			}
			if (ConstantAcceleration.SizeSquared() > 0.0)
			{
				PendingImpulse += ConstantAcceleration * DeltaSeconds;
			}
		}

		if (enableGrabBoost)
		{
			UpdateGrabBoost(State.bLeftGrip, State.bRightGrip);
		}

		if (LocalFreqData.isStunned)
		{
			if (LeftGrabber->IsHolding())
			{
				LeftGrabber->ForceRelease(false, true); // impl 0x1454ABEB0
			}
			if (RightGrabber->IsHolding())
			{
				RightGrabber->ForceRelease(false, true);
			}
			State.bLeftGrip = false;
			State.bRightGrip = false;
			PendingImpulse = FVector::ZeroVector;
			SetVelocity(FVector::ZeroVector, false);
		}

		if (bLowerBodyColliding)
		{
			bLowerBodyCollidingPrev = true;
		}
		else
		{
			bByteC21 = false;
			bLowerBodyCollidingPrev = false;
		}
		bLowerBodyColliding = false;

		// integrate
		FVector MoveDelta;
		int32 ClimbHand = 2; // 0 = left grabber climbs, 1 = right grabber, 2 = not climbing
		if (bClimbing)
		{
			const UGrabComponent* ClimberBefore = CurrentClimber;
			MoveDelta = FVector::ZeroVector;
			UpdateClimbing(DeltaSeconds);
			ClimbHand = ClimberBefore != LeftGrabber ? 1 : 0;
		}
		else
		{
			PawnVelocity += PendingImpulse;
			const FVector VelocityStep = PawnVelocity * DeltaSeconds;
			MoveDelta = GetActorQuat().RotateVector(ControllerHeadDelta) + VelocityStep;
		}
		PendingImpulse = FVector::ZeroVector;

		if (enableHandCollision)
		{
			if (RegrabCooldown != 0.f)
			{
				RegrabCooldown -= DeltaSeconds;
			}
			if (RegrabCooldown < 0.f)
			{
				RegrabCooldown = 0.f;
			}
			uint8 UnknownOut[32] = {};
			UpdateHandCollisions(DeltaSeconds, MoveDelta, UnknownOut);
		}

		if (ClimbHand != 2 && CurrentClimber != nullptr)
		{
			UGrabbableComponent* ClimbGrabbable = CurrentClimber->currentGrabbable;
			if (ClimbGrabbable != nullptr && !ClimbGrabbable->GetIsGrabConveyor()) // impl 0x1454AEC00
			{
				Vector1788 = FVector::ZeroVector;
				const float OffsetSize = ClimbGrabOffset.Size();
				const float HandDistance = GetClimbHandLocalDistance(CurrentClimber, ClimbGrabbable);
				const float OffsetDrift = ClimbGrabOffsetSize - OffsetSize;
				const float DistanceDrift = ClimbGrabHandDistance - HandDistance;
				if (OffsetDrift >= 10.f || OffsetDrift <= -10.f || DistanceDrift >= 10.f || DistanceDrift <= -10.f)
				{
					if (CurrentClimber != nullptr)
					{
						CurrentClimber->ForceRelease(false, true);
					}
				}
			}
		}

		// 0x1455089eb..0x145508b24: AddSample 0x1454D1D90 (xmm1 = DeltaSeconds, xmm2 = (float)World->TimeSeconds); each location is
		// copied before GetWorld() is called (ComponentToWorld translation +0x1F0 / RelativeLocation +0x130).
		{
			const FVector LeftWorld = LeftHandLocal->GetComponentLocation();
			HandWorldVelocitySamplers[0].AddSample(DeltaSeconds, (float)GetWorld()->TimeSeconds, LeftWorld); // +0x820
			const FVector RightWorld = RightHandLocal->GetComponentLocation();
			HandWorldVelocitySamplers[1].AddSample(DeltaSeconds, (float)GetWorld()->TimeSeconds, RightWorld); // +0x860
			const FVector LeftRelative = LeftHandLocal->GetRelativeLocation();
			HandRelativeVelocitySamplers[0].AddSample(DeltaSeconds, (float)GetWorld()->TimeSeconds, LeftRelative); // +0x7A0
			const FVector RightRelative = RightHandLocal->GetRelativeLocation();
			HandRelativeVelocitySamplers[1].AddSample(DeltaSeconds, (float)GetWorld()->TimeSeconds, RightRelative); // +0x7E0
		}

		// push-off momentum sampling
		if (bClimbing || HandContacts[1].bColliding || HandContacts[0].bColliding)
		{
			PushOffTimer = 0.f;
			PushOffMomentumSampleTimer += DeltaSeconds;
			SurfaceContactTimer += DeltaSeconds;
		}
		else
		{
			SurfaceContactTimer = 0.f;
			PushOffTimer += DeltaSeconds;
			PushOffMomentumSampleTimer += DeltaSeconds;
			if (PushOffMomentumSampleTimer > *CfgPushOffMomentumGainCooldown || PawnVelocity.Size() < PushOffMomentum.Size())
			{
				PushOffMomentumSampleTimer = 0.f;
				PushOffMomentum = PawnVelocity;
				PushOffMomentumSample = PawnVelocity;
			}
		}

		SavedBigChinDistance = (float)LocalFreqData.CurrentBigChinDistance;
		UpdateHandTransforms();
		PostMovementUpdate(DeltaSeconds);

		UpdateTouchUIBuffer(this, false);
		UpdateTouchUIBuffer(this, true);
	} // the three FScopedMovementUpdate end here (shipping 0x1438CEE00, right, left, head)
	bInMovementUpdate = false;

	{
		// ---- replicated frequent data ----
		if (entity->HasValidMassHandle()) // 0x14542CE10 at 0x145509ad7
		{
			// 0x145509af9: GetEntityView 0x145425a80 -> checked FA2PlayerTransformsFragment (0x1452ea060). Shipping evaluates the right hand
			// (+0x5F0) before the left (+0x5E8); the actor transform is RootComponent +0x1D0 or FTransform::Identity (= GetActorTransform).
			const FTransform RightHandTransform = RightHandLocal->GetRelativeTransform();
			const FTransform LeftHandTransform = LeftHandLocal->GetRelativeTransform();
			UA2PlayerEntity::SetLocalTransforms(entity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>(), GetActorTransform(),
				LeftHandTransform, RightHandTransform, headLocal->GetRelativeRotation()); // 0x145441790 at 0x145509b89
		}
		// 0x145509b8e..0x145509bc1: outside the HasValidMassHandle branch in shipping (the jz lands here), so the view is taken unconditionally.
		UA2PlayerEntity::WriteTransformsToFrequentData(entity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>(), LocalFreqData); // 0x14541C040
		const double ServerTime = GetWorld()->TimeSeconds + ServerTimeOffset;
		LocalFreqData.timestamp.seconds = (int32)ServerTime;
		LocalFreqData.timestamp.fractional = (uint16)(int32)((ServerTime - (double)(int32)ServerTime) * 10000.0);
		LocalFreqData.ping = AverageRoundTripTime;
		LocalFreqData.isShielding = false; // shipping: one word store over +0xD3/+0xD4
		LocalFreqData.isStunned = false;
		LocalFreqData.baseVelocity = PawnVelocity;
		LocalFreqData.lowerBodyColliding = bLowerBodyColliding;
		LocalFreqData.isBraking = State.bBrake && bEnableBrake;
		LocalFreqData.isBigBoosting = State.bBigBooster && *CfgEnableBoost && BoostComponent->GetCurrentEnergy() > 0.f; // impl 0x1454ACBC0
		LocalFreqData.leftSlidePaddling = HandContacts[0].bColliding && HandContacts[0].bSlidePaddling;
		LocalFreqData.rightSlidePaddling = HandContacts[1].bColliding && HandContacts[1].bSlidePaddling;
		auto CanThrustNow = [this]()
		{
			return bEnableThrusters
				&& (BoostComponent->ThrusterDisablingComponents.Num() == 0 || bDoDebugMovement)
				&& ((!BoostComponent->bBoostEconomyEnabled && !BoostComponent->bForceZoneBoostEconomy) || BoostComponent->CanThrust()); // impl 0x1454A29B0
		};
		LocalFreqData.leftThrusterActive = State.LeftThrusterValue > 0.f && CanThrustNow();
		LocalFreqData.rightThrusterActive = State.RightThrusterValue > 0.f && CanThrustNow();
		if (LeftGrabber != nullptr)
		{
			LocalFreqData.leftClimbing = LeftGrabber->IsClimbing();
		}
		if (RightGrabber != nullptr)
		{
			LocalFreqData.rightClimbing = RightGrabber->IsClimbing();
		}
		LocalFreqData.leftColliding = HandContacts[0].bColliding;
		LocalFreqData.rightColliding = HandContacts[1].bColliding;
		LocalFreqData.leftSliding = HandContacts[0].bSliding;
		LocalFreqData.rightSliding = HandContacts[1].bSliding;
		LocalFreqData.bCanHoldBall = *CfgCanHold;
		if (*CfgEnablePalmStop || *CfgGrabIncreasesFriction)
		{
			LocalFreqData.leftSlideBrake = HandContacts[0].bSliding && HandContacts[0].Float278 > 5000.f;
			LocalFreqData.rightSlideBrake = HandContacts[1].bSliding && HandContacts[1].Float278 > 5000.f;
		}
		else
		{
			LocalFreqData.leftSlideBrake = false;
			LocalFreqData.rightSlideBrake = false;
		}

		UGrabComponent* ClimbingGrabber = nullptr;
		if (LeftGrabber != nullptr && LeftGrabber->IsClimbing())
		{
			ClimbingGrabber = LeftGrabber;
		}
		else if (RightGrabber != nullptr && RightGrabber->IsClimbing())
		{
			ClimbingGrabber = RightGrabber;
		}
		if (ClimbingGrabber == nullptr)
		{
			LocalFreqData.climbingActor = nullptr;
		}
		else
		{
			AActor* ClimbingOwner = ClimbingGrabber->currentGrabbable->GetOwner();
			LocalFreqData.climbingActor = ClimbingOwner;
			if (ClimbingOwner != nullptr && !ClimbingOwner->GetIsReplicated())
			{
				LocalFreqData.climbingActor = nullptr;
			}
		}
		if (LocalFreqData.climbingActor != nullptr)
		{
			const FTransform& ClimbingActorTransform = LocalFreqData.climbingActor->GetActorTransform();
			LocalFreqData.localClimbOffset = ClimbingActorTransform.InverseTransformPosition(CurrentClimber->GetHandLocation());
		}

		auto GetReplicatedHeldActor = [](UGrabComponent* Grabber) -> AActor*
		{
			if (Grabber == nullptr || !Grabber->IsHolding())
			{
				return nullptr;
			}
			AActor* HeldOwner = Grabber->currentGrabbable->GetOwner();
			return HeldOwner->GetIsReplicated() ? HeldOwner : nullptr;
		};
		leftGrabbedActor = GetReplicatedHeldActor(LeftGrabber);
		rightGrabbedActor = GetReplicatedHeldActor(RightGrabber);

		// hand poses: base 0x30 holding, 0x10 touching a surface without grip, else 0xB0; low bits from the buttons
		auto MakeHandPose = [](uint8 Base, bool bGrip, bool bTrigger, bool bBit2, bool bThruster, bool bThumbsUp, bool bPoint) -> uint8
		{
			uint8 Pose = Base | ((!bThumbsUp || bBit2 || bThruster) ? 1 : 0) | (bTrigger ? 2 : 0);
			Pose |= (!bTrigger && bPoint) ? 4 : 0;
			return Pose | (bGrip ? 8 : 0);
		};
		uint8 LeftPoseBase = 0xB0;
		if (leftGrabbedActor != nullptr)
		{
			LeftPoseBase = 0x30;
		}
		else if ((HandContacts[0].bColliding || HandContacts[0].bSliding || HandContacts[0].bSlidePaddling) && !State.bLeftGrip)
		{
			LeftPoseBase = 0x10;
		}
		LocalFreqData.leftHandPose = MakeHandPose(LeftPoseBase, State.bLeftGrip, State.bLeftTrigger, State.bLeftBrake, State.bLeftThruster, State.bLeftThumbsUp, State.bLeftPoint);
		uint8 RightPoseBase = 0xB0;
		if (rightGrabbedActor != nullptr)
		{
			RightPoseBase = 0x30;
		}
		else if ((HandContacts[1].bColliding || HandContacts[1].bSliding || HandContacts[1].bSlidePaddling) && !State.bRightGrip)
		{
			RightPoseBase = 0x10;
		}
		LocalFreqData.rightHandPose = MakeHandPose(RightPoseBase, State.bRightGrip, State.bRightTrigger, State.bRightBigBooster, State.bRightThruster, State.bRightThumbsUp, State.bRightPoint);

		LocalFreqData.tackleGeneration = LastTackleGeneration;
		LocalFreqData.boostPercentage = BoostComponent->GetCurrentEnergy();
		if (LowerBodyHit.bBlockingHit || LowerBodyHit.bStartPenetrating)
		{
			const FVector HeadToFloorGravity = GravityComponent->GetGravityDir();
			const float HeadToFloor = (LowerBodyHit.Location - (FVector)LocalFreqData.root.position) | HeadToFloorGravity;
			LocalFreqData.headToFloorDistance = (uint8)FMath::Clamp(FMath::RoundToInt(HeadToFloor), 0, 255);
		}
		else
		{
			LocalFreqData.headToFloorDistance = 0xFF;
		}
		LocalFreqData.CurrentBigChinDistance = (uint8)(int32)SavedBigChinDistance;
		// TODO(vivox 0x149C5C988): shipping sets CommsData = (uint8)(int32)(Clamp01((Clamp(MicLevelDb, -50.0, 0.0) + 50.0) * 0.02f) * 255.0f) when
		//   the global is set. The global is the UA2VOIPSubsystem instance, assigned only by its Vivox Initialize 0x14542fdc0, and MicLevelDb
		//   (+0x50) is written by the Vivox capture callback 0x145416460. Receives: the capture callback gets int16 PCM frames (rate/channel count args) and stores 20*log10(peak/32767) at +0x50. Wire once the Vivox plugin exists.
	}

	entity->SetLocalFrequentData(LocalFreqData); // 0x145440350 at 0x14550a36a (no null check)
	if (APlayerRenderer* Renderer = GetRenderer()) // impl 0x1454EBF90
	{
		// 0x14550a383..0x14550a423 (IDA-verified argument order)
		Renderer->SetHandPoseInputs(ControllerState.LeftGripValue, ControllerState.LeftTriggerValue, ControllerState.RightGripValue,
			ControllerState.RightTriggerValue); // 0x145440BF0
		const bool bLeftHolding = LeftGrabber != nullptr && LeftGrabber->IsHolding();
		const bool bRightHolding = RightGrabber != nullptr && RightGrabber->IsHolding();
		Renderer->SetHandsHolding(bLeftHolding, bRightHolding); // 0x145440D00
		Renderer->SetHandsCarving(HandContacts[0].bCarving, HandContacts[1].bCarving, HandContacts[0].CarvingTurnForce,
			HandContacts[1].CarvingTurnForce); // 0x145440A40
	}

	if (GrabDisabledTimer > 0.f)
	{
		if (LeftGrabber != nullptr && LeftGrabber->IsHolding())
		{
			LeftGrabber->ForceRelease(false, true);
		}
		if (RightGrabber != nullptr && RightGrabber->IsHolding())
		{
			RightGrabber->ForceRelease(false, true);
		}
		GrabDisabledTimer -= DeltaSeconds;
		if (GrabDisabledTimer < 0.f)
		{
			GrabDisabledTimer = 0.f;
		}
	}
	else
	{
		if (bClimbing && GetWorld()->TimeSeconds - timeBeganClimbing <= 0.5)
		{
			if (LocalFreqData.leftClimbing)
			{
				LeftGrabber->UpdatePotentialGrabs(*CfgEnableStaticGrabbing); // 0x1454BD4B0 at 0x14550a485
				LeftGrabber->ProcessGrab(State.bLeftGrip, !State.bLeftGrip, true); // impl 0x1454BCAE0
			}
			if (LocalFreqData.rightClimbing)
			{
				RightGrabber->UpdatePotentialGrabs(*CfgEnableStaticGrabbing); // 0x14550a4c9
				RightGrabber->ProcessGrab(State.bRightGrip, !State.bRightGrip, true);
			}
		}
		// 0x14550a509 / 0x14550a524: both queries first, then both ProcessGrab calls
		if (LeftGrabber != nullptr)
		{
			LeftGrabber->UpdatePotentialGrabs(*CfgEnableStaticGrabbing);
		}
		if (RightGrabber != nullptr)
		{
			RightGrabber->UpdatePotentialGrabs(*CfgEnableStaticGrabbing);
		}
		if (LeftGrabber != nullptr)
		{
			LeftGrabber->ProcessGrab(State.bLeftGrip, !State.bLeftGrip, false);
		}
		if (RightGrabber != nullptr)
		{
			RightGrabber->ProcessGrab(State.bRightGrip, !State.bRightGrip, false);
		}
	}
	// 0x14550a603 / 0x14550a614: held channel-15 props follow the hands
	if (LeftGrabber != nullptr)
	{
		LeftGrabber->UpdateHeldObject(); // 0x1454BCC10
	}
	if (RightGrabber != nullptr)
	{
		RightGrabber->UpdateHeldObject();
	}
	if (LeftGrabber != nullptr && LeftGrabber->IsHoldingChannel15Object())
	{
		LeftGrabber->ProcessRelease(!State.bLeftGrip);
	}
	if (RightGrabber != nullptr && RightGrabber->IsHoldingChannel15Object())
	{
		RightGrabber->ProcessRelease(!State.bRightGrip);
	}

	// grip / trigger edge events
	if (PreviousControllerState.bLeftGrip != State.bLeftGrip)
	{
		OnGripAction.Broadcast(this, LeftGrabber, State.bLeftGrip); // 0x14534AD70
	}
	if (PreviousControllerState.bRightGrip != State.bRightGrip)
	{
		OnGripAction.Broadcast(this, RightGrabber, State.bRightGrip);
	}
	auto NotifyToolTrigger = [this](UGrabComponent* Grabber, bool bTrigger, EControllerHand Hand)
	{
		if (Grabber != nullptr && Grabber->currentGrabbable != nullptr)
		{
			AActor* HeldOwner = Grabber->currentGrabbable->GetOwner();
			if (HeldOwner != nullptr && HeldOwner->IsA<AA2ToolBase>()) // 0x1454D5420
			{
				Server_ToolTriggerAction(static_cast<AA2ToolBase*>(HeldOwner), this, Grabber, bTrigger, Hand); // caller 0x14534CB90
			}
		}
	};
	if (PreviousControllerState.bLeftTrigger != State.bLeftTrigger)
	{
		OnTriggerAction.Broadcast(this, LeftGrabber, State.bLeftTrigger, EControllerHand::Left); // 0x145302F30
		NotifyToolTrigger(LeftGrabber, State.bLeftTrigger, EControllerHand::Left);
	}
	if (PreviousControllerState.bRightTrigger != State.bRightTrigger)
	{
		OnTriggerAction.Broadcast(this, RightGrabber, State.bRightTrigger, EControllerHand::Right);
		NotifyToolTrigger(RightGrabber, State.bRightTrigger, EControllerHand::Right);
	}

	if (lastMomentumTransferPlayer != nullptr)
	{
		const FVector OtherLocation = lastMomentumTransferPlayer->GetActorLocation();
		if (FVector::Dist(GetActorLocation(), OtherLocation) > MomentumTransferRange * 2.0f)
		{
			lastMomentumTransferPlayer = nullptr;
		}
	}

	if (*CfgDoSpeedDecay
		&& (!*CfgEnableBoost || !State.bBigBooster || LocalFreqData.boostPercentage <= 0.f)
		&& *CfgTimeToStartDecay <= PushOffTimer
		&& (!*CfgSlidingPreventsDecay || (!LocalFreqData.leftSliding && !LocalFreqData.rightSliding)))
	{
		ApplySpeedDecay(DeltaSeconds);
	}

	// sliding recharges boost
	bool bLeftSlideRecharging = false;
	bool bRightSlideRecharging = false;
	float RightRechargeScale = 1.0f;
	if (!(!BoostComponent->bBoostEconomyEnabled && !BoostComponent->bForceZoneBoostEconomy)
		&& BoostComponent->GetCurrentEnergy() < 1.0f
		&& !LocalFreqData.leftThrusterActive
		&& !LocalFreqData.rightThrusterActive
		&& *CfgSlidingRechargesBoost
		&& PawnVelocity.SizeSquared() > 90000.0)
	{
		float* SlideTimers = SlideRechargeTimers.GetData();
		if (HandContacts[0].bSliding)
		{
			SlideTimers[0] = DeltaSeconds + SlideTimers[0];
		}
		else
		{
			SlideTimers[0] = 0.f;
		}
		if (HandContacts[0].bSliding && SlideRechargeTimers.GetData()[0] >= 0.1f)
		{
			const float GainStep = BoostComponent->GetSlidingGainRate() * DeltaSeconds; // impl 0x1454B0230
			const float Gain = PawnVelocity.Size() * 0.005 * GainStep + GainStep * 350.0f;
			BoostComponent->AddEnergy(Gain, false); // impl 0x14549D240
			const float Pitch = FMath::Clamp(BoostComponent->GetCurrentEnergy() * 100.0f, 0.0f, 100.0f);
			LeftHandRechargeSoundAK->SetRTPCValue(nullptr, Pitch, 0, FString(TEXT("RTPC_Player_SlideRecharge_Pitch")));
			RightHandRechargeSoundAK->SetRTPCValue(nullptr, Pitch, 0, FString(TEXT("RTPC_Player_SlideRecharge_Pitch")));
			bLeftSlideRecharging = true;
			RightRechargeScale = 0.25f;
		}
		SlideTimers = SlideRechargeTimers.GetData();
		if (HandContacts[1].bSliding)
		{
			SlideTimers[1] = DeltaSeconds + SlideTimers[1];
		}
		else
		{
			SlideTimers[1] = 0.f;
		}
		if (HandContacts[1].bSliding && SlideRechargeTimers.GetData()[1] >= 0.1f)
		{
			const float GainStep = BoostComponent->GetSlidingGainRate() * DeltaSeconds;
			const float Gain = PawnVelocity.Size() * 0.005 * GainStep + GainStep * 350.0f;
			BoostComponent->AddEnergy(Gain * RightRechargeScale, false);
			const float Pitch = FMath::Clamp(BoostComponent->GetCurrentEnergy() * 100.0f, 0.0f, 100.0f);
			LeftHandRechargeSoundAK->SetRTPCValue(nullptr, Pitch, 0, FString(TEXT("RTPC_Player_SlideRecharge_Pitch")));
			RightHandRechargeSoundAK->SetRTPCValue(nullptr, Pitch, 0, FString(TEXT("RTPC_Player_SlideRecharge_Pitch")));
			bRightSlideRecharging = true;
		}
	}
	if (bLeftSlideRecharging)
	{
		if (!bLeftSlideRechargeSoundPlaying)
		{
			LeftHandRechargeSoundAK->PostAkEvent(StartPlayerSlideRechargeLoop, 0, FOnAkPostEventCallback()); // vtable +0x600
		}
	}
	else if (bLeftSlideRechargeSoundPlaying)
	{
		LeftHandRechargeSoundAK->PostAkEvent(StopPlayerSlideRechargeLoop, 0, FOnAkPostEventCallback());
	}
	if (bRightSlideRecharging)
	{
		if (!bRightSlideRechargeSoundPlaying)
		{
			RightHandRechargeSoundAK->PostAkEvent(StartPlayerSlideRechargeLoop, 0, FOnAkPostEventCallback());
		}
	}
	else if (bRightSlideRechargeSoundPlaying)
	{
		RightHandRechargeSoundAK->PostAkEvent(StopPlayerSlideRechargeLoop, 0, FOnAkPostEventCallback());
	}
	bLeftSlideRechargeSoundPlaying = bLeftSlideRecharging;
	bRightSlideRechargeSoundPlaying = bRightSlideRecharging;

	PreviousControllerState = State;
}

// shipping 0x1454FDCF0
void AVRPawn::ApplySmoothQuatTurn(float TurnInput, float DeltaSeconds)
{
	const float TurnAngle = TurnInput * SmoothQuatTurnSpeed * DeltaSeconds;
	if (FMath::Abs(TurnInput) >= AVRPawnMovementCalls::SmoothQuatTurnDeadzone)
	{
		const FVector Up = GetActorUpVector();
		const FQuat TurnQuat = FQuat(TurnAngle * Up.X * 0.5, TurnAngle * Up.Y * 0.5, TurnAngle * Up.Z * 0.5, 0.0).Exp(); // 0x141089EF0
		SetActorRotation(TurnQuat * GetActorRotation().Quaternion(), ETeleportType::None); // 0x14351B7A0
	}
}

// shipping 0x1454E5EB0
float AVRPawn::GetClimbHandLocalDistance(UGrabComponent* Grabber, UGrabbableComponent* Grabbable) const
{
	if (Grabber == nullptr || Grabbable == nullptr)
	{
		return 100.0f;
	}
	const USphereComponent* HandCollision = Grabber->isLeftHand ? leftHandCollision : rightHandCollision;
	return Grabbable->GetOwner()->GetActorTransform().InverseTransformPosition(HandCollision->GetComponentLocation()).Size();
}

// shipping 0x1454E7030
void AVRPawn::ApplySpeedDecay(float DeltaSeconds)
{
	const float Speed = PawnVelocity.Size();
	const float DecayStart = *CfgSpeedDecayStart;
	if (Speed > DecayStart)
	{
		const float StartRate = *CfgSpeedDecayStartRate;
		const float EndRate = *CfgSpeedDecayEndRate;
		const float Rate = FMath::Clamp(((Speed - DecayStart) / (*CfgSpeedDecayEnd - DecayStart)) * (EndRate - StartRate) + StartRate, StartRate, EndRate);
		const float NewSpeed = Speed - Rate * DeltaSeconds;
		PawnVelocity = PawnVelocity.GetSafeNormal() * NewSpeed;
	}
}

namespace AVRPawnRotationCalls
{
	// shipping 0x14550BC40 (0x3d3 bytes, name inferred; 2 callers, both in UpdateRotation's MANUAL_HAND_PUSH case; returns by hidden pointer,
	// no AVRPawn this). Returns the reorientation push of one hand while its linger timer runs, then updates the timer and the stored
	// hand direction. Decomp scratchpad\mc50\j1.c:1-140, offline disassembly mc50\bc40.asm.
	static FVector ComputeHandReorientationPush(const FHandReorientationParams& Params, FA2PawnHandReorientState& HandState,
		const FVector& HandLocation, bool bHandContact, const FA2PawnHandContactState& Contact, const FTransform& ActorTransform,
		const FVector& Axis, float DeltaSeconds)
	{
		const FVector HandDirection = HandLocation.GetSafeNormal();
		FVector Push;
		if (HandState.LingerTimer > 0.f) // +0x00
		{
			// Swing of the hand direction since the last update, in world space, projected on the reorientation axis (never negative).
			const FVector Swing = ActorTransform.TransformVector(HandDirection ^ HandState.PreviousHandDirection); // +0x08
			Push = Axis * FMath::Max(Axis | Swing, 0.0);
		}
		else
		{
			Push = FVector::ZeroVector;
		}

		// Hit.Component lives at FHitResult +0xD8 (FWeakObjectPtr::Get 0x14138C000).
		const bool bTouching = bHandContact || Contact.bSliding || Contact.bSlidePaddling || Contact.Hit.GetComponent() != nullptr; // +0x1F1 / +0x1F2
		bool bKeepLingering;
		if (Params.bRequireSurfaceContact) // +0x18
		{
			bKeepLingering = bTouching;
		}
		else
		{
			const FVector HandDirectionVelocity = (HandDirection - HandState.PreviousHandDirection) / DeltaSeconds; // 1.0 / (double)dt, Z unused
			bKeepLingering = bTouching || HandDirectionVelocity.SizeSquared2D() > Params.MinHorizontalSwimHandSpeed; // +0x10 (compared unsquared)
		}
		HandState.LingerTimer = bKeepLingering ? Params.LingerTime : FMath::Max(HandState.LingerTimer - DeltaSeconds, 0.f); // +0x14
		HandState.PreviousHandDirection = HandDirection;
		return Push;
	}
}

// shipping 0x1454FEB70 (0x2d60 bytes). mc helper #50 from Hex-Rays scratchpad\mc43\q6.c + offline disassembly mc50\ur.asm (sincos arguments,
// constants and the jump table at 0x1455018a8 resolved there: case 0 SNAP shares the default target 0x145501751, 3/4/5 share 0x1454ff43f).
// Engine callees: GetGravityScale 0x143507C80, GetOrientationGravityTargetUpVector impl 0x145370CB0, USceneComponent::GetUpVector 0x1437E1420,
// FVector::RotateAngleAxis 0x14109CF20, FQuat::FindBetweenVectors 0x14108AAB0, FRotationMatrix::Make(FQuat) 0x143736F10, FQuat(FMatrix)
// 0x141079040, FQuat::Slerp_NotNormalized 0x1410A15B0 (+ inlined GetNormalized), FQuat::Rotator 0x14109D8D0, SetActorRotation(FQuat)
// 0x14351B7A0 / (FRotator) 0x14351B7F0, SetActorLocation 0x14351A8C0, FA2PawnHandContactState copy 0x1454DAA80.
// Constants: 0.5f 0x147352CA0, -0.5f 0x1473670F4, PI 0x14734FFF8, 2PI 0x147367064, DegToRad 0x14733D7E8, 0.8f 0x147388290, clamp 0/1 0x147485518/0x14733D7EC.
void AVRPawn::UpdateRotation(const FVRControllerState& State, float DeltaSeconds)
{
	if (vrController == nullptr) // +0x1C30
	{
		return;
	}
	if (GravityComponent->GetGravityScale() <= 0.f) // +0x930
	{
		bTouchReorientActive = false; // +0x1C8A
		return;
	}
	const FVector TargetUp = GravityComponent->GetOrientationGravityTargetUpVector();
	const FVector Up = GetActorUpVector(); // RootComponent ? GetUpVector 0x1437E1420 : FVector::UpVector 0x1494BC310
	if (TargetUp.Equals(Up) || GravityComponent->GetOrientationGravityTargetUpVector().IsNearlyZero()) // 1e-4 tolerances; the second read is a second call
	{
		bTouchReorientActive = false;
		return;
	}

	const float Dot = Up | TargetUp;
	const float Angle = FMath::Acos(Dot); // acosf of the clamped float dot
	const float AngleDegrees = FMath::RadiansToDegrees(Angle);
	if (!(AngleDegrees > 1e-8f)) // jbe: also returns on NaN
	{
		return;
	}

	const FVector Cross = Up ^ TargetUp;
	const FVector RotationAxis = Cross.GetSafeNormal(); // MANUAL_ROTATE_* recompute this from Cross (rematerialized)
	FVector TurnAxis = RotationAxis;
	if ((float)(Up.RotateAngleAxis(AngleDegrees, TurnAxis) | TargetUp) < Dot)
	{
		TurnAxis = (TargetUp ^ Up).GetSafeNormal();
	}

	switch (rotationMode) // +0xA19
	{
	case SMOOTH_EASE:
		return;

	case SMOOTH_LINEAR:
	{
		const FQuat ActorQuat = GetActorQuat();
		const FQuat TargetQuat(FRotationMatrix::Make(FQuat(TurnAxis, Angle) * ActorQuat));
		const float Alpha = FMath::Clamp(DeltaSeconds * smoothReorientationSpeed / AngleDegrees, 0.f, 1.f); // +0xA2C
		SetActorRotation(FQuat::Slerp(ActorQuat, TargetQuat, Alpha));
		return;
	}

	case MANUAL_ROTATE_TOWARDS:
	case MANUAL_ROTATE_AWAY:
	case MANUAL_ROTATE_ALL:
	{
		// Follow the head's own rotation this frame (HeadRotationDelta +0xDD0) around the gravity axis, scaled by manualReorientScale.
		// Shipping clamps W to [-1, 1] once more before FMath::Acos's own clamp (minsd/maxsd at 0x1454ff518).
		FVector HeadAxis;
		float HeadAngle;
		HeadRotationDelta.ToAxisAndAngle(HeadAxis, HeadAngle);
		const float ScaledHeadAngle = HeadAngle > UE_PI ? (HeadAngle - UE_TWO_PI) * manualReorientScale : manualReorientScale * HeadAngle; // +0xA28
		const float Step = FMath::Min((float)(HeadAxis | RotationAxis) * ScaledHeadAngle, Angle);

		const FQuat NewQuat = FQuat(RotationAxis, Step) * GetActorQuat();
		const float BaseDot = Up.GetSafeNormal() | TargetUp.GetSafeNormal();
		const float NewDot = NewQuat.GetUpVector().GetSafeNormal() | TargetUp.GetSafeNormal();
		if ((rotationMode == MANUAL_ROTATE_TOWARDS || rotationMode == MANUAL_ROTATE_ALL) && NewDot > BaseDot)
		{
			SetActorRotation(NewQuat.Rotator());
		}
		if ((rotationMode == MANUAL_ROTATE_AWAY || rotationMode == MANUAL_ROTATE_ALL) && NewDot < BaseDot)
		{
			// The step moved away from the target: rotate the other way instead (sincos of -0.5f * Step).
			SetActorRotation((FQuat(RotationAxis, -Step) * GetActorQuat()).Rotator());
		}
		return;
	}

	case MANUAL_ANALOG:
	{
		const float Step = FMath::Min(FMath::DegreesToRadians(smoothTurnSpeed) * (State.TurnAxis.Y * DeltaSeconds), Angle); // +0xA1C, State +0xE8
		const FQuat NewQuat = FQuat(TurnAxis, Step) * GetActorQuat();
		const float BaseDot = Up.GetSafeNormal() | TargetUp.GetSafeNormal();
		const float NewDot = NewQuat.GetUpVector().GetSafeNormal() | TargetUp.GetSafeNormal();
		if (NewDot > BaseDot)
		{
			SetActorRotation(NewQuat.Rotator());
		}
		return;
	}

	case MANUAL_ANALOG_SNAP:
	{
		if (FMath::Abs(State.TurnAxis.Y) <= 0.8f)
		{
			return;
		}
		const float Step = FMath::Sign(State.TurnAxis.Y) * Angle;
		const FQuat NewQuat = FQuat(TurnAxis, Step) * GetActorQuat();
		const float BaseDot = Up.GetSafeNormal() | TargetUp.GetSafeNormal();
		const float NewDot = NewQuat.GetUpVector().GetSafeNormal() | TargetUp.GetSafeNormal();
		if (NewDot > BaseDot)
		{
			SetActorRotation(NewQuat.Rotator());
		}
		return;
	}

	case MANUAL_HAND_PUSH:
	{
		FVector ReorientAxis = Cross;
		if (ReorientAxis.Normalize(UE_KINDA_SMALL_NUMBER))
		{
			const FTransform& ActorTransform = GetActorTransform(); // RootComponent +0x1D0, else FTransform::Identity 0x1496AD0D0
			const FVector LeftPush = AVRPawnRotationCalls::ComputeHandReorientationPush(HandReorientationParams, HandReorientStates[0], // +0xA30, +0x1CC0
				State.LeftHandLocation, LocalFreqData.leftColliding || LocalFreqData.leftSliding || LocalFreqData.leftClimbing, // +0x10D9/+0x10DC/+0x10D7
				HandContacts[0], ActorTransform, ReorientAxis, DeltaSeconds);
			const FVector RightPush = AVRPawnRotationCalls::ComputeHandReorientationPush(HandReorientationParams, HandReorientStates[1], // +0x1CE0
				State.RightHandLocation, LocalFreqData.rightColliding || LocalFreqData.rightSliding || LocalFreqData.rightClimbing, // +0x10DA/+0x10DD/+0x10D8
				HandContacts[1], ActorTransform, ReorientAxis, DeltaSeconds);
			FVector Push;
			FVector PivotHandLocation;
			if (LeftPush.SizeSquared() <= RightPush.SizeSquared())
			{
				Push = RightPush;
				PivotHandLocation = State.RightHandLocation; // State +0x90
			}
			else
			{
				Push = LeftPush;
				PivotHandLocation = State.LeftHandLocation; // State +0x60
			}

			double Step = FMath::Min(Push.Size() * (double)HandReorientationParams.ReorientationScale, (double)Angle);
			const float LerpOutRange = FMath::DegreesToRadians(HandReorientationParams.LerpOutRangeDegrees);
			if (Step >= LerpOutRange || HandReorientationParams.LerpOut == 0.f)
			{
				const double PreviousStep = DeltaSeconds * HandReorientRate; // +0x1D00
				const float LerpSpeed = Step > PreviousStep ? HandReorientationParams.LerpIn : HandReorientationParams.LerpOut;
				if (LerpSpeed != 0.f)
				{
					Step = (Step - PreviousStep) * (double)FMath::Min(LerpSpeed * DeltaSeconds, 1.f) + PreviousStep;
				}
			}
			else
			{
				Step = Step * (double)(float)(1.0 - Step / LerpOutRange);
			}
			if (Step > UE_SMALL_NUMBER)
			{
				Step = FMath::Min((double)Angle, Step);
				const FQuat DeltaQuat(ReorientAxis, Step);
				SetActorRotation((DeltaQuat * GetActorQuat()).Rotator());
				// Keep the pushing hand where it was: rotate the actor around the hand's (tracking-space) location.
				const FVector ActorLocation = GetActorLocation();
				SetActorLocation(DeltaQuat.RotateVector(PivotHandLocation) + (ActorLocation - PivotHandLocation), false, nullptr, ETeleportType::None);
			}
			HandReorientRate = Step / DeltaSeconds;
			return;
		}

		// No usable axis (up and target nearly opposite): rebuild the rotation from the actor's axes projected onto the target plane.
		const FTransform& ActorTransform = GetActorTransform();
		const FVector NewForward = FVector::VectorPlaneProject(ActorTransform.GetScaledAxis(EAxis::X), TargetUp)
			.GetSafeNormal(UE_SMALL_NUMBER, FVector::XAxisVector); // 0x1494BC3A0
		const FVector Right = ActorTransform.GetScaledAxis(EAxis::Y);
		const FVector NewRight = (Right - TargetUp * (TargetUp | Right) - NewForward * (Right | NewForward))
			.GetSafeNormal(UE_SMALL_NUMBER, FVector::YAxisVector); // 0x1494BC3B8
		SetActorRotation(FQuat(FMatrix(NewForward, NewRight, TargetUp, ActorTransform.GetTranslation())));
		HandReorientRate = 0.0;
		return;
	}

	case TOUCH:
	{
		if (bLowerBodyColliding // +0x18A0
			|| LocalFreqData.leftColliding || LocalFreqData.leftSliding || LocalFreqData.leftClimbing
			|| LocalFreqData.rightColliding || LocalFreqData.rightSliding || LocalFreqData.rightClimbing
			|| [this]()
			{
				// Shipping copies both contact blocks (0x1454DAA80, right first) and then tests the right copy before the left one.
				const FA2PawnHandContactState RightContact = HandContacts[1];
				const FA2PawnHandContactState LeftContact = HandContacts[0];
				return RightContact.bColliding || RightContact.bSliding || RightContact.bSlidePaddling || RightContact.Hit.GetComponent() != nullptr
					|| LeftContact.bColliding || LeftContact.bSliding || LeftContact.bSlidePaddling || LeftContact.Hit.GetComponent() != nullptr;
			}())
		{
			bTouchReorientActive = true;
		}
		if (!bTouchReorientActive)
		{
			return;
		}
		const FQuat ActorQuat = GetActorQuat();
		const FQuat TargetQuat(FRotationMatrix::Make(FQuat(TurnAxis, Angle) * ActorQuat));
		const float Alpha = FMath::Clamp(DeltaSeconds * smoothReorientationSpeed / AngleDegrees, 0.f, 1.f);
		SetActorRotation(FQuat::Slerp(ActorQuat, TargetQuat, Alpha));
		return;
	}

	default: // SNAP
		SetActorRotation(FQuat::FindBetween(Up, TargetUp) * GetActorQuat());
		return;
	}
}

// shipping 0x1454FD130 (mc helper #43 from scratchpad\mc40\q1.c:1541-2002; globals checked with pedis: 0x1494BC2E0 = FVector::ZeroVector,
// 0x1473671C0 = (1,0) -> the hand quat's forward axis). The hand rotation is read inline (ComponentToWorld during the movement update,
// else the fragment copy 0x1454EA890 / 0x1454EC050), not through GetHandTransform 0x1454EA060.
void AVRPawn::UpdateThrusters(float LeftThrusterValue, float RightThrusterValue, float DeltaSeconds)
{
	if (LeftThrusterValue <= 0.f && RightThrusterValue <= 0.f)
	{
		return;
	}

	FVector ThrustDirection = FVector::ZeroVector;
	if (LeftThrusterValue > 0.f)
	{
		const FQuat HandRotation = bInMovementUpdate // +0x1BD8
			? LeftHandLocal->GetComponentTransform().GetRotation() // +0x5E8, ComponentToWorld +0x1D0
			: GetFragmentLeftHandTransWorld().GetRotation(); // 0x1454EA890
		ThrustDirection += LeftThrusterValue * HandRotation.GetForwardVector();
	}
	if (RightThrusterValue > 0.f)
	{
		const FQuat HandRotation = bInMovementUpdate
			? RightHandLocal->GetComponentTransform().GetRotation() // +0x5F0
			: GetFragmentRightHandTransWorld().GetRotation(); // 0x1454EC050
		ThrustDirection += RightThrusterValue * HandRotation.GetForwardVector();
	}
	ThrustDirection = ThrustDirection.GetSafeNormal();

	const FVector Velocity = PawnVelocity + PendingImpulse; // +0xDF0 + +0xE08
	const float BeginSpeedFalloff = *CfgSmallThrusterBeginSpeedFalloff; // +0x9C8
	float Strength;
	if (FMath::Abs(BeginSpeedFalloff - *CfgSmallThrusterEndSpeedFalloff) >= 0.0001f) // +0x9D0
	{
		const float Alpha = FMath::Clamp(((float)Velocity.Size() - BeginSpeedFalloff) / (*CfgSmallThrusterEndSpeedFalloff - BeginSpeedFalloff), 0.f, 1.f);
		Strength = Alpha * (SmallThrusterEndStrength - SmallThrusterBeginStrength) + SmallThrusterBeginStrength; // +0x9B8 / +0x9B0
	}
	else
	{
		Strength = SmallThrusterEndStrength;
	}

	FVector ThrustForce = FVector::ZeroVector;
	BoostComponent->ApplyForce(ThrustForce, ThrustDirection, Strength, DeltaSeconds); // +0x1BE0
	if (*CfgEnableThrustersFixedVerticalAccel) // +0xAA0
	{
		BoostComponent->ApplyForce(ThrustForce, FVector(0.0, 0.0, ThrustDirection.Z), SmallThrusterBeginStrength, DeltaSeconds);
	}

	float SpeedLimit = MaxPawnSpeed; // +0xD78
	if (SpeedLimit < 0.f)
	{
		SpeedLimit = MaxThrusterSpeed; // +0x9A0
	}
	const FVector NewVelocity = ThrustForce + Velocity;
	const float MaxSpeed = FMath::Max(Velocity.Size(), (double)FMath::Min(MaxThrusterSpeed, SpeedLimit));
	FVector ClampedVelocity;
	if (NewVelocity.Size() <= MaxSpeed)
	{
		ClampedVelocity = NewVelocity;
	}
	else
	{
		ClampedVelocity = NewVelocity.GetSafeNormal() * MaxSpeed;
	}

	float ImpulseDeltaSeconds = DeltaSeconds;
	if (*CfgEnableThrustersCausesDeAccel) // +0xA88
	{
		const double ClampedSpeed = ClampedVelocity.Size();
		if (ClampedSpeed >= MaxThrusterSpeed)
		{
			const FVector ClampedDirection = ClampedVelocity.GetSafeNormal();
			const FVector VelocityDirection = Velocity.GetSafeNormal();
			if (!VelocityDirection.IsNearlyZero())
			{
				const float Alignment = ThrustDirection.GetSafeNormal() | VelocityDirection;
				if (Alignment >= 0.f && Alignment <= SmallThrusterDeAccelAngleStartCos) // +0x9BC
				{
					const float NewSpeed = (float)ClampedSpeed
						- (1.f - Alignment / SmallThrusterDeAccelAngleStartCos) * *CfgSmallThrusterDeAccelMaxStrength * DeltaSeconds; // +0x9C0
					ClampedVelocity = ClampedDirection * NewSpeed;
				}
			}
		}
	}

	const FVector VelocityChange = ClampedVelocity - Velocity;
	if (VelocityChange.IsNearlyZero())
	{
		return;
	}
	PendingImpulse += VelocityChange;
	if (*CfgEnableUpDirThrustersCancelGravity) // +0xA98
	{
		const FVector GravityDir = GravityComponent->GetGravityDir(); // impl 0x145370480
		const float UpAlignment = FMath::Clamp(ThrustDirection | -GravityDir, 0.0, 2.0);
		if (UpAlignment <= 0.f)
		{
			return;
		}
		ImpulseDeltaSeconds = ImpulseDeltaSeconds * UpAlignment;
	}
	else if (!*CfgEnableThrustersCancelGravity) // +0xA90
	{
		return;
	}
	PendingImpulse -= GravityComponent->GetGravityImpulse(ImpulseDeltaSeconds); // impl 0x1453704A0
}

// shipping 0x1454F6150 (0xaf3 bytes). mc helper #43 from q2.c:1-410 + pedis. Callees: ApplyForce impl 0x14549E520, ApplyChargedImpulse impl
// 0x14549E3A0, ChargeImpulse impl 0x1454A2A20, GetCurrentEnergy impl 0x1454ACBC0, AddImpulse impl 0x1454DBC20, PlayHapticEffect 0x143D2CAE0,
// SetHapticsByValue 0x143D36950. Haptic frequency constants: 200.0f 0x147459EF0, 150.0f 0x1474445E0, 100.0f 0x14735002C, 10.0f 0x14736706C.
void AVRPawn::UpdateBigBooster(bool bBigBoosterInput, float DeltaSeconds)
{
	if (!*CfgEnableChargeBoost) // +0xA78
	{
		if (!bBigBoosterInput)
		{
			return;
		}
		FVector BoostForce = FVector::ZeroVector;
		const FTransform& BoosterTransform = *CfgBigBoosterOnHand ? GetFragmentRightHandTransWorld() : GetFragmentHeadTransWorld(); // +0xC00; 0x1454EC050 / 0x1454EA210
		BoostComponent->ApplyForce(BoostForce, BoosterTransform.GetRotation().GetForwardVector(), *CfgBigBoosterStrength, DeltaSeconds); // +0x9D8
		const FVector CurrentVelocity = PawnVelocity + PendingImpulse; // +0xDF0 + +0xE08
		if ((BoostForce.GetSafeNormal() | CurrentVelocity.GetSafeNormal()) < 0.0)
		{
			BoostForce = BoostForce * 1.5;
		}
		BoostForce -= GravityComponent->GetGravityImpulse(DeltaSeconds); // impl 0x1453704A0
		float SpeedLimit = MaxPawnSpeed; // +0xD78
		if (SpeedLimit < 0.f)
		{
			SpeedLimit = *CfgMaxBigBoosterSpeed; // +0x9A8
		}
		const FVector Velocity = PawnVelocity + PendingImpulse;
		FVector NewVelocity = Velocity + BoostForce;
		const float MaxSpeed = FMath::Max(Velocity.Size(), (double)SpeedLimit);
		if (NewVelocity.Size() > MaxSpeed)
		{
			NewVelocity = NewVelocity.GetSafeNormal() * MaxSpeed;
		}
		PendingImpulse += NewVelocity - Velocity;
		return;
	}

	if (bChargeBoostCharging) // +0xFB0
	{
		if (!bBigBoosterInput)
		{
			// Released: fire the charged impulse along the head's forward axis.
			bChargeBoostCharging = false;
			FVector ChargedImpulse = FVector::ZeroVector;
			const float Energy = BoostComponent->GetCurrentEnergy();
			const float ChargeBoostStrength = *CfgChargeBoostStrength; // +0x9E0
			if (!BoostComponent->ApplyChargedImpulse(ChargedImpulse, GetFragmentHeadTransWorld().GetRotation().GetForwardVector(), ChargeBoostStrength))
			{
				return;
			}
			float SpeedLimit = MaxPawnSpeed;
			if (SpeedLimit < 0.f)
			{
				SpeedLimit = *CfgMaxBigBoosterSpeed;
			}
			FVector Velocity = PawnVelocity + PendingImpulse;
			const float MaxSpeed = FMath::Max(Velocity.Size(), (double)SpeedLimit);
			const FVector ImpulseDirection = ChargedImpulse.GetSafeNormal();
			const float Alignment = ImpulseDirection | Velocity;
			if (Alignment < 0.f)
			{
				// Cancel the velocity component against the boost first.
				AddImpulse(ImpulseDirection * (double)-Alignment, false);
				Velocity = PawnVelocity + PendingImpulse;
			}
			FVector NewVelocity = Velocity + ChargedImpulse;
			if (NewVelocity.Size() > MaxSpeed)
			{
				NewVelocity = NewVelocity.GetSafeNormal() * MaxSpeed;
			}
			AddImpulse(NewVelocity - Velocity, false);
			vrController->PlayHapticEffect(hapticGeneric, EControllerHand::Left, Energy * chargeBoostHapticFactor, false); // +0x1C30, +0xDB0, +0x9E8
			vrController->PlayHapticEffect(hapticGeneric, EControllerHand::Right, Energy * chargeBoostHapticFactor, false);
			return;
		}
	}
	else
	{
		if (!bBigBoosterInput)
		{
			return;
		}
		BoostComponent->bChargingImpulse = true; // +0xBC
	}
	if (BoostComponent->ChargeImpulse(DeltaSeconds))
	{
		const float Energy = BoostComponent->GetCurrentEnergy();
		float Frequency;
		if (Energy >= BoostComponent->ImpulseChargeMax) // +0xC4
		{
			Frequency = 200.f;
		}
		else if (Energy >= BoostComponent->ImpulseChargeFull) // +0xC0
		{
			Frequency = 150.f;
		}
		else
		{
			Frequency = Energy * 100.f + 10.f;
		}
		vrController->SetHapticsByValue(Frequency, Energy * chargeBoostHapticFactor, EControllerHand::Left);
		vrController->SetHapticsByValue(Frequency, Energy * chargeBoostHapticFactor, EControllerHand::Right);
	}
	bChargeBoostCharging = true;
}

// shipping 0x1454F7710 (0x8a2 bytes). mc helper #43 from q2.c:411-721 + pedis. Haptics = APlayerController::SetHapticsByValue 0x143D36950
// (freq 0.5f 0x147352CA0; hand = bGrabBoost*LeftHand ? Left : Right via sete r9b). Constants: 0.003f 0x148577FD0, 0.9f 0x14743241C, 50.0f 0x14743E838, 0.7f 0x147366E74.
void AVRPawn::UpdateGrabBoost(bool bLeftGrip, bool bRightGrip)
{
	if (LeftGrabber->IsHoldingChannel15Object() || RightGrabber->IsHoldingChannel15Object()) // 0x1454B31B0, +0x710 / +0x718
	{
		GrabBoostChargesRemaining = 0; // +0xAC8
		bGrabBoostActive = false;      // +0xAEC
		GrabBoostImpulseStrength = 0.f; // +0xB4C
		return;
	}
	if (GrabBoostImpulseStrength > 0.f)
	{
		vrController->SetHapticsByValue(0.5f, FMath::Clamp(GrabBoostImpulseStrength * 0.003f, 0.f, 0.9f),
			bGrabBoostHapticLeftHand ? EControllerHand::Left : EControllerHand::Right); // +0x1C30, +0xB48
		GrabBoostImpulseStrength = GrabBoostImpulseStrength - grabBoostDrainImpulsedStrengthRate * GetWorld()->DeltaTimeSeconds; // +0xB50, World +0x6E4
	}
	if (HandContacts[0].bColliding || HandContacts[1].bColliding) // +0x1478 / +0x16F8
	{
		GrabBoostChargesRemaining = grabBoostMaxCharges; // +0xAC4
	}
	if (bGrabBoostActive && bGrabBoostLeftHand && LeftGrabber->IsHolding()) // +0xB08
	{
		bGrabBoostActive = false;
	}
	if (bGrabBoostActive && !bGrabBoostLeftHand && RightGrabber->IsHolding())
	{
		bGrabBoostActive = false;
	}
	if (!bGrabBoostActive)
	{
		if (GrabBoostChargesRemaining <= 0)
		{
			return;
		}
		if (bLeftGrip && !LeftGrabber->IsHolding())
		{
			bGrabBoostActive = true;
			bGrabBoostLeftHand = true;
			GrabBoostStartHandLocation = GetFragmentLeftHandTrans().GetLocation(); // 0x1454EA830, +0xB18
		}
		else if (bRightGrip && !RightGrabber->IsHolding())
		{
			bGrabBoostActive = true;
			bGrabBoostLeftHand = false;
			GrabBoostStartHandLocation = GetFragmentRightHandTrans().GetLocation(); // 0x1454EBFF0
		}
		return;
	}

	const FVector LocalHandVelocity = HandRelativeVelocitySamplers[bGrabBoostLeftHand ? 0 : 1].GetAverage(0.2f); // +0x7A0 / +0x7E0, 0x1454ABFD0
	const FVector HandVelocity = GetActorQuat().RotateVector(LocalHandVelocity); // RootComponent +0x1A8 ComponentToWorld rotation, else identity
	const TSharedPtr<FActiveHapticFeedbackEffect> ActiveEffect = bGrabBoostLeftHand ? vrController->ActiveHapticEffect_Left : vrController->ActiveHapticEffect_Right; // +0x458 / +0x468
	if (!ActiveEffect.IsValid())
	{
		vrController->SetHapticsByValue(0.5f, FMath::Clamp(((float)HandVelocity.Size() - 50.f) / (grabBoostVelClamp - 50.f) * 0.7f, 0.f, 0.7f),
			bGrabBoostLeftHand ? EControllerHand::Left : EControllerHand::Right); // +0xB0C
	}
	if (bGrabBoostLeftHand ? bLeftGrip : bRightGrip)
	{
		return;
	}
	if (HandVelocity.Size() > grabBoostHandVelForActive) // +0xAE8
	{
		FVector BoostImpulse = HandVelocity * -1.0;
		if (BoostImpulse.Size() > grabBoostVelClamp)
		{
			BoostImpulse = BoostImpulse.GetSafeNormal() * grabBoostVelClamp;
		}
		const double BoostSize = BoostImpulse.Size();
		const float LostForwardSpeed = (float)FMath::Min(PawnVelocity.Size(), BoostSize) * grabBoostLoseForwardVel; // +0xDF0, +0xB10
		PendingImpulse -= PawnVelocity.GetSafeNormal() * LostForwardSpeed; // +0xE08
		PendingImpulse += BoostImpulse;
		const double Speed = PawnVelocity.Size();
		if (Speed > 250.0)
		{
			ClampPawnSpeed(FMath::Min(grabBoostClampIncrease + Speed, (double)grabBoostSpeedLimit)); // 0x1454E11A0, +0xB54 / +0xB58
		}
		OnGrabBoosted(bGrabBoostLeftHand); // UHT event caller 0x14534BED0 (FName 0x149C5B7A0 = "OnGrabBoosted"; DB name is COMDAT-folded)
		--GrabBoostChargesRemaining;
		bGrabBoostHapticLeftHand = bGrabBoostLeftHand;
		GrabBoostImpulseStrength = BoostSize;
	}
	bGrabBoostActive = false;
}

namespace AVRPawnMovementCalls
{
	/** 0x149C5D234 (.bss, init 0x140f0be40 = MomentumTransferRange * 0.3f): DecayPushOffMomentum speed threshold when not climbing. */
	static float ClimbMomentumKeepSpeed = MomentumTransferRange * 0.3f;
	// UpdateHandCollisions loop-3 sliding solver globals (mc helper #58; .data initial values read from the exe, each has a single
	// reference = the solver read, so no writer; names inferred).
	/** 0x1495DFA8C (1250.0): magnet-hand friction at 45 deg (ramp top) when the hand may not slide. */
	static float MagnetHandFrictionMax = 1250.0f;
	/** 0x1495DFA90 (200.0): magnet-hand friction ramp bottom. */
	static float MagnetHandFrictionMin = 200.0f;
	/** 0x1495DFB31 (byte, 1): paddle / easy-gain slide keeps the slide speed after dropping the off-axis part. */
	static bool bPaddleKeepsSlideSpeed = true;
	/** 0x1495DFB24 (2275.0): carve turn rate floor (units/s per second). */
	static float CarveTurnMinSpeed = 2275.0f;
	/** 0x1495DFB28 (0x3FFB3334 = 1.9625001): carve turn rate per unit of slide speed. */
	static float CarveTurnSpeedScale = 1.9625001f;
	/** 0x1495DFB2C (400.0): carve brake ramp rate. */
	static float CarveBrakeRate = 400.0f;
	/** 0x149C5D262 (.bss byte, 0; only reference is the read at 0x1454dc97d, writer not identified): palm stop also tests the surface
	 *  41.25 units ahead along the slide (line trace). */
	static bool bPalmStopTraceAhead = false;

	// shipping 0x1454EC890 (0x4c bytes, AVRPawn.cpp range, name inferred; 2 callers): is the grabber holding a component owned by a pawn.
	// Owner (+0x98) is not null-checked in shipping.
	static bool IsGrabbingPawn(UGrabComponent* Grabber)
	{
		if (Grabber->currentGrabbable != nullptr) // +0xC0
		{
			return Grabber->currentGrabbable->GetOwner()->IsA(APawn::StaticClass());
		}
		return false;
	}
}

// ---------------------------------------------------------------------------------------------
// Climbing (IDA-verified; climb begin 0x1454DD820, end 0x1454E7470, player resolution 0x14550AE20, separation 0x1454E7290)
// ---------------------------------------------------------------------------------------------

// shipping 0x14550AE20. Outputs are cleared first. Velocities are each pawn's replicated FrequentData.baseVelocity (+0xB8) read through
// its entity (+0x928) views; the climb chain follows FrequentData.climbingActor (+0xE8) up to 99 links.
void AVRPawn::ResolveClimbOnPlayer(AVRPawn* Other, bool& bSeparate, FVector& SeparationVector, bool& bTackle, bool& bTackleOther,
	FVector& TackleImpulse, bool& bForceRelease) const
{
	bSeparate = false;
	SeparationVector = FVector::ZeroVector;
	bTackle = false;
	bTackleOther = false;
	bForceRelease = false;
	const bool bCanTackleTeam = !*CfgTackleEnemyTeamOnly || GetPawnTeamIndex() != Other->GetPawnTeamIndex(); // +0xEB8
	const FVector MyVelocity = entity->GetEntityView().GetFragmentData<FA2PlayerReplicatedDataFragment>().FrequentData.baseVelocity;
	const FReplicatedFrequentData& OtherData = Other->entity->GetEntityView().GetFragmentData<FA2PlayerReplicatedDataFragment>().FrequentData;
	const FVector OtherVelocity = OtherData.baseVelocity;
	const bool bOtherLeftClimbing = OtherData.leftClimbing;   // +0xD7
	const bool bOtherRightClimbing = OtherData.rightClimbing; // +0xD8

	// The climb chain loops back to this pawn: separate along the root-to-root direction (GetSafeNormal inline, zero below 1e-8).
	const AVRPawn* Link = Other;
	for (int32 Count = 0; Count < 99; ++Count)
	{
		Link = Cast<AVRPawn>(Link->entity->GetEntityView().GetFragmentData<FA2PlayerReplicatedDataFragment>().FrequentData.climbingActor);
		if (Link == this)
		{
			const FVector MyRoot = RootComponent ? RootComponent->GetComponentLocation() : FVector::ZeroVector;
			const FVector OtherRoot = Other->RootComponent ? Other->RootComponent->GetComponentLocation() : FVector::ZeroVector;
			SeparationVector = (MyRoot - OtherRoot).GetSafeNormal();
			bSeparate = true;
			return;
		}
		if (Link == nullptr)
		{
			break;
		}
	}

	// Tackle: the relative speed must beat tackleMinSpeed plus tackleAnchorTackleSpeed per climbing hand of the other player.
	const float AnchorSpeed = (float)((bOtherLeftClimbing ? 1 : 0) + (bOtherRightClimbing ? 1 : 0)) * *CfgTackleAnchorTackleSpeed; // +0x1C70
	const float RelativeSpeed = (float)(OtherVelocity - MyVelocity).Size();
	const bool bAlreadyTransferred = lastMomentumTransferPlayer != nullptr && lastMomentumTransferPlayer == Other; // +0xE88
	if (RelativeSpeed >= AnchorSpeed + *CfgTackleMinSpeed && bCanTackleTeam && !bAlreadyTransferred) // +0xEC0
	{
		TackleImpulse = ((OtherVelocity + MyVelocity) * 0.5 - OtherVelocity) * (double)*CfgTransferMomentumStrength; // +0xEA0
		bForceRelease = RelativeSpeed >= AnchorSpeed + *CfgTackleMinDropSpeed; // +0xEC8
		bTackle = true;
		if (*CfgCanTackleInitiator) // +0xCF0
		{
			bTackleOther = OtherVelocity.Size() > MyVelocity.Size();
		}
	}
}

// shipping 0x1454E7290. Other is passed but not read. 0x1495C6E10 = 0.25f; PendingImpulse +0xE08, PushOffMomentum +0xE20.
void AVRPawn::ApplyClimbSeparation(AVRPawn* Other, const FVector& SeparationVector)
{
	DisableGrabbingFor(0.25f);
	PendingImpulse += SeparationVector * 50.0;
	PushOffMomentum += SeparationVector * 50.0;
}

// shipping 0x1454DD820 (rdx = Grabbable, r8 = Grabber)
bool AVRPawn::BeginClimb(UGrabbableComponent* Grabbable, UGrabComponent* Grabber)
{
	bool bSameTeam = false;
	if (CurrentClimber != nullptr) // +0xF20
	{
		CurrentClimber->ForceRelease(true, false);
	}
	ClimbStartVelocity = PawnVelocity;          // +0xE50 <- +0xDF0
	ClimbVectorF50 = FVector::ZeroVector;       // +0xF50
	const FVector HandLocation = Grabber->HandScene->GetComponentLocation(); // +0xD0 -> +0x1F0
	ClimbGrabOffset = Grabber->ComputeGrabOffset(Grabbable).GetTranslation(); // 0x1454A4970 -> +0xF38
	ClimbGrabHandDistance = GetClimbHandLocalDistance(Grabber, Grabbable);   // 0x1454E5EB0 -> +0x594
	ClimbPointPrevious = HandLocation;          // +0xF98
	ClimbGrabOffsetSize = (float)ClimbGrabOffset.Size(); // +0x590

	bool bTackle = false;
	bool bTackleOther = false;
	bool bForceRelease = false;
	FA2PawnHandContactState& Contact = HandContacts[Grabber->isLeftHand ? 0 : 1]; // +0xEC; 0x280 stride
	if (Grabbable->GetOwner()->IsA(AVRPawn::StaticClass())) // owner (+0x98) read unchecked
	{
		// A pending grab reset (non-zero reset vector, not yet consumed) blocks climbing onto a player.
		if (!Contact.GrabResetVector.IsNearlyZero(0.0001) && !Contact.bGrabResetPending) // +0x1490 / +0x14A8
		{
			return false;
		}
		AVRPawn* Other = Cast<AVRPawn>(Grabbable->GetOwner());
		bSameTeam = Other->GetPawnTeamIndex() == GetPawnTeamIndex();
		UA2PlayerEntity* OtherEntity = Other->FindComponentByClass<UA2PlayerEntity>(); // vtable +0x6F0
		bool bSeparate = false;
		FVector SeparationVector;
		FVector TackleImpulse;
		ResolveClimbOnPlayer(Other, bSeparate, SeparationVector, bTackle, bTackleOther, TackleImpulse, bForceRelease); // 0x14550AE20
		if (bSeparate)
		{
			Grabber->ForceRelease(false, true);
			ApplyClimbSeparation(Other, SeparationVector);                 // 0x1454E7290
			Server_OnClimbActor(Other, false, true, false, false, false);  // 0x14534C4E0
			return false;
		}
		if (bTackle)
		{
			if (*CfgStunOnTackle) // +0xEA8
			{
				DisableGrabbingFor(*CfgTackleDisableGrabTime); // +0x1C68
			}
			if (bTackleOther)
			{
				DoTackle(-TackleImpulse, bForceRelease);
				if (bForceRelease)
				{
					Server_OnClimbActor(Other, false, false, true, true, true);
					return false;
				}
			}
			else
			{
				lastMomentumTransferPlayer = Other;              // +0xE88
				OtherEntity->SetLocalVelocityOverride(TackleImpulse); // 0x145413730
			}
		}
		else if (OtherEntity->GetCurrentReplicatedVelocity().Size() > Other->clampSpeedOnGrabbed) // 0x145427D90, +0xD4C
		{
			OtherEntity->SetLocalVelocityClamp(Other->clampSpeedOnGrabbed, 0.5f); // 0x1454135F0 (0x1471B2CA0 = 0.5f)
		}
	}

	Contact.bGrabResetPending = true;
	Contact.GrabResetVector = FVector::ZeroVector;
	Server_OnClimbActor(Grabbable->GetOwner(), true, false, bTackle, bTackleOther, bForceRelease);
	CurrentClimber = Grabber;
	bClimbing = true; // +0x1C50
	if (!bSameTeam)
	{
		timeBeganClimbing = GetWorld()->TimeSeconds; // +0xD40 <- World +0x6C0
	}
	GrabBoostChargesRemaining = grabBoostMaxCharges; // +0xAC8 <- +0xAC4
	Vector1788 = FVector::ZeroVector;
	if (Grabbable->GetIsGrabConveyor())
	{
		const bool bLeft = CurrentClimber == LeftGrabber; // +0x710
		if (APlayerRenderer* Renderer = GetRenderer())
		{
			if (bLeft)
			{
				Renderer->LeftGrabConveyorChanged(bClimbing, Grabbable->GetIsConveyorGrindRail()); // 0x145334230
			}
			else
			{
				Renderer->RightGrabConveyorChanged(bClimbing, Grabbable->GetIsConveyorGrindRail()); // 0x145334480
			}
		}
		(bLeft ? leftHandCollision : rightHandCollision)->SetCollisionEnabled(ECollisionEnabled::NoCollision); // vtable +0x730 (0)
	}
	return true;
}

// shipping 0x1454E7470 (rdx = Grabber, r8b = bStartingNewGrab)
void AVRPawn::EndClimb(UGrabComponent* Grabber, bool bStartingNewGrab)
{
	if (Grabber != CurrentClimber)
	{
		return;
	}
	if (!bStartingNewGrab && Grabber->currentGrabbable != nullptr)
	{
		// The hand's relative velocity over the last 0.05 s (0x1454ABFD0, window 0x14741C018), negated and rotated into world space.
		const FVector Velocity = PawnVelocity;
		const FVector HandVelocity = HandRelativeVelocitySamplers[Grabber == LeftGrabber ? 0 : 1].GetAverage(0.05f); // +0x7A0 / +0x7E0
		const FQuat RootRotation = RootComponent ? RootComponent->GetComponentQuat() : FQuat::Identity;
		FVector Release = RootRotation.RotateVector(-HandVelocity);
		if (Float1CA8 > Float1CAC && ClimbVectorF50.IsNearlyZero(0.0001))
		{
			const float Damping = FMath::Clamp(((Float1CA8 - Float1CAC) / (Float1CB0 - Float1CAC)) * Float1CB8, 0.f, Float1CB8);
			Release *= (double)(1.0f - Damping);
		}
		if (AVRPawnMovementCalls::IsGrabbingPawn(CurrentClimber)) // 0x1454EC890
		{
			// Climbing a player: keep the fling, capped by regrabPushoffSpeedCurve (+0xD50) at |PawnVelocity| / 100, scaled by 100.
			const float MaxSpeed = regrabPushoffSpeedCurve->GetFloatValue((float)(Velocity.Size() / AVRPawnMovementCalls::MomentumTransferRange))
				* AVRPawnMovementCalls::MomentumTransferRange; // 0x1438654B0, 0x1495DF4EC
			if (Release.Size() > MaxSpeed)
			{
				Release = Release.GetSafeNormal() * (double)MaxSpeed;
			}
			SetVelocity(Velocity + Release, false);
		}
		else
		{
			PushOffMomentum = ClimbVectorF50; // +0xE20 <- +0xF50
			const FVector NewVelocity = ComputePushOffVelocity(Velocity + Release); // 0x1454E12F0
			if (GetWorld()->TimeSeconds - timeBeganClimbing < 0.5)
			{
				Release = ClimbStartVelocity - NewVelocity;
			}
			ClimbReleaseVelocity = NewVelocity;    // +0xF68
			ClimbReleaseVelocityF80 = NewVelocity; // +0xF80
			PawnVelocity = NewVelocity;            // +0xDF0
			PushOffMomentum = NewVelocity;         // +0xE20
			Float1CA8 += (float)Release.Size();
		}
	}
	if (UGrabbableComponent* Grabbable = Grabber->currentGrabbable)
	{
		if (Grabbable->GetIsGrabConveyor())
		{
			const bool bLeft = CurrentClimber == LeftGrabber;
			if (APlayerRenderer* Renderer = GetRenderer())
			{
				if (bLeft)
				{
					Renderer->LeftGrabConveyorChanged(false, Grabbable->GetIsConveyorGrindRail());
				}
				else
				{
					Renderer->RightGrabConveyorChanged(false, Grabbable->GetIsConveyorGrindRail());
				}
			}
			(bLeft ? leftHandCollision : rightHandCollision)->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics); // vtable +0x730 (3)
		}
	}
	bClimbing = false;
	CurrentClimber = nullptr;
	ClimbVectorF50 = FVector::ZeroVector;
	ClimbPointPrevious = FVector::ZeroVector; // +0xF98
}

// shipping 0x1454FE010 (0x3e2 bytes, name inferred; 2 callers: UpdateClimbing and UpdateHandCollisions). Decays PushOffMomentum (+0xE20)
// once the surface contact timer (+0xE70) reaches 0.5 s. Move is this update's root move.
void AVRPawn::DecayPushOffMomentum(float DeltaSeconds, const FVector& Move)
{
	using namespace AVRPawnMovementCalls;
	const float SlowRootSpeed = MomentumTransferRange * 1.5f;
	const float FullDecay = MomentumTransferRange * 20.0f;
	if (SurfaceContactTimer < 0.5f)
	{
		return;
	}
	const FVector RootVelocity = VelocitySampler720.GetAverage(SurfaceContactTimer); // +0x720, 0x1454ABFD0
	float Decay = 0.f;
	const double InvDeltaSeconds = 1.0 / DeltaSeconds;
	if (!bClimbing) // +0x1C50
	{
		if ((Move * InvDeltaSeconds).Size() < ClimbMomentumKeepSpeed)
		{
			Decay = FullDecay;
		}
	}
	else if (FMath::Abs(ControllerState.TurnAxis.X) <= SmoothQuatTurnDeadzone) // +0x43C, 0x1495DFB18
	{
		const FVector MomentumDirection = PushOffMomentum.GetSafeNormal();
		if ((Move | MomentumDirection) < 0.00000000999999993922529 || RootVelocity.Size() < SlowRootSpeed)
		{
			Decay = PushOffMomentum.Size() * InvDeltaSeconds;
		}
	}
	else
	{
		Decay = FullDecay;
	}
	const double DecayStep = (float)(Decay * DeltaSeconds);
	if (DecayStep <= PushOffMomentum.Size())
	{
		PushOffMomentum -= PushOffMomentum.GetSafeNormal() * DecayStep;
	}
	else
	{
		PushOffMomentum = FVector::ZeroVector;
	}
}

// shipping 0x1454F6C50 (0xac0 bytes). mc helper #43 from q2.c:722-1136 + pedis (sound block 0x1454f75e8..0x1454f76ba).
void AVRPawn::UpdateClimbing(float DeltaSeconds)
{
	using namespace AVRPawnMovementCalls;
	UGrabbableComponent* Grabbable = CurrentClimber != nullptr ? CurrentClimber->currentGrabbable : nullptr; // +0xF20, +0xC0
	if (!bClimbing || Grabbable == nullptr)
	{
		return;
	}
	int32 Hand;
	if (CurrentClimber == LeftGrabber) // +0x710
	{
		Hand = 0;
		LeftClimbTime = GetWorld()->TimeSeconds; // +0x1C98
	}
	else
	{
		Hand = 1;
		RightClimbTime = GetWorld()->TimeSeconds; // +0x1CA0
	}
	FTransform HandTransform;
	if (bInMovementUpdate) // +0x1BD8
	{
		HandTransform = (Hand == 1 ? RightHandLocal : LeftHandLocal)->GetComponentTransform();
	}
	else
	{
		HandTransform = Hand == 1 ? GetFragmentRightHandTransWorld() : GetFragmentLeftHandTransWorld();
	}
	const FVector HeadWorldLocation = headLocal->GetComponentLocation(); // +0x5E0
	const FVector ClimbPoint = Grabbable->GetComponentTransform().TransformPosition(ClimbGrabOffset); // +0xF38
	const FVector ConveyorVelocity = Grabbable->GetConveyorVelocity(HandTransform.GetLocation(), PawnVelocity); // impl of the UFUNCTION, +0xDF0
	const bool bGrindRail = Grabbable->GetIsConveyorGrindRail(); // 0x1454AEBB0
	FVector ConveyorMove;
	if (bGrindRail)
	{
		const float Slope = GravityComponent->GetGravityDir().GetSafeNormal() | ConveyorVelocity.GetSafeNormal();
		const float RailAcceleration = GravityComponent->GetGravityScale() * Slope; // 0x143507C80
		ConveyorMove = ConveyorVelocity.GetSafeNormal() * RailAcceleration * DeltaSeconds * DeltaSeconds + ConveyorVelocity * DeltaSeconds;
	}
	else
	{
		ConveyorMove = ConveyorVelocity * DeltaSeconds;
	}
	const FVector NewClimbPoint = ClimbPoint + ConveyorMove;
	const FVector Move = HeadWorldLocation - HandTransform.GetLocation() + NewClimbPoint - HeadWorldLocation;
	ClimbVectorF50 = (NewClimbPoint - ClimbPointPrevious) * (1.0 / DeltaSeconds); // +0xF50, +0xF98
	DecayPushOffMomentum(DeltaSeconds, Move); // 0x1454FE010
	Float1CA8 = Float1CA8 + Move.Size(); // +0x1CA8
	FHitResult Hit;
	safeMoveUtil.SafeMoveUpdatedComponent(Move, rootCollision->GetComponentTransform().GetRotation(), true, Hit, ETeleportType::None); // 0x1454C1800 (+0xFB8)
	if (Hit.Time < 1.f)
	{
		HandleRootCollisionHit(Hit); // 0x1454EF430
	}
	if (!IsValid(CurrentClimber) || !IsValid(CurrentClimber->HandScene)) // +0xD0
	{
		return;
	}
	const FVector HandSceneLocation = CurrentClimber->HandScene->GetComponentLocation();
	ClimbGrabOffset = CurrentClimber->ComputeGrabOffset(Grabbable).GetTranslation(); // 0x1454a4970 (friend AVRPawn in UGrabComponent.h), +0xF38
	ClimbPointPrevious = HandSceneLocation; // +0xF98
	if (IsGrabbingPawn(CurrentClimber)) // 0x1454EC890
	{
		// 0x1453480E0 = AVRPawn::StaticClass; the cast result is not null-checked before FindComponentByClass (0x1454067E0).
		if (UA2PlayerEntity* ClimbedEntity = Cast<AVRPawn>(Grabbable->GetOwner())->FindComponentByClass<UA2PlayerEntity>())
		{
			SetVelocity(ClimbedEntity->GetCurrentReplicatedVelocity(), false); // 0x145427D90, then 0x145504240
		}
	}
	else
	{
		PawnVelocity = ClimbVectorF50;    // +0xDF0
		PushOffMomentum = ClimbVectorF50; // +0xE20
	}
	if (Grabbable->ShouldEndClimb(ConveyorMove * DeltaSeconds + HandSceneLocation)) // impl 0x1454C9F80
	{
		UA2SoundComponent* HandSound = CurrentClimber->isLeftHand ? GetRenderer()->leftHandSoundComponent : GetRenderer()->rightHandSoundComponent; // +0xEC; +0x520 / +0x528
		HandSound->SetRTPCValue(nullptr, (float)bGrindRail, 0, FString(TEXT("RTPC_Grip_Broken_Type"))); // 0x145285B50
		HandSound->PostAkEvent(playSFXGripBrokenEvent, 0, FOnAkPostEventCallback()); // vtable +0x600, +0x11D8
		ambientSoundComponent->SetRTPCValue(nullptr, (float)bGrindRail, 0, FString(TEXT("RTPC_Grip_Broken_Type"))); // +0x11C0
		ambientSoundComponent->PostAkEvent(playUIGripBrokenEvent, 0, FOnAkPostEventCallback()); // +0x11D0
		CurrentClimber->ForceRelease(false, true); // impl 0x1454ABEB0
	}
}

// shipping 0x1454F7FC0
// Reconstructed by pawn helper #8 from Hex-Rays (scratchpad\pawn8\h1.c, decomp_verify 25/25) + pedis. Line refs "h1.c:N" point there.
// Shape: [prologue] -> [loop 1: per-hand sweep + contact correction] -> [root move through safeMoveUtil] -> [loop 2: hand re-sweep]
// -> [velocity samplers / push-off] -> [loop 3: per-hand contact state, slide/carve, grab release] -> [tail].
// The 4th argument is not read (its register is reused as a bool temporary at 0x1454f807d).
void AVRPawn::UpdateHandCollisions(float DeltaSeconds, const FVector& MoveDelta, void* UnknownOut)
{
	// ---- prologue (0x1454f7fc0..0x1454f82db) ----
	// Hand collision world transforms (Right first, then Left) and where they will be after this step's move.
	const FTransform RightHandStart = GetHandCollisionTransform(EControllerHand::Right, true); // 0x1454E9D70(this, &out, 1, true)
	const FVector RightHandTarget = RightHandStart.GetTranslation() + MoveDelta;
	const FTransform LeftHandStart = GetHandCollisionTransform(EControllerHand::Left, true);   // 0x1454E9D70(this, &out, 0, true)
	const FVector LeftHandTarget = LeftHandStart.GetTranslation() + MoveDelta;
	// The hand collision spheres' current world location/rotation (ComponentToWorld +0x1D0/+0x1F0 read directly).
	const FVector RightCollisionLocation = rightHandCollision->GetComponentLocation();
	const FVector LeftCollisionLocation = leftHandCollision->GetComponentLocation();
	const FQuat RightCollisionQuat = rightHandCollision->GetComponentQuat();
	const FQuat LeftCollisionQuat = leftHandCollision->GetComponentQuat();
	// pawn #10: the 4 FHitResult ctors (0x1432E8260 at 0x1454f82aa..) are the Hit/PreviousHit of a 2 x 0x280 stack copy of
	// HandContacts (stack 0x8b0 / 0xb30): loop 1 snapshots each hand's contact block there before sweeping it.
	FA2PawnHandContactState PrevContacts[2];
	bool bPushedOff = false; // [rsp+0x60] (cleared at 0x1454f82a6, set by the loop-1 push-off; read by the LABEL_149 push-off after loop 2)
	BuildHandSurfaceStates(); // 0x14550C530

	// Per-hand correction accumulated by loop 1 (stack 0x180 + 0x18*Hand, both start at FVector::ZeroVector) and the
	// number of hands that contributed ([rbp-0x68]); SlidingHandCount = [rbp] (compared with CorrectingHandCount at 0x1454fa31d).
	FVector HandCorrection[2] = { FVector::ZeroVector, FVector::ZeroVector };
	int32 CorrectingHandCount = 0;
	int32 SlidingHandCount = 0;

	// ---- loop 1 (0x1454f8390..0x1454f9630; h1.c:757-1303), Hand = 0 (left), 1 (right) ----
	// Stack arrays indexed by Hand (0x1454f8200..): components [rbp+0x1f0], targets [rbp+0x1c0], start locations [rbp+0x200],
	// start quats [rbp+0x2f0], target transforms (start hand-collision transform moved to the target) [rbp+0xe10].
	USphereComponent* const HandCollisions[2] = { leftHandCollision, rightHandCollision };
	const FVector HandTargets[2] = { LeftHandTarget, RightHandTarget };
	const FVector HandStartLocations[2] = { LeftCollisionLocation, RightCollisionLocation };
	const FQuat HandStartQuats[2] = { LeftCollisionQuat, RightCollisionQuat };
	FTransform HandTargetTransforms[2] = { LeftHandStart, RightHandStart };
	HandTargetTransforms[0].SetTranslation(LeftHandTarget);
	HandTargetTransforms[1].SetTranslation(RightHandTarget);
	const double InvDeltaSeconds = 1.0 / (double)DeltaSeconds; // 1.0 = 0x14733D7F0
	const double DeltaSecondsD = (double)DeltaSeconds;
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		USphereComponent* HandCollision = HandCollisions[Hand];
		FA2PawnHandContactState& Contact = HandContacts[Hand];
		const FA2PawnHandSurfaceState& Surface = HandSurfaceStates[Hand];
		const FA2PawnHandContactState& Prev = PrevContacts[Hand];

		// hand sweep velocity (contact +0x228), then contact state update and the snapshot
		Contact.Vector228 = (HandTargets[Hand] - HandCollision->GetComponentLocation()) * InvDeltaSeconds;
		UpdateHandContactState(Hand); // 0x14550C020
		PrevContacts[Hand] = Contact; // 0x280-byte block copy (0x1454f8430 loop)

		FHitResult SweepHit;          // [rbp+0x430]
		FHitResult SweepSecondaryHit; // [rbp+0x330]
		SweepHandCollision(Hand, DeltaSeconds, HandTargetTransforms[Hand], SweepHit, SweepSecondaryHit); // 0x1454F18F0

		// magnet-hand side assist (zero-g, hand free, grip held without a grabbable)
		if (GravityComponent->IsZeroG() && !Contact.bColliding && Surface.bMagnetHand && !Contact.bGrabResetPending && RegrabCooldown <= 0.f)
		{
			const FVector Side = Hand == 1 ? FVector::LeftVector : FVector::RightVector; // 0x1494BC388 / 0x1494BC370
			UGrabComponent* Grabber = Hand == 1 ? RightGrabber : LeftGrabber;
			if (!Grabber->IsHolding())
			{
				const FVector SideA = Side.RotateAngleAxis((double)HandSideAssistAngle, FVector::UpVector);  // 0x14109CF20
				const FVector SideB = Side.RotateAngleAxis((double)-HandSideAssistAngle, FVector::UpVector);
				if (!TrySideHandAssist(HandTargetTransforms[Hand], SideA, DeltaSeconds)) // 0x1454F1280
				{
					TrySideHandAssist(HandTargetTransforms[Hand], SideB, DeltaSeconds);
				}
			}
		}

		// push-off when the hand leaves a surface it was paddling on (0x1454f8757..0x1454f889f)
		if (Surface.bEasyPaddleSpeedGain || Surface.Float18 < 1.0f)
		{
			const bool bLeftSurface = Prev.bColliding && !Contact.bColliding && Prev.bSlidePaddling;
			const bool bStoppedPaddling = Prev.bColliding && Prev.bSlidePaddling && !Contact.bSlidePaddling;
			if (!Prev.bCarving && (bLeftSurface || (bStoppedPaddling && !Surface.Byte0E)))
			{
				const FVector SampledA = VelocitySampler720.GetAverage(AVRPawnMovementCalls::PushOffSampleWindow); // 0x1454ABFD0
				const FVector SampledB = VelocitySampler760.GetAverage(AVRPawnMovementCalls::PushOffSampleWindow);
				const FVector PushOffDelta = SampledA - SampledB;
				SetVelocity(ComputePushOffVelocity(PushOffDelta), false); // 0x1454E12F0, 0x145504240
				bPushedOff = true;
			}
		}

		if (!Contact.bColliding)
		{
			continue; // 0x1454f95c1 (also resets a loop-carried zero vector [rbp+0x70])
		}

		// contact normal facing the hand, palm rotational velocity
		FVector ContactNormal = Contact.Hit.ImpactNormal;
		if ((ContactNormal | Contact.Hit.Normal) < 0.0)
		{
			ContactNormal *= -1.0; // 0x147352CA8
		}
		const FTransform HandTransform = HandCollision->GetComponentTransform(); // +0x1d0..+0x220 read directly
		FVector RotVel = FVector::ZeroVector;
		if (Surface.bPalmCollision && IsHandMovingAlongSurface(Hand, ContactNormal)) // 0x1454ED8C0
		{
			const FQuat HandQuat = HandTransform.GetRotation();
			const FVector PalmOffset = HandQuat.UnrotateVector(ContactNormal) * AVRPawnMovementCalls::HandSphereRadius;
			RotVel = (HandQuat.RotateVector(PalmOffset) - HandStartQuats[Hand].RotateVector(PalmOffset)) * (1.0 / (double)AVRPawnMovementCalls::HandRotVelDivisor);
			FVector SurfaceNormal = Contact.Hit.ImpactNormal;
			if ((SurfaceNormal | Contact.Hit.Normal) < 0.0)
			{
				SurfaceNormal *= -1.0;
			}
			const float NormalPart = (float)(SurfaceNormal | RotVel);
			RotVel -= GetHitContactNormal(Contact.Hit) * (double)NormalPart; // 0x1454EA290
		}

		const FVector HandLocation = HandTransform.GetLocation();
		if (Prev.bColliding && Contact.bSliding && Contact.bSlidePaddling
			&& FMath::Abs(ControllerState.TurnAxis.X) < AVRPawnMovementCalls::SmoothQuatTurnDeadzone) // +0x43C, 0x1495DFB18
		{
			// paddling: keep the hand on the surface, limit the along-velocity part (0x1454f8ed0..0x1454f94ef)
			const FVector A = (HandLocation - HandTargets[Hand]) + ContactNormal * (RotVel | ContactNormal);
			FVector B = ((PawnVelocity * DeltaSecondsD + HandStartLocations[Hand]) - HandTargets[Hand]) + RotVel;
			B -= ContactNormal * (ContactNormal | B);
			const FVector VelP = PawnVelocity - ContactNormal * (ContactNormal | PawnVelocity);
			const FVector Dir = VelP.GetSafeNormal();
			const FVector VelPdt = VelP * DeltaSecondsD;
			const float Factor = Surface.bEasyPaddleSpeedGain ? 0.3f : 0.4f;
			FVector Along = Dir * (Dir | B);
			FVector Perp = B - Along;
			if (Contact.bCarving)
			{
				const float CarveScale = (float)(FMath::Sqrt(VelP.SizeSquared()) * (1.0 / 420.0));
				if (CarveScale > 1.0f)
				{
					const double AlongSize = Along.Size();
					if (AlongSize > UE_SMALL_NUMBER) // (double)1e-8f = 0x147357438
					{
						const double VelPdtSize = VelPdt.Size();
						if (VelPdtSize > UE_SMALL_NUMBER)
						{
							const double PerpSize = FMath::Sqrt(Perp.SizeSquared());
							const float PerpSizeF = (float)PerpSize;
							const float Ratio = (float)(PerpSize / AlongSize * VelPdtSize);
							const float NewPerpSize = FMath::Max(FMath::Min(PerpSizeF * CarveScale, Ratio), PerpSizeF); // minss/maxss 0x1454f9296
							Perp = Perp.GetSafeNormal() * (double)NewPerpSize;
						}
					}
				}
			}
			const double FactorD = (double)Factor;
			if (Along.Size() > VelPdt.Size() * FactorD && (Along | Dir) > 0.0)
			{
				Along -= VelPdt * FactorD;
			}
			else if ((Along | Dir) > 0.0)
			{
				Along = FVector::ZeroVector;
			}
			const double Scale = (double)AVRPawnMovementCalls::PaddleCorrectionScale; // 0x1495DFB20
			HandCorrection[Hand] += A + Along * Scale + Perp * Scale;
		}
		else if (Prev.bColliding && !Contact.bSliding)
		{
			HandCorrection[Hand] += HandStartLocations[Hand] - HandTargets[Hand];
		}
		else
		{
			HandCorrection[Hand] += RotVel;
			HandCorrection[Hand] += HandCollision->GetComponentLocation() - HandTargets[Hand];
		}
		++CorrectingHandCount;
		if (Contact.bSliding)
		{
			++SlidingHandCount;
		}
	}

	// ---- root move (h1.c:1304-1331) ----
	// Average correction over the correcting hands (operand order as at h1.c:1307-1310).
	FVector Correction = FVector::ZeroVector;
	if (CorrectingHandCount != 0)
	{
		const double InvCount = 1.0 / (double)CorrectingHandCount;
		Correction.X = (HandCorrection[1].X + HandCorrection[0].X) * InvCount;
		Correction.Y = InvCount * (HandCorrection[0].Y + HandCorrection[1].Y);
		Correction.Z = InvCount * (HandCorrection[0].Z + HandCorrection[1].Z);
	}
	const FVector RootDelta = Correction + MoveDelta;
	FHitResult RootHit; // 0x143681F70 = FHitResult()
	const FQuat RootQuat = rootCollision->GetComponentQuat(); // ComponentToWorld rotation +0x1D0 read directly
	// THIS IS THE CALL THAT MOVES THE PAWN (0x1454F9741: rcx = this+0xFB8, rdx = delta, r8 = quat copy, r9b = 1, Hit, Teleport 0).
	safeMoveUtil.SafeMoveUpdatedComponent(RootDelta, RootQuat, true, RootHit, ETeleportType::None); // 0x1454C1800
	if (RootHit.Time < 1.0f)
	{
		HandleRootCollisionHit(RootHit); // 0x1454EF430
	}

	// ---- loop 2 (0x1454f976b..0x1454f9c4b; h1.c:1333-1497; mc helper #50) ----
	// Re-read both hand collision targets after the root move (Right first, as in loop 1). They replace the loop-1 target transforms
	// ([rbp+0xe10]) and target locations ([rbp+0x1c0]).
	const FTransform RightHandEnd = GetHandCollisionTransform(EControllerHand::Right, true); // 0x1454E9D70
	const FTransform LeftHandEnd = GetHandCollisionTransform(EControllerHand::Left, true);
	HandTargetTransforms[0] = LeftHandEnd;
	HandTargetTransforms[1] = RightHandEnd;
	const FVector HandEndTargets[2] = { LeftHandEnd.GetTranslation(), RightHandEnd.GetTranslation() };
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		FA2PawnHandContactState& Contact = HandContacts[Hand];
		USphereComponent* HandCollision = HandCollisions[Hand];
		if (Contact.bSlidePaddling || FVector::Dist(HandCollision->GetComponentLocation(), HandEndTargets[Hand]) >= UE_KINDA_SMALL_NUMBER) // +0x1F2
		{
			// Re-sweep from the start location with the pre-loop-1 contact block; keep loop 1's result unless the re-sweep hits
			// and loop 1's secondary hit did not.
			const FA2PawnHandContactState LoopOneContact = Contact; // FHitResult copies 0x1434EFDA0 + field copies
			Contact = PrevContacts[Hand];                            // 0x280-byte block copy
			FHitResult SweepHit;          // [rbp+0x330]
			FHitResult SweepSecondaryHit; // [rbp+0x430]
			HandCollision->SetWorldLocation(HandStartLocations[Hand], false, nullptr, ETeleportType::None); // 0x1437F29C0
			SweepHandCollision(Hand, DeltaSeconds, HandTargetTransforms[Hand], SweepHit, SweepSecondaryHit); // 0x1454F18F0
			UpdateStuckHandRecovery(Hand, HandTargetTransforms[Hand], SweepHit); // 0x1454EF050
			if (SweepHit.Time >= 1.f || LoopOneContact.PreviousHit.Time < 1.f) // [rbp+0x334] / backup +0xF8+4 ([rbp+0x62c])
			{
				Contact = LoopOneContact;
			}
		}
	}

	// ---- velocity samplers / push-off (0x1454f9c4b..; h1.c:1498-1764) ----
	// The two sampler writes are real (pawn #10): root collision location, then the +0x760 sampler's own last position moved by
	// ControllerHeadDelta (+0x578) rotated by the actor quat (RootComponent +0x1D0, identity when null).
	VelocitySampler720.AddSample(DeltaSeconds, (float)GetWorld()->TimeSeconds, rootCollision->GetComponentLocation()); // 0x1454D1D90
	const FVector HeadSamplePosition = VelocitySampler760.LastPosition + GetActorQuat().RotateVector(ControllerHeadDelta); // 0x141055950
	VelocitySampler760.AddSample(DeltaSeconds, (float)GetWorld()->TimeSeconds, HeadSamplePosition);

	// ---- push-off / gravity / friction climb (0x1454f9e22..0x1454fa336; h1.c:1530-1764; mc helper #54 from scratchpad\mc50\uhc.asm) ----
	// Hex-Rays' gotos LABEL_100/110/115/149/162/128 fold into the branches below; every path ends at the 0x1454DC060 call (0x1454fa336).
	// RootVelocity ([rbp-0x58]) = averaged root-collision velocity minus the head-motion velocity; with a carving hand only the part of
	// the head velocity along the carve normal is removed.
	FVector RootVelocity = VelocitySampler720.GetAverage(AVRPawnMovementCalls::PushOffSampleWindow); // 0x1454ABFD0 (0x1495DFA9C)
	bool bCarvingHand = false; // bl
	if (CorrectingHandCount > 0 && (HandContacts[0].bCarving || HandContacts[1].bCarving)) // +0x147B / +0x16FB
	{
		bCarvingHand = true;
		// first hand that is colliding and carving (0x1454f9e80 loop); none -> zero normal
		FVector CarveNormal = FVector::ZeroVector; // 0x1494BC2E0
		for (int32 Hand = 0; Hand < 2; ++Hand)
		{
			const FA2PawnHandContactState& Contact = HandContacts[Hand];
			if (Contact.bColliding && Contact.bCarving)
			{
				CarveNormal = Contact.Hit.ImpactNormal;
				if ((CarveNormal | Contact.Hit.Normal) < 0.0)
				{
					CarveNormal *= -1.0; // 0x147352CA8
				}
				break;
			}
		}
		const FVector HeadVelocity = VelocitySampler760.GetAverage(AVRPawnMovementCalls::PushOffSampleWindow);
		const float NormalPart = (float)(CarveNormal | HeadVelocity); // cvtsd2ss 0x1454f9efa
		if (NormalPart > 0.f)
		{
			RootVelocity -= CarveNormal * (double)NormalPart;
		}
		else
		{
			// scale 0 in zero-g, else fades out as the carve surface faces up (-gravity)
			float GravityScale = 0.f;
			if (!GravityComponent->IsZeroG()) // 0x145373B10, +0x930
			{
				const FVector GravityDir = GravityComponent->GetGravityDir(); // 0x145370480
				const double Facing = FMath::Max(FMath::Min(CarveNormal | -GravityDir, 1.0), 0.0); // minsd / maxsd
				GravityScale = 1.f - FMath::Max(FMath::Min((float)Facing * 2.5f, 1.f), 0.f);  // 0x1473B6F88 = 2.5f
			}
			RootVelocity -= (CarveNormal * (double)NormalPart) * (double)GravityScale;
		}
	}
	else
	{
		RootVelocity -= VelocitySampler760.GetAverage(AVRPawnMovementCalls::PushOffSampleWindow); // 0x1454fa09e
	}

	bool bAllHandsSliding = false; // r12b (read by loop 3)
	if (CorrectingHandCount > 0)
	{
		// gravity into PushOffMomentum (0x1454fa107): skipped while a hand slide-paddles without carving
		if (!(HandContacts[0].bSlidePaddling || HandContacts[1].bSlidePaddling) || bCarvingHand) // +0x147A / +0x16FA
		{
			FVector Gravity = GravityComponent->GetGravityImpulse(DeltaSeconds); // 0x1453704A0
			for (int32 Hand = 0; Hand < 2; ++Hand) // unrolled: left +0x1478, right +0x16F8
			{
				const FA2PawnHandContactState& Contact = HandContacts[Hand];
				if (Contact.bColliding)
				{
					FVector ContactNormal = Contact.Hit.ImpactNormal;
					if ((ContactNormal | Contact.Hit.Normal) < 0.0)
					{
						ContactNormal *= -1.0;
					}
					Gravity -= ContactNormal * (Gravity | ContactNormal);
				}
			}
			const FVector NewMomentum = Gravity + PushOffMomentum; // +0xE20
			if (NewMomentum.Size() > PushOffMomentum.Size())
			{
				PushOffMomentum = NewMomentum;
			}
		}
		bAllHandsSliding = CorrectingHandCount == SlidingHandCount; // 0x1454fa31d: cmp r15d, [rbp]
	}
	else if (bPushedOff && AVRPawnMovementCalls::bPushOffWithoutHandContact) // [rsp+0x60], 0x149C5D263
	{
		// LABEL_149: 0x1454E12F0, then an inlined copy of SetVelocity 0x145504240 with ignoreLimit = false (MaxPawnSpeed +0xD78 clamp)
		SetVelocity(ComputePushOffVelocity(RootVelocity), false);
	}
	// LABEL_162 (0x1454fa800)
	if (!bAllHandsSliding && CorrectingHandCount > 0 && !bClimbing) // +0x1C50
	{
		DecayPushOffMomentum(DeltaSeconds, VelocitySampler720.GetLatest() * DeltaSeconds); // 0x1454AF330, 0x1454FE010
	}
	UpdateFrictionClimb(DeltaSeconds); // 0x1454DC060

	// ---- loop 3 (0x1454fa33b..0x1454fc698; h1.c:1765-2823; mc helper #54 from scratchpad\mc50\uhc.asm) ----
	// Contact timer / free-hand location, grab reset, climb grace window, the non-sliding push-off, the sliding solver (mc #58) and the
	// haptics call / palm stop (mc #58) are real, translated from the disassembly (Hex-Rays drops live xmm values in this region).
	// The renderer call 0x145440B80 (APlayerRenderer::SetHandContact) is at LABEL_360.
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		if (*CfgEnablePalmStop) // +0xB68
		{
			UpdatePalmStop(Hand, HandTargetTransforms[Hand], DeltaSeconds); // 0x1454DC350 at 0x1454fa3aa ([rbp+0xe10] + 0x60 * Hand)
		}
		FA2PawnHandContactState& Contact = HandContacts[Hand];
		if (!Contact.bColliding) // +0x1478
		{
			Contact.ContactTime = 0.f; // +0x240
			Contact.LastFreeHandLocation = GetHandCollisionTransform(static_cast<EControllerHand>(Hand), false).GetTranslation(); // 0x1454E9D70 (r9b 0), +0x248
		}
		else
		{
			Contact.ContactTime += DeltaSeconds;
			FVector ContactNormal = Contact.Hit.ImpactNormal; // [rsp+0x40]
			if ((ContactNormal | Contact.Hit.Normal) < 0.0)
			{
				ContactNormal *= -1.0;
			}
			// hand sweep velocity split at the contact plane (0x1454fa45e..0x1454fa4d2; read by the sliding solver)
			const float HandNormalSpeed = (float)(Contact.Vector228 | ContactNormal);                           // cvtsd2ss
			const float HandIntoSurfaceSpeed = -HandNormalSpeed;                                                // [rbp-0x60]
			const FVector HandTangentVelocity = Contact.Vector228 - ContactNormal * (double)HandNormalSpeed;    // [rbp+0x10]

			// grab reset (0x1454fa4d7..0x1454fa933): a magnet hand on a surface with friction remembers where it touched down
			if (HandSurfaceStates[Hand].bMagnetHand && RegrabCooldown <= 0.f) // +0x1AFD + 0x24 * Hand, +0x1C7C
			{
				const UPhysicalMaterial* Material = GetHitPhysicalMaterial(Contact.Hit); // 0x1454EB1C0
				if (!(Material != nullptr && Material->Friction <= 0.f))
				{
					if (Contact.GrabResetVector.Size() < (double)UE_SMALL_NUMBER) // +0x208, 0x147357438
					{
						Contact.GrabResetVector = GetHandCollisionTransform(static_cast<EControllerHand>(Hand), false).GetTranslation();
						// inlined IsGrabbingPawn 0x1454EC890 (currentGrabbable +0xC0 checked, its owner +0x98 not)
						if (CurrentClimber != nullptr && AVRPawnMovementCalls::IsGrabbingPawn(CurrentClimber)) // +0xF20
						{
							CurrentClimber->ProcessRelease(true); // impl 0x1454BD460
						}
					}
					const double RootSpeed = RootVelocity.Size();
					const double NormalSpeed = ContactNormal | RootVelocity;
					const bool bPushingAway = (RootSpeed > (double)AVRPawnMovementCalls::HandGrabResetMinSpeed
						&& NormalSpeed > (double)AVRPawnMovementCalls::HandGrabResetFastNormalSpeed)
						|| NormalSpeed > (double)AVRPawnMovementCalls::HandGrabResetNormalSpeed; // r15b
					const FVector HandLocation = GetHandCollisionTransform(static_cast<EControllerHand>(Hand), false).GetTranslation();
					const bool bMovedAway = (float)(Contact.GrabResetVector - HandLocation).Size() > AVRPawnMovementCalls::HandGrabResetDistance; // bl
					const float SurfaceAngle = GetHandContactSurfaceAngle(Hand); // 0x1454E9F60
					if ((!GravityComponent->IsZeroG() && SurfaceAngle > AVRPawnMovementCalls::HandSlideMaxSurfaceAngle) || (bPushingAway && bMovedAway))
					{
						Contact.bGrabResetPending = true; // +0x220
					}
				}
			}

			// climb grace window (0x1454fa93f): this hand climbed within the last ClimbReleaseGraceTime seconds
			const double Now = GetWorld()->TimeSeconds; // World +0x6C0
			bool bRecentlyClimbed = false; // r15b
			if (Hand == 0)
			{
				bRecentlyClimbed = Now - (double)ClimbReleaseGraceTime < LeftClimbTime; // +0x1C94, +0x1C98
			}
			else if (Hand == 1)
			{
				bRecentlyClimbed = Now - (double)ClimbReleaseGraceTime < RightClimbTime; // +0x1CA0
			}

			if (Contact.bSliding || bClimbing) // +0x1479, +0x1C50 (LABEL_178)
			{
				if (bAllHandsSliding && !bClimbing)
				{
					// ---- sliding solver (0x1454fac8a..0x1454fc463; mc helper #58 from the disassembly, Hex-Rays loses xmm values here) ----
					// (a) the previous sweep hit still blocks: drop the PawnVelocity part going into it
					if (Contact.PreviousHit.Time < 1.f) // +0xFC (comiss 1.0, Time)
					{
						FVector PrevNormal = Contact.PreviousHit.ImpactNormal; // +0x150
						if ((PrevNormal | Contact.PreviousHit.Normal) < 0.0)   // +0x138
						{
							PrevNormal *= -1.0;
						}
						const double PrevNormalSpeed = PrevNormal | PawnVelocity; // +0xDF0
						if (!((float)PrevNormalSpeed > 0.f))                     // cvtsd2ss; ja skips
						{
							PawnVelocity -= PrevNormal * PrevNormalSpeed;
						}
					}

					// (b) split PawnVelocity at the contact normal
					float NormalSpeed = (float)(ContactNormal | PawnVelocity);          // [rbp] (cvtpd2ps)
					FVector NormalVelocity = ContactNormal * (double)NormalSpeed;       // [rbp+0x60] / [rbp-0x40] / [rbp+0xf0]
					FVector TangentVelocity = PawnVelocity - NormalVelocity;            // xmm9 / xmm8 / [rbp+0x40]

					// (c) a fresh contact on an overhang keeps the previous slide speed (Vector1788) for 0.8 s
					if (!GravityComponent->IsZeroG()) // 0x145373B10
					{
						const FVector NormalDir = ContactNormal.GetSafeNormal();
						const FVector GravityDir = GravityComponent->GetGravityDir().GetSafeNormal(); // 0x145370480
						const float NormalGravityAngle = (float)FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(GravityDir | NormalDir, -1.0, 1.0))); // [rbp-0x70]
						const FVector VelocityDir = PawnVelocity.GetSafeNormal();
						const float VelocityNormalAngle = (float)FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(VelocityDir | ContactNormal.GetSafeNormal(), -1.0, 1.0)));
						if (!PrevContacts[Hand].bColliding                                   // [rbp+0xaa0 + 0x280 * Hand]
							&& TangentVelocity.Size() < Vector1788.Size()
							&& NormalGravityAngle > 145.f                                    // 0x14857807c
							&& VelocityNormalAngle < 120.f                                   // 0x1473670a4
							&& Vector1788Time - GetWorld()->TimeSeconds > (double)-0.8f      // +0x17A0, World +0x6C0
							&& TangentVelocity.Size() > 400.0)
						{
							TangentVelocity = TangentVelocity.GetSafeNormal() * Vector1788.Size();
						}
					}

					// (d) friction strength for this contact
					const FA2PawnHandSurfaceState& Surface = HandSurfaceStates[Hand];
					float FrictionStrength = Surface.FrictionStrength; // +0x1AF0 (xmm13)
					bool bApplyFriction = Surface.bGrabFriction;       // +0x1AFC (bl)
					if (Surface.Byte0C && FrictionStrength > 0.f)      // +0x1AF4
					{
						FrictionStrength = ComputeSurfaceFrictionStrength(DeltaSeconds, FrictionStrength, Hand); // 0x1454DCEE0
					}
					if (!bFrictionClimbing && Surface.bMagnetHand) // +0x1B31, +0x1AFD
					{
						if (!IsHandSlideAllowed(Hand)) // 0x1454E0820
						{
							// magnet hand that may not slide: friction falls from MagnetHandFrictionMax as the surface tilts past 45 deg
							const float Alpha = (GetHandContactSurfaceAngle(Hand) - AVRPawnMovementCalls::HandSlideMaxSurfaceAngle)
								/ (90.f - AVRPawnMovementCalls::HandSlideMaxSurfaceAngle); // 0x1454E9F60, 0x1495DFA88, 0x147350028
							const float Ramp = Alpha * (AVRPawnMovementCalls::MagnetHandFrictionMax - AVRPawnMovementCalls::MagnetHandFrictionMin)
								+ AVRPawnMovementCalls::MagnetHandFrictionMin;
							const float Clamped = Ramp >= AVRPawnMovementCalls::MagnetHandFrictionMin
								? FMath::Min(Ramp, AVRPawnMovementCalls::MagnetHandFrictionMax) : AVRPawnMovementCalls::MagnetHandFrictionMin;
							FrictionStrength = AVRPawnMovementCalls::MagnetHandFrictionMax - Clamped;
							if (RegrabCooldown > 0.f) // +0x1C7C (comiss 0, cooldown; jae keeps)
							{
								FrictionStrength = 0.f;
							}
						}
					}

					// (e) floor friction while slow on an upward-facing surface (or in zero-g)
					const double TangentSpeed = TangentVelocity.Size(); // [rbp+0xb0]
					if (TangentSpeed < (double)SoccerChinLowerBodyMaxSpeed && !Contact.bSlidePaddling) // +0x1AD0, +0x1F2
					{
						const FVector GravityDir = GravityComponent->GetGravityDir(); // 0x145370480
						const float UpFacing = FMath::Max(FMath::Min((float)-(ContactNormal | GravityDir), 1.f), 0.f); // minss / maxss
						if (UpFacing > 0.99f || GravityComponent->IsZeroG()) // 0x1476b7064
						{
							const float FloorFriction = SoccerChinLowerBodyFriction / (float)FMath::Max((double)DeltaSeconds * TangentSpeed, 1.0); // +0x1AD4
							if (FloorFriction > FrictionStrength)
							{
								FrictionStrength = FloorFriction;
								bApplyFriction = true;
							}
						}
					}

					// (f) sliding friction from the hand's push into the surface
					if (HandIntoSurfaceSpeed > 0.f || bApplyFriction)
					{
						TangentVelocity += ComputeSlidingFriction(DeltaSeconds, HandTangentVelocity, HandIntoSurfaceSpeed, FrictionStrength); // 0x1454E06F0
					}
					else
					{
						FrictionStrength = 0.f;
					}
					Contact.Float278 = FrictionStrength; // +0x278

					// (g) root velocity into the surface; paddle / carve handling of the along-surface velocity
					const FVector TangentVelocityIn = TangentVelocity; // [rbp+0xa8] / [rbp+0x10] / [rbp-0x60]
					const double RootNormalSpeed = ContactNormal | RootVelocity;
					if (RootNormalSpeed > (double)AVRPawnMovementCalls::ClimbMomentumKeepSpeed || Contact.bSlidePaddling) // 0x149C5D234
					{
						NormalVelocity = ContactNormal * RootNormalSpeed; // [rbp+0xe0] / [rbp+0xe8] / [rbp+0xf0]
						if (Contact.bSlidePaddling)
						{
							if (!Surface.bEasyPaddleSpeedGain && !Contact.bCarving) // +0x1AE8, +0x1F3
							{
								if (!Surface.bEasyPaddleSpeedGain) // re-tested in shipping (0x1454fb724)
								{
									const float PaddleBlend = Surface.Float18; // +0x1B00
									if (PaddleBlend >= 1.f && !Contact.bCarving)
									{
										TangentVelocity = RootVelocity - NormalVelocity;
									}
									else
									{
										const float Blend = Contact.bCarving ? Surface.Float1C : PaddleBlend; // +0x1B04
										TangentVelocity += ((RootVelocity - NormalVelocity) - TangentVelocity) * (double)Blend;
									}
								}
							}
							else
							{
								// keep only the part along the root's surface velocity
								const FVector RootTangent = RootVelocity - NormalVelocity; // [rbp-0x20] / [rbp+0x98] / [rbp+8]
								const FVector RootTangentDir = RootTangent.GetSafeNormal();
								const FVector Perpendicular = TangentVelocity - RootTangentDir * (RootTangentDir | TangentVelocity);
								TangentVelocity -= Perpendicular;
								if (AVRPawnMovementCalls::bPaddleKeepsSlideSpeed) // 0x1495DFB31
								{
									TangentVelocity = TangentVelocity.GetSafeNormal() * TangentVelocityIn.Size();
								}
								const FVector Along = RootTangentDir * (RootTangentDir | TangentVelocity);
								const FVector Remainder = RootTangent - Along;
								if ((Remainder | Along) < 0.0 && !Contact.bCarving) // 0x14733d7d8 (0.0)
								{
									TangentVelocity += Remainder.GetClampedToMaxSize(Along.Size());
								}
							}
						}
						NormalSpeed = (float)(NormalVelocity | ContactNormal); // [rbp] (cvtpd2ps)
						if (Contact.bCarving)
						{
							// carving turns the slide toward the hand direction at a limited rate
							const FVector CarveVelocity = TangentVelocity.GetSafeNormal() * TangentVelocityIn.Size();
							if (RootNormalSpeed < 125.0) // 0x148578058
							{
								NormalSpeed = 0.f;
								NormalVelocity = FVector::ZeroVector;
							}
							const float TurnDelta = (float)(CarveVelocity - TangentVelocityIn).Size();
							const double CarveSpeed = CarveVelocity.Size();
							const float MaxTurn = (float)FMath::Max((double)AVRPawnMovementCalls::CarveTurnSpeedScale * CarveSpeed,
								(double)AVRPawnMovementCalls::CarveTurnMinSpeed) * DeltaSeconds; // 0x1495DFB28, 0x1495DFB24
							Contact.CarvingTurnForce = FMath::Max(FMath::Min(TurnDelta / MaxTurn, 1.f), 0.f); // +0x1F4
							TangentVelocity = CarveVelocity;
							if (TurnDelta > MaxTurn)
							{
								const float Excess = TurnDelta - MaxTurn;
								float Brake = FMath::Max(FMath::Min(Excess / (DeltaSeconds * AVRPawnMovementCalls::CarveBrakeRate), 1.f), 0.f) * Excess; // 0x1495DFB2C
								if ((double)Brake > CarveSpeed)
								{
									Brake = (float)CarveSpeed;
								}
								TangentVelocity = CarveVelocity - CarveVelocity.GetSafeNormal() * (double)Brake;
							}
						}
					}

					// (h) no push into the surface; PushOffMomentum follows the slide
					if (!(NormalSpeed > 0.f))
					{
						NormalVelocity = FVector::ZeroVector;
					}
					if (Contact.bSlidePaddling && !Contact.bCarving)
					{
						const float MomentumNormal = (float)(ContactNormal | PushOffMomentum); // +0xE20
						if (MomentumNormal < 0.f)
						{
							PushOffMomentum -= ContactNormal * (double)MomentumNormal;
						}
					}
					else
					{
						const float MomentumSize = (float)FMath::Min((TangentVelocity + NormalVelocity).Size(), PushOffMomentum.Size());
						PushOffMomentum = TangentVelocity.GetSafeNormal() * (double)MomentumSize;
					}

					// (i) the slide velocity becomes the pawn velocity
					const FVector SlideVelocity = ComputePushOffVelocity(TangentVelocity + NormalVelocity); // 0x1454E12F0 (out [rsp+0x70])
					if (!bRecentlyClimbed)
					{
						Vector1788 = SlideVelocity;                    // +0x1788
						Vector1788Time = GetWorld()->TimeSeconds;      // +0x17A0
						SetVelocity(SlideVelocity, false);             // inlined 0x145504240 (MaxPawnSpeed +0xD78 clamp)
					}
					if (PrevContacts[Hand].bColliding && !Contact.bSlidePaddling)
					{
						Contact.LastFreeHandLocation = GetHandCollisionTransform(static_cast<EControllerHand>(Hand), false).GetTranslation(); // 0x1454E9D70
					}
				}
			}
			else
			{
				// not sliding (0x1454fa9b5): push off with the root velocity, or stop
				const double RootSpeed = RootVelocity.Size();
				if (RootSpeed > (double)AVRPawnMovementCalls::ClimbMomentumKeepSpeed && !bRecentlyClimbed) // 0x149C5D234
				{
					// 0x1454E12F0, then an inlined copy of SetVelocity 0x145504240 (ignoreLimit false)
					SetVelocity(ComputePushOffVelocity(RootVelocity.GetSafeNormal() * RootSpeed * (double)AVRPawnMovementCalls::HandReleasePushOffScale), false);
				}
				else
				{
					SetVelocity(FVector::ZeroVector, false); // inlined 0x145504240
				}
			}

			// LABEL_360 (0x1454fc480..0x1454fc52e): entity (+0x928, no null check) -> renderer (+0xB8) -> owner (+0x98) cast to
			// APlayerRenderer. The delta is the hand START location ([rbp+0x200] = var_DB0, not the target) minus the collision's
			// ComponentToWorld translation (+0x1F0); the normal is ContactNormal ([rsp+0x40]).
			if (entity->renderer != nullptr)
			{
				if (APlayerRenderer* HandRenderer = Cast<APlayerRenderer>(entity->renderer->GetOwner()))
				{
					HandRenderer->SetHandContact(Hand == 0, HandStartLocations[Hand] - HandCollisions[Hand]->GetComponentLocation(), ContactNormal); // 0x145440B80
				}
			}
		}

		// LABEL_369
		if (vrController != nullptr && AVRPawnMovementCalls::bHandContactHaptics) // +0x1C30, 0x1495DFB30
		{
			// arguments (0x1454fc564..0x1454fc676): hand correction speed (xmm2) and hand collision speed (xmm3), both 0 when free
			float CorrectionSpeed = 0.f; // xmm2
			float HandSpeed = 0.f;       // xmm3
			if (Contact.bColliding) // +0x1478
			{
				const float InvDeltaSecondsF = 1.f / DeltaSeconds; // divss 0x1454fc5ed
				HandSpeed = (float)(HandStartLocations[Hand] - HandCollisions[Hand]->GetComponentLocation()).Size() * InvDeltaSecondsF; // [rbp+0x200], [rbp+0x1f0]
				float CorrectionSize = (float)HandCorrection[Hand].Size(); // [rbp+0x180 + 0x18 * Hand]
				if (CorrectingHandCount == 2) // [rbp-0x68]
				{
					const float AverageCorrectionSize = (float)FMath::Sqrt(Correction.SizeSquared()); // [rbp+0x70] (squared at 0x1454fa35e)
					if (AverageCorrectionSize < CorrectionSize && CorrectionSize > 1e-8f) // 0x14734ff70
					{
						CorrectionSize = AverageCorrectionSize;
					}
				}
				CorrectionSpeed = CorrectionSize * InvDeltaSecondsF;
				if (PrevContacts[Hand].bColliding && !Contact.bSliding) // +0x1F1
				{
					HandSpeed = 0.f;
				}
			}
			UpdateHandContactHaptics(Hand, CorrectionSpeed, HandSpeed); // 0x1454FC780
		}
	}

	// ---- tail (h1.c:2824-2830) ----
	if (vrController != nullptr && bEnableSoccerChin) // +0x1C30, +0xAB9
	{
		UpdateSoccerChin(); // 0x1454E0920
		if (bLowerBodyColliding) // +0x18A0
		{
			UpdateSoccerChinLowerBody(DeltaSeconds); // 0x1454EE540
		}
	}
	PostHandCollisionUpdate(DeltaSeconds); // 0x1454E8A10 (its return value is returned by shipping; the caller 0x145507980 ignores it)
}

// shipping 0x1454EF050 (0x3dc bytes, name inferred; 1 caller: UpdateHandCollisions loop 2). mc helper #50 from scratchpad\mc50\j1.c:141-330.
// Collects the hand's (target - collision) offsets while they exceed HandPushMinDistance; once HandPushSampleWindow samples were counted,
// a mean offset still above the distance snaps the hand collision to headLocal (+0x5E0) and safe-moves it by the latest offset.
// Hand == 1 selects the right hand everywhere (rightHandCollision +0x5F8 / rightHandMoveUtil +0xFE8, else +0x600 / +0xFD0).
void AVRPawn::UpdateStuckHandRecovery(int32 Hand, const FTransform& HandTargetTransform, FHitResult& Hit)
{
	USphereComponent* HandCollision = Hand == 1 ? rightHandCollision : leftHandCollision;
	FSafeMoveUtil& MoveUtil = Hand == 1 ? rightHandMoveUtil : leftHandMoveUtil;
	const FVector Offset = HandTargetTransform.GetTranslation() - HandCollision->GetComponentLocation();
	if (!(Offset.Size() > HandPushMinDistance)) // +0x5D0
	{
		return;
	}
	const int32 HandIndex = Hand == 1 ? 1 : 0;
	TArray<FVector>& Samples = HandPushSamples[HandIndex]; // +0x5B0
	if (Samples.Num() == HandPushSampleWindow) // +0x5A8
	{
		Samples.RemoveAt(0); // memmove + shrink 0x140FEE300
	}
	Samples.Add(Offset);
	++HandPushSampleCounts[HandIndex]; // +0x598
	if (HandPushSampleCounts[HandIndex] < HandPushSampleWindow)
	{
		return;
	}
	for (const FVector& Sample : Samples)
	{
		HandPushSampleSums[HandIndex] += Sample; // +0x5C0
	}
	HandPushSampleSums[HandIndex] /= HandPushSampleWindow;
	if (HandPushSampleSums[HandIndex].Size() > HandPushMinDistance)
	{
		HandCollision->SetWorldLocation(headLocal->GetComponentLocation(), false, nullptr, ETeleportType::None); // 0x1437F29C0
		MoveUtil.SafeMoveUpdatedComponent(Offset, HandTargetTransform.GetRotation(), true, Hit, ETeleportType::None); // 0x1454C1800
	}
	Samples.Empty(); // Num = 0, then ResizeTo(0) 0x140FCD070 when Max != 0
	HandPushSampleSums[HandIndex] = FVector::ZeroVector;
	HandPushSampleCounts[HandIndex] = 0;
}

// shipping 0x1454DCEE0 (0x6d9 bytes, name inferred; 1 caller: the loop-3 sliding solver of 0x1454F7FC0). mc helper #58 from the disassembly
// (scratchpad\mc58\dcee0.asm; Hex-Rays j1.c:723-966 agrees). The 2nd argument (xmm1 = DeltaSeconds at the call 0x1454fb3a6) is not read.
// Scales FrictionStrength by two angles: SlideAngle between the hand's move away from where it touched down (rotated by the actor quat,
// projected on the contact plane) and the planar PawnVelocity, and LiftAngle between that move and -ContactNormal.
float AVRPawn::ComputeSurfaceFrictionStrength(float /*DeltaSeconds (unread)*/, float FrictionStrength, int32 Hand)
{
	const FA2PawnHandContactState& Contact = HandContacts[Hand];
	FVector ContactNormal = Contact.Hit.ImpactNormal;
	if ((ContactNormal | Contact.Hit.Normal) < 0.0)
	{
		ContactNormal *= -1.0; // 0x147352CA8
	}
	if (!IsHandMovingAlongSurface(Hand, ContactNormal) && !Contact.bSlidePaddling) // 0x1454ED8C0, +0x1F2
	{
		return FrictionStrength;
	}
	const FVector VelocityDir = (PawnVelocity - ContactNormal * (PawnVelocity | ContactNormal)).GetSafeNormal(); // +0xDF0
	const FVector HandDelta = GetHandCollisionTransform(static_cast<EControllerHand>(Hand), false).GetTranslation() - Contact.LastFreeHandLocation; // 0x1454E9D70, +0x248
	if (HandSurfaceStates[Hand].Byte0D && Contact.ContactTime > 0.38f) // +0x1AF5, +0x240, 0x147fd067c
	{
		return FrictionStrength;
	}
	const FVector HandMove = GetActorQuat().RotateVector(HandDelta); // RootComponent +0x1A8 -> ComponentToWorld rotation (identity when null)
	const FVector AwayFromHand = -HandMove;
	const FVector AwayDir = (AwayFromHand - ContactNormal * (AwayFromHand | ContactNormal)).GetSafeNormal();
	const float SlideAngle = FMath::Acos(FMath::Clamp((float)(AwayDir | VelocityDir), -1.f, 1.f)); // acosf 0x1471c76b5
	const FVector HandMoveDir = HandMove.GetSafeNormal();
	const float LiftAngle = FMath::Acos(FMath::Clamp((float)(-ContactNormal | HandMoveDir), -1.f, 1.f));

	// radian ramps: 20..40 deg (lift), 20..60 deg (slide), 60..100 deg (overhang)
	float LiftScale = 1.f;
	if (LiftAngle < 0.34906584f) // 0x148577fe0
	{
		LiftScale = 0.f;
	}
	else if (LiftAngle < 0.69813168f) // 0x148577fe8
	{
		LiftScale = (LiftAngle - 0.34906584f) * 2.86478901f; // 0x148578040
	}
	float SlideScale = 1.f;
	float OverhangScale = 0.f;
	if (SlideAngle < 0.34906584f)
	{
		SlideScale = 0.f;
	}
	else if (SlideAngle > 1.04719758f) // 0x14749fe08
	{
		OverhangScale = 1.f;
		if (SlideAngle < 1.74532926f) // 0x148578020
		{
			OverhangScale = (SlideAngle - 1.04719758f) * 1.4323945f; // 0x14857801c (0x3FB758B4)
		}
	}
	else
	{
		SlideScale = (SlideAngle - 0.34906584f) * 1.43239439f; // 0x148578018 (0x3FB758B3)
	}
	return ((LiftScale * LiftScale) * (LiftScale * LiftScale) * OverhangScale + SlideScale * LiftScale) * FrictionStrength;
}

// shipping 0x1454DC350 (0xb8c bytes, name inferred; 1 caller: loop 3 of 0x1454F7FC0 when *CfgEnablePalmStop). mc helper #58 from the
// disassembly (scratchpad\mc58\dc350.asm; Hex-Rays j1.c:330-722). A palm pushed against the contact (palm direction vs the slide)
// turns the hand's surface state into a high-friction stop. The palm direction is the hand target rotation times a -5 deg pitch
// (mirrored for the left hand), applied to the right vector (negated for the right hand).
void AVRPawn::UpdatePalmStop(int32 Hand, const FTransform& HandTargetTransform, float DeltaSeconds)
{
	const FRotator PalmRotator(-5.0, 0.0, 0.0); // 0x1485780A0 {-5.0, 0.0} + Roll 0.0
	FQuat PalmQuat(PalmRotator);                // 0x141091BD0
	if (Hand == 0)
	{
		PalmQuat.X *= -1.0; // 0x1473673F0
		PalmQuat.Z *= -1.0;
	}
	PalmQuat.Normalize(); // vectorised (tolerance 1e-8, identity fallback 0x147362C30)
	FQuat HandQuat = HandTargetTransform.GetRotation() * PalmQuat; // inlined VectorQuaternionMultiply (signs 0x147362DB0..0x147362E00)
	HandQuat.Normalize();
	FVector PalmDir = HandQuat.RotateVector(FVector::RightVector); // 0x1494BC370; [rbp-0x40]
	if (Hand == 1)
	{
		PalmDir = -PalmDir;
	}

	FA2PawnHandContactState& Contact = HandContacts[Hand];
	FA2PawnHandSurfaceState& Surface = HandSurfaceStates[Hand];
	if ((!*CfgEnableHockeyStop && !*CfgEnablePalmStop) || !Contact.bColliding || Surface.bMagnetHand) // +0xB60, +0xB68, +0x1F0, +0x15
	{
		Contact.Vector260 = FVector::ZeroVector; // 0x1454dceaf
		return;
	}
	FVector ContactNormal = Contact.Hit.ImpactNormal; // [rsp+0x70]
	if ((ContactNormal | Contact.Hit.Normal) < 0.0)
	{
		ContactNormal *= -1.0;
	}
	float StopFactor = ComputePalmStopFactor(PawnVelocity, PalmDir, ContactNormal, 0.506145477f, 0.959931076f); // 0x1454DFEA0 (29 / 55 deg)

	// smoothed contact normal (+0x260): snaps to a new normal, else follows it at 0.75 and is tested again
	FVector& SmoothedNormal = Contact.Vector260;
	if (SmoothedNormal.SizeSquared() < UE_SMALL_NUMBER || (ContactNormal | SmoothedNormal) > 0.99999999) // 0x147A0C618
	{
		SmoothedNormal = ContactNormal;
	}
	else
	{
		SmoothedNormal = FMath::VInterpTo(SmoothedNormal, ContactNormal, DeltaSeconds, 0.75f).GetSafeNormal(); // 0x1410A4450
		StopFactor = FMath::Min(ComputePalmStopFactor(PawnVelocity, PalmDir, SmoothedNormal, 0.506145477f, 0.959931076f), StopFactor);
		if (StopFactor > 1e-8f && AVRPawnMovementCalls::bPalmStopTraceAhead) // 0x14734ff70, 0x149C5D262
		{
			// look 41.25 units ahead along the slide for the next WorldStatic surface
			const FVector TraceStart = ContactNormal * 2.5 + Contact.Hit.ImpactPoint; // 0x1473D5D48
			const FVector TraceDir = (PawnVelocity - ContactNormal * (ContactNormal | PawnVelocity)).GetSafeNormal();
			TArray<AActor*> ActorsToIgnore;
			ActorsToIgnore.Add(this);
			FHitResult TraceHit; // 0x1432E8260
			TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
			ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic)); // 0x1438D6250(0)
			const FVector TraceEnd = TraceStart + TraceDir * 2.5 * 16.5; // 0x148578038 (x folded to 41.25 = 0x148578050 in shipping)
			if (UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(), TraceStart, TraceEnd, ObjectTypes, true, ActorsToIgnore, EDrawDebugTrace::None,
				TraceHit, true, FLinearColor::Red, FLinearColor::Green, 5.0f)) // 0x143A24CF0
			{
				FVector TraceNormal = TraceHit.ImpactNormal;
				if ((TraceNormal | TraceHit.Normal) < 0.0)
				{
					TraceNormal *= -1.0; // mulsd / mulpd 0x1473673F0
				}
				StopFactor = FMath::Min(ComputePalmStopFactor(PawnVelocity, PalmDir, TraceNormal, 0.506145477f, 0.959931076f), StopFactor);
			}
		}
	}

	const bool bMovingAlong = IsHandMovingAlongSurface(Hand, ContactNormal); // 0x1454ED8C0
	FVector RootVelocity = VelocitySampler720.GetLatest();                     // 0x1454AF330
	const FVector Gravity = GravityComponent->GetGravityImpulse(DeltaSeconds);  // 0x1453704A0
	RootVelocity += ContactNormal * (Gravity | ContactNormal);
	float Strength;
	if (*CfgPalmStopActivatesOnPaddle && (Contact.bSlidePaddling || bMovingAlong) && Contact.bColliding // +0xB78, +0x1F2, +0x1F0
		&& (ContactNormal | RootVelocity) > (double)(AVRPawnMovementCalls::MomentumTransferRange * 0.3f)) // 0x1495DF4EC, 0x147366e14
	{
		Strength = AVRPawnMovementCalls::GrabFrictionStrength; // 0x1495DFAAC
	}
	else if (StopFactor > 1e-8f)
	{
		Strength = AVRPawnMovementCalls::GrabFrictionStrength * StopFactor;
	}
	else
	{
		return;
	}
	Surface.FrictionStrength = Strength;                       // +0x08
	Surface.NoSlideImpactAngle = *CfgHandsNoSlideImpactAngle;  // +0x04 (+0x11E8)
	Surface.bGrabFriction = true;                              // +0x14
	Surface.Byte0C = true;                                     // +0x0C (word store 1 at +0x0C)
	Surface.Byte0D = false;                                    // +0x0D
}

// shipping 0x1454DFEA0 (0x849 bytes, name inferred; 3 calls, all from 0x1454DC350 with Velocity = &PawnVelocity and angles 29 / 55 deg).
// mc helper #58 from the disassembly (scratchpad\mc58\dfea0.asm) and Hex-Rays (mc58\d1.c:1-322). Returns 0..1: how squarely the palm
// faces into the surface (ramp over 0.5 deg above MinPalmAngle). With hockey stop the palm is first projected off the slide side axis,
// and a palm plane direction further than MaxSlideAngle from the slide direction gives 0. 0 when the surface faces more than 70 deg
// away from -gravity. The 10000 speed test reads PawnVelocity (+0xDF0) directly, not the Velocity argument.
float AVRPawn::ComputePalmStopFactor(const FVector& Velocity, const FVector& PalmDir, const FVector& SurfaceNormal, float MinPalmAngle, float MaxSlideAngle)
{
	const FVector PalmPlaneDir = (PalmDir - SurfaceNormal * (SurfaceNormal | PalmDir)).GetSafeNormal();
	FVector Palm = PalmDir;
	const bool bHockeyStop = *CfgEnableHockeyStop; // +0xB60 (dil)
	if (bHockeyStop)
	{
		const FVector SideDir = (Velocity.GetSafeNormal() ^ SurfaceNormal).GetSafeNormal();
		Palm = (PalmDir - SideDir * (SideDir | PalmDir)).GetSafeNormal();
	}
	const FVector PalmN = Palm.GetSafeNormal();
	const float PalmAngle = FMath::Acos(FMath::Clamp((float)(-SurfaceNormal | PalmN), -1.f, 1.f)); // acosf 0x1471c76b5
	float Factor;
	if (PalmAngle > 1.57079637f) // 0x14734ffe0
	{
		Factor = 0.f;
	}
	else if (PalmAngle > MinPalmAngle + 0.00872664619f) // 0x1476b7060 (0.5 deg)
	{
		Factor = 1.f;
	}
	else if (PalmAngle >= MinPalmAngle)
	{
		Factor = (PalmAngle - MinPalmAngle) * 114.59156f; // 0x148578078
	}
	else
	{
		Factor = 0.f;
	}
	if (bHockeyStop && Factor > 1e-8f && PawnVelocity.SizeSquared() > 10000.0) // 0x14734ff70, +0xDF0, 0x14733b678
	{
		const FVector SlideDir = (Velocity - SurfaceNormal * (Velocity | SurfaceNormal)).GetSafeNormal();
		const FVector PalmPlaneN = PalmPlaneDir.GetSafeNormal();
		if (FMath::Acos(FMath::Clamp((float)(SlideDir | PalmPlaneN), -1.f, 1.f)) > MaxSlideAngle)
		{
			Factor = 0.f;
		}
	}
	const FVector GravityDir = GravityComponent->GetGravityDir(); // 0x145370480
	if (FMath::Acos(FMath::Clamp((float)-(SurfaceNormal | GravityDir), -1.f, 1.f)) > 1.22173047f) // 0x148578004 (70 deg)
	{
		return 0.f;
	}
	return Factor;
}

// shipping 0x1454FC780 (0x62f bytes, name inferred; 1 caller: loop 3 of 0x1454F7FC0). mc helper #58 from the disassembly
// (scratchpad\mc58\fc780.asm): Hex-Rays (j1.c:968-1086) drops the xmm3 argument, the correction-speed averaging and every PerlinNoise2D
// result. Amplitude = max(impact (cubed correction speed), Perlin surface texture scaled by the hand speed); carving hard = full.
void AVRPawn::UpdateHandContactHaptics(int32 Hand, float CorrectionSpeed, float HandSpeed)
{
	UGrabComponent* Grabber = Hand != 0 ? RightGrabber : LeftGrabber;                          // +0x718 / +0x710
	USphereComponent* HandCollision = Hand != 0 ? rightHandCollision : leftHandCollision;     // +0x5F8 / +0x600
	float Amplitude = 0.f; // xmm9
	if (!Grabber->IsHolding()) // 0x1454B31A0
	{
		FA2PawnHandContactState& Contact = HandContacts[Hand];
		if (Contact.bColliding) // +0x1478
		{
			const bool bFrictionHaptics = *CfgEnablePalmStop || (*CfgGrabIncreasesFriction && !*CfgEnableMagnetHands); // +0xB68, +0xB88, +0xB90 (r14b)
			if (bFrictionHaptics && Contact.bSliding && Contact.Float278 > 2000.f) // +0x1F1, +0x278, 0x147663ea4
			{
				CorrectionSpeed = FMath::Max(CorrectionSpeed, 65.f); // 0x147fd2414
			}
			const float RawCorrectionSpeed = CorrectionSpeed;
			if (Contact.HapticCorrectionSpeed > 1e-8f) // +0x27C, 0x14734ff70
			{
				CorrectionSpeed = (Contact.HapticCorrectionSpeed + CorrectionSpeed) * 0.5f;
			}
			Contact.HapticCorrectionSpeed = RawCorrectionSpeed;
			float Impact = FMath::Max(FMath::Min(CorrectionSpeed * 0.008f, 1.f), 0.f); // 0x148577fd4
			Impact = Impact * (Impact * Impact);

			// surface texture: 4-octave Perlin noise of the hand location in the contact plane
			const FVector SurfaceNormal = Contact.Hit.Normal;                  // +0x40 (Normal, not ImpactNormal)
			const FVector HandLocation = HandCollision->GetComponentLocation(); // ComponentToWorld translation +0x1F0
			FVector TangentA = FVector::UpVector - SurfaceNormal * (SurfaceNormal | FVector::UpVector); // 0x1494BC310
			if (!(TangentA.Size() > (double)0.1f)) // 0x147366ee8
			{
				TangentA = FVector::ForwardVector - SurfaceNormal * (SurfaceNormal | FVector::ForwardVector); // 0x1494BC340
			}
			TangentA.Normalize();
			FVector TangentB = TangentA ^ SurfaceNormal;
			TangentB.Normalize();
			const FVector2D NoiseLocation(TangentB | HandLocation, TangentA | HandLocation);
			const float Noise0 = FMath::PerlinNoise2D(NoiseLocation); // 0x141095AF0
			const FVector2D NoiseOffset = NoiseLocation + 3000.0;      // 0x148578060
			const float Noise1 = FMath::PerlinNoise2D(NoiseOffset + NoiseOffset);
			const float Noise2 = FMath::PerlinNoise2D(NoiseOffset * 4.0);
			const float Noise3 = FMath::PerlinNoise2D(NoiseOffset * 8.0);
			const float Noise = (Noise3 * 0.125f + Noise2 * 0.25f) + (Noise1 * 0.5f + Noise0); // shipping summation order

			const float SpeedRef = AVRPawnMovementCalls::MomentumTransferRange; // 0x1495DF4EC
			float SpeedAlpha = FMath::Max(FMath::Min((HandSpeed - SpeedRef * 0.4f) / (SpeedRef * 4.f - SpeedRef * 0.4f), 1.f), 0.f);
			SpeedAlpha *= SpeedAlpha;
			float GripScale = 0.62f; // 0x147fd06ac
			if (*CfgGrabIncreasesFriction && ((ControllerState.bLeftGrip && Hand == 0) || (ControllerState.bRightGrip && Hand == 1))) // +0x418 / +0x428 bit 0
			{
				GripScale = 0.f;
			}
			if (bFrictionHaptics && Contact.bSliding && Contact.Float278 > 2000.f)
			{
				Amplitude = FMath::Max(Noise * 0.6f * SpeedAlpha, Impact); // 0x1474315b0
			}
			else
			{
				Amplitude = FMath::Max(((1.f - GripScale) * Noise * 0.6f + GripScale * 0.1f) * SpeedAlpha, Impact); // 0x147366dec
			}
			if (Contact.bSliding && Contact.bCarving && !(0.9f > Contact.CarvingTurnForce)) // +0x1F3, +0x1F4, 0x14743241c
			{
				Amplitude = 1.f;
			}
		}
	}
	PlayControllerHaptics(Hand != 0 ? EControllerHand::Right : EControllerHand::Left, 1.0f, Amplitude); // tail jump 0x1454DB9F0
}

// ---- UpdateHandCollisions loop-1 callees (pawn helper #10; offline disassembly in scratchpad\pawn10, Hex-Rays pawn8\h2.c / pawn9\d1.c) ----

// Per-hand block layouts (handoffs\native_struct_layouts.md). FHitResult holds FNames, so the contact/aux blocks only match
// shipping in the Game layout (same guard as Generated\A2LayoutAsserts.cpp).
static_assert(sizeof(FA2PawnHandSurfaceState) == 0x24, "FA2PawnHandSurfaceState size");
static_assert(sizeof(FA2PawnHandReorientState) == 0x20, "FA2PawnHandReorientState size (AVRPawn +0x1CC0 / +0x1CE0)");
static_assert(offsetof(FA2PawnHandReorientState, PreviousHandDirection) == 0x08, "FA2PawnHandReorientState::PreviousHandDirection");
static_assert(STRUCT_OFFSET(FA2PawnHandSurfaceState, MinVelForSlide) == 0x10, "FA2PawnHandSurfaceState::MinVelForSlide");
static_assert(STRUCT_OFFSET(FA2PawnHandSurfaceState, bMagnetHand) == 0x15, "FA2PawnHandSurfaceState::bMagnetHand");
static_assert(STRUCT_OFFSET(FA2PawnHandSurfaceState, Float18) == 0x18, "FA2PawnHandSurfaceState::Float18");
static_assert(STRUCT_OFFSET(FA2PawnHandSurfaceState, bPalmCollision) == 0x20, "FA2PawnHandSurfaceState::bPalmCollision");
static_assert(sizeof(FA2PawnVelocitySample) == 0x20, "FA2PawnVelocitySample size");
static_assert(STRUCT_OFFSET(FA2PawnVelocitySample, Time) == 0x18, "FA2PawnVelocitySample::Time");
static_assert(sizeof(FA2PawnVelocitySampler) == 0x40, "FA2PawnVelocitySampler size");
static_assert(STRUCT_OFFSET(FA2PawnVelocitySampler, LastFrame) == 0x08, "FA2PawnVelocitySampler::LastFrame");
static_assert(STRUCT_OFFSET(FA2PawnVelocitySampler, LastPosition) == 0x10, "FA2PawnVelocitySampler::LastPosition");
static_assert(STRUCT_OFFSET(FA2PawnVelocitySampler, CurrentTime) == 0x28, "FA2PawnVelocitySampler::CurrentTime");
static_assert(STRUCT_OFFSET(FA2PawnVelocitySampler, Count) == 0x2C, "FA2PawnVelocitySampler::Count");
static_assert(STRUCT_OFFSET(FA2PawnVelocitySampler, Samples) == 0x30, "FA2PawnVelocitySampler::Samples");
static_assert(sizeof(FA2PawnFloatSampleHistory) == 0x18, "FA2PawnFloatSampleHistory size");
static_assert(sizeof(FA2PawnHandAuxState) == 0x98, "FA2PawnHandAuxState size");
static_assert(STRUCT_OFFSET(FA2PawnHandAuxState, Qword28) == 0x28, "FA2PawnHandAuxState::Qword28");
static_assert(STRUCT_OFFSET(FA2PawnHandAuxState, Qword40) == 0x40, "FA2PawnHandAuxState::Qword40");
static_assert(STRUCT_OFFSET(FA2PawnHandAuxState, FloatHistory) == 0x58, "FA2PawnHandAuxState::FloatHistory");
static_assert(STRUCT_OFFSET(FA2PawnHandAuxState, Int70) == 0x70, "FA2PawnHandAuxState::Int70");
static_assert(STRUCT_OFFSET(FA2PawnHandAuxState, Vector78) == 0x78, "FA2PawnHandAuxState::Vector78");
static_assert(STRUCT_OFFSET(FA2PawnHandAuxState, Byte90) == 0x90, "FA2PawnHandAuxState::Byte90");
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FHitResult) == 0xF8, "FHitResult size (Game)");
static_assert(sizeof(FA2PawnHandContactState) == 0x280, "FA2PawnHandContactState size");
static_assert(STRUCT_OFFSET(FA2PawnHandContactState, bColliding) == 0x1F0, "FA2PawnHandContactState::bColliding");
static_assert(STRUCT_OFFSET(FA2PawnHandContactState, Qword1F8) == 0x1F8, "FA2PawnHandContactState::Qword1F8");
static_assert(STRUCT_OFFSET(FA2PawnHandContactState, GrabResetVector) == 0x208, "FA2PawnHandContactState::GrabResetVector");
static_assert(STRUCT_OFFSET(FA2PawnHandContactState, bGrabResetPending) == 0x220, "FA2PawnHandContactState::bGrabResetPending");
static_assert(STRUCT_OFFSET(FA2PawnHandContactState, Vector228) == 0x228, "FA2PawnHandContactState::Vector228");
static_assert(STRUCT_OFFSET(FA2PawnHandContactState, ContactTime) == 0x240, "FA2PawnHandContactState::ContactTime");
static_assert(STRUCT_OFFSET(FA2PawnHandContactState, LastFreeHandLocation) == 0x248, "FA2PawnHandContactState::LastFreeHandLocation");
static_assert(STRUCT_OFFSET(FA2PawnHandContactState, Vector260) == 0x260, "FA2PawnHandContactState::Vector260");
static_assert(STRUCT_OFFSET(FA2PawnHandContactState, Float278) == 0x278, "FA2PawnHandContactState::Float278");
static_assert(STRUCT_OFFSET(FA2PawnHandContactState, HapticCorrectionSpeed) == 0x27C, "FA2PawnHandContactState::HapticCorrectionSpeed");
#endif

// shipping 0x1454B12C0 (AVRPawn ctor, 8 samplers)
void FA2PawnVelocitySampler::Init(int32 InCount)
{
	Count = InCount;
	LastPosition = FVector::ZeroVector; // 0x1494BC2E0
	FA2PawnVelocitySample Default;
	Default.Value = FVector::ZeroVector;
	Default.Time = -1.0f;
	Default.DeltaTime = 0.0111111114f; // 0x3c360b61 (1/90)
	Samples.Empty();
	Samples.Init(Default, Count);
}

// shipping 0x1454D1D90 (10 callers)
void FA2PawnVelocitySampler::AddSample(float DeltaSeconds, float Time, const FVector& Position)
{
	if (LastFrame == (int64)GFrameCounter) // 0x1496D9500
	{
		// same frame: fold the extra displacement into the previous sample (raw delta, not divided by dt; LastPosition kept)
		int32 Previous = Head - 1;
		if (Previous < 0)
		{
			Previous = Count - 1;
		}
		FA2PawnVelocitySample& Sample = Samples.GetData()[Previous]; // no bounds check in shipping
		Sample.Value = (Position - LastPosition) + Sample.Value;
		return;
	}
	if (LastFrame < 0)
	{
		LastPosition = Position;
		CurrentTime = Time;
	}
	LastFrame = (int64)GFrameCounter;
	const double InvDeltaSeconds = 1.0 / (double)DeltaSeconds; // 0x14733D7F0
	FA2PawnVelocitySample& Sample = Samples.GetData()[Head];
	Sample.Value = (Position - LastPosition) * InvDeltaSeconds;
	Sample.Time = Time;
	Sample.DeltaTime = DeltaSeconds;
	++Head;
	if (Head >= Count)
	{
		Head = 0;
	}
	LastPosition = Position;
	CurrentTime = Time;
}

// shipping 0x1454ABFD0 (8 callers): walks Count entries from Head (wrapping at Count) and averages the samples whose Time is
// within Window of CurrentTime.
FVector FA2PawnVelocitySampler::GetAverage(float Window) const
{
	if (Samples.Num() == 0)
	{
		return FVector::ZeroVector;
	}
	const float MinTime = CurrentTime - Window;
	if (Count <= 0)
	{
		return FVector::ZeroVector;
	}
	int32 Used = 0;
	FVector Sum = FVector::ZeroVector;
	int32 Index = Head;
	for (int32 Remaining = Count; Remaining != 0; --Remaining)
	{
		const FA2PawnVelocitySample& Sample = Samples.GetData()[Index]; // no bounds check in shipping
		if (MinTime <= Sample.Time)
		{
			++Used;
			Sum += Sample.Value;
		}
		const int32 Next = Index + 1;
		Index = Next < Count ? Next : 0;
	}
	if (Used > 0)
	{
		const double InvUsed = 1.0 / (double)Used;
		return FVector(Sum.X * InvUsed, InvUsed * Sum.Y, InvUsed * Sum.Z);
	}
	return FVector::ZeroVector;
}

// shipping 0x1454DC060 (0x2e8 bytes, name inferred; 1 caller: UpdateHandCollisions 0x1454fa336). mc helper #54 from
// scratchpad\mc50\j1.c:1088-1205 + pedis. Both hands on non-frictionless surfaces: facing-apart contact normals start a friction climb
// (unlimited below StrongFrictionClimbImpactSurfaceAngleThreshold, else timed), which raises both hands' surface FrictionStrength and
// sets bGrabFriction. When the timer runs out the climb slips for FrictionClimbSlipDuration.
void AVRPawn::UpdateFrictionClimb(float DeltaSeconds)
{
	if (!HandContacts[0].bColliding || !HandContacts[1].bColliding) // +0x1478 / +0x16F8
	{
		return;
	}
	const UPhysicalMaterial* LeftMaterial = GetHitPhysicalMaterial(HandContacts[0].Hit); // 0x1454EB1C0
	if (LeftMaterial != nullptr && LeftMaterial->Friction <= 0.f) // +0x28
	{
		return;
	}
	const UPhysicalMaterial* RightMaterial = GetHitPhysicalMaterial(HandContacts[1].Hit);
	if (RightMaterial != nullptr && RightMaterial->Friction <= 0.f)
	{
		return;
	}
	if (FrictionClimbSlipTimer > 0.f) // +0xD18
	{
		FrictionClimbSlipTimer -= DeltaSeconds;
		return;
	}
	const bool bLeftGrip = HandSurfaceStates[0].bMagnetHand && RegrabCooldown <= 0.f;  // +0x1AFD, +0x1C7C
	const bool bRightGrip = HandSurfaceStates[1].bMagnetHand && RegrabCooldown <= 0.f; // +0x1B21
	float Timer = FrictionClimbTimer; // +0xD10
	bool bExpired = false;
	if (Timer > 0.f)
	{
		Timer -= DeltaSeconds;
		FrictionClimbTimer = Timer;
		bExpired = Timer <= 0.f;
	}
	bFrictionClimbing = false; // +0x1B31
	if (bExpired)
	{
		FrictionClimbSlipTimer = FrictionClimbSlipDuration; // +0xD14
		FrictionClimbTimer = -1.f;
		return;
	}
	if (Timer <= 0.f)
	{
		if (!HandContacts[0].bColliding || !HandContacts[1].bColliding)
		{
			return;
		}
		const FVector& LeftNormal = HandContacts[0].Hit.ImpactNormal;  // +0x12E0 (read raw, not flipped)
		const FVector& RightNormal = HandContacts[1].Hit.ImpactNormal; // +0x1560
		float NewTimer;
		if ((LeftNormal | RightNormal) < (double)StrongFrictionClimbImpactSurfaceAngleThreshold) // +0xD00
		{
			NewTimer = -1.f; // 0x147350034
		}
		else
		{
			if ((RightNormal | LeftNormal) >= (double)WeakFrictionClimbImpactSurfaceAngleThreshold) // +0xD04
			{
				return;
			}
			NewTimer = FrictionClimbTimeLimitWeakening + FrictionClimbTimeLimitStrong; // +0xD0C + +0xD08
		}
		bFrictionClimbing = true;
		FrictionClimbTimer = NewTimer;
	}
	else
	{
		bFrictionClimbing = true;
		if (Timer < FrictionClimbTimeLimitWeakening)
		{
			// weakening: scale the climb friction by the remaining fraction (0x1454dc25e)
			const float Scale = Timer / FrictionClimbTimeLimitWeakening;
			const float LeftStrength = bLeftGrip ? FrictionClimbGripFrictionStrength : FrictionClimbFrictionStrength; // +0xCFC / +0xCF8
			const float RightStrength = bRightGrip ? FrictionClimbGripFrictionStrength : FrictionClimbFrictionStrength;
			HandSurfaceStates[1].bGrabFriction = true; // +0x1B20
			HandSurfaceStates[0].bGrabFriction = true; // +0x1AFC
			HandSurfaceStates[0].FrictionStrength = FMath::Max(HandSurfaceStates[0].FrictionStrength, Scale * LeftStrength); // +0x1AF0
			HandSurfaceStates[1].FrictionStrength = FMath::Max(Scale * RightStrength, HandSurfaceStates[1].FrictionStrength); // +0x1B14
			return;
		}
	}
	// full climb friction (0x1454dc22b)
	const float LeftStrength = bLeftGrip ? FrictionClimbGripFrictionStrength : FrictionClimbFrictionStrength;
	const float RightStrength = bRightGrip ? FrictionClimbGripFrictionStrength : FrictionClimbFrictionStrength;
	HandSurfaceStates[0].FrictionStrength = FMath::Max(HandSurfaceStates[0].FrictionStrength, LeftStrength);
	HandSurfaceStates[1].FrictionStrength = FMath::Max(HandSurfaceStates[1].FrictionStrength, RightStrength);
	HandSurfaceStates[1].bGrabFriction = true;
	HandSurfaceStates[0].bGrabFriction = true;
}

// shipping 0x1454AF330 (0x2f bytes, 5 callers; scratchpad\mc50\j1.c:1207-1229): Samples[Head - 1] (Count - 1 when Head is 0), no bounds check.
FVector FA2PawnVelocitySampler::GetLatest() const
{
	int32 Index = Head - 1;
	if (Index < 0)
	{
		Index = Count - 1;
	}
	return Samples.GetData()[Index].Value;
}

// shipping 0x1454AC0E0 (name inferred): each sample newer than CurrentTime - Window counts for the part of its DeltaTime inside the window;
// the weighted sum is divided by Window. A Window below 1e-8 returns the newest sample.
FVector FA2PawnVelocitySampler::GetTimeWeightedAverage(float Window) const
{
	if (Window < 0.0000000099999999f)
	{
		return GetLatest();
	}
	if (Samples.Num() == 0)
	{
		return FVector::ZeroVector;
	}
	const float WindowStart = CurrentTime - Window;
	FVector Sum = FVector::ZeroVector;
	int32 NumUsed = 0;
	int32 Index = Head;
	for (int32 Step = 0; Step < Count; ++Step)
	{
		const FA2PawnVelocitySample& Sample = Samples.GetData()[Index];
		if (Sample.Time >= WindowStart)
		{
			++NumUsed;
			const double Weight = FMath::Min(Sample.Time - WindowStart, Sample.DeltaTime);
			Sum += Weight * Sample.Value;
		}
		Index = Index + 1 < Count ? Index + 1 : 0;
	}
	if (NumUsed > 0)
	{
		return Sum * (1.0 / Window);
	}
	return FVector::ZeroVector;
}

// shipping 0x14550C530 (name inferred; called once at the start of 0x1454F7FC0)
void AVRPawn::BuildHandSurfaceStates()
{
	bHandSurfaceStatesBuilt = true;
	for (int32 Hand = 0; Hand < 2; ++Hand) // shipping unrolls left (+0x1AE8) then right (+0x1B0C)
	{
		FA2PawnHandSurfaceState& State = HandSurfaceStates[Hand];
		State.bEasyPaddleSpeedGain = *CfgEnableEasyPaddleSpeedGain;
		State.NoSlideImpactAngle = *CfgHandsNoSlideImpactAngle;
		State.FrictionStrength = *CfgSlidingFrictionStrength;
		State.bGrabFriction = false; // word store +0x14
		State.bMagnetHand = false;
		State.MinVelForSlide = *CfgMinVelForSlide;
		State.Byte0C = false;        // word store +0x0C
		State.Byte0D = false;
		State.Byte0E = false;
		State.bPalmCollision = false; // word store +0x20 = 0x100
		State.Byte21 = true;
		State.Float18 = 1.0f;
		State.Float1C = 1.0f;
		if (*CfgEnablePalmCollisionOffset || AVRPawnMovementCalls::bForcePalmCollisionOffset)
		{
			State.bPalmCollision = true;
			State.Float18 = 0.5f;
		}
		const bool bGrip = Hand == 1 ? ControllerState.bRightGrip : ControllerState.bLeftGrip; // +0x428 / +0x418 bit 0
		UGrabComponent* Grabber = Hand == 1 ? RightGrabber : LeftGrabber;
		const bool bEmptyGrip = Grabber->IsHolding() ? false : bGrip; // cmovne
		if (*CfgGrabIncreasesFriction && RegrabCooldown <= 0.f && bEmptyGrip)
		{
			State.FrictionStrength = AVRPawnMovementCalls::GrabFrictionStrength;
			State.NoSlideImpactAngle = 45.0f;
			State.bGrabFriction = true;
			if (!*CfgEnableMagnetHands)
			{
				State.NoSlideImpactAngle = *CfgHandsNoSlideImpactAngle;
				State.Byte0C = true; // word store +0x0C = 1
				State.Byte0D = false;
			}
		}
		if (*CfgEnableMagnetHands)
		{
			State.bMagnetHand = bEmptyGrip;
		}
		if (*CfgPalmStopActivatesOnPaddle && *CfgEnablePalmStop)
		{
			State.Byte0E = false;
		}
		if (bLowerBodyColliding)
		{
			if (const UPhysicalMaterial* Material = GetHitPhysicalMaterial(LowerBodyHit))
			{
				if (Material->Friction >= 1.0f)
				{
					State.FrictionStrength = AVRPawnMovementCalls::GrabFrictionStrength;
					State.bGrabFriction = true;
					State.Byte0C = true; // word store +0x0C = 0x101
					State.Byte0D = true;
				}
			}
		}
	}
}

// shipping 0x14550C020 (name inferred; loop 1 of 0x1454F7FC0 is its only caller)
void AVRPawn::UpdateHandContactState(int32 Hand)
{
	FA2PawnHandContactState& Contact = HandContacts[Hand];
	const UPhysicalMaterial* Material = GetHitPhysicalMaterial(Contact.Hit);
	if (Material != nullptr && Material->Friction <= 0.f)
	{
		// frictionless surface: slide off it unless it is (nearly) a floor
		const FVector GravityDir = GravityComponent->GetGravityDir(); // 0x145370480
		const float FloorDot = (float)-(Contact.Hit.ImpactNormal | GravityDir);
		if (FloorDot < 0.975)
		{
			Contact.bSliding = true; // word store +0x1F1 = 1
			Contact.bSlidePaddling = false;
			Contact.bCarving = false;
			Contact.GrabResetVector = FVector::ZeroVector;
			Contact.bGrabResetPending = true;
			RegrabCooldown = 0.1f;
			return;
		}
		Contact.GrabResetVector = FVector::ZeroVector;
		Contact.bGrabResetPending = true;
		RegrabCooldown = 0.25f;
	}
	else
	{
		const UPhysicalMaterial* Material2 = GetHitPhysicalMaterial(Contact.Hit);
		if (Material2 != nullptr && Material2->Friction >= 100.f && Material2->Restitution <= 0.f)
		{
			Contact.bSliding = true;
			Contact.bSlidePaddling = false;
			Contact.bCarving = false;
			Contact.GrabResetVector = FVector::ZeroVector;
			Contact.bGrabResetPending = true;
			RegrabCooldown = 0.25f;
			// 0.25 x the nine doubles +0xDF0..+0xE30 (xmmword 0x1485780B0)
			PawnVelocity *= 0.25;
			PendingImpulse *= 0.25;
			PushOffMomentum *= 0.25;
			return;
		}
	}

	if (Contact.bColliding && Contact.bSliding)
	{
		FVector Normal = Contact.Hit.ImpactNormal;
		if ((Normal | Contact.Hit.Normal) < 0.0)
		{
			Normal *= -1.0;
		}
		const FVector Tangential = PawnVelocity - Normal * (PawnVelocity | Normal);
		const bool bMovingAlong = IsHandMovingAlongSurface(Hand, Normal); // 0x1454ED8C0
		const bool bCarve = IsHandCarving(Hand, Normal);                    // 0x1454EC8F0
		if (bMovingAlong
			|| (Tangential.Size() < AVRPawnMovementCalls::HandSlideTangentialSpeedMax && IsHandSlideAllowed(Hand) && RegrabCooldown <= 0.f))
		{
			if (AVRPawnMovementCalls::bPaddleKeepsSliding && Tangential.Size() > AVRPawnMovementCalls::HandSlideTangentialSpeedMax)
			{
				Contact.bSlidePaddling = true;
			}
			else
			{
				Contact.bSliding = false;
			}
			Contact.bCarving = false;
		}
		else if (bCarve)
		{
			Contact.bSlidePaddling = true;
			Contact.bCarving = true;
			Contact.Qword1F8 = GetWorld()->TimeSeconds; // World +0x6C0
		}
		else if (Contact.bSlidePaddling && (!Contact.bCarving || GetWorld()->TimeSeconds - Contact.Qword1F8 > 0.08888888888888889))
		{
			Contact.bSlidePaddling = false;
			Contact.bCarving = false;
		}
	}
}

// FSafeMoveUtil slide helpers used only by SweepHandCollision 0x1454F18F0 (shipping members of the move util; kept file-local here).
namespace AVRPawnSlide
{
	/** 0x1495DFA84 (1.5): palm-stop probe depth along the contact normal at the end of the sliding path. */
	static float PalmStopProbeDistance = 1.5f;

	static FHitResult ClearedHit() // 0x143348260 (FHitResult reset: Time 1, FaceIndex / ElementIndex -1)
	{
		return FHitResult(1.0f);
	}

	static FVector FacingImpactNormal(const FHitResult& Hit)
	{
		const FVector Normal = Hit.ImpactNormal;
		return (Normal | Hit.Normal) < 0.0 ? Normal * -1.0 : Normal;
	}

	/** 0x1454A4D10 (UMovementComponent::ComputeSlideVector without the hit): (Delta - N * (Delta|N)) * Time. */
	static FVector ComputeSlideVector(const FVector& Delta, float Time, const FVector& Normal)
	{
		return (Delta - Normal * (Normal | Delta)) * (double)Time;
	}

	/** 0x1454A4DD0 (UMovementComponent::TwoWallAdjust form; OldNormal = a5, HitNormal = a6). */
	static FVector TwoWallAdjust(const FVector& InDelta, float Time, const FVector& OldNormal, const FVector& HitNormal)
	{
		FVector Delta = InDelta;
		const double Dot = OldNormal | HitNormal;
		if (Dot > 0.0)
		{
			Delta = (Delta - HitNormal * (Delta | HitNormal)) * (double)Time;
			if ((Delta | InDelta) > 0.0)
			{
				if (FMath::Abs(Dot - 1.0) < 1e-4)
				{
					Delta += HitNormal * 0.01f;
				}
			}
			else
			{
				Delta = FVector::ZeroVector;
			}
			return Delta;
		}
		FVector Crease = HitNormal ^ OldNormal;
		const double CreaseSizeSquared = Crease.SizeSquared();
		if (CreaseSizeSquared != 1.0)
		{
			Crease = CreaseSizeSquared >= 1e-8 ? Crease * (1.0 / FMath::Sqrt(CreaseSizeSquared)) : FVector::ZeroVector;
		}
		Delta = Crease * ((Crease | Delta) * (double)Time);
		if ((Delta | InDelta) < 0.0)
		{
			Delta = -Delta;
		}
		return Delta;
	}

	static void MarkNoHit(FHitResult& Hit)
	{
		Hit.bBlockingHit = false; // +0xAD bit 0
		Hit.Time = 1.0f;          // qword +0x04 = 0x3F800000: Time 1, Distance 0
		Hit.Distance = 0.0f;
	}

	/** 0x1454C9FE0 (SlideAlongSurface form): slide along Normal, swept with the component's current rotation. */
	static FVector SlideAlongSurface(FSafeMoveUtil& MoveUtil, const FVector& Delta, float Time, const FVector& Normal, FHitResult& Hit)
	{
		const FVector Slide = ComputeSlideVector(Delta, Time, Normal);
		if ((Slide | Delta) <= 0.0)
		{
			MarkNoHit(Hit);
		}
		else
		{
			MoveUtil.SafeMoveUpdatedComponent(Slide, MoveUtil.UpdatedPrimitive->GetComponentQuat(), true, Hit, ETeleportType::None);
		}
		return Slide;
	}

	/** 0x1454CA0C0: slide in the plane of NormalA adjusted against NormalB (the second wall), swept. */
	static FVector TwoWallSlide(FSafeMoveUtil& MoveUtil, const FVector& Delta, float Time, const FVector& NormalA, const FVector& NormalB, FHitResult& Hit)
	{
		const FQuat Rotation = MoveUtil.UpdatedPrimitive->GetComponentQuat();
		const FVector Projected = Delta - NormalA * (NormalA | Delta);
		const FVector Slide = TwoWallAdjust(Projected, Time, NormalA, NormalB);
		if ((FMath::Abs(Slide.X) <= 0.001 && FMath::Abs(Slide.Y) <= 0.001 && FMath::Abs(Slide.Z) <= 0.001) || (Slide | Delta) <= 0.0)
		{
			MarkNoHit(Hit);
		}
		else
		{
			MoveUtil.SafeMoveUpdatedComponent(Slide, Rotation, true, Hit, ETeleportType::None);
		}
		return Slide;
	}

	/** 0x1454CB760: step out along Normal by Distance, apply Move, step back in. Keeps the result (and returns the inward hit) only when
	 *  nothing started penetrating, Move was unobstructed and the hand ended up less than Distance out; otherwise teleports back. */
	static bool PushOutAndMove(FSafeMoveUtil& MoveUtil, float Distance, const FVector& Move, const FVector& Normal, FHitResult& OutHit)
	{
		UPrimitiveComponent* Component = MoveUtil.UpdatedPrimitive;
		const FVector StartLocation = Component->GetComponentLocation();
		const FQuat Rotation = Component->GetComponentQuat();
		FHitResult OutwardHit(1.0f);
		MoveUtil.SafeMoveUpdatedComponent(Normal * (double)Distance, Rotation, true, OutwardHit, ETeleportType::None);
		bool bKeep = false;
		FHitResult InwardHit(1.0f);
		if (!OutwardHit.bStartPenetrating)
		{
			FHitResult MoveHit(1.0f);
			MoveUtil.SafeMoveUpdatedComponent(Move, Rotation, true, MoveHit, ETeleportType::None);
			if (!MoveHit.bStartPenetrating && MoveHit.Time >= 1.0f)
			{
				MoveUtil.SafeMoveUpdatedComponent(-(Normal * (double)Distance), Rotation, true, InwardHit, ETeleportType::None);
				const float Out = (float)((Component->GetComponentLocation() - StartLocation) | Normal);
				bKeep = Out < Distance;
			}
		}
		if (!bKeep)
		{
			Component->SetWorldLocation(StartLocation, false, nullptr, ETeleportType::None); // 0x1437F29C0
			return false;
		}
		OutHit = InwardHit;
		return true;
	}

	/** 0x1454CBB10: component multi-sweep Start -> End ("MoveComponent" query, ignoring touches); OutHit takes the earliest blocking hit
	 *  that is earlier than its current Time. Returns the sweep's result. */
	static bool PalmStopSweep(FSafeMoveUtil& MoveUtil, const FVector& Start, const FVector& End, const FQuat& Rotation, FHitResult& OutHit)
	{
		UPrimitiveComponent* Component = MoveUtil.UpdatedPrimitive;
		FComponentQueryParams Params(SCENE_QUERY_STAT(MoveComponent), Component->GetOwner());
		FCollisionResponseParams ResponseParams;
		Component->InitSweepCollisionParams(Params, ResponseParams); // vtable +0x850
		Params.bIgnoreTouches = true;
		Params.bReturnPhysicalMaterial = Component->bReturnMaterialOnMove;
		TArray<FHitResult> Hits;
		const bool bResult = Component->GetWorld()->ComponentSweepMulti(Hits, Component, Start, End, Rotation, Params);
		if (bResult)
		{
			for (const FHitResult& Candidate : Hits)
			{
				if (Candidate.bBlockingHit && OutHit.Time > Candidate.Time)
				{
					OutHit = Candidate;
				}
			}
		}
		return bResult;
	}
}

// shipping 0x1454F18F0 (name inferred; 2 call sites in 0x1454F7FC0). Hex-Rays: scratchpad\pawn9\d1.c:209 / pawn10\sweep.c.
void AVRPawn::SweepHandCollision(int32 Hand, float DeltaSeconds, const FTransform& Target, FHitResult& OutHit, FHitResult& OutSecondaryHit)
{
	USphereComponent* HandCollision = Hand == 1 ? rightHandCollision : leftHandCollision;
	FSafeMoveUtil& MoveUtil = Hand == 1 ? rightHandMoveUtil : leftHandMoveUtil; // +0xFE8 / +0xFD0
	FA2PawnHandContactState& Contact = HandContacts[Hand];
	FHitResult Hit; // v213
	FVector Delta = Target.GetTranslation() - HandCollision->GetComponentLocation();

	// contact normals (Hit / PreviousHit) facing the hand; zero when not colliding
	FVector HitNormal = FVector::ZeroVector;
	FVector PreviousHitNormal = FVector::ZeroVector;
	if (Contact.bColliding)
	{
		HitNormal = Contact.Hit.ImpactNormal;
		if ((HitNormal | Contact.Hit.Normal) < 0.0)
		{
			HitNormal *= -1.0;
		}
		PreviousHitNormal = Contact.PreviousHit.ImpactNormal;
		if ((PreviousHitNormal | Contact.PreviousHit.Normal) < 0.0)
		{
			PreviousHitNormal *= -1.0;
		}
	}

	// magnet hand stuck to a surface: hold the contact (not sliding) or slide along it
	if (HandSurfaceStates[Hand].bMagnetHand && Contact.bColliding && !Contact.bGrabResetPending)
	{
		const FA2PawnHandContactState& OtherContact = HandContacts[Hand == 1 ? 0 : 1];
		if (!OtherContact.bColliding && RegrabCooldown <= 0.f)
		{
			if (!Contact.bSliding)
			{
				OutHit = Contact.Hit;
				OutSecondaryHit = FHitResult();
				return; // shipping returns before UpdateHandContact
			}
			Delta = Delta - HitNormal * (HitNormal | Delta);
		}
	}

	MoveUtil.SafeMoveUpdatedComponent(Delta, Target.GetRotation(), true, Hit, ETeleportType::None); // 0x1454C1800
	const FHitResult FirstHit = Hit; // v217 (copied into SecondaryHit by the two-wall branch of the sliding path)
	FHitResult SecondaryHit;          // v214
	SecondaryHit.bBlockingHit = false;
	if (!Contact.bColliding)
	{
		UpdateHandContact(Hand, Hit, SecondaryHit, DeltaSeconds); // 0x1454EEA60
	}

	if (!Contact.bSliding || !Contact.bColliding)
	{
		if (Hit.Time < 1.0f)
		{
			Hit = RetraceHandImpactNormal(Hand, Hit); // 0x145503790
		}
	}
	else
	{
		// Sliding contact (0x1454F18F0, from "v57 = v186" to LABEL_98). Normals are the facing impact normals of the hits.
		using namespace AVRPawnSlide;
		const float Radius = AVRPawnMovementCalls::HandSphereRadius; // 0x1495DFA98
		bool bSlid = false;              // v218
		bool bNotPenetrating = false;    // v219
		float PercentApplied = Hit.Time; // v58
		const bool bNoInitialHit = Hit.Time >= 1.0f; // v183
		FVector PalmNormal = HitNormal;  // v59 / v211: probe direction of the final palm-stop test
		FVector SlideNormal = HitNormal; // v190 / v191
		FVector LatestNormal = HitNormal; // v57 / v206
		FVector WallNormal = HitNormal;  // v68
		bool bPalmTest = false;          // LABEL_82
		FHitResult TempHit;              // v213

		if (!bNoInitialHit)
		{
			Hit = RetraceHandImpactNormal(Hand, Hit); // 0x145503790
			SlideNormal = FacingImpactNormal(Hit);
			PalmNormal = SlideNormal;
			WallNormal = SlideNormal;
			bool bDone = false;
			if ((SlideNormal | HitNormal) >= 0.99000001)
			{
				// still on the same surface: slide along it
				TempHit = ClearedHit();
				SlideAlongSurface(MoveUtil, Delta, 1.0f - PercentApplied, SlideNormal, TempHit); // 0x1454C9FE0
				bSlid = true;
				PercentApplied += (1.0f - PercentApplied) * TempHit.Time;
				if (TempHit.Time >= 1.0f)
				{
					if (TempHit.Distance > 0.0f)
					{
						bPalmTest = true;
						bDone = true;
					}
				}
				else
				{
					bNotPenetrating = !TempHit.bStartPenetrating;
					Hit = RetraceHandImpactNormal(Hand, TempHit);
					LatestNormal = FacingImpactNormal(Hit);
				}
				WallNormal = SlideNormal;
			}
			if (!bDone && PercentApplied < 1.0f)
			{
				// Hand ahead of the contact plane (closer than the sphere radius): unless a static line trace along the move finds a wall
				// within four radii, try pushing out from the surface and sliding the remaining move (0x1454CB760).
				const FVector HandLocation = HandCollision->GetComponentLocation();
				bool bTryPushOut = Radius > (float)((Hit.ImpactPoint - HandLocation) | HitNormal) + Radius;
				if (bTryPushOut)
				{
					TArray<AActor*> ActorsToIgnore;
					ActorsToIgnore.Add(this);
					TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
					ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic)); // 0x143996250(0)
					TempHit = ClearedHit();
					const FVector MoveDir = Delta.GetSafeNormal(1e-8);
					const FVector TraceEnd = HandLocation + MoveDir * (double)(Radius * 4.0f);
					if (UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(), HandLocation, TraceEnd, ObjectTypes, true, ActorsToIgnore,
						EDrawDebugTrace::None, TempHit, true, FLinearColor::Red, FLinearColor::Green, 5.0f)) // 0x143A24CF0
					{
						bTryPushOut = false;
					}
					if (bTryPushOut)
					{
						const FVector SlideMove = ComputeSlideVector(Delta, 1.0f - PercentApplied, HitNormal); // 0x1454A4D10
						TempHit = ClearedHit();
						// push distance: [rbp+40h], stored from HandSphereRadius (0x1495DFA98) at 0x1454f234b
						if (PushOutAndMove(MoveUtil, Radius, SlideMove, HitNormal, TempHit))
						{
							Hit = Contact.Hit; // LABEL_80 with +0x1288: keep the existing contact
							bDone = true;
							bPalmTest = bNoInitialHit;
						}
					}
				}
				if (!bDone && !bSlid)
				{
					TempHit = ClearedHit();
					SlideAlongSurface(MoveUtil, Delta, 1.0f - PercentApplied, SlideNormal, TempHit);
					const float Applied = PercentApplied + (1.0f - PercentApplied) * TempHit.Time;
					if (TempHit.Time >= 1.0f)
					{
						if (TempHit.Distance > 0.0f)
						{
							bPalmTest = true;
							bDone = true;
						}
					}
					else
					{
						bNotPenetrating = !TempHit.bStartPenetrating;
						Hit = RetraceHandImpactNormal(Hand, TempHit);
						LatestNormal = FacingImpactNormal(Hit);
						PalmNormal = LatestNormal;
					}
					if (!bDone && Applied >= 1.0f)
					{
						bDone = true;
						bPalmTest = bNoInitialHit;
					}
					WallNormal = SlideNormal;
				}
				if (!bDone && bNotPenetrating)
				{
					// second wall: pick the normal to slide against (the previous contacts when the new one matches)
					FVector NormalA = WallNormal;
					if ((LatestNormal | WallNormal) > 0.99000001)
					{
						if ((LatestNormal | HitNormal) >= 0.99000001)
						{
							if (!(Contact.PreviousHit.Time >= 1.0f || (LatestNormal | PreviousHitNormal) >= 0.99000001))
							{
								NormalA = PreviousHitNormal;
							}
						}
						else
						{
							NormalA = HitNormal;
						}
					}
					if ((LatestNormal | NormalA) < 0.99000001)
					{
						TempHit = ClearedHit();
						const FVector TwoWallMove = TwoWallSlide(MoveUtil, Delta, 1.0f - PercentApplied, NormalA, LatestNormal, TempHit); // 0x1454CA0C0
						SecondaryHit = FirstHit; // v215 = v217
						if (TempHit.Time < 1.0f)
						{
							TempHit = RetraceHandImpactNormal(Hand, TempHit);
							const FVector ThirdNormal = FacingImpactNormal(TempHit);
							if ((ThirdNormal | NormalA) <= 0.99000001 && (ThirdNormal | LatestNormal) <= 0.99000001)
							{
								Hit = RetraceHandImpactNormal(Hand, TempHit); // LABEL_80
								bPalmTest = bNoInitialHit;
							}
							else
							{
								// wedged between the two walls: push out along their average normal with the rest of the move
								const FVector Average = (NormalA + LatestNormal).GetSafeNormal(1e-8);
								FHitResult PushHit = ClearedHit();
								PushOutAndMove(MoveUtil, Radius, TwoWallMove * (double)(1.0f - TempHit.Time), Average, PushHit);
								PalmNormal = LatestNormal;
								bPalmTest = true;
							}
						}
						else if (TempHit.Distance > 0.0f)
						{
							PalmNormal = LatestNormal;
							bPalmTest = true;
						}
						else
						{
							bPalmTest = bNoInitialHit;
						}
					}
					else
					{
						bPalmTest = bNoInitialHit;
					}
				}
				else if (!bDone)
				{
					bPalmTest = bNoInitialHit;
				}
			}
			else if (!bDone)
			{
				bPalmTest = bNoInitialHit; // LABEL_81
			}
		}
		else
		{
			bPalmTest = true; // LABEL_81 with v183
		}

		if (bPalmTest)
		{
			// LABEL_82: short sweep into the contact; a hit facing within 45 degrees of the probe normal becomes the contact.
			FHitResult PalmHit = ClearedHit();
			const FVector Start = HandCollision->GetComponentLocation();
			const FVector End = Start - PalmNormal * (double)PalmStopProbeDistance;
			if (PalmStopSweep(MoveUtil, Start, End, HandCollision->GetComponentQuat(), PalmHit)) // 0x1454CBB10
			{
				PalmHit = RetraceHandImpactNormal(Hand, PalmHit);
				if ((FacingImpactNormal(PalmHit) | PalmNormal) >= AVRPawnMovementCalls::HandNewNormalCos) // 0x1495DFA80
				{
					Hit = PalmHit;
				}
			}
		}
	}

	OutHit = Hit;
	OutSecondaryHit = SecondaryHit;
	if (Contact.PreviousHit.Time < 1.0f && SecondaryHit.Time < 1.0f)
	{
		FVector SecondaryNormal = OutSecondaryHit.ImpactNormal;
		if ((SecondaryNormal | OutSecondaryHit.Normal) < 0.0)
		{
			SecondaryNormal *= -1.0;
		}
		FVector OutNormal = OutHit.ImpactNormal;
		if ((OutNormal | OutHit.Normal) < 0.0)
		{
			OutNormal *= -1.0;
		}
		// swap when each new hit matches the other old contact better
		if ((SecondaryNormal | PreviousHitNormal) < (SecondaryNormal | HitNormal)
			&& (OutNormal | HitNormal) < (OutNormal | PreviousHitNormal))
		{
			const FHitResult Swap = OutHit; // 0x1434EFDA0
			OutHit = OutSecondaryHit;
			OutSecondaryHit = Swap;
		}
	}
	UpdateHandContact(Hand, OutHit, OutSecondaryHit, DeltaSeconds); // 0x1454EEA60 (by-value copies 0x1434EFDA0)
}

// shipping 0x1454EEA60 (name inferred; called by SweepHandCollision 0x1454F18F0). Sets bColliding and the slide flags.
void AVRPawn::UpdateHandContact(int32 Hand, FHitResult Hit, FHitResult SecondaryHit, float DeltaSeconds)
{
	FA2PawnHandContactState& Contact = HandContacts[Hand];
	FA2PawnHandSurfaceState& Surface = HandSurfaceStates[Hand];
	FVector OldNormal = Contact.Hit.ImpactNormal;
	if ((OldNormal | Contact.Hit.Normal) < 0.0)
	{
		OldNormal *= -1.0;
	}
	FVector NewNormal = Hit.ImpactNormal;
	if ((NewNormal | Hit.Normal) < 0.0)
	{
		NewNormal *= -1.0;
	}

	if (Hit.Time < 1.0f && (!Contact.bColliding || (NewNormal | OldNormal) < (double)AVRPawnMovementCalls::HandNewNormalCos))
	{
		// new contact (or a new face): decide whether the hand slides
		const float NormalSpeed = (float)(PawnVelocity | NewNormal);
		const FVector Tangential = PawnVelocity - NewNormal * (double)NormalSpeed;
		bool bTooSteep = false;
		if (90.0f > *CfgHandsNoSlideImpactAngle && !(NormalSpeed > 0.f)) // 0x147350028
		{
			const double TangentialSpeed = FMath::Sqrt(Tangential.SizeSquared());
			bTooSteep = (double)(FMath::Tan(Surface.NoSlideImpactAngle * 0.017453292f) * FMath::Abs(NormalSpeed)) > TangentialSpeed; // tanf 0x1471c7715
		}
		const bool bPaddle = IsHandPaddling(Hand, NewNormal); // 0x1454EDF10
		if (bSlidingAllowed && !bPaddle && !bTooSteep && FMath::Sqrt(Tangential.SizeSquared()) >= (double)Surface.MinVelForSlide)
		{
			Contact.bSliding = true;
		}
		else
		{
			Contact.bSlidePaddling = false; // word store +0x1F2
			Contact.bCarving = false;
			Contact.bSliding = false;
		}
		if (!IsHandSlideAllowed(Hand) || RegrabCooldown > 0.f) // 0x1454E0820
		{
			Contact.bSliding = true;
		}
	}

	Contact.Hit = Hit;
	Contact.bColliding = 1.0f > Hit.Time;
	Contact.PreviousHit = SecondaryHit;
	if (!Contact.bColliding)
	{
		Contact.bSlidePaddling = false;
		Contact.bCarving = false;
		Contact.bSliding = false;
		Contact.bGrabResetPending = false;
		Contact.GrabResetVector = FVector::ZeroVector;
		return;
	}
	if (const UPhysicalMaterial* Material = GetHitPhysicalMaterial(Contact.Hit))
	{
		if (Material->Friction >= 1.0f)
		{
			Surface.FrictionStrength = AVRPawnMovementCalls::GrabFrictionStrength;
			Surface.NoSlideImpactAngle = *CfgHandsNoSlideImpactAngle;
			Surface.bGrabFriction = true;
			Surface.Byte0C = true; // word store +0x0C = 0x101
			Surface.Byte0D = true;
		}
	}
	static_cast<void>(DeltaSeconds); // passed in xmm3 by both callers; not read
}

// shipping 0x145503790 (name inferred): Hit with its ImpactNormal replaced by a WorldStatic line trace from the hand collision
// towards the impact point (100 units, LineTraceSingleForObjects 0x143A24CF0).
FHitResult AVRPawn::RetraceHandImpactNormal(int32 Hand, const FHitResult& Hit)
{
	FHitResult Result = Hit; // 0x1434EFDA0
	if (Hit.Time < 1.0f)
	{
		USphereComponent* HandCollision = Hand == 1 ? rightHandCollision : leftHandCollision;
		TArray<AActor*> ActorsToIgnore;
		ActorsToIgnore.Add(this);
		FHitResult TraceHit;
		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
		ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic)); // 0x1438D6250(0)
		const FVector Start = HandCollision->GetComponentLocation();
		const FVector Direction = (Hit.ImpactPoint - Start).GetSafeNormal();
		const FVector End = Start + Direction * 100.0; // 0x14735C970
		if (UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(), Start, End, ObjectTypes, true, ActorsToIgnore, EDrawDebugTrace::None,
			TraceHit, true, FLinearColor::Red, FLinearColor::Green, 5.0f))
		{
			Result.ImpactNormal = TraceHit.ImpactNormal;
		}
	}
	return Result;
}

// shipping 0x1454F1280 (name inferred): magnet-hand side assist. Both arguments are passed by value.
bool AVRPawn::TrySideHandAssist(FTransform HandTransform, FVector Direction, float DeltaSeconds)
{
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic)); // 0x1438D6250(0)
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);
	const FVector Start = HandTransform.GetLocation();
	const FVector End = HandTransform.TransformPosition(Direction * HandSideAssistTraceDistance); // +0xED4
	TArray<FHitResult> OutHits;
	UKismetSystemLibrary::LineTraceMultiForObjects(GetWorld(), Start, End, ObjectTypes, true, ActorsToIgnore, EDrawDebugTrace::None,
		OutHits, true, FLinearColor::Red, FLinearColor::Green, 5.0f); // 0x143A24620
	for (const FHitResult& Hit : OutHits)
	{
		if (Hit.Component.IsValid() && Hit.Component.Get()->IsA(UStaticMeshComponent::StaticClass()))
		{
			FVector PullDir = -Hit.Normal;
			PullDir.Normalize();
			SetVelocity(PawnVelocity + PullDir * DeltaSeconds * HandSideAssistSpeed, false); // +0xED8, 0x145504240
			return true;
		}
	}
	return false;
}

// shipping 0x1454E12F0 (name inferred): push-off velocity for a hand velocity delta.
FVector AVRPawn::ComputePushOffVelocity(const FVector& Delta)
{
	const float MomentumSpeed = (float)PushOffMomentum.Size();
	float BaseScale = 1.0f;
	float GainedScale = 1.0f;
	if (MomentumSpeed > 0.1f)
	{
		const float Cos = (float)(Delta.GetSafeNormal() | PushOffMomentum.GetSafeNormal());
		const float Angle = FMath::Acos(FMath::Clamp(Cos, -1.0f, 1.0f)) * (180.f / UE_PI); // acosf 0x1471c76b5, 57.29578
		BaseScale = clampPushOffBaseSpeedCurve->GetFloatValue(Angle);      // +0xAE0
		GainedScale = clampPushOffGainedSpeedCurve->GetFloatValue(Angle);  // +0xAD8
	}
	float ClimbMaxPushOffSpeed = 0.f;
	if (!ClimbVectorF50.IsNearlyZero() && CurrentClimber != nullptr && CurrentClimber->currentGrabbable != nullptr)
	{
		ClimbMaxPushOffSpeed = CurrentClimber->currentGrabbable->ClimbableMaxPushOffSpeed;
	}
	float PushMax = FMath::Max(PushOffSpeedCurve->GetFloatValue(MomentumSpeed), ClimbMaxPushOffSpeed); // +0xD20
	float Base = MomentumSpeed;
	if (!*CfgPushOffAlwaysAdds)
	{
		if (*CfgPushOffMomentumProjects)
		{
			Base = (float)FMath::Clamp(Delta.GetSafeNormal() | PushOffMomentum, 0.0, (double)MomentumSpeed);
		}
		else
		{
			Base = BaseScale * MomentumSpeed;
		}
		PushMax *= GainedScale;
	}
	const double DeltaSize = Delta.Size();
	float Speed = (float)FMath::Min((double)(Base + PushMax), DeltaSize);
	if (Speed < *CfgInitialPushOffMaxSpeedDelta)
	{
		Speed = (float)FMath::Min((double)*CfgInitialPushOffMaxSpeedDelta, DeltaSize);
	}
	return Delta.GetSafeNormal() * (double)Speed;
}

// shipping 0x1454ED8C0 (name inferred): controller linear/angular velocity checks against the contact surface.
bool AVRPawn::IsHandMovingAlongSurface(int32 Hand, const FVector& SurfaceNormal)
{
	if (vrController == nullptr)
	{
		return false;
	}
	if (AVRPawnMovementCalls::bForceHandMovingAlongSurface)
	{
		return true;
	}
	const bool bLeft = Hand == 0;
	FVector Linear = FVector::ZeroVector;  // shipping pre-zeroes all outputs (0x1494BC2E0)
	FVector Angular = FVector::ZeroVector;
	vrController->GetThrowVelocity(0.002f, bLeft, false, Linear, Angular); // 0x145510660 (xmm1 = (double)0.002f 0x147496050, r8b bLeft, r9b false)
	const float UnitScale = AVRPawnMovementCalls::MomentumTransferRange; // 0x1495DF4EC (100)
	Linear = Linear * UnitScale;
	Linear = GetActorQuat().RotateVector(Linear); // RootComponent ComponentToWorld rotation, identity when null
	FVector Velocity2 = FVector::ZeroVector;
	FVector Unused2 = FVector::ZeroVector;
	vrController->GetHandAcceleration(bLeft, Velocity2, Unused2); // 0x145510350 (both outputs re-zeroed just before the call)
	Velocity2 = Velocity2 * UnitScale;
	Velocity2 = GetActorQuat().RotateVector(Velocity2);

	const double NormalPart = Linear | SurfaceNormal;
	const FVector Tangent = Linear - SurfaceNormal * NormalPart;
	const double TangentSize = FMath::Sqrt(Tangent.SizeSquared());
	if (NormalPart > 0.0)
	{
		Linear = Tangent;
	}
	const double LinearSize = FMath::Sqrt(Linear.SizeSquared());
	const FVector LinearDir = Linear.GetSafeNormal();
	if (((Velocity2 | LinearDir) > (double)(UnitScale * 3.0f) && FMath::Sqrt(Velocity2.SizeSquared()) > AVRPawnMovementCalls::HandMoveAlongSpeedA)
		|| LinearSize > AVRPawnMovementCalls::HandMoveLinearSpeed
		|| TangentSize > AVRPawnMovementCalls::HandMoveTangentSpeed)
	{
		return true;
	}
	return FMath::Sqrt(Angular.SizeSquared()) > AVRPawnMovementCalls::HandAngularSpeedThreshold; // 0x1495DFA94
}

// shipping 0x1454EDF10 (name inferred; reads vrController and *Cfg +0xE90 first).
// mc helper #50 from Hex-Rays scratchpad\mc50\j2.c (0x62e bytes): the IsHandMovingAlongSurface checks with a config early-out instead
// of the force flag.
bool AVRPawn::IsHandPaddling(int32 Hand, const FVector& SurfaceNormal)
{
	if (vrController == nullptr || *CfgSlideOnlyChecksImpactAngle) // +0x1C30, +0xE90
	{
		return false;
	}
	const bool bLeft = Hand == 0;
	FVector Linear = FVector::ZeroVector;  // outputs pre-zeroed (0x1494BC2E0)
	FVector Angular = FVector::ZeroVector;
	vrController->GetThrowVelocity(0.002f, bLeft, false, Linear, Angular); // 0x145510660
	const float UnitScale = AVRPawnMovementCalls::MomentumTransferRange; // 0x1495DF4EC (100)
	Linear = Linear * UnitScale;
	Linear = GetActorQuat().RotateVector(Linear);
	FVector Acceleration = FVector::ZeroVector;
	FVector AngularAcceleration = FVector::ZeroVector;
	vrController->GetHandAcceleration(bLeft, Acceleration, AngularAcceleration); // 0x145510350
	Acceleration = Acceleration * UnitScale;
	Acceleration = GetActorQuat().RotateVector(Acceleration);

	const double NormalPart = Linear | SurfaceNormal;
	const FVector Tangent = Linear - SurfaceNormal * NormalPart;
	const double TangentSize = FMath::Sqrt(Tangent.SizeSquared());
	if (NormalPart > 0.0)
	{
		Linear = Tangent;
	}
	const double LinearSize = FMath::Sqrt(Linear.SizeSquared());
	const FVector LinearDir = Linear.GetSafeNormal();
	if (((Acceleration | LinearDir) > (double)(UnitScale * 3.0f) && FMath::Sqrt(Acceleration.SizeSquared()) > AVRPawnMovementCalls::HandMoveAlongSpeedA) // 0x149C5D1C4
		|| LinearSize > AVRPawnMovementCalls::HandMoveLinearSpeed    // 0x149C5D1D4
		|| TangentSize > AVRPawnMovementCalls::HandMoveTangentSpeed) // 0x149C5D230
	{
		return true;
	}
	return FMath::Sqrt(Angular.SizeSquared()) > AVRPawnMovementCalls::HandAngularSpeedThreshold; // 0x1495DFA94
}

// shipping 0x1454EC8F0 (0xfc2 bytes, name inferred; 1 caller: UpdateHandContactState 0x14550C020).
// mc helper #54 from Hex-Rays scratchpad\pawn10\e2.c:112-670 + pedis (scratchpad\mc54\carve.asm).
// The caller passes the facing contact normal in r8 (0x14550c284) but the body never reads it (r8 is reused for the
// GetThrowVelocity call); the normal is recomputed from HandContacts[Hand].Hit.
bool AVRPawn::IsHandCarving(int32 Hand, const FVector& SurfaceNormal)
{
	static_cast<void>(SurfaceNormal);
	if (vrController == nullptr) // +0x1C30
	{
		return false;
	}
	const FA2PawnHandContactState& Contact = HandContacts[Hand];
	if (!Contact.bColliding || !HandSurfaceStates[Hand].Byte21) // +0x1F0, surface +0x21
	{
		return false;
	}
	const FTransform HandTransform = GetHandCollisionTransform(static_cast<EControllerHand>(Hand), true); // 0x1454E9D70 (r9b = 1)
	FVector Normal = Contact.Hit.ImpactNormal;
	if ((Normal | Contact.Hit.Normal) < 0.0)
	{
		Normal *= -1.0; // 0x147352CA8
	}
	// Body anchor 10 units behind and below the head (headLocal +0x5E0 ComponentToWorld rotation, inline SIMD rotate of (1,0,0) / (0,0,1),
	// i.e. FTransform::GetUnitAxis; no call to USceneComponent::GetForwardVector 0x143791400); the actor location is RootComponent
	// ComponentToWorld +0x1F0 (zero without a root).
	const FTransform& HeadTransform = headLocal->GetComponentTransform();
	const FVector BodyAnchor = GetActorLocation() - HeadTransform.GetUnitAxis(EAxis::X) * 10.0 - HeadTransform.GetUnitAxis(EAxis::Z) * 10.0;
	const FVector HandOffset = HandTransform.GetTranslation() - BodyAnchor;
	const FVector HandOffsetPlanar = HandOffset - Normal * (HandOffset | Normal);
	const FVector HandOffsetDir = HandOffsetPlanar.GetSafeNormal();
	const FVector VelocityPlanar = PawnVelocity - Normal * (PawnVelocity | Normal); // +0xDF0
	const FVector VelocityDir = VelocityPlanar.GetSafeNormal();
	const float AlongVelocity = (float)(HandOffsetPlanar | VelocityDir); // cvtsd2ss 0x1454ecee9
	const FVector AlongPart = VelocityDir * (double)AlongVelocity;
	const FVector AcrossPart = HandOffsetPlanar - AlongPart;
	const FVector BehindPart = AlongVelocity >= 0.f ? FVector::ZeroVector : AlongPart;
	const FVector HandForward = HandTransform.GetRotation().GetForwardVector();

	FVector Linear = FVector::ZeroVector;  // outputs pre-zeroed (0x1494BC2E0)
	FVector Angular = FVector::ZeroVector;
	vrController->GetThrowVelocity(0.002f, Hand == 0, false, Linear, Angular); // 0x145510660 (xmm1 = (double)0.002f)
	const float UnitScale = AVRPawnMovementCalls::MomentumTransferRange; // 0x1495DF4EC (100)
	Linear = Linear * UnitScale;
	Linear = GetActorQuat().RotateVector(Linear); // RootComponent ComponentToWorld rotation, identity when null
	FVector HandSide = HandTransform.GetRotation().RotateVector(FVector::RightVector); // 0x1494BC370
	if (Hand == 1)
	{
		HandSide = -HandSide;
	}
	const bool bCarving = Contact.bCarving; // +0x1F3
	const FVector AngularAlongSide = HandSide * (HandSide | Angular);
	const FVector AngularAlongNormal = Normal * (Angular | Normal);
	if (!bCarving)
	{
		const float MinAngularSpeed = AVRPawnMovementCalls::HandAngularSpeedThreshold * 0.15f; // 0x1495DFA94 * 0.15f (mulss)
		if (AngularAlongSide.Size() < MinAngularSpeed && AngularAlongNormal.Size() < MinAngularSpeed)
		{
			return false;
		}
		if ((HandForward | HandOffsetDir) < 0.75)
		{
			return false;
		}
		if (AcrossPart.Size() < 38.1f && BehindPart.Size() < 0.75)
		{
			return false;
		}
	}
	const FVector LinearPlanar = Linear - Normal * (Linear | Normal);
	const FVector LinearDir = LinearPlanar.GetSafeNormal();
	FVector Tangent = FVector::CrossProduct(Normal, HandOffsetDir).GetSafeNormal();
	if ((Tangent | LinearDir) < 0.0)
	{
		Tangent *= -1.0;
	}
	const float TangentAngle = FMath::Acos(FMath::Clamp((float)(Tangent | LinearDir), -1.f, 1.f)); // acosf 0x1471c76b5
	const float BackAngle = FMath::Acos(FMath::Clamp((float)(-VelocityDir | LinearDir), -1.f, 1.f));
	const float MaxTangentAngle = bCarving ? 60.f : 40.f;
	const float MinLinearSpeed = bCarving ? 15.f : 25.f;
	if (TangentAngle > FMath::DegreesToRadians(MaxTangentAngle) || LinearPlanar.Size() < MinLinearSpeed || BackAngle > 1.2217305f)
	{
		return false;
	}
	FVector Side = FVector::CrossProduct(Normal, VelocityDir).GetSafeNormal();
	if ((Side | HandOffsetDir) < 0.0)
	{
		Side *= -1.0;
	}
	return (Side | LinearPlanar) <= (double)UE_SMALL_NUMBER;
}

// shipping 0x1454E0820 (name inferred)
bool AVRPawn::IsHandSlideAllowed(int32 Hand)
{
	const UPhysicalMaterial* Material = GetHitPhysicalMaterial(HandContacts[Hand].Hit);
	if ((Material != nullptr && Material->Friction <= 0.f) || RegrabCooldown > 0.f)
	{
		return false;
	}
	if (*CfgCanMagnetHandStopAnySurface || GravityComponent->IsZeroG())
	{
		return true;
	}
	return AVRPawnMovementCalls::HandSlideMaxSurfaceAngle > GetHandContactSurfaceAngle(Hand);
}

// shipping 0x1454E9F60 (name inferred)
float AVRPawn::GetHandContactSurfaceAngle(int32 Hand)
{
	const FA2PawnHandContactState& Contact = HandContacts[Hand];
	FVector Normal = Contact.Hit.ImpactNormal;
	if ((Normal | Contact.Hit.Normal) < 0.0)
	{
		Normal *= -1.0;
	}
	const float Cos = (float)-(Normal | GravityComponent->GetGravityDir());
	return FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(Cos, -1.0f, 1.0f)));
}

// shipping 0x1454EA290 (name inferred)
FVector AVRPawn::GetHitContactNormal(const FHitResult& Hit) const
{
	FVector Result = Hit.ImpactNormal;
	if ((Result | Hit.Normal) < 0.0)
	{
		Result = -Result;
	}
	return Result;
}

// shipping 0x1454EB1C0 (name inferred)
UPhysicalMaterial* AVRPawn::GetHitPhysicalMaterial(const FHitResult& Hit) const
{
	if (!Hit.Location.IsNearlyZero())
	{
		if (Hit.PhysMaterial.IsValid()) // 0x14138C260
		{
			return Hit.PhysMaterial.Get(); // 0x14138C000
		}
		if (Hit.Component.IsValid())
		{
			UPrimitiveComponent* Component = Hit.Component.Get();
			FBodyInstance& Body = Component->BodyInstance; // +0x348
			if (Body.IsValidBodyInstance() && Body.GetSimplePhysicalMaterial() != nullptr && Body.GetSimplePhysicalMaterial() != nullptr)
			{
				return Body.GetSimplePhysicalMaterial(); // 0x143C98E70 (called three times in shipping)
			}
		}
	}
	return nullptr;
}

// shipping 0x1454E9D70 (10 callers; name inferred): hand collision transform = hand transform (0x1454EA060) with its translation
// moved by a per-hand palm offset in hand space. The offset pair switches when *CfgEnablePalmCollisionOffset (+0xB70) or the
// global byte 0x149C5D260 is set.
FTransform AVRPawn::GetHandCollisionTransform(EControllerHand Hand, bool bWorld) const
{
	FVector Offset = Hand == EControllerHand::Right ? AVRPawnMovementCalls::RightHandCollisionOffset : AVRPawnMovementCalls::LeftHandCollisionOffset;
	if (*CfgEnablePalmCollisionOffset || AVRPawnMovementCalls::bForcePalmCollisionOffset)
	{
		Offset = Hand == EControllerHand::Right ? AVRPawnMovementCalls::RightPalmCollisionOffset : AVRPawnMovementCalls::LeftPalmCollisionOffset;
	}
	FTransform Result = GetHandTransform(Hand, bWorld);
	Result.SetTranslation(Result.GetTranslation() + Result.GetRotation().RotateVector(Offset)); // scale not applied (0x1454e9e12..)
	return Result;
}

// shipping 0x1454EA060 (name inferred): during the movement update (bInMovementUpdate +0x1BD8) the hand scene component's
// world (ComponentToWorld) or relative (0x1437DE780) transform; otherwise the entity's FA2PlayerTransformsFragment copy.
FTransform AVRPawn::GetHandTransform(EControllerHand Hand, bool bWorld) const
{
	if (bInMovementUpdate)
	{
		USceneComponent* HandComponent = Hand == EControllerHand::Right ? RightHandLocal : LeftHandLocal; // +0x5F0 / +0x5E8
		return bWorld ? HandComponent->GetComponentTransform() : HandComponent->GetRelativeTransform();
	}
	if (bWorld)
	{
		return Hand == EControllerHand::Right ? GetFragmentRightHandTransWorld() : GetFragmentLeftHandTransWorld(); // 0x1454EC050 / 0x1454EA890
	}
	return Hand == EControllerHand::Right ? GetFragmentRightHandTrans() : GetFragmentLeftHandTrans(); // 0x1454EBFF0 / 0x1454EA830
}

// shipping 0x1454EA830 / 0x1454EBFF0 / 0x1454EA890 / 0x1454EC050 (names inferred): same shape as GetCurrentHMDRotation 0x1454ea1b0;
// the fallback is the global at 0x1496AD0D0 (FTransform::Identity).
const FTransform& AVRPawn::GetFragmentLeftHandTrans() const
{
	if (entity->HasValidMassHandle())
	{
		return entity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>().CurrentLeftHandTrans; // +0xC0
	}
	return FTransform::Identity;
}

const FTransform& AVRPawn::GetFragmentRightHandTrans() const
{
	if (entity->HasValidMassHandle())
	{
		return entity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>().CurrentRightHandTrans; // +0x120
	}
	return FTransform::Identity;
}

const FTransform& AVRPawn::GetFragmentLeftHandTransWorld() const
{
	if (entity->HasValidMassHandle())
	{
		return entity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>().CurrentLeftHandTransWorld; // +0x200
	}
	return FTransform::Identity;
}

const FTransform& AVRPawn::GetFragmentRightHandTransWorld() const
{
	if (entity->HasValidMassHandle())
	{
		return entity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>().CurrentRightHandTransWorld; // +0x260
	}
	return FTransform::Identity;
}

// shipping 0x1454EA210 (name inferred; mc helper #43): same shape (entity +0x928, 0x14542CE10 / 0x145425A80 / 0x144754EA0, fallback 0x1496AD0D0).
const FTransform& AVRPawn::GetFragmentHeadTransWorld() const
{
	if (entity->HasValidMassHandle())
	{
		return entity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>().CurrentHeadTransWorld; // +0x1A0
	}
	return FTransform::Identity;
}

// shipping 0x1454EF430 (3 callers; name inferred): root collision hit response.
void AVRPawn::HandleRootCollisionHit(const FHitResult& Hit)
{
	AActor* HitActor = Hit.GetActor();                  // FActorInstanceHandle::FetchActor 0x1438DB9A0 (+0xB8)
	UPrimitiveComponent* HitComponent = Hit.GetComponent(); // FWeakObjectPtr::Get (+0xD8)
	if (HitActor != nullptr && HitComponent != nullptr)
	{
		const FVector Normal = Hit.Normal; // +0x40
		const FVector HitVelocity = HitComponent->GetPhysicsLinearVelocity(); // 0x143D79360 (BoneName NAME_None)
		const float HitNormalSpeed = FVector::DotProduct(HitVelocity, Normal); // stored as float (cvtsd2ss)
		const FVector RelativeVelocity = PawnVelocity - Normal * (double)HitNormalSpeed; // +0xDF0
		Vector1788 = FVector::ZeroVector; // 0x1454ef57c
		const float RelativeNormalSpeed = FVector::DotProduct(RelativeVelocity, Normal);
		if (RelativeNormalSpeed <= 0.f)
		{
			OnHeadImpact(PawnVelocity); // UHT event caller 0x14534BF10 (COMDAT-named in the DB)
			if (GetRenderer() != nullptr) // 0x1454EBF90, called twice
			{
				GetRenderer()->OnHeadImpact(PawnVelocity); // UHT event caller 0x1453343E0
			}
			const double Bounce = -RelativeNormalSpeed;
			const double Restitution = *CfgHeadBounceRestitution; // +0xA50
			const double FrictionScale = FMath::Clamp(1.f - *CfgHeadBounceFriction, 0.f, 1.f); // +0xA58 (minss/maxss)
			const FVector NewVelocity((Bounce * Normal.X + RelativeVelocity.X) * FrictionScale + Bounce * Normal.X * Restitution,
				(Bounce * Normal.Y + RelativeVelocity.Y) * FrictionScale + Bounce * Normal.Y * Restitution,
				(Bounce * Normal.Z + RelativeVelocity.Z) * FrictionScale + Bounce * Normal.Z * Restitution);
			SetVelocity(NewVelocity, false); // 0x145504240
			GrabBoostChargesRemaining = grabBoostMaxCharges; // +0xAC8 = +0xAC4
		}
	}
}

// shipping 0x1454E0920 (0x875 bytes; name inferred from its bEnableSoccerChin gate). mc helper #43 from scratchpad\mc40\q1.c:1-336.
// Trace colors / draw time from the call setup at 0x1454e0af4..0x1454e0b29 (TraceColor 0x14735CB90 = Red, TraceHitColor 0x14735CBA0 = Green, 5.0f).
void AVRPawn::UpdateSoccerChin()
{
	const FVector GravityDir = GravityComponent->GetGravityDir(); // impl 0x145370480, +0x930
	const FVector UpDir = -GravityDir;
	const FVector HeadWorldLocation = headLocal->GetComponentLocation(); // +0x5E0, ComponentToWorld translation
	const float TraceLength = *CfgBigChinDistance + *CfgBigChinDistance; // +0xC18
	const FVector TraceDelta = TraceLength * GravityDir;
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);
	TArray<FHitResult> OutHits;
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));  // 0x1438D6250(0)
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldDynamic)); // 0x1438D6250(1)
	const bool bHit = UKismetSystemLibrary::LineTraceMultiForObjects(GetWorld(), HeadWorldLocation, HeadWorldLocation + TraceDelta, ObjectTypes, true,
		ActorsToIgnore, EDrawDebugTrace::None, OutHits, true, FLinearColor::Red, FLinearColor::Green, 5.0f); // 0x143A24620
	LowerBodyHit = FindSoccerChinFloorHit(OutHits); // 0x1454EC0F0, +0x17A8
	if (!LowerBodyHit.HasValidHitObjectHandle()) // FActorInstanceHandle::IsValid 0x1438E72E0 on +0x1860
	{
		LocalFreqData.CurrentBigChinDistance = (uint8)*CfgBigChinDistance; // +0x10E7 (cvttss2si, low byte)
		return;
	}

	const float CurrentChinDistance = (float)LocalFreqData.CurrentBigChinDistance;
	const float HeadHeight = (HeadWorldLocationBeforeUpdate - LowerBodyHit.ImpactPoint) | LowerBodyHit.ImpactNormal; // +0xC28, +0x17D0, +0x1800
	if (HeadHeight <= CurrentChinDistance && LowerBodyHit.Distance <= CurrentChinDistance) // +0x17B0
	{
		LowerBodyHit.Distance = FMath::Max(LowerBodyHit.Distance, HeadHeight); // maxss
	}

	// +0xC20 / +0xC21. Both branches fall back to the configured chin distance when the trace hit nothing (LABEL_12).
	if (!(bLowerBodyCollidingPrev && !bByteC21) && bHit)
	{
		if (CurrentChinDistance >= LowerBodyHit.Distance)
		{
			const float FloorUpAlignment = -(LowerBodyHit.ImpactNormal | GravityDir);
			if (FloorUpAlignment >= 0.99000001f)
			{
				bByteC21 = false;
			}
			else
			{
				// Not on a flat floor: trace again from the head, a quarter second of velocity ahead.
				const FVector VelocityDirection = PawnVelocity.GetSafeNormal(); // +0xDF0
				const double Speed = PawnVelocity.Size();
				TArray<FHitResult> AheadHits;
				if (UKismetSystemLibrary::LineTraceMultiForObjects(GetWorld(), HeadWorldLocation, VelocityDirection * Speed * 0.25 + HeadWorldLocation + TraceDelta,
					ObjectTypes, true, ActorsToIgnore, EDrawDebugTrace::None, AheadHits, true, FLinearColor::Red, FLinearColor::Green, 5.0f))
				{
					const FHitResult AheadHit = FindSoccerChinFloorHit(AheadHits); // 0x1454EC0F0
					if (AheadHit.HasValidHitObjectHandle())
					{
						const float AheadUpAlignment = AheadHit.ImpactNormal | UpDir;
						if (AheadUpAlignment >= 0.99000001f && AheadHit.Distance <= *CfgBigChinDistance + *CfgBigChinDistance)
						{
							bByteC21 = true;
							LowerBodyHit = AheadHit;
						}
					}
				}
			}
		}
	}
	else if (!bHit)
	{
		if ((float)LocalFreqData.CurrentBigChinDistance < *CfgBigChinDistance)
		{
			LocalFreqData.CurrentBigChinDistance = (uint8)*CfgBigChinDistance;
		}
		return;
	}

	float FloorDistance = LowerBodyHit.Distance;
	if (FloorDistance > (float)LocalFreqData.CurrentBigChinDistance)
	{
		const float BigChinDistance = *CfgBigChinDistance;
		if (FloorDistance > BigChinDistance && !bByteC21)
		{
			LocalFreqData.CurrentBigChinDistance = (uint8)BigChinDistance;
			return;
		}
	}
	else
	{
		const float MinFloorDistance = rootCollision->GetScaledSphereRadius() * 2.1f; // +0x5D8: SphereRadius +0x540 * min |scale|
		if (FloorDistance < MinFloorDistance)
		{
			FloorDistance = MinFloorDistance;
		}
	}
	LocalFreqData.CurrentBigChinDistance = (uint8)FloorDistance;
	bLowerBodyColliding = true; // +0x18A0
}

// shipping 0x1454EC0F0 (0x30d bytes, name inferred; 2 callers, both in UpdateSoccerChin): the nearest hit within 2 * bigChinDistance
// on a static mesh that a character may stand on. Iterates by value (FActorInstanceHandle copy 0x1438CC570) and re-reads Hit.Component
// (FWeakObjectPtr::Get 0x14138C000) for every test. Slot 180 (+0x5A0) = GetCollisionObjectType, +0x283 = CanCharacterStepUpOn.
FHitResult AVRPawn::FindSoccerChinFloorHit(const TArray<FHitResult>& Hits) const
{
	FHitResult Result; // 0x1432E8260
	float BestDistance = *CfgBigChinDistance + *CfgBigChinDistance;
	for (const FHitResult Hit : Hits)
	{
		if (Hit.GetComponent() != nullptr && Cast<UStaticMeshComponent>(Hit.GetComponent()) != nullptr) // 0x143825050
		{
			if ((Hit.GetComponent()->GetCollisionObjectType() != ECC_WorldDynamic || Hit.GetComponent()->CanCharacterStepUpOn == ECB_Owner)
				&& (Hit.GetComponent()->GetCollisionObjectType() != ECC_WorldStatic || Hit.GetComponent()->CanCharacterStepUpOn != ECB_No))
			{
				if (Hit.Distance <= BestDistance)
				{
					BestDistance = Hit.Distance;
					Result = Hit;
				}
			}
		}
	}
	return Result;
}

// shipping 0x1454EE540 (0x499 bytes; name inferred; runs when bLowerBodyColliding)
void AVRPawn::UpdateSoccerChinLowerBody(float DeltaSeconds)
{
	const FVector FloorNormal = LowerBodyHit.ImpactNormal; // +0x1800
	const FVector GravityDir = GravityComponent->GetGravityDir(); // impl of the UFUNCTION, +0x930
	const float IntoFloorSpeed = FloorNormal.Y * PawnVelocity.Y + FloorNormal.X * PawnVelocity.X + FloorNormal.Z * PawnVelocity.Z; // float
	if (IntoFloorSpeed < 0.f)
	{
		PawnVelocity.X -= IntoFloorSpeed * FloorNormal.X; // +0xDF0
		PawnVelocity.Y -= IntoFloorSpeed * FloorNormal.Y;
		PawnVelocity.Z -= IntoFloorSpeed * FloorNormal.Z;
		Vector1788 = FVector::ZeroVector;
	}
	const float FrictionStrength = FMath::Min(HandSurfaceStates[1].FrictionStrength, HandSurfaceStates[0].FrictionStrength); // fminf(+0x1B14, +0x1AF0)
	const float UpAlignment = -(GravityDir.X * FloorNormal.X + GravityDir.Y * FloorNormal.Y + GravityDir.Z * FloorNormal.Z);
	if (bHandSurfaceStatesBuilt) // +0x1B30
	{
		const UPhysicalMaterial* Material = GetHitPhysicalMaterial(LowerBodyHit); // 0x1454EB1C0
		if (Material != nullptr && Material->Friction >= 1.f && FrictionStrength > 0.0000000099999999f)
		{
			PawnVelocity += ComputeSlidingFriction(DeltaSeconds, PawnVelocity, -IntoFloorSpeed, FrictionStrength); // 0x1454E06F0
			return;
		}
	}
	const double Speed = PawnVelocity.Size();
	if (Speed < SoccerChinLowerBodyMaxSpeed && UpAlignment > 0.99000001f) // +0x1AD0
	{
		const FVector Friction = ComputeSlidingFriction(DeltaSeconds, PawnVelocity, -1.f, SoccerChinLowerBodyFriction); // +0x1AD4
		const float Scale = (float)FMath::Max(DeltaSeconds * Speed, 1.0);
		PawnVelocity = Friction * (1.0 / Scale) + PawnVelocity;
		const float ChinDistance = (float)LocalFreqData.CurrentBigChinDistance; // +0x10E7
		const float TargetChinDistance = *CfgBigChinDistance; // +0xC18
		if (ChinDistance != TargetChinDistance && PawnVelocity.SizeSquared() < 10000.0)
		{
			float NewChinDistance = TargetChinDistance - 1.f;
			const float Remaining = NewChinDistance - ChinDistance;
			if (Remaining * Remaining >= 0.0000000099999999f)
			{
				NewChinDistance = FMath::Max(FMath::Min(DeltaSeconds * 10.f, Remaining), -(DeltaSeconds * 10.f)) + ChinDistance;
			}
			const float Step = NewChinDistance - ChinDistance;
			const FVector Delta(-(GravityDir.X * Step), -(GravityDir.Y * Step), -(GravityDir.Z * Step));
			FHitResult Hit;
			const FQuat RootRotation = rootCollision->GetComponentTransform().GetRotation(); // +0x5D8 ComponentToWorld rotation
			safeMoveUtil.SafeMoveUpdatedComponent(Delta, RootRotation, true, Hit, ETeleportType::None); // 0x1454C1800 (+0xFB8)
			if (Hit.Time < 1.f)
			{
				HandleRootCollisionHit(Hit); // 0x1454EF430
			}
		}
	}
}

// shipping 0x1454E06F0 (name inferred)
FVector AVRPawn::ComputeSlidingFriction(float DeltaSeconds, const FVector& Velocity, float NormalForce, float FrictionStrength) const
{
	float Deceleration = FMath::Max(FMath::Min(*CfgSlidingNormalForceMax, NormalForce), *CfgSlidingNormalForceMin); // minss / maxss (+0x11F8 / +0x11F0)
	Deceleration = Deceleration * FrictionStrength * DeltaSeconds;
	const double Speed = Velocity.Size();
	if ((double)Deceleration > Speed)
	{
		Deceleration = (float)Speed;
	}
	return Velocity.GetSafeNormal() * (double)-Deceleration; // inline GetSafeNormal (== 1 / < 1e-8 -> ZeroVector)
}

// shipping 0x1454E8A10 (0x38a bytes; name inferred): last call of UpdateHandCollisions.
void AVRPawn::PostHandCollisionUpdate(float DeltaSeconds)
{
	// Hand world transforms: the hand scene components' ComponentToWorld during the movement update (+0x1BD8), else the fragment copies.
	const FTransform LeftTransform = bInMovementUpdate ? LeftHandLocal->GetComponentTransform() : GetFragmentLeftHandTransWorld(); // +0x5E8 / 0x1454EA890
	const FTransform RightTransform = bInMovementUpdate ? RightHandLocal->GetComponentTransform() : GetFragmentRightHandTransWorld(); // +0x5F0 / 0x1454EC050
	// Inlined FQuat::RotateVector of constant palm offsets plus the translation (scale not applied).
	const FVector LeftPalm = LeftTransform.GetRotation().RotateVector(FVector(-1.5, -2.0, -4.0)) + LeftTransform.GetTranslation();
	const FVector RightPalm = RightTransform.GetRotation().RotateVector(FVector(-1.5, 2.0, -4.0)) + RightTransform.GetTranslation();
	HandPalmVelocitySamplers[0].AddSample(DeltaSeconds, (float)GetWorld()->TimeSeconds, LeftPalm);  // +0x8A0, 0x1454D1D90
	HandPalmVelocitySamplers[1].AddSample(DeltaSeconds, (float)GetWorld()->TimeSeconds, RightPalm); // +0x8E0 (tail call)
}

// shipping 0x145503B30
void AVRPawn::UpdateHandTransforms()
{
	using namespace AVRPawnMovementCalls;
	// *CfgEnablePalmCollisionOffset (+0xB70) is read once; the global byte 0x149C5D260 is tested per offset pair.
	const bool bPalmConfig = *CfgEnablePalmCollisionOffset;
	const FVector LeftOffset = (bPalmConfig || bForcePalmCollisionOffset) ? LeftPalmCollisionOffset : LeftHandCollisionOffset;     // 0x1495DFAE8 / 0x1495DFAD0
	const FVector RightOffset = (bPalmConfig || bForcePalmCollisionOffset) ? RightPalmCollisionOffset : RightHandCollisionOffset; // 0x1495DFB00 / 0x1495DFAB8
	// Hand scene transform = hand collision ComponentToWorld with the offset rotated (inlined FQuat::RotateVector, no scale) and subtracted.
	FTransform LeftTransform = leftHandCollision->GetComponentTransform(); // +0x600
	LeftTransform.SetTranslation(LeftTransform.GetTranslation() - LeftTransform.GetRotation().RotateVector(LeftOffset));
	FTransform RightTransform = rightHandCollision->GetComponentTransform(); // +0x5F8
	RightTransform.SetTranslation(RightTransform.GetTranslation() - RightTransform.GetRotation().RotateVector(RightOffset));
	LeftHandLocal->SetWorldLocationAndRotation(LeftTransform.GetTranslation(), LeftTransform.GetRotation());    // 0x1437F2DE0 (+0x5E8)
	RightHandLocal->SetWorldLocationAndRotation(RightTransform.GetTranslation(), RightTransform.GetRotation()); // 0x1437F2DE0 (+0x5F0)
	if (entity->HasValidMassHandle()) // +0x928, no null check
	{
		FA2PlayerTransformsFragment& Transforms = entity->GetEntityView().GetFragmentData<FA2PlayerTransformsFragment>(); // GetFragmentPtrChecked
		UA2PlayerEntity::SetHandWorldTransform(Transforms, true, LeftTransform);   // 0x145440700
		UA2PlayerEntity::SetHandWorldTransform(Transforms, false, RightTransform); // 0x1454412A0
	}
}

// shipping 0x14550C890 (0xf04 bytes). mc helper #43 from scratchpad\mc40\q1.c:909-1467. Part 1 (widget cursor + right-hand widget
// interaction follow) and part 2 (index-finger sockets -> L/R widget interaction + UI collisions) are real.
void AVRPawn::PostMovementUpdate(float DeltaSeconds)
{
	FHitResult LastHit;
	if (WidgetInteractionComponent != nullptr && InteractionCursorRoot != nullptr) // +0x938 / +0x968
	{
		LastHit = WidgetInteractionComponent->GetLastHitResult(); // 0x1432F2C10
		bool bShowCursor = LastHit.IsValidBlockingHit(); // bBlockingHit && !bStartPenetrating (+0xAD bits)
		if (UWidgetComponent* WidgetComponent = Cast<UWidgetComponent>(LastHit.GetComponent()))
		{
			UUserWidget* Widget = WidgetComponent->GetWidget(); // vtable +0xA90
			if (Widget->bOverride_Cursor && Widget->GetCursor() == EMouseCursor::None) // UWidget +0xD9 bit 0x08, GetCursor 0x1432A5EE0
			{
				bShowCursor = false;
			}
		}
		InteractionCursorRoot->SetVisibility(bShowCursor, true); // EVisibilityPropagation::Propagate (2)
		if (LastHit.IsValidBlockingHit())
		{
			const FVector ToHead = headLocal->GetComponentLocation() - LastHit.Location; // +0x5E0
			InteractionCursorRoot->SetWorldLocationAndRotation(LastHit.Location, FRotationMatrix::MakeFromX(ToHead).Rotator()); // 0x1437F31F0
		}
		const FTransform RightHandTransform = bInMovementUpdate ? RightHandLocal->GetRelativeTransform() : GetFragmentRightHandTrans(); // +0x5F0 / 0x1454EBFF0
		const FVector NewLocation = FMath::VInterpTo(WidgetInteractionComponent->GetRelativeLocation(), RightHandTransform.GetLocation(), DeltaSeconds, 15.f);
		const FRotator NewRotation = FMath::RInterpTo(WidgetInteractionComponent->GetRelativeRotation(), RightHandTransform.GetRotation().Rotator(), DeltaSeconds, 15.f);
		WidgetInteractionComponent->SetRelativeLocationAndRotation(NewLocation, NewRotation);
	}

	UA2AnimationSubsystem* AnimationSubsystem = GetWorld()->GetSubsystem<UA2AnimationSubsystem>();
	APlayerRenderer* Renderer = GetRenderer(); // 0x1454EBF90
	if (AnimationSubsystem == nullptr || Renderer == nullptr)
	{
		return;
	}
	// Part 2: index-finger sockets. 0x145371690 = UA2AnimationSubsystem::GetSocketMatrix (space 0 = world); only the matrix origin
	// (+0x60..+0x70) is read. RootTransform = rootCollision (+0x5D8) ComponentToWorld, copied once.
	// Deviation: shipping passes AnimationInstanceId unchecked; -1 (before the chassis is applied) would trip the editor's TArray range checks.
	if (Renderer->AnimationInstanceId == -1)
	{
		return;
	}
	const FTransform RootTransform = rootCollision->GetComponentTransform();
	FMatrix SocketMatrix = FMatrix::Identity;
	AnimationSubsystem->GetSocketMatrix(Renderer->AnimationInstanceId, FName(TEXT("IndexLCSocket")), 0, SocketMatrix);
	FVector Socket = SocketMatrix.GetOrigin();
	FVector Local = RootTransform.InverseTransformPosition(Socket);
	WidgetInteractionComponentL->SetWorldLocation(Socket);     // +0x940
	LeftUICollision->SetRelativeLocation(Local);               // +0x610
	LeftUIHoverCollision->SetRelativeLocation(Local);          // +0x620
	AnimationSubsystem->GetSocketMatrix(Renderer->AnimationInstanceId, FName(TEXT("IndexRCSocket")), 0, SocketMatrix);
	Socket = SocketMatrix.GetOrigin();
	Local = RootTransform.InverseTransformPosition(Socket);
	WidgetInteractionComponentR->SetWorldLocation(Socket);     // +0x948
	RightUICollision->SetRelativeLocation(Local);              // +0x608
	RightUIHoverCollision->SetRelativeLocation(Local);         // +0x618
}

// shipping 0x1454e9930
bool AVRPawn::CanTouchBalls() const
{
	if (!IsValid(entity)) // +0x928
	{
		return true;
	}
	return entity->GetEntityView().GetFragmentData<FA2PlayerReplicatedDataFragment>().FrequentData.bCanHoldBall; // fragment +0xE2
}

// shipping 0x1454F46D0 (name from its log record 0x148575DF8): local-player setup once this pawn is possessed by the local VR controller.
void AVRPawn::OnProperLocalBegin()
{
	UA2AuthSubsystem* Auth = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>(); // 0x143506b50, 0x1452d8670
	if (Auth == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("AVRPawn::OnProperLocalBegin: Unable to get auth subsystem.")); // category 0x149C5CA50
	}
	else
	{
		// +0x1BD0: the display name follows the auth subsystem (UHT caller 0x14534c7d0 = Server_SetPlayerName), applied once right away.
		DisplayNameChangedHandle = Auth->OnDisplayNameChanged.AddUObject(this, &AVRPawn::Server_SetPlayerName); // Auth +0xA8
		Server_SetPlayerName(Auth->A2GetDisplayName());
		if (Auth->A2IsMothershipLoggedIn())
		{
			if (UA2StoreSubsystem* Store = UA2StoreSubsystem::GetSubsystem(GetWorld())) // 0x145303a90
			{
				Store->StartLoadingPlayerInventory(); // 0x145442f30
			}
			ClientReadSettingsAndSafetyPersistentData(); // inlined 0x1454e2000 (same flag/handles/key; log category differs)
		}
	}

	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>()) // 0x1446849a0
	{
		ClientProgression->SetPlayerQuestComponent(PlayerQuestComponent); // 0x144690ff0, +0x1E70
	}
	Server_SetHeartCoreProxyVisibility(true); // 0x14534c6e0
	FinishLoadingScreen(); // inlined 0x1454e84b0 (GEngine -> UA2TransitionSubsystem::PullUpGame 0x1453f2530)
	// GEngine->XRSystem (+0xE40): vtable slot 38 = GetHMDDevice, slot 25 = ResetOrientationAndPosition.
	if (GEngine != nullptr && GEngine->XRSystem.IsValid() && GEngine->XRSystem->GetHMDDevice() != nullptr)
	{
		GEngine->XRSystem->ResetOrientationAndPosition();
	}
	vrController->LoginToStationDashboardFromClient(); // 0x14550e790 (+0x1C30, not null-checked)
}

// 0x145504380 (moved here from AA2KioskActor.cpp, where it was a file-local copy): with touch UI (+0x952) each hand's widget interaction
// component and UI hover collision are switched (the hover sphere snaps to the root collision while on); otherwise the single widget
// interaction component is switched and attached to / detached from the root collision. ActorComponent vtable +0x2D0 = SetActive,
// +0x4B8 = AttachToComponent, +0x4C8 = DetachFromComponent.
void AVRPawn::SetWidgetInteractionEnabled(bool bEnable)
{
	AVRPawn* Pawn = this;
	static const FAttachmentTransformRules HoverAttachRules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, EAttachmentRule::KeepWorld, false); // 0x00010102
	if (Pawn->bEnableTouchUI) // +0x952
	{
		UWorld* World = Pawn->GetWorld();
		if (World == nullptr || World->GetSubsystem<UA2AnimationSubsystem>() == nullptr || Pawn->GetRenderer() == nullptr) // 0x1453cfff0
		{
			return;
		}
		auto SwitchHand = [Pawn, bEnable](UWidgetInteractionComponent* Interaction, USphereComponent* HoverCollision)
		{
			if (!IsValid(Interaction) || Interaction->IsActive() || HoverCollision == nullptr)
			{
				return;
			}
			Interaction->SetActive(bEnable, false);
			HoverCollision->SetActive(bEnable, false);
			if (bEnable)
			{
				HoverCollision->AttachToComponent(Pawn->rootCollision, HoverAttachRules, NAME_None); // +0x5D8
			}
			else
			{
				HoverCollision->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform); // 0x149543bc0
			}
		};
		SwitchHand(Pawn->WidgetInteractionComponentL, Pawn->LeftUIHoverCollision);  // +0x940 / +0x620
		SwitchHand(Pawn->WidgetInteractionComponentR, Pawn->RightUIHoverCollision); // +0x948 / +0x618
		return;
	}
	UWidgetInteractionComponent* Interaction = Pawn->WidgetInteractionComponent; // +0x938
	if (!IsValid(Interaction) || Interaction->IsActive() == bEnable)
	{
		return;
	}
	Interaction->SetActive(bEnable, false);
	if (bEnable)
	{
		Interaction->AttachToComponent(Pawn->rootCollision, FAttachmentTransformRules::SnapToTargetNotIncludingScale, NAME_None); // 0x149543bb4
	}
	else
	{
		Interaction->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
	}
}
