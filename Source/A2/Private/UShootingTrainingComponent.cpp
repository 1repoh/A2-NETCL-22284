// @reconstructed
// NOTE: Done: all 10 native UFUNCTIONs. GetRelevantPawn 0x1454afe00, GetSlot 0x1454b02f0, PlayerHasJoined 0x1454bc4d0,
// NOTE: RequestTrainingBallAtLocation 0x1454c0a30, SetMostGoalsOnDifficulty 0x1454c6df0 (log message/branches),
// NOTE: EndBecausePlayerLeft 0x1454a9b90 (= BlueprintEndBecausePlayerLeft.Broadcast()), SpawnNextBallOnServer (inline SpawnNextBall.Broadcast()).
// NOTE: The gameData (+0x288) writes use ULuauBehavior::SetGameDataNumber / SetGameDataString (0x14463fe20 + 0x144643f30 / 0x144644120).
// NOTE: Findings: 0x1435045b0 = AActor::GetAttachParentActor; 0x1410a23a0 = FVector::Rotation; 0x141c12470 = AAxGameState ObjectPoolingManager getter.
// NOTE: Original source: A2/Private/Training/ShootingTrainingComponent.cpp.
#include "UShootingTrainingComponent.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "ADiscEntity.h"
#include "AObjectPoolingManager.h"
#include "AAxGameState.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "UTicketHolder.h"
#include "AVRPawn.h"
#include "Engine/World.h"

// native thunk 0x14533d970
// impl 0x1454a9b90
void UShootingTrainingComponent::EndBecausePlayerLeft()
{
	BlueprintEndBecausePlayerLeft.Broadcast();
}

// native thunk 0x14533db40
// impl 0x1454afe00
AVRPawn* UShootingTrainingComponent::GetRelevantPawn()
{
	if (!Slot)
	{
		GetSlot();
	}
	if (!Slot || !Slot->TicketManager)
	{
		return nullptr;
	}
	const TArray<TScriptInterface<ITicketHolder>>& Holders = Slot->TicketManager->VerifiedTicketHolders;
	if (Holders.Num() != 0)
	{
		const TScriptInterface<ITicketHolder>& LastHolder = Holders.Last();
		if (LastHolder.GetObject() && LastHolder.GetInterface())
		{
			if (AVRPawn* Pawn = Cast<AVRPawn>(LastHolder.GetInterface()->_getUObject()))
			{
				return Pawn;
			}
		}
	}
	return Player;
}

// native thunk 0x14533db90
// impl 0x1454b02f0
void UShootingTrainingComponent::GetSlot()
{
	AActor* Owner = GetOwner();
	if (Owner && Owner->GetAttachParentActor())
	{
		Slot = Cast<AModuleSlot>(Owner->GetAttachParentActor());
	}
}

// native thunk 0x14533e300
// impl 0x1454b5960
void UShootingTrainingComponent::LuaDisable()
{
	SetGameDataBool(FName("shootingTrainingEnabled"), false); // +0x288, 0x14463fe20 + 0x1446443b0
}

// native thunk 0x14533e320
// impl 0x1454b5aa0
void UShootingTrainingComponent::LuaEnable()
{
	SetGameDataBool(FName("shootingTrainingEnabled"), true); // +0x288, 0x14463fe20 + 0x1446443b0
}

// native thunk 0x14533e340
// impl 0x1454bc4d0
void UShootingTrainingComponent::PlayerHasJoined()
{
	if (!Slot)
	{
		GetSlot();
	}
	if (!Slot || !Slot->TicketManager)
	{
		Player = nullptr;
		return;
	}
	const TArray<TScriptInterface<ITicketHolder>>& Holders = Slot->TicketManager->VerifiedTicketHolders;
	if (Holders.Num() != 0)
	{
		const TScriptInterface<ITicketHolder>& LastHolder = Holders.Last();
		if (LastHolder.GetObject() && LastHolder.GetInterface())
		{
			if (AVRPawn* Pawn = Cast<AVRPawn>(LastHolder.GetInterface()->_getUObject()))
			{
				Player = Pawn;
				return;
			}
		}
	}
	// Shipping keeps the current Player otherwise.
}

