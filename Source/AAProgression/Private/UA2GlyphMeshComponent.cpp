// @reconstructed
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: Done: ctor (0x144684d40), BeginPlay (0x144688300), EndPlay (0x14468a2f0), OnLocalQuestUpdated (0x14468c760), SetQuestProgressComponent (inlined in thunk 0x144696b30), SetColors (inlined in 0x144690bf0).
// NOTE: Non-reflected FA2GlyphColors GlyphColors at +0x5E8 (state -> color mapping matches FA2GlyphColors field order). Material params: "GlyphTexture" (FName 0x149C08A90), "GlyphColor" (0x149C08A88).
// NOTE: Uses the new non-reflected UClientProgression::QuestEntries (TMap<FGuid, FAAQuestEntry>, shipping +0x150; 0x138-byte set elements, lookup 0x144684770).
// NOTE: Left: ctor SetCollisionProfileName(<engine FName global 0x149A00640>, true) not identified. BeginPlay's log uses a literal fallback when Owner is null (string not decoded; GetNameSafe used).
#include "UA2GlyphMeshComponent.h"
#include "UA2QuestProgressComponent.h"
#include "UClientProgression.h"
#include "Engine/World.h"
#include "Engine/CollisionProfile.h"
#include "GameFramework/Actor.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInstanceDynamic.h"

// LogA2Progression: shared category, declared in AAProgressionTypes.h

// 0x144684d40 (FObjectInitializer::Get() -> default ctor)
UA2GlyphMeshComponent::UA2GlyphMeshComponent()
{
	DynamicMaterial = nullptr;
	GlyphColors.ActiveColor = FLinearColor(0.0f, 0.5f, 1.0f, 1.0f);
	GlyphColors.ArchivedColor = FLinearColor(1.0f, 0.2f, 0.0f, 1.0f);
	GlyphColors.CompletedColor = FLinearColor(0.0f, 0.7f, 0.0f, 1.0f);
	GlyphColors.InactiveColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f); // +0x618 = xmmword 0x14735cb80 (all zero)
	GlyphColors.LockedColor = FLinearColor(0.5f, 0.5f, 0.5f, 1.0f);
	QuestProgressComponent = nullptr;

	SetGenerateOverlapEvents(false);
	// 0x143837590 = UPrimitiveComponent::SetCollisionProfileName; FName global 0x149A00640 = UCollisionProfile::NoCollision_ProfileName
	// (team memory: CustomCollisionProfileName 0x149a00638, +0x640 NoCollision).
	SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);
}

// slot 118 0x144688300
void UA2GlyphMeshComponent::BeginPlay()
{
	Super::BeginPlay();

	if (!IsVisible())
	{
		return;
	}

	if (!QuestProgressComponent)
	{
		AActor* Owner = GetOwner();
		if (Owner)
		{
			QuestProgressComponent = Owner->FindComponentByClass<UA2QuestProgressComponent>();
		}
		if (!QuestProgressComponent)
		{
			UE_LOG(LogA2Progression, Warning, TEXT("Failed to find quest progress component in actor %s. Cannot display glyphs."), *GetNameSafe(Owner));
			return;
		}
	}

	DynamicMaterial = CreateDynamicMaterialInstance(0);
	if (DynamicMaterial)
	{
		QuestProgressComponent->OnLocalQuestUpdated.AddDynamic(this, &UA2GlyphMeshComponent::OnLocalQuestUpdated);
	}

	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		ClientProgression->RegisterGlyphMeshComponent(QuestProgressComponent->QuestID, this);
	}
}

// slot 119 0x14468a2f0
void UA2GlyphMeshComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		if (QuestProgressComponent)
		{
			ClientProgression->UnregisterGlyphMeshComponent(QuestProgressComponent->QuestID);
		}
	}

	Super::EndPlay(EndPlayReason);
}

// native thunk 0x144695b90, impl 0x14468c760
void UA2GlyphMeshComponent::OnLocalQuestUpdated(const FAARuntimeQuestState& Quest)
{
	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>();
	if (!IsValid(ClientProgression))
	{
		UE_LOG(LogA2Progression, Error, TEXT("UA2GlyphMeshComponent::OnLocalQuestUpdated: failed to get client progression for %s."), *GetName());
		return;
	}

	if (const FAAQuestEntry* QuestEntry = ClientProgression->QuestEntries.Find(Quest.ID))
	{
		DynamicMaterial->SetTextureParameterValue(TEXT("GlyphTexture"), QuestEntry->Runtime_Glyph.Get());
	}

	FLinearColor Color;
	switch (Quest.State)
	{
	case EA2QuestState::Locked:    Color = GlyphColors.LockedColor; break;
	case EA2QuestState::Inactive:  Color = GlyphColors.InactiveColor; break;
	case EA2QuestState::Active:    Color = GlyphColors.ActiveColor; break;
	case EA2QuestState::Completed: Color = GlyphColors.CompletedColor; break;
	case EA2QuestState::Archived:  Color = GlyphColors.ArchivedColor; break;
	default: break; // shipping leaves the color uninitialized here
	}
	DynamicMaterial->SetVectorParameterValue(TEXT("GlyphColor"), Color);
}

// native thunk 0x144696b30 (body inlined in the thunk)
void UA2GlyphMeshComponent::SetQuestProgressComponent(UA2QuestProgressComponent* Component)
{
	QuestProgressComponent = Component;
}

// inlined in 0x144690bf0 (A2GlyphMeshComponent.cpp:82)
void UA2GlyphMeshComponent::SetColors(const FA2GlyphColors& Colors)
{
	GlyphColors = Colors;
	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>();
	if (ClientProgression && DynamicMaterial)
	{
		if (QuestProgressComponent && QuestProgressComponent->QuestID.IsValid())
		{
			OnLocalQuestUpdated(ClientProgression->GetQuestState(ClientProgression->QuestInstance, QuestProgressComponent->QuestID)); // 0x14468af00
		}
		else
		{
			UE_LOG(LogA2Progression, Warning, TEXT("UA2GlyphMeshComponent::SetColors: cannot update local quest on %s, %s, quest progress component or ID invalid."),
				*GetNameSafe(GetOwner()), *GetName());
		}
	}
}
