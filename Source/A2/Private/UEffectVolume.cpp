// @reconstructed
// NOTE: done: ctor, BeginPlay (owner overlap bindings), EndPlay, slots 193/195/202/203, CheckOverlappingComponents, the overlap handlers,
// NOTE:   ApplyEffect 0x145390910 / RemoveEffect 0x1453ca5a0 (A2NetVarConfigLayer), slot 206 ImGui panel 0x1453b7d40.
// NOTE:   Shipping calls GetWorld() in each handler and discards the result.
#include "UEffectVolume.h"
#include "imgui.h"
#include "A2NetVarConfigLayer.h"
#include "A2PropertyBag.h"
#include "NetworkedVariable.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "AVRPawn.h"

static bool IsLocallyRelevantPawn(const AActor* Actor)
{
	if (const AVRPawn* Pawn = Cast<AVRPawn>(Actor))
	{
		const ENetRole Role = Pawn->GetLocalRole();
		return Role == ROLE_AutonomousProxy || Role == ROLE_Authority;
	}
	return false;
}

// native thunk 0x14531df30
void UEffectVolume::CheckOverlappingComponents()
{
	TArray<AActor*> OverlappingActors;
	GetOwner()->GetOverlappingActors(OverlappingActors);

	for (AActor* Actor : OverlappingActors)
	{
		if (Actor && IsLocallyRelevantPawn(Actor))
		{
			if (TeamIndexFilter == -1 || Cast<AVRPawn>(Actor)->GetPawnTeamIndex() == TeamIndexFilter)
			{
				if (!bEffectApplied)
				{
					ApplyEffect();
				}
				return;
			}
			break;
		}
	}

	if (bEffectApplied)
	{
		RemoveEffect();
	}
}

// native thunk 0x14531efd0
void UEffectVolume::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor && IsLocallyRelevantPawn(OtherActor))
	{
		if (TeamIndexFilter == -1 || Cast<AVRPawn>(OtherActor)->GetPawnTeamIndex() == TeamIndexFilter)
		{
			ApplyEffect();
		}
	}
}

// native thunk 0x14531f0a0
void UEffectVolume::OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor)
{
	if (IsLocallyRelevantPawn(OtherActor) && bEffectApplied)
	{
		RemoveEffect();
	}
}

namespace
{
	UNetVarSystem* EffectNetVarSystem(const UEffectVolume* Volume)
	{
		UWorld* World = Volume->GetWorld(); // +0xA0 cached world, else 0x14377bbd0
		UNetVarsManager* Manager = World != nullptr ? UNetVarsManager::Get(World) : nullptr; // 0x144664960
		return Manager != nullptr ? Manager->netVarSystem : nullptr; // +0x58
	}

	// The number in a serverData leaf (record node +0x38).
	bool ReadServerNumber(const ULuauBehavior* Behavior, FName Name, float& OutValue)
	{
		const TOptional<FNetVarRef> Leaf = A2PropertyBag::Field(Behavior, Name); // 0x14463fe20
		if (!Leaf.IsSet())
		{
			return false;
		}
		FNetworkedVariable* Node = A2PropertyBag::Node(Leaf.GetValue());
		if (Node == nullptr || Node->Type != GNetVarTypeId_Number)
		{
			return false;
		}
		OutValue = static_cast<FNetworkedNumber*>(Node)->Value;
		return true;
	}

	// 0x144643600: an object node Name holding Children (Malloc 0xA0, 0x14464b9d0, tracked 0x144648020)
	FNetworkedObject* MakeObject(FName Name, TArray<FNetworkedVariable*> Children)
	{
		FNetworkedObject* Object = new FNetworkedObject(Name);
		NetVarTrackObjectAllocation(Object);
		for (FNetworkedVariable* Child : Children)
		{
			const int32 Index = Object->Children.Add(FNetVarNodePtr(Child));
			Object->ChildIndices.Add(Child->Name, Index);
		}
		return Object;
	}

	FNetworkedNumber* MakeNumber(FName Name, float Value)
	{
		FNetworkedNumber* Number = new FNetworkedNumber(Name, Value); // Malloc 0x48, 0x14464c150 type 3
		NetVarTrackNumberAllocation(Number);
		return Number;
	}

	void AddChild(FNetworkedObject* Parent, FNetworkedVariable* Child)
	{
		const int32 Index = Parent->Children.Add(FNetVarNodePtr(Child));
		Parent->ChildIndices.Add(Child->Name, Index); // 0x14431c? (ReplaceControlName-folded TMap add)
	}
}

// 0x14538b3a0
UEffectVolume::UEffectVolume()
{
	ComponentName = TEXT("effectVolume"); // +0x360
}

// slot 118, 0x145395500: Super, then the owner's overlap events
void UEffectVolume::BeginPlay()
{
	Super::BeginPlay(); // 0x14672c040
	if (AActor* Owner = GetOwner()) // +0x98
	{
		Owner->OnActorBeginOverlap.AddDynamic(this, &UEffectVolume::OnOverlapBegin);
		Owner->OnActorEndOverlap.AddDynamic(this, &UEffectVolume::OnOverlapEnd);
	}
}

// slot 119, 0x14539ee30: the effect is removed, the layer unregistered and deleted
void UEffectVolume::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x143034ce0
	UNetVarSystem* System = EffectNetVarSystem(this);
	if (bEffectApplied) // +0x460
	{
		RemoveEffect();
	}
	if (System != nullptr)
	{
		System->InstanceStores.Remove(EffectStore); // +0x140, 0x143257970
	}
	delete EffectStore; // 0x1446ada30 + Free
	EffectStore = nullptr;
}

