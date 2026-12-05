// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UA2Entity.h"
#include "UA2SpectatorEntity.generated.h"

class ASpectatorCameraManagerPawn;

// shipping size 0x138
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2SpectatorEntity : public UA2Entity
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FReplicatedTransformData LocalData; // 0x00D0
	UPROPERTY()
	TObjectPtr<ASpectatorCameraManagerPawn> Pawn; // 0x0100
	UPROPERTY(ReplicatedUsing=OnRep_Data)
	FReplicatedTransformData RepData; // 0x0108

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_Data(); // thunk 0x1452fff60
	UFUNCTION(Server, Unreliable)
	void Server_ApplyData(const FReplicatedTransformData& NewData); // thunk 0x1453000f0
};
