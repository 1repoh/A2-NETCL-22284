// @reconstructed
// NOTE: bin1b: added ctor, engine overrides, new virtuals slots 325/326, SpawnTool and bPendingReset (+0x550).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SphereComponent.h"
#include "UA2ToolSpawnerComponent.generated.h"

class AA2ToolBase;

// shipping size 0x560
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2ToolSpawnerComponent : public USphereComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AA2ToolBase> ToolToSpawn; // 0x0548
	UPROPERTY(ReplicatedUsing=OnRep_SpawnedTool)
	TObjectPtr<AA2ToolBase> SpawnedTool; // 0x0558

	UA2ToolSpawnerComponent(); // shipping 0x145497e40 (ictor 0x1453020e0)

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // slot 62, 0x1454aefa0
	virtual void Activate(bool bReset = false) override; // slot 88, 0x14549d1a0
	virtual void Deactivate() override; // slot 89, 0x1454a6a90
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x1454aa1e0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1454cde50

	virtual bool IsPointInside(const FVector& Point) const; // slot 325, 0x1454b3d20 (name is a guess)
	virtual void ResetTool(); // slot 326, 0x1454c0ea0 (name is a guess)

	void SpawnTool(); // 0x1454ca690
	void CheckToolLeftSpawner(); // 0x1454a3730 (TickComponent helper; name is a guess)

	// Non-reflected (shipping offsets)
	bool bPendingReset = false; // +0x550

	UFUNCTION(Server, Reliable, WithValidation)
	void ServerResetTool(); // thunk 0x145304580
	UFUNCTION()
	void OnRep_SpawnedTool(); // thunk 0x145304110
	UFUNCTION(Client, Reliable)
	void ClientResetTool(); // thunk 0x145303620
};
