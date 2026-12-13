// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LuauTypes.h"
#include "UnrealLuaBridge/LuauBridgeTypeData.h"
#include "UUnrealLuaBridgeDataAsset.generated.h"


// shipping size 0x188
UCLASS(Blueprintable, BlueprintType)
class LUAU_API UUnrealLuaBridgeDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<uint8> Data; // 0x0030

	// UObject interface (vftable 0x148014540; slot 20 PostLoad is inherited from UPrimaryDataAsset, not overridden)
	virtual void Serialize(FArchive& Ar) override; // slot 26, 0x14461fe60
	virtual void Serialize(FStructuredArchive::FRecord Record) override; // slot 25, 0x14461ffe0
	virtual FPrimaryAssetId GetPrimaryAssetId() const override; // slot 58, 0x144610280

	// Non-reflected: the Luau bridge type registry decoded from Data on load (value 0x140 B at +0x40, bIsSet +0x180;
	// ctor 0x1445d7da0 clears only bIsSet, implicit dtor resets it via 0x14461c210). Serialized by
	// TOptional<FLuauBridgeTypeData>::Serialize 0x14461f930.
	TOptional<FLuauBridgeTypeData> BridgeTypeData; // shipping +0x40
};
