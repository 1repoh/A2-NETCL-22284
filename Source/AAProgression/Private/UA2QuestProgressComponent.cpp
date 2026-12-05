// @reconstructed
// NOTE: Done: GetProgressOnLocalClient (thunk 0x1446950b0, A2QuestProgressComponent.cpp:83), OnQuestProgressionUpdated (impl 0x14468d070),
// NOTE:   SetQuestID (inlined in thunk 0x144696980). Partial: GetProgressOnServerForPawn (invalid-pawn log done, A2QuestProgressComponent.cpp:91;
// NOTE:   server lookup TODO). Left: SetProgressFromLocalClient (impl 0x1446915a0), SetProgressFromServer (impl 0x144691710), BeginPlay 0x1446885b0,
// NOTE:   EndPlay 0x14468a350 (decomp in C:\RE\A2\decomp\virtuals\AAProgression__UA2QuestProgressComponent.c).
#include "UA2QuestProgressComponent.h"
#include "UClientProgression.h"
#include "UA2PlayerQuestComponent.h"
#include "UA2GlyphMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"

// native thunk 0x1446950b0
uint8 UA2QuestProgressComponent::GetProgressOnLocalClient() const
{
	if (GetWorld())
	{
		UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x1446849a0
		if (ClientProgression && ClientProgression->PlayerQuestComponent && ClientProgression->PlayerQuestComponent->IsInitialized)
		{
			for (const FA2QuestStorage& Quest : ClientProgression->PlayerQuestComponent->QuestProgression.Quests)
			{
				if (Quest.ID == QuestID)
				{
					return Quest.Progress;
				}
			}
		}
		UE_LOG(LogA2Progression, Warning, TEXT("UA2QuestProgressComponent::GetProgressOnLocalClient: Could not get quest progress."));
	}
	return 0;
}

// native thunk 0x1446951d0 (body inlined)
uint8 UA2QuestProgressComponent::GetProgressOnServerForPawn(APawn* Pawn) const
{
	// 0x144695240..0x144695253: Pawn null test + ObjectFlags RF_MirroredGarbage (0x40000000) = UE 5.4's inlined IsValid() exactly.
	if (!IsValid(Pawn))
	{
		// log record 0x14802ebe8, category 0x149C08A98 (LogA2Progression), verbosity Error
		UE_LOG(LogA2Progression, Error, TEXT("%s, %s cannot get progress, input pawn is invalid."), *GetNameSafe(GetOwner()), *GetNameSafe(this));
		return 0;
	}
	// TODO(ida 0x1446951d0): UServerProgression* Server = Pawn->GetWorld()->GetSubsystem<UServerProgression>(); if Server and its native
	//   TMap<APawn*, UA2PlayerQuestComponent*> at +0x260 (24-byte set elements, hash of the pointer) is non-empty, find Pawn; if the component is
	//   non-null, look QuestID up with 0x14468a540(component + 0x128) and return the found entry's byte at +0x10 (Progress). Otherwise 0.
	//   Needs the +0x260 map declared on UServerProgression.
	return 0;
}

// native thunk 0x144695c30, impl 0x14468d070
void UA2QuestProgressComponent::OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression)
{
	if (QuestProgression.CalculatedState.Contains(QuestID))
	{
		OnLocalQuestUpdated.Broadcast(QuestProgression.CalculatedState[QuestID]);
	}
}

// native thunk 0x144696540
void UA2QuestProgressComponent::SetProgressFromLocalClient(APawn* Pawn, const uint8 Progress) const
{
	// TODO(ida 0x1446915a0): out-of-line impl (identified by bin2 #4), not reconstructed.
}

// native thunk 0x144696760
void UA2QuestProgressComponent::SetProgressFromServer(APawn* Pawn, const uint8 Progress) const
{
	// TODO(ida 0x144691710): out-of-line impl (identified by bin2 #4), not reconstructed.
}

// native thunk 0x144696980 (body inlined)
void UA2QuestProgressComponent::SetQuestID(const FGuid& Guid)
{
	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		if (AActor* Owner = GetOwner())
		{
			if (UA2GlyphMeshComponent* Glyph = Owner->FindComponentByClass<UA2GlyphMeshComponent>()) // 0x143505790 + inlined Cast
			{
				ClientProgression->UnregisterGlyphMeshComponent(QuestID); // old ID
				ClientProgression->RegisterGlyphMeshComponent(Guid, Glyph);
			}
		}
		QuestID = Guid;
		if (const FAARuntimeQuestState* State = ClientProgression->QuestInstance.CalculatedState.Find(QuestID)) // +0x2E0
		{
			OnLocalQuestUpdated.Broadcast(*State);
		}
	}
}
