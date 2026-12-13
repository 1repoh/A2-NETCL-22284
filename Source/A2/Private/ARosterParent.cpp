// @reconstructed
// NOTE: done: ctor, BeginPlay, EndPlay (Super only), OnOverlapBegin, OnOverlapEnd, RosterSetup, SetRoster.
// NOTE: ctor sets the bounds line thickness (10) and the roster widget cull distance (3000). SetRoster uses the local-pawn
// NOTE:   getter 0x1454ead60 (AVRPawn::GetLocalPlayer) and the pawn head location (+0xDB8), and invalidates the roster
// NOTE:   widget (layout and volatility, 0x1432f5140) before each text update.
#include "ARosterParent.h"
#include "Components/SphereComponent.h"
#include "AA2PresenceZone.h"
#include "AAxPlayerState.h"
#include "AVRPawn.h"
#include "URosterUI.h"
#include "UA2OnlineRosterSubsystem.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"

ARosterParent::ARosterParent()
{
	MapArea = TEXT("Space");
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp"));
	SetRootComponent(RootComponent);

	Bounds = CreateDefaultSubobject<UBoxComponent>(TEXT("TickBounds"));
	Bounds->SetupAttachment(RootComponent);
	Bounds->SetCollisionEnabled((ECollisionEnabled::Type)1);
	Bounds->ShapeColor = FColor::Red;
	Bounds->SetLineThickness(10.f); // UShapeComponent::SetLineThickness 0x1437ee970 (+0x534, then MarkRenderStateDirty)
	Bounds->SetCollisionProfileName(TEXT("OverlapOnlyPawn"), true);

	RosterUIComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("RosterUIComponent"));
	RosterUIComponent->SetupAttachment(RootComponent);
	RosterUIComponent->SetCullDistance(3000.f); // UPrimitiveComponent::SetCullDistance 0x1437a66a0
}

// shipping 0x145493420: World->GetSubsystem<UA2OnlineRosterSubsystem>() (World + 0x838 subsystem collection)
static UA2OnlineRosterSubsystem* GetRosterSubsystem(UWorld* World)
{
	return World->GetSubsystem<UA2OnlineRosterSubsystem>();
}

// vtable slot 114, shipping 0x1454a0b30
void ARosterParent::BeginPlay()
{
	Super::BeginPlay();

	Bounds->OnComponentBeginOverlap.AddDynamic(this, &ARosterParent::OnOverlapBegin);
	Bounds->OnComponentEndOverlap.AddDynamic(this, &ARosterParent::OnOverlapEnd);

	if (RosterUIComponent)
	{
		RosterUIParent = Cast<URosterUI>(RosterUIComponent->GetUserWidgetObject());
	}

	if (UA2OnlineRosterSubsystem* RosterSubsystem = GetRosterSubsystem(GetWorld()))
	{
		RosterSubsystem->UA2OnlineRosterUpdatedDelegate.AddUniqueDynamic(this, &ARosterParent::SetRoster);
	}

	// inlined RosterSetup()
	TArray<AActor*> PresenceZones;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AA2PresenceZone::StaticClass(), PresenceZones);
	for (AActor* Actor : PresenceZones)
	{
		AA2PresenceZone* Zone = Cast<AA2PresenceZone>(Actor);
		if (Zone && IsOverlappingActor(Zone))
		{
			MapArea = Zone->ZoneName;
		}
	}

	SetRoster();

	GetWorld()->GetTimerManager().SetTimer(RefreshTimerHandle, FTimerDelegate::CreateUObject(this, &ARosterParent::SetRoster), 5.0f, true, -1.0f);
}

