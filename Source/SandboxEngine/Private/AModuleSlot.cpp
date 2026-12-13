// @wip NOT COMPLETE: EndPlay slot 115 0x1446d28c0 (prefab ShutdownPrefab loop + UGamemodesManager::RemoveSlot 0x1446f5980) not reconstructed.
// NOTE: done: ctor 0x1446be8f0 (mc #37), GetLifetimeReplicatedProps, GenerateUniqueSlotID, HandleLoadingGamemode, LuauGetTransform,
// NOTE:   UpdateSlotIDFromPosition.
// NOTE: PushNetVars 0x1446f2ab0 (CommitRef of the gamemode entry) and the BeginPlay +0x303 term are done.
// NOTE: (mc helper #49) real: BeginPlay 0x1446cbd00 (drains PendingModuleStateCallbacks, binds the three UModuleState native delegates;
// NOTE:   handles at +0x2E0/+0x2E8/+0x2F0 now declared, which also fixes the 0x18-byte gap before bShouldLoadOnStart). Left: the
// NOTE:   USandboxEngine +0x303 term in BeginPlay's load test, EndPlay slot 115 0x1446d28c0 (not declared; presumably removes the handles).
// NOTE: ctor (ictor 0x14469a490 tail-jumps to 0x1446be8f0; AActor::AActor() 0x1434ee930 = default ctor). Shipping creates ONLY
// NOTE:   "DefaultSceneRoot" (Root, Static, root component) and "Module Bounds" (Bounds, Static, attached to Root, NoCollision,
// NOTE:   FColor::Green, LineThickness 30). GameStateManagerComponent/GameSoundManagerComponent are NOT created in the ctor.
// NOTE:   Subobject names are ANSI literals (FName ctor 0x14113a1b0). LuauTransform/arrays/TSet are default-constructed only.
// NOTE: finding: GeneratedSlotID = "<Prefix>_<abs(GetTypeHash(floored actor location))>", so slot IDs are stable per placement.
// NOTE: finding: LuauGetTransform returns the actor (root component) transform, not the LuauTransform member.
#include "AModuleSlot.h"
#include "Net/UnrealNetwork.h"
#include "Misc/Crc.h"
#include "Engine/World.h"
#include "UGamemodesManager.h"
#include "ULoadedGameMode.h"
#include "Components/SceneComponent.h"
#include "Components/BoxComponent.h"
#include "UModuleState.h"
#include "ATicketManager.h"
#include "USandboxEngine.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"

// shipping file-static TOptional<FString>: value 0x149C09A48, bIsSet 0x149C09A58 (destroyed by the atexit stub 0x1472B1340 with three
// sibling optionals at 0x149C09A60..0x149C09AC0). Only reader: BeginPlay 0x1446cbd00; no writer found in the binary. Name INFERRED.
static TOptional<FString> GModuleSlotNoUnitTestsSlotID;

