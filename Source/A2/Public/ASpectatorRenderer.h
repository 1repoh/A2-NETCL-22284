// @wip ctor 0x145496b70 done (mc #47); BeginPlay/EndPlay/Tick overrides not declared yet
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "ASpectatorRenderer.generated.h"

class ASpectatorCameraManagerPawn;
class UA2EntityRenderer;
class USceneComponent;
class UTextRenderComponent;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ASpectatorRenderer : public AActor
{
	GENERATED_BODY()

public:
	// shipping ctor 0x145496b70 (ictor 0x145341780); default ctor (AActor::AActor() 0x1434ee930 called with `this` only)
	ASpectatorRenderer();

	UPROPERTY()
	TObjectPtr<ASpectatorCameraManagerPawn> SpectatorPawn; // 0x0298
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> HeadMesh; // 0x02A0
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextRenderComponent> NametagComponent; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UA2EntityRenderer> EntityRenderer; // 0x02B8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsLocalPlayer = false; // 0x02C0
	UPROPERTY()
	FString CurrentName; // 0x02C8

	// 0x14549e4d0: K2_SetActorLocationAndRotation(Data.position, Data.rotation, no sweep, no teleport). Name INFERRED.
	void SetSpectatorTransform(const FReplicatedTransformData& Data);
	// 0x1454c7350: name tag text = Name unless local / unchanged (case-insensitive vs CurrentName). Name INFERRED.
	void SetSpectatorName(const FString& Name);
};
