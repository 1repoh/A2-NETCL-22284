// @reconstructed
// NOTE: Done: GetProgressOnLocalClient (thunk 0x1446950b0, A2QuestProgressComponent.cpp:83), OnQuestProgressionUpdated (impl 0x14468d070),
// NOTE:   SetQuestID (inlined in thunk 0x144696980). Partial: GetProgressOnServerForPawn (invalid-pawn log done, A2QuestProgressComponent.cpp:91;
// NOTE:   server lookup done). Done: SetProgressFromLocalClient (impl 0x1446915a0). Done: SetProgressFromServer (impl 0x144691710). Left: BeginPlay 0x1446885b0,
// NOTE:   EndPlay 0x14468a350 (decomp in C:\RE\A2\decomp\virtuals\AAProgression__UA2QuestProgressComponent.c).
#include "UA2QuestProgressComponent.h"
#include "UClientProgression.h"
#include "UServerProgression.h"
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
	// 0x144695260..: Server = Pawn->GetWorld()->GetSubsystem<UServerProgression>(); PawnMapping (+0x260) probed only when non-empty; the
	// component's QuestProgression.Quests (+0x128) searched by ID (0x14468a540) and the entry's Progress (+0x10) returned. Otherwise 0.
	if (UServerProgression* Server = Pawn->GetWorld()->GetSubsystem<UServerProgression>())
	{
		if (const TObjectPtr<UA2PlayerQuestComponent>* Found = Server->PawnMapping.Find(Pawn))
		{
			if (const UA2PlayerQuestComponent* Component = *Found)
			{
				for (const FA2QuestStorage& Quest : Component->QuestProgression.Quests)
				{
					if (Quest.ID == QuestID)
					{
						return Quest.Progress;
					}
				}
			}
		}
	}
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

// native thunk 0x144696540, impl 0x1446915a0
void UA2QuestProgressComponent::SetProgressFromLocalClient(APawn* Pawn, const uint8 Progress) const
{
	if (IsValid(Pawn) && GetWorld() != nullptr) // null + RF_MirroredGarbage test, then the component's world (+0xA0 or 0x14371bbd0)
	{
		if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>()) // 0x1446849a0
		{
			// 0x144691070 = UClientProgression::SetProgress (PlayerQuestComponent->Server_SetProgress); 0 means DefaultProgress (+0xB8).
			ClientProgression->SetProgress(QuestID, Progress != 0 ? Progress : DefaultProgress);
		}
		return;
	}
	// log record 0x14808ED18 (line 178), LogA2Progression Error
	UE_LOG(LogA2Progression, Error, TEXT("%s, %s cannot set progress, input pawn or world is invalid."), *GetNameSafe(GetOwner()), *GetNameSafe(this));
}

// native thunk 0x144696760, impl 0x144691710
void UA2QuestProgressComponent::SetProgressFromServer(APawn* Pawn, const uint8 Progress) const
{
	if (IsValid(Pawn) && GetWorld() != nullptr)
	{
		if (UServerProgression* Server = GetWorld()->GetSubsystem<UServerProgression>()) // 0x144684aa0
		{
			Server->SetProgress(Pawn, QuestID, Progress != 0 ? Progress : DefaultProgress); // 0x1446910d0
		}
		return;
	}
	// log record 0x14802EC78, LogA2Progression Error
	UE_LOG(LogA2Progression, Error, TEXT("%s, %s cannot set progress, input pawn or world is invalid."), *GetNameSafe(GetOwner()), *GetNameSafe(this));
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

// ctor 0x144684f40 (shipping; UActorComponent() first)
UA2QuestProgressComponent::UA2QuestProgressComponent()
{
	PrimaryComponentTick.bCanEverTick = false;          // byte +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
	DefaultProgress = 0xFF; // +0xB8 = -1
}