// slot 193, 0x1453a3340: Super, then the layer store (priority 10) registered with the system
void UEffectVolume::LuauSlot193_BindPrefab()
{
	Super::LuauSlot193_BindPrefab(); // 0x1446dff80
	EffectStore = new FNetVarStore(); // Malloc 0x670 + 0x14464aa00
	EffectStore->Data.Name = GetName(); // store +0x5A8
	EffectStore->Data.Unknown5C0 = 1;   // +0x5C8
	EffectStore->Unknown00 = 10;        // priority
	EffectStore->Data.bUnknown5C2 = 1;  // +0x5CA
	if (UNetVarSystem* System = EffectNetVarSystem(this))
	{
		System->InstanceStores.Add(EffectStore);
	}
}

// slot 195, 0x1453aa6e0: serverData "teamId" / "priority" / "effects" -> the layer (its root replaced by a copy of "effects")
void UEffectVolume::LuauSlot195_OnGameDataChanged()
{
	float TeamId = 0.f;
	if (!ReadServerNumber(this, FName("teamId"), TeamId) || EffectStore == nullptr)
	{
		return;
	}
	float Priority = 0.f;
	if (ReadServerNumber(this, FName("priority"), Priority))
	{
		EffectStore->Unknown00 = (int32)Priority;
	}
	UNetVarSystem* System = static_cast<UNetVarSystem*>(ServerDataRef.Holder); // +0x308
	const TOptional<FNetVarRef> Effects = ServerDataRef.FindChild(FName("effects")); // 0x1446401d0
	if (!Effects.IsSet() || System == nullptr)
	{
		return;
	}
	FNetVarNodePtr Copy = NetVarCloneNode(A2PropertyBag::Node(Effects.GetValue())); // 0x144657490
	EffectStore->Data.ReplaceNode(MoveTemp(Copy), 0, true, TSet<FName>()); // 0x14467d010 on the root
	const FNetVarRef Root = System->MakeStoreRootRef(EffectStore); // 0x144667030
	TeamIndexFilter = (int32)TeamId; // +0x464
	System->Commit(); // 0x1446716c0
	if (bEffectApplied) // re-link the rebuilt layer
	{
		ApplyEffect();
	}
}

// slot 202, 0x1453a4210: Super, then "effects" (object with an empty "config") and "teamId" (-1020304) when missing
void UEffectVolume::LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot202_ApplyDefaults(Defaults, Properties); // 0x1446e4b00
	if (!Defaults->ChildIndices.Contains(FName("effects"))) // 0x1446bdcc0
	{
		AddChild(Defaults, MakeObject(FName("effects"), { MakeObject(FName("config"), {}) }));
	}
	if (!Defaults->ChildIndices.Contains(FName("teamId")))
	{
		AddChild(Defaults, MakeNumber(FName("teamId"), -1020304.f)); // dword 0x14957ca00
	}
}

// slot 203, 0x1453a6f90: Super, then "effects" = { config = {} }, "teamId" = -1, "priority" = 50
void UEffectVolume::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot203_BuildDefaults(Defaults); // 0x1446e56d0
	AddChild(Defaults, MakeObject(FName("effects"), { MakeObject(FName("config"), {}) }));
	AddChild(Defaults, MakeNumber(FName("teamId"), -1.f));
	AddChild(Defaults, MakeNumber(FName("priority"), 50.f));
}

// 0x145390910: the layer goes under the default root once NetVars are ready (else on the system's ready event)
void UEffectVolume::ApplyEffect()
{
	UNetVarSystem* System = EffectNetVarSystem(this); // 0x144664960 (+0x58)
	if (System == nullptr || EffectStore == nullptr)
	{
		return;
	}
	if (System->bIsReady) // +0x41
	{
		A2NetVarConfigLayer::Apply(System, EffectStore); // +0x450
		bEffectApplied = true; // +0x460
	}
	else
	{
		System->Unknown60.AddUObject(this, &UEffectVolume::ApplyEffect); // +0x60, 0x141fc0530
	}
}

// 0x1453ca5a0: only with bound serverData (+0x2C0 holder, +0x288 bound flag) and a ready system
void UEffectVolume::RemoveEffect()
{
	if (GameDataRef.Holder == nullptr || EffectStore == nullptr)
	{
		return;
	}
	UNetVarSystem* System = EffectNetVarSystem(this);
	if (System != nullptr && System->bIsReady)
	{
		A2NetVarConfigLayer::Remove(System, EffectStore); // 0x144674670 per root child
		bEffectApplied = false;
	}
}


// slot 206, 0x1453b7d40: Apply / Unapply, then the effects tree and the "Add Effects" pull table.
// The two property trees (effects.config and the default config) are drawn by the NetVars debug inspector (UNetVarsManager +0x88,
// draw 0x14465de90) and a "networked_variable" drag-drop payload is merged into effects.config (0x1446b3a40, then Commit 0x144671850).
// That inspector is not reconstructed (NetVars has no ImGui dependency), so this panel keeps the buttons, labels and popup only.
void UEffectVolume::LuauSlot206_DrawImGuiDebug()
{
	if (!bEffectApplied)
	{
		if (ImGui::Button("Apply")) // 0x144440d30
		{
			ApplyEffect();
		}
	}
	else if (ImGui::Button("Unapply"))
	{
		RemoveEffect();
	}
	ImGui::SeparatorText("Effects"); // 0x1445281c0
	if (ImGui::Button("Add Effects"))
	{
		ImGui::OpenPopup("Config_Object_Pull_Table"); // 0x144506540
	}
	if (ImGui::BeginPopup("Config_Object_Pull_Table")) // 0x1444396a0
	{
		ImGui::TextUnformatted("Drag properties from this table into the effects table to add them"); // 0x144586d30
		ImGui::Separator(); // 0x144527c40
		ImGui::EndPopup(); // 0x144493e70
	}
}