void ARosterParent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// native thunk 0x1453399d0, impl 0x1454b8710
void ARosterParent::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || !OtherComp)
	{
		return;
	}
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (!Pawn)
	{
		return;
	}
	AVRPawn* VRPawn = Cast<AVRPawn>(OtherActor);
	if (VRPawn && OtherComp != VRPawn->rootCollision)
	{
		return;
	}
	if (!Pawn->IsLocallyControlled())
	{
		return;
	}
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	TimerManager.ClearTimer(RefreshTimerHandle);
	TimerManager.SetTimer(RefreshTimerHandle, FTimerDelegate::CreateUObject(this, &ARosterParent::SetRoster), 1.0f, true, -1.0f);
	SetRoster();
}

// native thunk 0x145339c30, impl 0x1454b8dd0
void ARosterParent::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherActor || !OtherComp)
	{
		return;
	}
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (!Pawn)
	{
		return;
	}
	AVRPawn* VRPawn = Cast<AVRPawn>(OtherActor);
	if (VRPawn && OtherComp != VRPawn->rootCollision)
	{
		return;
	}
	if (!Pawn->IsLocallyControlled())
	{
		return;
	}
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	TimerManager.ClearTimer(RefreshTimerHandle);
	TimerManager.SetTimer(RefreshTimerHandle, FTimerDelegate::CreateUObject(this, &ARosterParent::SetRoster), 5.0f, true, -1.0f);
}

// native thunk 0x14533a010, impl 0x1454c1700
void ARosterParent::RosterSetup()
{
	TArray<AActor*> PresenceZones;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AA2PresenceZone::StaticClass(), PresenceZones);
	for (AActor* Actor : PresenceZones)
	{
		AA2PresenceZone* Zone = Cast<AA2PresenceZone>(Actor);
		if (Zone && IsOverlappingActor(Zone))
		{
			MapArea = Zone->ZoneName;
		}
	}
}

// native thunk 0x14533a7e0, impl 0x1454c7fb0
void ARosterParent::SetRoster()
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()); // 0x1454ead60
	if (!LocalPawn)
	{
		return;
	}
	const FVector LocalViewLocation = LocalPawn->HeadLocation; // AVRPawn +0xDB8
	if (FVector::DistSquared(LocalViewLocation, GetActorLocation()) > 9000000.0)
	{
		return;
	}

	PlayerNames = FString("");
	ZoneNames = FString("");
	PlayerCount = 0;

	UA2OnlineRosterSubsystem* RosterSubsystem = GetRosterSubsystem(GetWorld());
	if (!RosterSubsystem || !RosterUIComponent)
	{
		return;
	}

	TMap<FString, FPlayerPresenceList> PlayersByPresence = RosterSubsystem->GetPlayersByPresence();
	TArray<FString> Presences;
	PlayersByPresence.GetKeys(Presences);
	for (const FString& Presence : Presences)
	{
		const FPlayerPresenceList* List = PlayersByPresence.Find(Presence);
		TArray<TObjectPtr<AAxPlayerState>> Players = List ? List->Players : TArray<TObjectPtr<AAxPlayerState>>();
		for (AAxPlayerState* PlayerState : Players)
		{
			if (PlayerState && PlayerState->GetPlayerName().Len() > 1)
			{
				PlayerNames.Append(PlayerState->GetPlayerName() + FString(TEXT("\n")));
				ZoneNames.Append(PlayerState->PresenceString + FString(TEXT("\n")));
				++PlayerCount;
			}
		}
	}

	RosterUIParent->InvalidateLayoutAndVolatility(); // 0x1432f5140(widget, 5)
	RosterUIParent->NameList->SetText(FText::FromString(FString(PlayerNames)));
	RosterUIParent->InvalidateLayoutAndVolatility(); // 0x1432f5140(widget, 5)
	RosterUIParent->LocationList->SetText(FText::FromString(FString(ZoneNames)));
	RosterUIParent->InvalidateLayoutAndVolatility(); // 0x1432f5140(widget, 5)
	RosterUIParent->PlayerCount->SetText(FText::FromString(FString("Drifters: ") + FString::FromInt(PlayerCount)));
	RosterUIComponent->RequestRenderUpdate();
}
