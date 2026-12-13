// @reconstructed
// NOTE: Done: ctor, BeginPlay registration (inlined in 0x1454a2000), EndPlay 0x1454a9e90, children, detach/reattach.
// NOTE: Deviation: shipping only runs code LODs on clients (NM_Client); standalone play is treated as a client too (not a dedicated server).
// NOTE: mc helper #46: DetachLODChild 0x1454a7840 / ReattachLODChild 0x1454bd7a0 + FDetachedLODChildInfo non-reflected layout (A2Types.h).
// NOTE: mc helper #23: RegisterChild 0x1454bebe0 / UnregisterChild 0x1454d1c80 / UpdateLOD 0x1454c3f00 + LODChildren (+0xC0) added (calls IA2LODChild slot 2).
#include "UA2LODComponent.h"
#include "UA2LODChild.h"
#include "UA2LODSubsystem.h"
#include "Engine/World.h"
#include "Components/SceneComponent.h"
#include "GameFramework/Pawn.h"

// FDetachedLODChildInfo non-reflected layout (A2Types.h, mc helper #46): pair stride 0xB0 = key 8 + pad, value 0x90 at +0x10, hash links.
static_assert(STRUCT_OFFSET(FDetachedLODChildInfo, RelativeTransform) == 0x10, "FDetachedLODChildInfo +0x10 (0x1454a7840)");
static_assert(STRUCT_OFFSET(FDetachedLODChildInfo, bWasActive) == 0x70, "FDetachedLODChildInfo +0x70 (0x1454bd7a0)");
static_assert(STRUCT_OFFSET(FDetachedLODChildInfo, HiddenStates) == 0x78, "FDetachedLODChildInfo +0x78 (0x1454bd7a0)");
static_assert(sizeof(FDetachedLODChildInfo) == 0x90, "FDetachedLODChildInfo shipping size 0x90");
static_assert(sizeof(TSetElement<TPair<TObjectPtr<USceneComponent>, FDetachedLODChildInfo>>) == 0xB0, "DetachedChildren pair stride 0xB0");

UA2LODComponent::UA2LODComponent()
{
	bManualLOD = false;
	UnknownAC = -1.f;
	bUnknownB0 = true;
	LODRadius = 100.f;
	CurrentLODLevel = 0;
	PrimaryComponentTick.bCanEverTick = false;
}

void UA2LODComponent::BeginPlay()
{
	Super::BeginPlay();
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() != NM_DedicatedServer && !bManualLOD) // shipping: == NM_Client (see NOTE on standalone)
	{
		if (UA2LODSubsystem* LODSubsystem = World->GetSubsystem<UA2LODSubsystem>())
		{
			// inlined registration: {this, 0, 1} appended once (unless the subsystem is a listen server), then evaluated right away against the
			// subsystem pawn's location (0x1454a47a0)
			if (!LODSubsystem->bIsListenServer && !LODSubsystem->LODEntries.ContainsByPredicate([this](const FA2LODSubsystemEntry& Entry) { return Entry.Component == this; }))
			{
				FA2LODSubsystemEntry& Entry = LODSubsystem->LODEntries.AddDefaulted_GetRef();
				Entry.Component = this;
				if (APawn* Viewer = LODSubsystem->Pawn.Get())
				{
					LODSubsystem->UpdateLODComponent(Entry, Viewer->GetActorLocation(), false);
				}
			}
		}
	}
}

void UA2LODComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	// 0x1454a9e90: parked children go back, then the subsystem entry is dropped
	TArray<TObjectPtr<USceneComponent>> Parked;
	DetachedChildren.GetKeys(Parked);
	for (USceneComponent* Child : Parked)
	{
		ReattachLODChild(Child);
	}
	if (UWorld* World = GetWorld())
	{
		if (UA2LODSubsystem* LODSubsystem = World->GetSubsystem<UA2LODSubsystem>())
		{
			LODSubsystem->LODEntries.RemoveAll([this](const FA2LODSubsystemEntry& Entry) { return Entry.Component == this; });
		}
	}
}

// shipping 0x1454bebe0 (mc helper #23). Logs = LogTemp (byte_1496D89F8) Error, records 0x148571318 / 0x148571408
// (A2\Source\A2\Private\Utils\A2LODComponent.cpp:58 / :64). The world is fetched again after the null-world check (0x1454bec5d).
// Client only (InternalGetNetMode == 3): linear Find in LODChildren (+0xC0); if absent, Add, then child vtable slot 2
// (+0x10) with (UnknownAC +0xAC, bUnknownB0 +0xB0).
void UA2LODComponent::RegisterChild(IA2LODChild* Child)
{
	if (Child == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("RegisterChild: Registering null instance! Shouldn't be possible!"));
		return;
	}
	if (GetWorld() == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("RegisterChild: World is null!"));
		return;
	}
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() != NM_DedicatedServer) // shipping: == NM_Client
	{
		if (!LODChildren.Contains(Child))
		{
			LODChildren.Add(Child);
			Child->OnLODUpdated(UnknownAC, bUnknownB0);
		}
	}
}

