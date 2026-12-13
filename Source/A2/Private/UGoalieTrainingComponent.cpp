// @reconstructed
// NOTE: Done: all 10 UFUNCTIONs, ctor 0x1454993e0 (ictor 0x1453217d0) incl. the 45 HardcodedShotTargets (stack table recovered from
// NOTE:   the disassembly; the last Z = 90.0 from 0x147366fe8).
// NOTE: Also done: slot 195 0x1454b6430, slot 203 0x1454b4160, the default net var names; 199 0x145391110 and 202 0x1453a4110 are
// NOTE:   shared Super thunks.
// NOTE: Slot 118 (BeginPlay) / 119 (EndPlay) are shared jump thunks to the parent implementations, so they are not overridden here.
// NOTE: GetRelevantPawn/PlayerHasJoined: the last VerifiedTicketHolders entry of the slot's TicketManager, else Player.
#include "UGoalieTrainingComponent.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "AAxGameState.h"
#include "ADiscEntity.h"
#include "AModuleSlot.h"
#include "AObjectPoolingManager.h"
#include "ATicketManager.h"
#include "AVRPawn.h"
#include "Engine/World.h"

// 0x1454993e0 (ictor 0x1453217d0; ULuauBehavior default ctor 0x1446c0250)
UGoalieTrainingComponent::UGoalieTrainingComponent()
{
	HardcodedShotTargets = {
		FVector(200.0, 1495.0, 60.0),
		FVector(210.0, 1495.0, 120.0),
		FVector(220.0, 1495.0, 175.0),
		FVector(225.0, 1495.0, 195.0),
		FVector(150.0, 1495.0, 225.0),
		FVector(115.0, 1495.0, 240.0),
		FVector(65.0, 1495.0, 240.0),
		FVector(15.0, 1495.0, 240.0),
		FVector(-35.0, 1495.0, 240.0),
		FVector(-90.0, 1495.0, 240.0),
		FVector(-140.0, 1495.0, 240.0),
		FVector(-185.0, 1495.0, 205.0),
		FVector(-230.0, 1495.0, 185.0),
		FVector(-210.0, 1495.0, 120.0),
		FVector(-190.0, 1495.0, 55.0),
		FVector(-190.0, 1495.0, 55.0),
		FVector(-130.0, 1495.0, 55.0),
		FVector(-55.0, 1495.0, 55.0),
		FVector(5.0, 1495.0, 55.0),
		FVector(80.0, 1495.0, 55.0),
		FVector(140.0, 1495.0, 55.0),
		FVector(185.0, 1495.0, 55.0),
		FVector(185.0, 1495.0, 100.0),
		FVector(185.0, 1495.0, 170.0),
		FVector(185.0, 1495.0, 200.0),
		FVector(110.0, 1495.0, 200.0),
		FVector(45.0, 1495.0, 200.0),
		FVector(-30.0, 1495.0, 200.0),
		FVector(-95.0, 1495.0, 200.0),
		FVector(-145.0, 1495.0, 200.0),
		FVector(-190.0, 1495.0, 200.0),
		FVector(-190.0, 1495.0, 155.0),
		FVector(-130.0, 1495.0, 155.0),
		FVector(-70.0, 1495.0, 155.0),
		FVector(-15.0, 1495.0, 155.0),
		FVector(55.0, 1495.0, 155.0),
		FVector(120.0, 1495.0, 155.0),
		FVector(170.0, 1495.0, 155.0),
		FVector(170.0, 1495.0, 90.0),
		FVector(95.0, 1495.0, 90.0),
		FVector(30.0, 1495.0, 90.0),
		FVector(-25.0, 1495.0, 90.0),
		FVector(-80.0, 1495.0, 90.0),
		FVector(-130.0, 1495.0, 90.0),
		FVector(-185.0, 1495.0, 90.0),
	};

	bIsEnabled = false;
	GoalieDifficulty = -1;
	MostSavesOnEasy = -1;
	MostSavesOnMedium = -1;
	MostSavesOnHard = -1;
	MostSavesOnZen = -1;

	ComponentName = FString("goalieTraining"); // ULuauBehavior +0x360 (the Luau component type name)
	// the default net var names (ULuauBehavior +0x370)
	DefaultNetVarNames = {
		FName("default__goalieTrainingEnabled"), FName("default__goalieTrainingDifficulty"),
		FName("default__goalieTrainingMostSavesOnEasy"), FName("default__goalieTrainingMostSavesOnMedium"),
		FName("default__goalieTrainingMostSavesOnHard"), FName("default__goalieTrainingMostSavesOnZen"),
		FName("default__goalieTrainingHighScorePlayerEasy"), FName("default__goalieTrainingHighScorePlayerMedium"),
		FName("default__goalieTrainingHighScorePlayerHard"), FName("default__goalieTrainingHighScorePlayerZen") };
}