// slot 114, 0x1446cbd00
void AModuleSlot::BeginPlay()
{
	if (SlotID.Contains(FString("Full"))) // ANSI literal; Find 0x140FC4BE0 (IgnoreCase, FromStart)
	{
		bAllObjectsVisibleAtAllTimes = true; // +0x2FC
	}
	ModuleState = NewObject<UModuleState>(this); // 0x1446B4600
	for (TFunction<void(UModuleState*)> Callback : PendingModuleStateCallbacks) // copy, invoke, destroy
	{
		Callback(ModuleState);
	}
	PendingModuleStateCallbacks.Empty();
	if (GModuleSlotNoUnitTestsSlotID.IsSet() && GModuleSlotNoUnitTestsSlotID.GetValue() == SlotID) // Equals(IgnoreCase), 0x140FF44F0
	{
		bShouldRunUnitTests = false; // +0x2FB
	}
	Super::BeginPlay();
	// 0x1446cbeee..0x1446cbf2f: bShouldLoadOnStart (+0x2F8), else (after a discarded GetWorld() call) the engine's +0x303 byte, else its
	// bLocalSpectatorMode (+0x305); each engine read re-fetches GetWorld()->GetSubsystem<USandboxEngine>() (0x1446B2F20).
	if (bShouldLoadOnStart || (GetWorld(), GetWorld()->GetSubsystem<USandboxEngine>()->bUnknown303)
		|| GetWorld()->GetSubsystem<USandboxEngine>()->bLocalSpectatorMode)
	{
		bHasModuleSlotLoadedYetOnClient = true; // +0x2F9
		GetWorld()->GetSubsystem<UGamemodesManager>()->AddSlot(this); // 0x1446B2DA0
	}
	// Inlined CallWhenModuleStateReady 0x1446DD8F0; lambda functor vtable 0x14733D608, invoker 0x1446CD130 -> body 0x1446C4BE0.
	CallWhenModuleStateReady([this](UModuleState* State)
	{
		// instance vtable 0x14804F7D0, Execute 0x1446d2a90 -> UHT event caller 0x14469E000
		TeamColorsChangedHandle = State->OnTeamColorsChanged.AddLambda([this](const TArray<FTeamColor>& Colors) // State +0x6B8
		{
			OnTeamColorsChangedModuleSlotEvent(Colors);
		});
		// instance vtable 0x14804F838, Execute 0x1446d2ab0
		TicketManagerSpawnedHandle = State->OnTicketManagerSpawned.AddLambda([this](ATicketManager* Manager) // State +0x6E8
		{
			TicketManager = Manager;
			TicketManager->OnRep_TeamColors(); // 0x144728B00, re-read from +0x438, no null check
		});
		// instance vtable 0x14804F8A0, Execute 0x1446d2f00
		TicketManagerRemovedHandle = State->OnTicketManagerRemoved.AddLambda([this]() // State +0x700
		{
			TicketManager = nullptr;
		});
	});
	if (TicketManager != nullptr) // +0x438
	{
		TicketManager->OnRep_TeamColors(); // 0x144728B00
	}
}

// shipping 0x1446be8f0 (default ctor: AActor::AActor() 0x1434ee930 fetches the initializer itself)
AModuleSlot::AModuleSlot()
{
	// member defaults, in store order
	bShouldUpdateBallIndicatorsWhenPlayerJoinsTeam = true; // +0x29C = 1
	bShouldLoadOnStart = true;                             // dword +0x2F8 = 0x01000001
	bHasModuleSlotLoadedYetOnClient = false;
	bUseRollbackNetcode = false;
	bShouldRunUnitTests = true;
	bAllObjectsVisibleAtAllTimes = true;                   // +0x2FC = 1
	SlotID = "";                                           // ANSI "" 0x14733bb60 via FString(const ANSICHAR*) 0x140fbd9e0
	VisibleName = "";                                      // same
	GeneratedSlotID = FName("");                           // FName(const ANSICHAR*) 0x14113a1b0, FNAME_Add
	IsLiveSubModuleSlot = false;                           // word +0x448 = 0
	IsADependency = false;

	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 2
	bReplicates = false;                  // +0x63 &= ~0x08

	Root = CreateDefaultSubobject<USceneComponent>("DefaultSceneRoot");
	Root->SetMobility(EComponentMobility::Static); // vslot 181
	SetRootComponent(Root);                        // 0x14351e670
	RootComponent->SetMobility(EComponentMobility::Static);

	Bounds = CreateDefaultSubobject<UBoxComponent>("Module Bounds");
	Bounds->SetMobility(EComponentMobility::Static);
	Bounds->SetupAttachment(Root);                                // 0x1437f3690, socket NAME_None
	Bounds->SetCollisionEnabled(ECollisionEnabled::NoCollision);  // vslot 230
	Bounds->ShapeColor = FColor::Green;                           // +0x520 = dword 0x14735cbfc (FColor statics table)
	Bounds->SetLineThickness(30.0f);                              // 0x1437ee970 (+0x534, then MarkRenderStateDirty)
}

// slot 62, 0x1446dc770. Slot 84 0x14469e280 is the UHT-generated ValidateGeneratedRepEnums.
void AModuleSlot::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AModuleSlot, SlotID);
	DOREPLIFETIME(AModuleSlot, IsLiveSubModuleSlot);
	DOREPLIFETIME(AModuleSlot, IsADependency);
}

