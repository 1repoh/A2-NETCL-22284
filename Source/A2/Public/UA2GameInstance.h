// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/GameInstance.h"
#include "UObject/NoExportTypes.h"
#include "ConvexVolume.h"
#include "Engine/Scene.h"
#include "Camera/CameraTypes.h"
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
	float UnknownFloat428 = 90.f; // shipping +0x428 (ctor 0x1453d7650 stores 90.0f)
	uint8 Pad_042C[0x4] = {};
	// shipping +0x430..+0xC28: the local player camera manager's cached view (APlayerCameraManager::GetCameraCacheView, vtable +0x750),
	// copied every frame by 0x1453e1c10 from UA2GameViewportClient::FinalizeViews. Layout matches FMinimalViewInfo exactly (Location +0x430,
	// Rotation +0x448, FOV +0x460, OrthoWidth +0x468, AspectRatio +0x484, the bitfield +0x490, PostProcessSettings +0x4A0, OffCenterProjectionOffset
	// +0xB90, PreviousViewTransform +0xBA0 (set flag +0xC00), CameraToViewTarget +0xC10). Name INFERRED.
	FMinimalViewInfo CachedCameraView;
	// 0x1453e1c10: CachedCameraView = View (field-wise copy). Name INFERRED.
	void CacheCameraView(const FMinimalViewInfo& View);
	FMatrix ProjectionMatrix = FMatrix::Identity; // shipping +0xC30
};
