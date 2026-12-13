// @reconstructed
// NOTE: Done: EnableGoal, GetForwardVectorLuau, GetPosition, OverlapBegin, OverlapEnd, SetColor, SimulateGoalOnTeam0,
// NOTE: UpdateTeamGoalColors, ResetColor/SetColorByIndex/UpdateCppTeam/UpdateGoalShape (except the Luau net-field writes),
// NOTE: helpers PostGoal (0x1453af7c0, SendEvent<FGoalInfo, ADiscEntity*> 0x145383a50) and OnQueuedGoalTimer (0x1453b4170); the game-data
// NOTE: writes; slots 195/199/200/202/203 and the PostGoalWithDisc listener 0x1453af990.
// NOTE: Left: BindLuauClasses (0x145396690, 0xa5c bytes of Luau class binding) and slot 206 (ImGui panel 0x1453b8c20).
// NOTE: No ctor/virtuals dump exists for this class.
#include "UGoalComponent.h"
#include "A2LuauClasses.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UNetEventsManager.h"
#include "UModuleState.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "UA2PhysicsSync.h"
#include "UPrefabComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

void UGoalComponent::PostGoal(const FGoalInfo& GoalInfo)
{
	SetComponentTickEnabled(false);
	ADiscEntity* Disc = nullptr;
	if (QueuedGoalDisc && QueuedGoalDisc->GetOwner())
	{
		Disc = Cast<ADiscEntity>(QueuedGoalDisc->GetOwner());
	}
	const FString EventName = ObjectPrefabComponent->NetworkGUId + TEXT("_GoalComponent_PostGoalWithDisc");
	GetWorld()->GetSubsystem<UNetEventsManager>()->SendEvent(EventName, GoalInfo, Disc); // 0x1446b2e20, SendEvent<FGoalInfo, ADiscEntity*> 0x145383a50
}

void UGoalComponent::OnQueuedGoalTimer()
{
	if (bQueuedGoalValid)
	{
		PostGoal(QueuedGoalInfo);
	}
	bHasQueuedGoal = false;
}

// native thunk 0x145322810
// impl 0x145396690
void UGoalComponent::BindLuauClasses(ULuauVM* LuauVM)
{
	// impl 0x145396690: _G.Goal with properties "inGoal" (+0x5A8, read-only) and "team" (+0x590), functions SetColor / SetColorByIndex /
	// ResetColor / UpdateCppTeam / UpdateGoalShape (UFUNCTIONs, reached through reflection), and the struct class FGoalInfo (__call
	// constructor; fields scoringTeam, velocity, distance, goalLocation, playerScored, goalPoints, bounces, passes)
	if (lua_State* L = A2LuauClasses::StateOf(LuauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "Goal");
		LuauBinding::RegisterStructGlobal(L, "FGoalInfo", FGoalInfo::StaticStruct());
	}
	A2LuauClasses::BoolProperty("inGoal", &UGoalComponent::bInGoal, false);
	A2LuauClasses::IntProperty("team", &UGoalComponent::Team);
}

// native thunk 0x1453228b0
// impl 0x14539e6e0
void UGoalComponent::EnableGoal(bool Enable)
{
	bGoalEnabled = Enable;
}

// native thunk 0x14530f190
// impl 0x1453a0a70
FVector UGoalComponent::GetForwardVectorLuau()
{
	return GetForwardVector();
}

// native thunk 0x1434b8c70 (shared with USceneComponent::K2_GetComponentLocation)
FVector UGoalComponent::GetPosition()
{
	return GetComponentLocation();
}