// native thunk 0x14469e7c0
// impl 0x1446d9290
void AModuleSlot::GenerateUniqueSlotID(FName SlotPrefix)
{
	const FVector Location = GetActorLocation();
	const FVector FlooredLocation(
		(double)FMath::FloorToInt(Location.X),
		(double)FMath::FloorToInt(Location.Y),
		(double)FMath::FloorToInt(Location.Z));
	// 0x1410EA140 = FCrc::MemCrc_DEPRECATED(ptr, 24) = GetTypeHash(FVector) (also used by UGamemodesManager's TMap<FVector,...>)
	const int32 Hash = FMath::Abs((int32)GetTypeHash(FlooredLocation));

	GeneratedSlotID = FName(*(SlotPrefix.ToString() + TEXT("_") + FString::FromInt(Hash)));
	SlotID = GeneratedSlotID.ToString();
}

// native thunk 0x14469eef0
// impl 0x1446dfea0
void AModuleSlot::HandleLoadingGamemode()
{
	if (bHasModuleSlotLoadedYetOnClient)
	{
		return;
	}
	bHasModuleSlotLoadedYetOnClient = true;
	if (HasActorBegunPlay())
	{
		// sub_1446B2DA0(World) = GetSubsystem<UGamemodesManager> (confirmed with whichclass.py)
		GetWorld()->GetSubsystem<UGamemodesManager>()->AddSlot(this);
	}
	else
	{
		bShouldLoadOnStart = true;
	}
}

// native thunk 0x14469ef40 (impl inlined into thunk)
FTransform AModuleSlot::LuauGetTransform()
{
	return GetActorTransform();
}

// native thunk 0x14469f050
// impl 0x1446f2ab0
void AModuleSlot::PushNetVars()
{
	// LoadedGameMode (+0x440) with a live entry ref (ULoadedGameMode::RootRef +0x218, holder +0x250): UNetVarsManager::Get(GetWorld())
	// (0x144664960)->netVarSystem (+0x58, no null check)->CommitRef(copy of that ref) (0x1446720F0; the copy registers 0x144651EF0 and is
	// released 0x144675A60 afterwards). The same body as ULoadedGameMode::PushNetVars, but on the slot's world.
	if (LoadedGameMode != nullptr && LoadedGameMode->RootRef.Holder != nullptr)
	{
		UNetVarsManager::Get(GetWorld())->netVarSystem->CommitRef(FNetVarRef(LoadedGameMode->RootRef));
	}
}

// (mc helper #45) 0x1446DD8F0 (callers: ATicketManager 0x144724ee0 and others). Name INFERRED. The queue is drained by BeginPlay
// 0x1446cbd00 (BeginPlay above).
void AModuleSlot::CallWhenModuleStateReady(TFunction<void(UModuleState*)> Callback)
{
	if (ModuleState != nullptr)
	{
		Callback(ModuleState);
	}
	else
	{
		PendingModuleStateCallbacks.Add(Callback); // copy (CloneToEmptyStorage), not a move
	}
}

// native thunk 0x14469fb90
// impl 0x1446ff960
void AModuleSlot::UpdateSlotIDFromPosition()
{
	GenerateUniqueSlotID(FName(*SlotIDPrefix));
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AModuleSlot, PendingModuleStateCallbacks) == 0x308, "AModuleSlot +0x308 queue (0x1446DD8F0)");
static_assert(STRUCT_OFFSET(AModuleSlot, TicketManagerSpawnedHandle) == 0x2E0 && STRUCT_OFFSET(AModuleSlot, TicketManagerRemovedHandle) == 0x2E8
	&& STRUCT_OFFSET(AModuleSlot, TeamColorsChangedHandle) == 0x2F0 && STRUCT_OFFSET(AModuleSlot, bShouldLoadOnStart) == 0x2F8
	&& STRUCT_OFFSET(AModuleSlot, ModuleState) == 0x300 && STRUCT_OFFSET(AModuleSlot, TicketManager) == 0x438 && sizeof(AModuleSlot) == 0x450,
	"AModuleSlot BeginPlay handles (0x1446C4BE0)");
#endif