// shipping 0x1454d1c80 (mc helper #23): client only (InternalGetNetMode == 3), removes every match from LODChildren (+0xC0)
// (same stable-compaction body as the folded TArray::Remove 0x145404120).
void UA2LODComponent::UnregisterChild(IA2LODChild* Child)
{
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() != NM_DedicatedServer) // shipping: == NM_Client
	{
		LODChildren.Remove(Child);
	}
}

// shipping 0x1454c3f00 (mc helper #23): UnknownAC (+0xAC) = Distance, bUnknownB0 (+0xB0) = bInView, then for each non-null child in
// LODChildren: vtable slot 2 (+0x10) with (Distance, the re-read bUnknownB0).
void UA2LODComponent::UpdateLOD(float Distance, bool bInView)
{
	UnknownAC = Distance;
	bUnknownB0 = bInView;
	for (int32 Index = 0; Index < LODChildren.Num(); ++Index)
	{
		if (IA2LODChild* Child = LODChildren[Index])
		{
			Child->OnLODUpdated(Distance, bUnknownB0);
		}
	}
}

// native thunk 0x1439466a0
int32 UA2LODComponent::GetCurrentLODLevel() const
{
	return CurrentLODLevel;
}

// 0x1454a7840 (mc helper #46). 9 callers (APlayerRenderer::OnLODUpdated passes head/lHand/rHand/lowerBody).
void UA2LODComponent::DetachLODChild(USceneComponent* Child, bool bHide)
{
	if (Child == nullptr)
	{
		return;
	}
	if (DetachedChildren.Contains(Child)) // inlined probe of +0xD0 (pair stride 0xB0)
	{
		return;
	}
	if (Child->GetAttachParent() == nullptr) // +0xB8
	{
		return;
	}
	if (bHide)
	{
		Child->SetHiddenInGame(true, true); // propagation 2 = Propagate
	}
	// Value-initialised on the stack (padding +0x08 / +0x71.. / +0x88 zeroed; transform = identity), then filled.
	FDetachedLODChildInfo Info = FDetachedLODChildInfo();
	Info.RelativeTransform = Child->GetRelativeTransform();
	Info.bWasActive = Child->IsActive(); // byte +0x92 bit 3
	Info.Parent = Child->GetAttachParent();
	FDetachmentTransformRules DetachRules = FDetachmentTransformRules::KeepWorldTransform; // dword_149543BC0
	DetachRules.bCallModify = true;                                                       // byte 3 stored again (0x1454a7975)
	if (Child->IsActive())
	{
		Child->Deactivate(); // vtable +0x2C8
	}
	// The attach-children array is copied (0x1411c9c50, TObjectPtr barrier per element); the copy is only used for the Reserve.
	const TArray<TObjectPtr<USceneComponent>> AttachChildren = Child->GetAttachChildren();
	Info.HiddenStates.Reserve(AttachChildren.Num() + 1);
	Info.HiddenStates.Add(Child->bHiddenInGame); // byte +0x191 bit 3
	for (USceneComponent* AttachChild : Child->GetAttachChildren())
	{
		if (AttachChild != nullptr)
		{
			Info.HiddenStates.Add(AttachChild->bHiddenInGame);
		}
	}
	DetachedChildren.Add(Child, Info); // 0x1454924c0
	Child->SetHiddenInGame(true, true);
	Child->DetachFromComponent(DetachRules); // vtable +0x4C8
	// xmmword_148575230 = (1000.0, 0.0), Z = 0xC0F869F000000000 = -100000.0
	Child->SetWorldLocation(FVector(1000.0, 0.0, -100000.0));
}

// 0x1454bd7a0 (mc helper #46). Logs: LogTemp Error, records 0x148571468 (A2LODComponent.cpp:164) / 0x148571540 (:185).
void UA2LODComponent::ReattachLODChild(USceneComponent* Child)
{
	if (!DetachedChildren.Contains(Child))
	{
		return;
	}
	// Second probe; the found value is copied (0x1454974a0) and the entry removed (0x1454bfa80) before anything else.
	FDetachedLODChildInfo Info = DetachedChildren.FindChecked(Child);
	DetachedChildren.Remove(Child);
	if (Info.Parent == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Trying to re-attach %s to old parent but it's gone now! Leaving this component behind!"), *Child->GetName());
		return;
	}
	Child->AttachToComponent(Info.Parent, FAttachmentTransformRules::KeepWorldTransform); // vtable +0x4B8, dword_149543BB0, NAME_None
	Child->SetRelativeTransform(Info.RelativeTransform);
	if (Info.bWasActive)
	{
		Child->Activate(false); // vtable +0x2C0
	}
	Child->SetHiddenInGame(Info.HiddenStates[0], false); // propagation 1 = DirtyOnly
	int32 StateIndex = 1;
	for (USceneComponent* AttachChild : Child->GetAttachChildren())
	{
		if (AttachChild == nullptr)
		{
			continue;
		}
		if (Info.HiddenStates.Num() <= StateIndex)
		{
			UE_LOG(LogTemp, Error, TEXT("Hit an unknown index when un-hiding a child LOD, maybe it changed while it was deactivated?"));
			AttachChild->SetHiddenInGame(false, false);
			break;
		}
		AttachChild->SetHiddenInGame(Info.HiddenStates[StateIndex], false);
		++StateIndex;
	}
}