// native thunk 0x145322ed0
// impl 0x1453b22d0
void UGoalComponent::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OverlappedComponent != Collider)
	{
		return;
	}
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!Disc || Disc->ModuleSlot != ModuleSlot)
	{
		return;
	}
	if (bHasQueuedGoal && Disc->FindComponentByClass<UA2PhysicsSync>() == QueuedGoalDisc)
	{
		return;
	}
	if (bHasQueuedGoal && Disc->FindComponentByClass<UA2PhysicsSync>() != QueuedGoalDisc)
	{
		// A different disc entered: post the goal queued for the previous one right away.
		if (bQueuedGoalValid)
		{
			PostGoal(QueuedGoalInfo);
		}
		bHasQueuedGoal = false;
	}

	bInGoal = true;
	const float Distance = Disc->IsBeingHeld() ? 0.f : FVector::Dist(Disc->networkedReleasePosition, GetComponentLocation());
	const FVector GoalPosition = GetComponentLocation();

	FString PlayerScored;
	int32 PlayerScoredTeam = 0;
	int32 PlayerScoredID = 0;
	if (Disc->GetLastHitPlayerID() == -1)
	{
		PlayerScored = TEXT("The Server");
		PlayerScoredID = -1;
		PlayerScoredTeam = FMath::RandHelper(2);
	}
	else
	{
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), Disc->GetLastHitPlayerID());
		if (!Pawn || !Pawn->IsValidLowLevel())
		{
			return;
		}
		PlayerScored = Pawn->storedName;
		PlayerScoredTeam = (int32)Pawn->GetPawnTeamIndex();
		PlayerScoredID = Pawn->PlayerIndex;
	}

	FGoalInfo GoalInfo;
	GoalInfo.ScoringTeam = Team == 0 ? 1 : 0;
	GoalInfo.Velocity = Disc->GetDiscVelocity();
	GoalInfo.Distance = Distance;
	GoalInfo.GoalPosition = GoalPosition;
	GoalInfo.PlayerScored = PlayerScored;
	GoalInfo.GoalPoints = 1;
	GoalInfo.Bounces = Disc->GetDiscBounces();
	GoalInfo.Passes = Disc->networkedPassCount;
	GoalInfo.PlayerScoredTeam = PlayerScoredTeam;
	GoalInfo.PlayerScoredID = PlayerScoredID;
	GoalInfo.Timestamp = GetWorld()->TimeSeconds;
	QueuedGoalInfo = GoalInfo;

	QueuedGoalDisc = Disc->FindComponentByClass<UA2PhysicsSync>();
	if (QueuedGoalDisc)
	{
		QueuedGoalDiscOwner = QueuedGoalDisc->PhysicsSyncRepData.owningActor;
	}
	bQueuedGoalValid = true;
	bHasQueuedGoal = true;
	SetComponentTickEnabled(true);
	GetWorld()->GetTimerManager().SetTimer(QueuedGoalTimerHandle, FTimerDelegate::CreateUObject(this, &UGoalComponent::OnQueuedGoalTimer), 0.125f, false, -1.f);
}

// native thunk 0x145323130
// impl 0x1453b2d00
void UGoalComponent::OverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	bInGoal = false;
}

// native thunk 0x145323650
// impl 0x1453ba680
void UGoalComponent::ResetColor(bool bResetBlocks)
{
	ObjectPrefabComponent = GetOwner()->FindComponentByClass<UPrefabComponent>();
	if (bResetBlocks)
	{
		SetNeutralGoalieBlocks.Broadcast();
	}
	SetGameDataNumber(FName("teamIndex"), -1.0f); // +0x288, 0x14463fe20 + 0x144643f30
}

// native thunk 0x145323790
// impl 0x1453be3c0
void UGoalComponent::SetColor(const FLinearColor& GoalColor)
{
	SetColorAction.Broadcast(GoalColor);
}

// native thunk 0x145323820
// impl 0x1453be3f0
void UGoalComponent::SetColorByIndex(int32 TeamIndex)
{
	SetGameDataNumber(FName("teamIndex"), (float)TeamIndex); // +0x288, 0x14463fe20 + 0x144643f30
}

// native thunk 0x145323d10
// impl 0x1453c1690
void UGoalComponent::SimulateGoalOnTeam0()
{
	bInGoal = true;
	FGoalInfo GoalInfo;
	GoalInfo.ScoringTeam = 1;
	GoalInfo.Velocity = FVector::ZeroVector;
	GoalInfo.Distance = 100.f;
	GoalInfo.GoalPosition = FVector::ZeroVector;
	GoalInfo.PlayerScored = TEXT("Server");
	GoalInfo.GoalPoints = 1;
	GoalInfo.Bounces = 1;
	GoalInfo.Passes = 1;
	GoalInfo.PlayerScoredTeam = 0;
	GoalInfo.PlayerScoredID = -1;
	GoalInfo.Timestamp = GetWorld()->TimeSeconds;
	PostGoal(GoalInfo);
}

// native thunk 0x145323ed0
// impl 0x1453cb610
void UGoalComponent::UpdateCppTeam(int32 NewTeam)
{
	SetGameDataNumber(FName("team"), (float)NewTeam); // +0x288, 0x14463fe20 + 0x144643f30
}

// native thunk 0x145323fe0
// impl 0x1453cb790
void UGoalComponent::UpdateGoalShape(int32 NewShape)
{
	Shape = NewShape;
	SetGameDataNumber(FName("goalShape"), (float)Shape); // +0x288, 0x14463fe20 + 0x144643f30
}

// native thunk 0x145324070
// impl 0x1453cbcb0
void UGoalComponent::UpdateTeamGoalColors(bool bResetBlocks)
{
	ObjectPrefabComponent = GetOwner()->FindComponentByClass<UPrefabComponent>();
	if (bResetBlocks)
	{
		SetNeutralGoalieBlocks.Broadcast();
	}
}