namespace
{
	AModuleSlot* FindOwningSlot(const UActorComponent* Component)
	{
		AActor* Owner = Component->GetOwner();
		if (Owner != nullptr && Owner->GetAttachParentActor() != nullptr)
		{
			return Cast<AModuleSlot>(Owner->GetAttachParentActor());
		}
		return nullptr;
	}

	// Last verified ticket holder of the slot, if it is an AVRPawn.
	AVRPawn* GetLastVerifiedPawn(AModuleSlot* Slot)
	{
		ATicketManager* TicketManager = Slot->TicketManager;
		if (TicketManager != nullptr && TicketManager->VerifiedTicketHolders.Num() != 0)
		{
			const TScriptInterface<ITicketHolder>& Holder = TicketManager->VerifiedTicketHolders.Last();
			if (Holder.GetObject() != nullptr && Holder.GetInterface() != nullptr)
			{
				return Cast<AVRPawn>(Holder.GetInterface()->_getUObject());
			}
		}
		return nullptr;
	}
}

// native thunk 0x145322940 (inlined)
void UGoalieTrainingComponent::EndBecausePlayerLeft()
{
	BlueprintEndBecausePlayerLeft.Broadcast();
}

// native thunk 0x145322b20, impl 0x1454afcf0
AVRPawn* UGoalieTrainingComponent::GetRelevantPawn()
{
	if (Slot == nullptr)
	{
		AActor* Owner = GetOwner();
		if (Owner != nullptr && Owner->GetAttachParentActor() != nullptr)
		{
			Slot = FindOwningSlot(this);
		}
	}
	if (Slot == nullptr || Slot->TicketManager == nullptr)
	{
		return nullptr;
	}
	if (AVRPawn* VerifiedPawn = GetLastVerifiedPawn(Slot))
	{
		return VerifiedPawn;
	}
	return Player;
}

// native thunk 0x145322b50, impl 0x1454b0280
void UGoalieTrainingComponent::GetSlot()
{
	AActor* Owner = GetOwner();
	if (Owner != nullptr && Owner->GetAttachParentActor() != nullptr)
	{
		Slot = FindOwningSlot(this);
	}
}

// native thunk 0x145322ba0, impl 0x1454b58c0
void UGoalieTrainingComponent::LuaDisable()
{
	SetGameDataBool(FName("goalieTrainingEnabled"), false); // +0x288, 0x14463FE20 + 0x1446443B0
}

// native thunk 0x145322bc0, impl 0x1454b5a00
void UGoalieTrainingComponent::LuaEnable()
{
	SetGameDataBool(FName("goalieTrainingEnabled"), true); // +0x288, 0x14463FE20 + 0x1446443B0
}

// native thunk 0x1453232b0, impl 0x1454bc3a0
void UGoalieTrainingComponent::PlayerHasJoined()
{
	if (Slot == nullptr)
	{
		AActor* Owner = GetOwner();
		if (Owner != nullptr && Owner->GetAttachParentActor() != nullptr)
		{
			Slot = FindOwningSlot(this);
		}
	}
	if (Slot == nullptr || Slot->TicketManager == nullptr)
	{
		Player = nullptr;
		return;
	}
	if (AVRPawn* VerifiedPawn = GetLastVerifiedPawn(Slot))
	{
		Player = VerifiedPawn;
	}
	// else: Player keeps its current value
}

