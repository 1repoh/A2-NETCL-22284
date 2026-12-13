// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: done: ctor 0x1453d4950, BeginPlay 0x1453dce30, EndPlay 0x1453e80e0, SetPlayerSortingType (impl 0x1453f5770),
// NOTE:   OnPlayerStartedInteracting override (slot 228, 0x1453f7cf0 = parent body inlined + player-list refresh).
// NOTE: also done: RefreshPlayerEntries 0x145404cb0, LoadCredits 0x1453eec90, the FGameModeEvents post-login / logout bindings (handler 0x1453efd00).
// NOTE: findings: 0x149a00638 = UCollisionProfile::CustomCollisionProfileName ("Custom"), 0x149a00640 = NoCollision,
// NOTE:   0x149a00658 = BlockAllDynamic, 0x149a00660 = Pawn (from their static initialisers).
#include "AA2SettingsAndSafetyKioskActor.h"
#include "AVRPawn.h"
#include "AAxPlayerState.h"
#include "Algo/Sort.h"
#include "Dom/JsonObject.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameStateBase.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/CollisionProfile.h"

// ctor 0x1453d4950
AA2SettingsAndSafetyKioskActor::AA2SettingsAndSafetyKioskActor()
{
	KeyboardWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("KeyboardWidget"));
	KeyboardWidgetComponent->SetupAttachment(RootComponent);
	KeyboardWidgetComponent->SetTickMode(ETickMode::Disabled);
	KeyboardWidgetComponent->SetManuallyRedraw(true);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->SetGenerateOverlapEvents(false);
	StaticMeshComponent->SetCollisionProfileName(UCollisionProfile::CustomCollisionProfileName, true);

	NameToPlayerSortTypes = {
		{ FName(TEXT("Alphabetic")), EA2SettingsAndSafetyPlayerSortType::Alphabetic },
		{ FName(TEXT("Proximity")), EA2SettingsAndSafetyPlayerSortType::Proximity },
	};
}

// slot 114, 0x1453dce30
void AA2SettingsAndSafetyKioskActor::BeginPlay()
{
	Super::BeginPlay();

	KeyboardWidgetComponent->SetVisibility(false, true);

	// FGameModeEvents::GameModePostLoginEvent (0x149545950) / GameModeLogoutEvent (0x149545968), both bound to 0x1453efd00 (AddUObject 0x143900890)
	SettingsDelegateHandleA = FGameModeEvents::GameModePostLoginEvent.AddWeakLambda(this, [this](AGameModeBase* GameMode, APlayerController* NewPlayer)
	{
		HandleGameModePlayerChanged(GameMode, NewPlayer); // same handler as the logout binding
	});
	SettingsDelegateHandleB = FGameModeEvents::GameModeLogoutEvent.AddUObject(this, &AA2SettingsAndSafetyKioskActor::HandleGameModePlayerChanged);
	LoadCredits(); // 0x1453eec90

	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		LocalPawn->OnSettingsAndSafetyUpdated.AddDynamic(this, &AA2SettingsAndSafetyKioskActor::OnSettingsAndSafetyUpdated);
	}
}

// slot 115, 0x1453e80e0
void AA2SettingsAndSafetyKioskActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (SettingsDelegateHandleA.IsValid()) // +0x2D8
	{
		FGameModeEvents::GameModePostLoginEvent.Remove(SettingsDelegateHandleA); // 0x140fed760
	}
	if (SettingsDelegateHandleB.IsValid()) // +0x2E0
	{
		FGameModeEvents::GameModeLogoutEvent.Remove(SettingsDelegateHandleB);
	}

	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		LocalPawn->OnSettingsAndSafetyUpdated.RemoveDynamic(this, &AA2SettingsAndSafetyKioskActor::OnSettingsAndSafetyUpdated);
	}
}

// slot 228, 0x1453f7cf0
void AA2SettingsAndSafetyKioskActor::OnPlayerStartedInteracting()
{
	Super::OnPlayerStartedInteracting();
	RefreshPlayerEntries();
}