// 0x1453af990 (listener of "_GoalComponent_PostGoalWithDisc"; GoalInfo copied for each broadcast)
void UGoalComponent::OnPostGoalWithDisc(FGoalInfo GoalInfo, ADiscEntity* Disc)
{
	OnGoalScored.Broadcast(GoalInfo); // +0x570
	if (Disc != nullptr)
	{
		OnGoalScoredWithDisc.Broadcast(GoalInfo, Disc); // +0x580
	}
}

// Goal colour for a team as slots 195 and the team-colour lambda read it: team 0 (and an invalid negative team in slot 195) take the
// first entry's Primary, every other in-range team its own entry's Secondary (FTeamColor +0x04).
static FColor GoalTeamColor(const TArray<FTeamColor>& Colors, int32 TeamIndex)
{
	return TeamIndex != 0 ? Colors[TeamIndex].Secondary : Colors[0].Primary;
}

// slot 195, 0x1453ab070 (no Super call): "goalShape", "teamIndex" (looked up, unused) and "team"; a new team recolours the goal from the
// slot's ticket-manager team colours, a new shape is broadcast through SetGoalShape.
void UGoalComponent::LuauSlot195_OnGameDataChanged()
{
	auto LeafNode = [](const TOptional<FNetVarRef>& Ref) -> FNetworkedVariable*
	{
		const FNetVarId& Id = Ref.GetValue().Id;
		return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
	};
	TOptional<FNetVarRef> ShapeRef = GameDataRef.FindLeaf(FName("goalShape"), false); // +0x288
	const float NewShape = static_cast<FNetworkedNumber*>(LeafNode(ShapeRef))->Value;
	ShapeRef.Reset();
	TOptional<FNetVarRef> TeamIndexRef = GameDataRef.FindLeaf(FName("teamIndex"), false);
	TeamIndexRef.Reset();
	TOptional<FNetVarRef> TeamRef = GameDataRef.FindLeaf(FName("team"), false);
	const float NewTeam = static_cast<FNetworkedNumber*>(LeafNode(TeamRef))->Value;
	TeamRef.Reset();

	if ((float)Team != NewTeam) // +0x590
	{
		Team = (int32)NewTeam;
		if (ModuleSlot != nullptr && ModuleSlot->TicketManager != nullptr) // +0x448 -> +0x438
		{
			const TArray<FTeamColor>& Colors = ModuleSlot->TicketManager->TeamColors; // +0x2E8
			if (Team < 0 ? Colors.Num() > 0 : Team < Colors.Num())
			{
				SetColorAction.Broadcast(FLinearColor(GoalTeamColor(Colors, FMath::Max(Team, 0)))); // +0x5B0 (sRGB table 0x14b51bde0)
			}
		}
	}
	if ((float)Shape != NewShape) // +0x594
	{
		Shape = (int32)NewShape;
		SetGoalShape.Broadcast(Shape); // +0x560
	}
}

// slot 199, 0x145392640: Super, the goal net-event listener, then recolour on team-colour changes of the slot's module state.
void UGoalComponent::LuauSlot199_BindGameData()
{
	Super::LuauSlot199_BindGameData(); // 0x1446cb640
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>(); // 0x1446b2e20
	PostGoalListener = NetEventsManager->AddListener<FGoalInfo, ADiscEntity*>(this, &UGoalComponent::OnPostGoalWithDisc,
		ObjectPrefabComponent->NetworkGUId + FString("_GoalComponent_PostGoalWithDisc")); // 0x145382360, +0x478
	ModuleSlot->ModuleState->OnTeamColorsChanged.AddLambda([this](const TArray<FTeamColor>& TeamColors) // +0x300 -> +0x6B8 (Execute 0x1453df220)
	{
		const TArray<FTeamColor> Colors = TeamColors; // copied (0x1453ee0b0 takes it by value)
		if (Team >= 0 && Team < Colors.Num())
		{
			SetColorAction.Broadcast(FLinearColor(GoalTeamColor(Colors, Team)));
		}
	});
}

// slot 200, 0x145398350: Super, drop the net-event listeners, then clear the collider's overlap delegates (the lambda above stays bound).
void UGoalComponent::LuauSlot200_UnbindNetVars()
{
	Super::LuauSlot200_UnbindNetVars(); // 0x1446cd5e0
	if (PostGoalListener != nullptr)
	{
		GetWorld()->GetSubsystem<UNetEventsManager>()->RemoveObjectListeners(this); // 0x1446dc440
	}
	if (Collider != nullptr) // +0x5A0
	{
		Collider->OnComponentBeginOverlap.Clear(); // sparse storage clear 0x1433b1c10 ("OnComponentBeginOverlap")
		Collider->OnComponentEndOverlap.Clear();   // ("OnComponentEndOverlap")
	}
}