// native thunk 0x1453234c0, impl 0x1454c0a30
ADiscEntity* UGoalieTrainingComponent::RequestTrainingBallAtLocation(const FVector& Location, const FVector& Rotation)
{
	AAxGameState* GameState = Cast<AAxGameState>(GetWorld()->GetGameState()); // 0x1453ea630
	AObjectPoolingManager* PoolingManager = GameState->ObjectPoolingManager;        // 0x141c12470 (no null check on the game state)
	if (PoolingManager == nullptr)
	{
		return nullptr;
	}

	USceneComponent* SlotRoot = ModuleSlot->GetRootComponent();
	const FTransform& SlotTransform = SlotRoot != nullptr ? SlotRoot->GetComponentTransform() : FTransform::Identity;
	const FRotator WorldRotation = (SlotTransform.GetRotation() * Rotation.Rotation().Quaternion()).Rotator();
	const FVector WorldLocation = SlotTransform.TransformPosition(Location);

	ADiscEntity* Ball = PoolingManager->RequestTrainingBallAtLocation(WorldLocation, WorldRotation);
	if (Ball == nullptr)
	{
		return nullptr;
	}
	Ball->ModuleSlot = ModuleSlot;
	return Ball;
}

// native thunk 0x145323940, impl 0x1454c46a0
void UGoalieTrainingComponent::SetDifficulty(int32 NewDifficulty)
{
	SetGameDataNumber(FName("goalieTrainingDifficulty"), (float)NewDifficulty); // 0x14463FE20 + 0x144643F30
}

// native thunk 0x1453239d0, impl 0x1454c70a0
void UGoalieTrainingComponent::SetMostSavesOnDifficulty(int32 Difficulty, int32 NewMostSaves, const FString& PlayerName)
{
	const TCHAR* MostSavesKey = nullptr;
	const TCHAR* HighScorePlayerKey = nullptr;
	switch (Difficulty)
	{
	case 1: MostSavesKey = TEXT("goalieTrainingMostSavesOnEasy");   HighScorePlayerKey = TEXT("goalieTrainingHighScorePlayerEasy");   break;
	case 2: MostSavesKey = TEXT("goalieTrainingMostSavesOnMedium"); HighScorePlayerKey = TEXT("goalieTrainingHighScorePlayerMedium"); break;
	case 3: MostSavesKey = TEXT("goalieTrainingMostSavesOnHard");   HighScorePlayerKey = TEXT("goalieTrainingHighScorePlayerHard");   break;
	case 4: MostSavesKey = TEXT("goalieTrainingMostSavesOnZen");    HighScorePlayerKey = TEXT("goalieTrainingHighScorePlayerZen");    break;
	default:
		UE_LOG(LogTemp, Warning, TEXT("UGoalieTrainingComponent::SetMostSavesOnDifficulty --- invalid difficulty argument"));
		return;
	}
	SetGameDataNumber(FName(MostSavesKey), (float)NewMostSaves); // +0x288, 0x144643F30
	SetGameDataString(FName(HighScorePlayerKey), PlayerName);      // 0x144644120
}

// native thunk 0x145323d90 (inlined)
void UGoalieTrainingComponent::SpawnNextBallOnServer()
{
	SpawnNextBall.Broadcast();
}

// Leaf node of a game-data field (record pool by PoolSelect, no IsSet check), as the slot bodies inline it.
static FNetworkedVariable* GoalieTrainingLeafNode(const TOptional<FNetVarRef>& Ref)
{
	const FNetVarId& Id = Ref.GetValue().Id;
	return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
}