// 0x145404cb0
void AA2SettingsAndSafetyKioskActor::RefreshPlayerEntries()
{
	if (GetWorld() == nullptr || GetWorld()->GetGameState() == nullptr) // World +0x160
	{
		return;
	}
	TArray<FA2SettingsAndSafetyPlayerEntry> Entries;
	for (APlayerState* PlayerState : GetWorld()->GetGameState()->PlayerArray) // +0x2B0
	{
		AVRPawn* Pawn = Cast<AVRPawn>(PlayerState->GetPawn()); // PlayerState +0x310
		if (Pawn == nullptr || !IsValid(Pawn) || Pawn->IsLocallyControlled())
		{
			continue;
		}
		const FString PlayerName = PlayerState->GetPlayerName();
		if (!PlayerName.IsEmpty())
		{
			FA2SettingsAndSafetyPlayerEntry& Entry = Entries.AddDefaulted_GetRef(); // flags 0
			Entry.Name = PlayerName;
			Entry.Pawn = Pawn;
		}
	}
	if (PlayerSortType == EA2SettingsAndSafetyPlayerSortType::Alphabetic) // +0x338 == 0: case-insensitive names (0x1453d1ac0)
	{
		Algo::Sort(Entries, [](const FA2SettingsAndSafetyPlayerEntry& A, const FA2SettingsAndSafetyPlayerEntry& B)
		{
			return FCString::Stricmp(*A.Name, *B.Name) < 0;
		});
	}
	else if (PlayerSortType == EA2SettingsAndSafetyPlayerSortType::Proximity)
	{
		if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
		{
			const FVector LocalLocation = LocalPawn->GetRootComponent() != nullptr ? LocalPawn->GetRootComponent()->GetComponentLocation() : FVector::ZeroVector;
			// 0x1453d1df0 with predicate 0x1453db240: B's distance is compared against A's squared distance (as in shipping)
			Algo::Sort(Entries, [LocalLocation](const FA2SettingsAndSafetyPlayerEntry& A, const FA2SettingsAndSafetyPlayerEntry& B)
			{
				const USceneComponent* RootA = A.Pawn->GetRootComponent();
				const USceneComponent* RootB = B.Pawn->GetRootComponent();
				const FVector LocationA = RootA != nullptr ? RootA->GetComponentLocation() : FVector::ZeroVector;
				const FVector LocationB = RootB != nullptr ? RootB->GetComponentLocation() : FVector::ZeroVector;
				return FVector::Dist(LocalLocation, LocationB) > FVector::DistSquared(LocalLocation, LocationA);
			});
		}
	}
	UpdatePlayerEntries(Entries); // 0x14535e560
}


// 0x1453efd00
void AA2SettingsAndSafetyKioskActor::HandleGameModePlayerChanged(AGameModeBase* GameMode, AController* Controller)
{
	const AAxPlayerState* PlayerState = Controller != nullptr ? Cast<AAxPlayerState>(Controller->PlayerState) : nullptr; // controller +0x2A0
	if (PlayerState != nullptr && !PlayerState->GetPlayerName().IsEmpty())
	{
		RefreshPlayerEntries(); // 0x145404cb0
	}
}

// 0x1453eec90
void AA2SettingsAndSafetyKioskActor::LoadCredits()
{
	const FString CreditsPath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Temporary"), TEXT("credits.json"));
	FString CreditsJson;
	if (!FFileHelper::LoadFileToString(CreditsJson, *CreditsPath))
	{
		UE_LOG(LogTemp, Error, TEXT("AA2SettingsAndSafetyKioskActor::LoadCredits: Failed to load file %s to string."), *CreditsPath);
		return;
	}
	TSharedPtr<FJsonObject> Credits = MakeShared<FJsonObject>();
	if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(CreditsJson), Credits))
	{
		UE_LOG(LogTemp, Error, TEXT("AA2SettingsAndSafetyKioskActor::LoadCredits: Failed to deserialize credits. %s"), *CreditsJson);
		return;
	}
	// one line per entry of the top-level object: "Preferred Name" when set, else "Name"
	FString Names;
	for (const TPair<FString, TSharedPtr<FJsonValue>>& Pair : Credits->Values)
	{
		const TSharedPtr<FJsonObject> Entry = Pair.Value->AsObject();
		FString Name;
		FString PreferredName;
		Entry->TryGetStringField(TEXT("Name"), Name);
		Entry->TryGetStringField(TEXT("Preferred Name"), PreferredName);
		Names += (PreferredName.Len() > 0 ? PreferredName : Name) + TEXT("\n");
	}
	UpdateCredits(Names); // 0x14535e4b0
}

// native thunk 0x1453002c0, impl 0x1453f5770
void AA2SettingsAndSafetyKioskActor::SetPlayerSortingType(const EA2SettingsAndSafetyPlayerSortType Type)
{
	PlayerSortType = Type;
	RefreshPlayerEntries();
}