// slot 202, 0x1453a4880: Super (0x1446e4b00), then the "teamIndex" property = -1.
void UGoalComponent::LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot202_ApplyDefaults(Defaults, Properties);
	FNetworkedNumber* TeamIndexNode = new FNetworkedNumber(FName("teamIndex"), -1.0f); // Malloc 0x48, type 3
	NetVarTrackNumberAllocation(TeamIndexNode);
	const int32 Index = Properties->Children.Add(FNetVarNodePtr(TeamIndexNode));
	Properties->ChildIndices.Add(TeamIndexNode->Name, Index);
}

// slot 203, 0x1453a77b0: Super, then "default__goalShape" = 3 and "default__team" = 0.
void UGoalComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot203_BuildDefaults(Defaults);
	for (const TPair<const char*, float>& Default : { TPair<const char*, float>("default__goalShape", 3.0f), TPair<const char*, float>("default__team", 0.0f) })
	{
		FNetworkedNumber* Node = new FNetworkedNumber(FName(Default.Key), Default.Value);
		NetVarTrackNumberAllocation(Node);
		const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node));
		Defaults->ChildIndices.Add(Node->Name, Index);
	}
}

// slot 102, 0x1453b0b60: the collider is attached to this component (0x1437f3690, NAME_None), then the base OnRegister (0x1437e6b70).
void UGoalComponent::OnRegister()
{
	if (Collider != nullptr) // +0x5A0
	{
		Collider->SetupAttachment(this, NAME_None);
	}
	Super::OnRegister();
}

// slot 118, 0x145395790: Super (0x1446cc040); the collider's overlap events are bound only in a standalone world.
void UGoalComponent::BeginPlay()
{
	Super::BeginPlay();
	if (Collider != nullptr)
	{
		UWorld* World = GetWorld();
		if (World != nullptr && World->GetNetMode() == NM_Standalone)
		{
			Collider->OnComponentBeginOverlap.AddDynamic(this, &UGoalComponent::OverlapBegin); // sparse delegate add 0x145361c20
			Collider->OnComponentEndOverlap.AddDynamic(this, &UGoalComponent::OverlapEnd);     // 0x145361cc0
		}
	}
}

// slot 121, 0x1453c9020: Super; anywhere but a listen server the tick switches itself off. A queued goal is dropped (and the tick
// switched off) once its disc changed hands after the goal was queued (QueuedGoalInfo.Timestamp > the disc's replicated timestamp).
void UGoalComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (GetNetMode() != NM_ListenServer)
	{
		SetComponentTickEnabled(false); // vtable +0x3D8
		return;
	}
	if (bQueuedGoalValid && QueuedGoalDisc != nullptr) // +0x480, +0x4F8
	{
		if (QueuedGoalDisc->PhysicsSyncRepData.owningActor != QueuedGoalDiscOwner && // +0xC8 vs +0x500
			QueuedGoalInfo.Timestamp > QueuedGoalDisc->PhysicsSyncRepData.timestamp) // +0x4F0 vs +0xC0
		{
			bQueuedGoalValid = false;
			QueuedGoalDisc = nullptr;
			QueuedGoalDiscOwner = nullptr;
			SetComponentTickEnabled(false);
		}
	}
}

// ctor 0x14538b9e0 (shipping; ULuauBehavior() 0x1446c0250 first)
UGoalComponent::UGoalComponent()
{
	PrimaryComponentTick.bCanEverTick = true;  // byte +0x42: |= 2, &= ~4
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ComponentName = FString("goal"); // +0x360
	// QueuedGoalInfo (+0x488): ScoringTeam / Distance / GoalPoints / Bounces / Passes / PlayerScoredTeam / PlayerScoredID = -1
	QueuedGoalInfo.ScoringTeam = -1;      // +0x488
	QueuedGoalInfo.Distance = -1.f;       // +0x4A8
	QueuedGoalInfo.GoalPoints = -1;       // +0x4D8
	QueuedGoalInfo.Bounces = -1;          // +0x4DC
	QueuedGoalInfo.Passes = -1;           // +0x4E0
	QueuedGoalInfo.PlayerScoredTeam = -1; // +0x4E4
	QueuedGoalInfo.PlayerScoredID = -1;   // +0x4E8
	Team = -1;          // +0x590
	Shape = -1;         // +0x594
	GoalTeamIndex = -2; // +0x598
}
