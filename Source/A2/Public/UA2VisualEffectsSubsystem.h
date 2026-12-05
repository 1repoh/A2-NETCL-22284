// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "HAL/CriticalSection.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2VisualEffectsSubsystem.generated.h"

class AActor;
class AVRPawn;
class UInstancedStaticMeshComponent;
class USceneComponent;

// shipping size 0x250
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2VisualEffectsSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TObjectPtr<AActor> Base; // 0x0040
	// Non-reflected (mc helper #13): guards every map below (ctor 0x145307d00 InitializeCriticalSection(+0x48), spin 4000).
	FCriticalSection CriticalSection; // +0x48 (0x28 bytes)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bDestroyUnusedInstancedStaticMeshComponents = false; // 0x0070
	UPROPERTY(Transient)
	TMap<FA2VisualEffectsMeshKey, TObjectPtr<UInstancedStaticMeshComponent>> InstancedStaticMeshComponents; // 0x0078
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bLogIsm = false; // 0x00C8
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> LocalVRPawn; // 0x00D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bShouldCreateSubsystem = false; // 0x00D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 EffectsQualityLevelRequiredForMeshEffects = 0; // 0x00DC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 MaximumNumberOfMeshEffectsPerType = 0; // 0x00E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MaximumRenderDistanceSquaredForMeshEffects = 0.f; // 0x00E4
	UPROPERTY(Transient)
	TMap<TObjectPtr<UInstancedStaticMeshComponent>, FA2VisualEffectsMeshPropertiesArray> MeshEffects; // 0x00E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bLogMeshEffects = false; // 0x0138
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 EffectsQualityLevelRequiredForSlideBraking = 0; // 0x013C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bLogSlideBraking = false; // 0x0140
	UPROPERTY(Transient)
	TMap<TObjectPtr<USceneComponent>, FA2VisualEffectsSlideBrakeProperties> SlideBrakingHands; // 0x0148
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 EffectsQualityLevelRequiredForSpeedLines = 0; // 0x0198
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bLogSpeedLines = false; // 0x019C
	UPROPERTY(Transient)
	TMap<TObjectPtr<AVRPawn>, FA2VisualEffectsSpeedLinesProperties> SpeedLines; // 0x01A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 EffectsQualityLevelRequiredForTrails = 0; // 0x01F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bLogTrails = false; // 0x01F4
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 MaximumNumberOfTrails = 0; // 0x01F8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MaximumRenderDistanceSquaredForTrails = 0.f; // 0x01FC
	UPROPERTY(Transient)
	TMap<TObjectPtr<USceneComponent>, FA2VisualEffectsTrailProperties> Trails; // 0x0200

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddMeshEffect(const FA2VisualEffectsMeshProperties& VisualEffectsMeshProperties); // thunk 0x145309d60
	UFUNCTION(BlueprintCallable, Category="A2")
	void AddTrailingComponent(USceneComponent* Component, const FA2VisualEffectsTrailProperties& VisualEffectsTrailProperties); // thunk 0x145309ea0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetComponentIsTrailing(USceneComponent* Component); // thunk 0x14530a0a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveTrailingComponent(USceneComponent* Component); // thunk 0x14530a8b0

	// ctor 0x145307d00 (inlined into InternalConstructor; parent default ctor 0x143f6ee90)
	UA2VisualEffectsSubsystem();

	// USubsystem / UWorldSubsystem
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override; // slot 87, 0x1454c9f10
	virtual void Deinitialize() override;                             // slot 89, 0x1454a6b80
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;           // slot 91, 0x1454ba930

	// FTickableGameObject (secondary vtable 0x1484c0bf8)
	virtual void Tick(float DeltaTime) override;          // slot 0, 0x1454cda70
	virtual bool IsTickable() const override;              // slot 2, 0x145309910
	virtual TStatId GetStatId() const override;            // slot 4, 0x140fb5b60

	// Non-UFUNCTION API (called by AVRPawn::BeginPlay 0x1454dee17 / AVRPawn::EndPlay 0x1454e8006)
	void AddSpeedLiningComponent(AVRPawn* Pawn, const FA2VisualEffectsSpeedLinesProperties& SpeedLinesProperties); // 0x14549da10
	void RemoveSpeedLiningComponent(AVRPawn* Pawn); // 0x1454c0110
	bool GetPawnIsSpeedLining(AVRPawn* Pawn);       // 0x1454b07e0

private:
	UInstancedStaticMeshComponent* CreateInstancedStaticMeshComponentIfNotExisting(const FA2VisualEffectsMeshKey& StaticMeshKey); // 0x1454af420
	void DestroyUnusedInstancedStaticMeshComponents(); // 0x1454a6e50
	void TickMeshEffects(float DeltaTime);  // 0x1454ce3e0
	void TickSlideBraking();                // 0x1454ce9b0
	void TickSpeedLines(float DeltaTime);   // 0x1454cf1e0
	void TickTrails(float DeltaTime);       // 0x1454cffc0
};
