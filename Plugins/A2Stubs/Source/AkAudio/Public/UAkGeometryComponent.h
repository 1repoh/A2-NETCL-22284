// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkAcousticTextureSetComponent.h"
#include "UAkGeometryComponent.generated.h"

class AActor;
class UMaterialInterface;

// shipping size 0x3D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API UAkGeometryComponent : public UAkAcousticTextureSetComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	AkMeshType MeshType; // 0x0248
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 LOD = 0; // 0x024C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float WeldingThreshold = 0.f; // 0x0250
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TMap<TObjectPtr<UMaterialInterface>, FAkGeometrySurfaceOverride> StaticMeshSurfaceOverride; // 0x0258
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FAkGeometrySurfaceOverride CollisionMeshSurfaceOverride; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableDiffraction = false; // 0x02C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableDiffractionOnBoundaryEdges = false; // 0x02C1
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<AActor> AssociatedRoom; // 0x02C8
	UPROPERTY()
	FAkGeometryData GeometryData; // 0x02E0
	UPROPERTY()
	TMap<int32, double> SurfaceAreas; // 0x0330

	UFUNCTION(BlueprintCallable, Category="A2")
	void ConvertMesh(); // thunk 0x14524c170
	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveGeometry(); // thunk 0x14524c770
	UFUNCTION(BlueprintCallable, Category="A2")
	void SendGeometry(); // thunk 0x14524c790
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateGeometry(); // thunk 0x14524c7b0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