// native thunk 0x1453234c0
// impl 0x1454c0a30
ADiscEntity* UShootingTrainingComponent::RequestTrainingBallAtLocation(const FVector& Location, const FVector& Rotation)
{
	AAxGameState* GameState = GetWorld() ? Cast<AAxGameState>(GetWorld()->GetGameState()) : nullptr;
	AObjectPoolingManager* PoolingManager = GameState ? GameState->ObjectPoolingManager.Get() : nullptr;
	if (!PoolingManager)
	{
		return nullptr;
	}
	USceneComponent* SlotRoot = ModuleSlot->GetRootComponent();
	const FTransform SlotTransform = SlotRoot ? SlotRoot->GetComponentTransform() : FTransform::Identity;
	const FRotator WorldRotation = (SlotTransform.GetRotation() * Rotation.Rotation().Quaternion()).Rotator();
	const FVector WorldLocation = SlotTransform.TransformPosition(Location);
	ADiscEntity* Ball = PoolingManager->RequestTrainingBallAtLocation(WorldLocation, WorldRotation);
	if (!Ball)
	{
		return nullptr;
	}
	Ball->ModuleSlot = ModuleSlot;
	return Ball;
}

// native thunk 0x14533efe0
// impl 0x1454c4760
void UShootingTrainingComponent::SetDifficulty(int32 NewDifficulty)
{
	SetGameDataNumber(FName("shootingTrainingDifficulty"), (float)NewDifficulty); // 0x14463fe20 + 0x144643f30
}

// native thunk 0x14533fb10
// impl 0x1454c6df0
void UShootingTrainingComponent::SetMostGoalsOnDifficulty(int32 Difficulty, int32 NewMostGoals, const FString& PlayerName)
{
	const TCHAR* MostGoalsField = nullptr;
	const TCHAR* HighScorePlayerField = nullptr;
	switch (Difficulty)
	{
	case 1:
		MostGoalsField = TEXT("shootingTrainingMostGoalsOnEasy");
		HighScorePlayerField = TEXT("shootingTrainingHighScorePlayerEasy");
		break;
	case 2:
		MostGoalsField = TEXT("shootingTrainingMostGoalsOnMedium");
		HighScorePlayerField = TEXT("shootingTrainingHighScorePlayerMedium");
		break;
	case 3:
		MostGoalsField = TEXT("shootingTrainingMostGoalsOnHard");
		HighScorePlayerField = TEXT("shootingTrainingHighScorePlayerHard");
		break;
	case 4:
		MostGoalsField = TEXT("shootingTrainingMostGoalsOnZen");
		HighScorePlayerField = TEXT("shootingTrainingHighScorePlayerZen");
		break;
	default:
		UE_LOG(LogTemp, Warning, TEXT("UShootingTrainingComponent::SetMostGoalsOnDifficulty --- invalid difficulty argument"));
		return;
	}
	SetGameDataNumber(FName(MostGoalsField), (float)NewMostGoals); // +0x288, 0x14463fe20 + 0x144643f30
	SetGameDataString(FName(HighScorePlayerField), PlayerName);  // 0x144644120
}

// native thunk 0x14533ff20 (body inlined in the thunk)
void UShootingTrainingComponent::SpawnNextBallOnServer()
{
	SpawnNextBall.Broadcast();
}

// Leaf node of a game-data field (record pool by PoolSelect, no IsSet check), as the slot bodies inline it.
static FNetworkedVariable* ShootingTrainingLeafNode(const TOptional<FNetVarRef>& Ref)
{
	const FNetVarId& Id = Ref.GetValue().Id;
	return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
}

