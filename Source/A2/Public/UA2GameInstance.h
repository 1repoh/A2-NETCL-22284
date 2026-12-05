// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/GameInstance.h"
#include "UObject/NoExportTypes.h"
#include "ConvexVolume.h"
#include "Engine/Scene.h"
#include "UA2GameInstance.generated.h"

class APawn;
class UA2DataAssetSubsystem;
class UDataTable;
class ULevelEditorConfiguration;
class UMaterialInterface;
class UStaticMesh;

// shipping size 0xCB0
UCLASS(Blueprintable, BlueprintType, Transient)
class A2_API UA2GameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	// Non-reflected members (shipping offsets)
	FDelegateHandle SessionSubsystemDelegateHandle; // shipping +0x1C0
	// 0x1453ec500 (name inferred): bound in Init to UA2SessionSubsystem::OnA2SessionJoinComplete via AddUObject. On success it
	// browses to the session's ConnectString (A2GameInstance.cpp:151).
	void HandleSessionJoinComplete(bool bWasSuccessful, const FA2SessionSearchResult& JoinedSession);
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> KeypadButtonMesh; // 0x01C8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInterface> KeypadButtonOffMaterial; // 0x01D0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInterface> KeypadButtonOnMaterial; // 0x01D8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UDataTable> CosmeticMeshMetadataTable; // 0x01E0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UDataTable> CosmeticMaterialMetadataTable; // 0x01E8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UDataTable> ItemCatalogMetadataTable; // 0x01F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<APawn> LevelEditorPawn; // 0x01F8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<ULevelEditorConfiguration> LevelEditorConfiguration; // 0x0200
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UA2DataAssetSubsystem> DataAssetSubsystem; // 0x0208

	UFUNCTION(BlueprintPure, Category="A2")
	float ComputeSphereScreenRadiusSquared(const FVector& SphereOrigin, const float SphereRadius) const; // thunk 0x1452e3260
	UFUNCTION(BlueprintPure, Category="A2")
	float ComputeSphereScreenSize(const FVector& SphereOrigin, const float SphereRadius) const; // thunk 0x1452e3350
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsLocationInViewFrustum(const FVector& Location) const; // thunk 0x1452e3cf0
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsSphereInViewFrustum(const FVector& Center, float Radius) const; // thunk 0x1452e3d90

	UA2GameInstance();

	virtual void Init() override;
	virtual void Shutdown() override;
	virtual void StartGameInstance() override;
	virtual TSubclassOf<AGameModeBase> OverrideGameModeClass(TSubclassOf<AGameModeBase> GameModeClass, const FString& MapName, const FString& Options, const FString& Portal) const override;
	virtual void ReturnToMainMenu() override;

	FConvexVolume ViewFrustum; // shipping +0x210 (local view frustum cache used by the IsXInViewFrustum helpers)
	FVector ViewOrigin = FVector::ZeroVector; // shipping +0x410
	// Unnamed non-reflected members initialised by the ctor (0x1453d7650); usage not identified yet, names are offsets.
	float UnknownFloat428 = 100.f; // shipping +0x428
	uint8 Pad_042C[0x4] = {};
	void* UnknownPtrs430[6] = {}; // shipping +0x430..+0x458 (zeroed)
	float UnknownFloat460 = 100.f; // shipping +0x460
	float UnknownFloat464 = 100.f; // shipping +0x464
	float UnknownFloat468 = 512.f; // shipping +0x468
	bool bUnknown46C = true; // shipping +0x46C
	uint8 Pad_046D[0x3] = {};
	int32 UnknownInt470 = 0; // shipping +0x470
	uint16 UnknownWord474 = 0; // shipping +0x474
	uint8 Pad_0476[0x2] = {};
	int32 UnknownInt478 = 0; // shipping +0x478
	float UnknownFloat47C = 2097152.f; // shipping +0x47C
	float UnknownFloat480 = -1.f; // shipping +0x480
	float UnknownFloat484 = 1.3333334f; // shipping +0x484 (4:3 aspect ratio)
	uint8 Pad_0488[0x4] = {};
	bool bUnknown48C = false; // shipping +0x48C
	uint8 Pad_048D[0x3] = {};
	uint8 bUnknownFlag490_0 : 1; // shipping +0x490 bit0 (ctor clears it)
	uint8 bUnknownFlag490_1 : 1; // shipping +0x490 bit1 (ctor sets it)
	uint8 Pad_0491[0x3] = {};
	bool bUnknown494 = false; // shipping +0x494
	uint8 Pad_0495[0x3] = {};
	int32 UnknownInt498 = 0; // shipping +0x498
	uint8 Pad_049C[0x4] = {};
	FPostProcessSettings UnknownPostProcessSettings; // shipping +0x4A0
	void* UnknownPtrB90 = nullptr; // shipping +0xB90
	void* UnknownPtrB98 = nullptr; // shipping +0xB98
	uint8 Pad_0BA0[0x60] = {};
	bool bUnknownC00 = false; // shipping +0xC00
	uint8 Pad_0C01[0xF] = {};
	FVector UnknownVectorC10 = FVector::ZeroVector; // shipping +0xC10
	uint8 Pad_0C28[0x8] = {};
	FMatrix ProjectionMatrix = FMatrix::Identity; // shipping +0xC30
};
