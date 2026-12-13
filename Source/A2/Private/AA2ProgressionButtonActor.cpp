// @reconstructed
// NOTE: Done: the 3 UFUNCTIONs (OnLocalButtonBeginOverlap 0x1454702a0, OnLocalQuestUpdated 0x145470390,
// NOTE:   OnQuestProgressionUpdated 0x1454709a0).
// NOTE: Done: the "TargetQuest" read (Luau property bag +0x2D0, 0x14463FE20) via A2PropertyBag. Done: the prefab visibility call
// NOTE:   0x1446F8F00 (UPrefabLODSystem::SetPrefabHidden). BeginPlay 0x14545ab90 is not reconstructed.
// NOTE: ctor 0x1454534f0 done 1:1 (mc #47): "Root" Movable root, "ButtonBox" OverlapOnlyPawn + no overlap events, "ProgressionButtonSound".
// NOTE: Findings: sub_14351A6B0 = AActor::SetActorEnableCollision; sub_1446B2F20 = World->GetSubsystem<USandboxEngine>();
// NOTE:   sub_1410EB9A0 = FGuid::Parse.
#include "AA2ProgressionButtonActor.h"
#include "USandboxEngine.h"
#include "UPrefabLODSystem.h"
#include "AVRPawn.h"
#include "UA2SoundComponent.h"
#include "UProgressionButtonComponent.h"
#include "A2PropertyBag.h"
#include "UPrefabComponent.h"
#include "UClientProgression.h"
#include "Engine/World.h"
#include "Components/BoxComponent.h"

// shipping 0x1454534f0 (ictor 0x1452f3a40). Default ctor: AActor::AActor() 0x1434ee930 is called with `this` only.
AA2ProgressionButtonActor::AA2ProgressionButtonActor()
{
	PrimaryActorTick.bCanEverTick = false;          // +0x3A &= ~0x06
	PrimaryActorTick.bStartWithTickEnabled = false;

	// member defaults, in store order (+0x298..+0x2D8 zeroed by the member ctors)
	Cooldown = 1.0f; // +0x2B0 = 0x3F800000
	bLocked = false; // +0x2B4 = 0

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root")); // FName(WIDE) 0x14113a300, CDSO 0x1412cb380; direct store to +0x1A8
	RootComponent->SetMobility(EComponentMobility::Movable);               // vslot 181 (+0x5A8), edx = 2

	ButtonBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("ButtonBox"));
	ButtonBoxComponent->SetupAttachment(RootComponent);                        // 0x1437f3690, NAME_None
	ButtonBoxComponent->SetCollisionProfileName(FName(TEXT("OverlapOnlyPawn"))); // vslot 231 (+0x738), bUpdateOverlaps = true
	ButtonBoxComponent->SetGenerateOverlapEvents(false);                       // 0x1437a72b0, edx = 0

	ProgressionButtonSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("ProgressionButtonSound"));
	ProgressionButtonSoundComponent->SetupAttachment(RootComponent);
}

// native thunk 0x1452f6260, impl 0x1454702a0
void AA2ProgressionButtonActor::OnLocalButtonBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (GetWorld() == nullptr)
	{
		return;
	}

	const double Now = GetWorld()->TimeSeconds;
	if (Now >= NextAllowedPressTime && OtherActor != nullptr)
	{
		AVRPawn* VRPawn = Cast<AVRPawn>(OtherActor);
		if (VRPawn != nullptr && IsValid(VRPawn) && VRPawn->IsLocallyControlled())
		{
			NextAllowedPressTime = Now + Cooldown;
			ProgressionButtonSoundComponent->PostAkEvent(ButtonPushAkAudioEvent, 0, FOnAkPostEventCallback());
			OnButtonPressedLocally.Broadcast(this, VRPawn);
		}
	}
}

// native thunk 0x1452f64c0, impl 0x145470390
void AA2ProgressionButtonActor::OnLocalQuestUpdated(const FAARuntimeQuestState& Quest)
{
	const bool bQuestActive = Quest.State != EA2QuestState(0);
	if (UPrefabComponent* PrefabComponent = FindComponentByClass<UPrefabComponent>())
	{
		// 0x1446b2f20 = World->GetSubsystem<USandboxEngine>(); LODSystem (+0xD8)->SetPrefabHidden (0x1446f8f00); no null checks in shipping
		GetWorld()->GetSubsystem<USandboxEngine>()->LODSystem->SetPrefabHidden(PrefabComponent, !bQuestActive);
	}
	else
	{
		SetActorHiddenInGame(!bQuestActive);
	}
	SetActorEnableCollision(bQuestActive);
}

// native thunk 0x1452f6920, impl 0x1454709a0
void AA2ProgressionButtonActor::OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression)
{
	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>();
	UProgressionButtonComponent* ButtonComponent = FindComponentByClass<UProgressionButtonComponent>();
	if (ClientProgression == nullptr || ButtonComponent == nullptr)
	{
		return;
	}

	// 0x14463fe20: the "TargetQuest" string of ButtonComponent's Luau property bag (+0x2D0)
	const FString TargetQuestString = A2PropertyBag::GetString(ButtonComponent, FName(TEXT("TargetQuest")));
	FGuid TargetQuest;
	if (FGuid::Parse(TargetQuestString, TargetQuest))
	{
		if (const FAARuntimeQuestState* QuestState = QuestProgression.CalculatedState.Find(TargetQuest))
		{
			OnLocalQuestUpdated(*QuestState);
		}
	}
}