// slot 195, 0x1454b6430 (no Super call). Reads every field first (each leaf optional released after its read), then: difficulty change ->
// BlueprintGoalieDifficultyChanged; enabled change -> BlueprintOnEnabled / BlueprintOnDisabled; best saves only ever rise; any record or
// record holder change -> BlueprintUpdateLeaderboard.
void UGoalieTrainingComponent::LuauSlot195_OnGameDataChanged()
{
	auto ReadBool = [this](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false); // +0x288, 0x14463fe20
		const bool Value = static_cast<FNetworkedBool*>(GoalieTrainingLeafNode(Ref))->Value;
		Ref.Reset();
		return Value;
	};
	auto ReadInt = [this](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false);
		const int32 Value = (int32)static_cast<FNetworkedNumber*>(GoalieTrainingLeafNode(Ref))->Value; // float, truncated
		Ref.Reset();
		return Value;
	};
	auto ReadString = [this](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false);
		FString Value = static_cast<FNetworkedString*>(GoalieTrainingLeafNode(Ref))->Value;
		Ref.Reset();
		return Value;
	};
	const bool bNewEnabled = ReadBool("goalieTrainingEnabled");
	const int32 NewDifficulty = ReadInt("goalieTrainingDifficulty");
	const int32 NewEasy = ReadInt("goalieTrainingMostSavesOnEasy");
	const int32 NewMedium = ReadInt("goalieTrainingMostSavesOnMedium");
	const int32 NewHard = ReadInt("goalieTrainingMostSavesOnHard");
	const int32 NewZen = ReadInt("goalieTrainingMostSavesOnZen");
	const FString NewEasyPlayer = ReadString("goalieTrainingHighScorePlayerEasy");
	const FString NewMediumPlayer = ReadString("goalieTrainingHighScorePlayerMedium");
	const FString NewHardPlayer = ReadString("goalieTrainingHighScorePlayerHard");
	const FString NewZenPlayer = ReadString("goalieTrainingHighScorePlayerZen");

	if (GoalieDifficulty != NewDifficulty) // +0x49C
	{
		GoalieDifficulty = NewDifficulty;
		BlueprintGoalieDifficultyChanged.Broadcast(); // +0x520
	}
	if (bIsEnabled != bNewEnabled) // +0x498
	{
		bIsEnabled = bNewEnabled;
		if (bNewEnabled)
		{
			BlueprintOnEnabled.Broadcast();  // +0x500
		}
		else
		{
			BlueprintOnDisabled.Broadcast(); // +0x4F0
		}
	}
	bool bLeaderboardChanged = false;
	auto RaiseRecord = [&bLeaderboardChanged](int32& Record, int32 NewValue)
	{
		if (Record < NewValue)
		{
			Record = NewValue;
			bLeaderboardChanged = true;
		}
	};
	RaiseRecord(MostSavesOnEasy, NewEasy);     // +0x4A0
	RaiseRecord(MostSavesOnMedium, NewMedium); // +0x4A4
	RaiseRecord(MostSavesOnHard, NewHard);     // +0x4A8
	RaiseRecord(MostSavesOnZen, NewZen);       // +0x4AC
	auto UpdateHolder = [&bLeaderboardChanged](FString& Holder, const FString& NewValue)
	{
		if (!Holder.Equals(NewValue, ESearchCase::CaseSensitive)) // inlined wide compare
		{
			Holder = NewValue;
			bLeaderboardChanged = true;
		}
	};
	UpdateHolder(HighScorePlayerEasy, NewEasyPlayer);     // +0x4B0
	UpdateHolder(HighScorePlayerMedium, NewMediumPlayer); // +0x4C0
	UpdateHolder(HighScorePlayerHard, NewHardPlayer);     // +0x4D0
	UpdateHolder(HighScorePlayerZen, NewZenPlayer);       // +0x4E0
	if (bLeaderboardChanged)
	{
		BlueprintUpdateLeaderboard.Broadcast(); // +0x530
	}
}

// slot 203, 0x1454b4160: Super (0x1446e56d0), then the "default__goalieTraining*" defaults: disabled, difficulty -1, no saves, holder "none".
void UGoalieTrainingComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot203_BuildDefaults(Defaults);
	auto AddNode = [Defaults](FNetworkedVariable* Node)
	{
		const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node));
		Defaults->ChildIndices.Add(Node->Name, Index);
	};
	auto AddNumber = [&AddNode](const char* Name, float Value)
	{
		FNetworkedNumber* Node = new FNetworkedNumber(FName(Name), Value); // Malloc 0x48, type 3
		NetVarTrackNumberAllocation(Node);
		AddNode(Node);
	};
	auto AddString = [&AddNode](const char* Name)
	{
		FNetworkedString* Node = new FNetworkedString(FName(Name), FString(TEXT("none"))); // Malloc 0x50, type 4
		NetVarTrackStringAllocation(Node);
		AddNode(Node);
	};
	FNetworkedBool* EnabledNode = new FNetworkedBool(FName("default__goalieTrainingEnabled"), false); // Malloc 0x40, type 2
	NetVarTrackBoolAllocation(EnabledNode);
	AddNode(EnabledNode);
	AddNumber("default__goalieTrainingDifficulty", -1.0f);
	AddNumber("default__goalieTrainingMostSavesOnEasy", 0.0f);
	AddString("default__goalieTrainingHighScorePlayerEasy");
	AddNumber("default__goalieTrainingMostSavesOnMedium", 0.0f);
	AddString("default__goalieTrainingHighScorePlayerMedium");
	AddNumber("default__goalieTrainingMostSavesOnHard", 0.0f);
	AddString("default__goalieTrainingHighScorePlayerHard");
	AddNumber("default__goalieTrainingMostSavesOnZen", 0.0f);
	AddString("default__goalieTrainingHighScorePlayerZen");
}