// slot 195, 0x1454b6c90 (no Super call). Reads every field first (each leaf optional released after its read), then: difficulty change ->
// BlueprintShootingDifficultyChanged; enabled change -> BlueprintOnEnabled / BlueprintOnDisabled; best goal counts only ever rise; any record or
// record holder change -> BlueprintUpdateLeaderboard.
void UShootingTrainingComponent::LuauSlot195_OnGameDataChanged()
{
	auto ReadBool = [this](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false); // +0x288, 0x14463fe20
		const bool Value = static_cast<FNetworkedBool*>(ShootingTrainingLeafNode(Ref))->Value;
		Ref.Reset();
		return Value;
	};
	auto ReadInt = [this](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false);
		const int32 Value = (int32)static_cast<FNetworkedNumber*>(ShootingTrainingLeafNode(Ref))->Value; // float, truncated
		Ref.Reset();
		return Value;
	};
	auto ReadString = [this](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false);
		FString Value = static_cast<FNetworkedString*>(ShootingTrainingLeafNode(Ref))->Value;
		Ref.Reset();
		return Value;
	};
	const bool bNewEnabled = ReadBool("shootingTrainingEnabled");
	const int32 NewDifficulty = ReadInt("shootingTrainingDifficulty");
	const int32 NewEasy = ReadInt("shootingTrainingMostGoalsOnEasy");
	const int32 NewMedium = ReadInt("shootingTrainingMostGoalsOnMedium");
	const int32 NewHard = ReadInt("shootingTrainingMostGoalsOnHard");
	const int32 NewZen = ReadInt("shootingTrainingMostGoalsOnZen");
	const FString NewEasyPlayer = ReadString("shootingTrainingHighScorePlayerEasy");
	const FString NewMediumPlayer = ReadString("shootingTrainingHighScorePlayerMedium");
	const FString NewHardPlayer = ReadString("shootingTrainingHighScorePlayerHard");
	const FString NewZenPlayer = ReadString("shootingTrainingHighScorePlayerZen");

	if (ShootingDifficulty != NewDifficulty) // +0x47C
	{
		ShootingDifficulty = NewDifficulty;
		BlueprintShootingDifficultyChanged.Broadcast(); // +0x500
	}
	if (bIsEnabled != bNewEnabled) // +0x478
	{
		bIsEnabled = bNewEnabled;
		if (bNewEnabled)
		{
			BlueprintOnEnabled.Broadcast();  // +0x4E0
		}
		else
		{
			BlueprintOnDisabled.Broadcast(); // +0x4D0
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
	RaiseRecord(MostGoalsOnEasy, NewEasy);     // +0x480
	RaiseRecord(MostGoalsOnMedium, NewMedium); // +0x484
	RaiseRecord(MostGoalsOnHard, NewHard);     // +0x488
	RaiseRecord(MostGoalsOnZen, NewZen);       // +0x48C
	auto UpdateHolder = [&bLeaderboardChanged](FString& Holder, const FString& NewValue)
	{
		if (!Holder.Equals(NewValue, ESearchCase::CaseSensitive)) // inlined wide compare
		{
			Holder = NewValue;
			bLeaderboardChanged = true;
		}
	};
	UpdateHolder(HighScorePlayerEasy, NewEasyPlayer);     // +0x490
	UpdateHolder(HighScorePlayerMedium, NewMediumPlayer); // +0x4A0
	UpdateHolder(HighScorePlayerHard, NewHardPlayer);     // +0x4B0
	UpdateHolder(HighScorePlayerZen, NewZenPlayer);       // +0x4C0
	if (bLeaderboardChanged)
	{
		BlueprintUpdateLeaderboard.Broadcast(); // +0x510
	}
}

// slot 203, 0x1454b49f0: Super (0x1446e56d0), then the "default__shootingTraining*" defaults: disabled, difficulty -1, no saves, holder "none".
void UShootingTrainingComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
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
	FNetworkedBool* EnabledNode = new FNetworkedBool(FName("shootingTrainingEnabled") /* no default__ prefix in shipping */, false); // Malloc 0x40, type 2
	NetVarTrackBoolAllocation(EnabledNode);
	AddNode(EnabledNode);
	AddNumber("shootingTrainingDifficulty" /* no default__ prefix in shipping */, -1.0f);
	AddNumber("default__shootingTrainingMostGoalsOnEasy", 0.0f);
	AddString("default__shootingTrainingHighScorePlayerEasy");
	AddNumber("default__shootingTrainingMostGoalsOnMedium", 0.0f);
	AddString("default__shootingTrainingHighScorePlayerMedium");
	AddNumber("default__shootingTrainingMostGoalsOnHard", 0.0f);
	AddString("default__shootingTrainingHighScorePlayerHard");
	AddNumber("default__shootingTrainingMostGoalsOnZen", 0.0f);
	AddString("default__shootingTrainingHighScorePlayerZen");
}

// ctor 0x145499f10 (shipping; ULuauBehavior() 0x1446c0250 first)
UShootingTrainingComponent::UShootingTrainingComponent()
{
	ComponentName = FString("shootingTraining"); // +0x360
	ShootingDifficulty = -1; // +0x47C
	MostGoalsOnEasy = -1;    // +0x480
	MostGoalsOnMedium = -1;  // +0x484
	MostGoalsOnHard = -1;    // +0x488
	MostGoalsOnZen = -1;     // +0x48C
	DefaultNetVarNames = { FName("shootingTrainingEnabled"), FName("shootingTrainingDifficulty"),
		FName("default__shootingTrainingMostGoalsOnEasy"), FName("default__shootingTrainingMostGoalsOnMedium"),
		FName("default__shootingTrainingMostGoalsOnHard"), FName("default__shootingTrainingMostGoalsOnZen"),
		FName("default__shootingTrainingHighScorePlayerEasy"), FName("default__shootingTrainingHighScorePlayerMedium"),
		FName("default__shootingTrainingHighScorePlayerHard"), FName("default__shootingTrainingHighScorePlayerZen") }; // +0x370
}
