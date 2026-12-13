// @reconstructed (header) Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "PixelFormat.h"
#include "UObject/NoExportTypes.h"
#include "A2InstancedRenderingTypes.generated.h"

class USkeletalMesh;
class UStaticMesh;
class UTexture2D;
struct FA2InstancedTextureUpload;

// size 0x18
// A transient float texture that carries per-instance material data to the instanced vertex factories ("MaterialInstanceDataTexture").
USTRUCT(BlueprintType)
struct A2INSTANCEDRENDERING_API FA2InstancedMeshMaterialInfo
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UTexture2D> MaterialTexture; // 0x0000

	// Non-reflected members; defaults from the inlined ctor (UA2InstancedSkinningMeshComponent ctor 0x1451e9500, TArray::SetNum in 0x1451f00d0).
	EPixelFormat PixelFormat = PF_A32B32G32R32F;                        // +0x08
	int32 Width = 2;                                                    // +0x0C (texels)
	int32 Height = 2;                                                   // +0x10
	int32 BytesPerPixel = GPixelFormats[PF_A32B32G32R32F].BlockBytes; // +0x14 (shipping reads dword_1494C2298 = GPixelFormats[1].BlockBytes)

	// 0x1451efda0: creates the transient texture (InRowBytes / BytesPerPixel texels wide) and uploads zeros.
	void Init(UObject* Outer, int32 InRowBytes, int32 InHeight, EPixelFormat InPixelFormat);
	// 0x1451f3420: MaterialTexture->UpdateTextureRegions with Upload; the cleanup callback deletes Upload.
	void UpdateTexture(FA2InstancedTextureUpload* Upload);
};

// size 0xD0
USTRUCT(BlueprintType)
struct A2INSTANCEDRENDERING_API FA2InstancedSkinningMeshSection
{
	GENERATED_BODY()

	// Shipping UScriptStruct ops Construct 0x1451e8b10 (ICF-shared by both section structs, ops vtable 0x1483ef628, size 0xD0):
	// mesh pointer null, Transform = identity (constants 0x1494bc450..), LocalBox zeroed with IsValid 0.
	FA2InstancedSkinningMeshSection()
		: Transform(FMatrix::Identity)
		, LocalBox(ForceInit)
	{
	}

	UPROPERTY()
	TObjectPtr<USkeletalMesh> SkeletalMesh; // 0x0000
	UPROPERTY()
	FMatrix Transform; // 0x0010
	UPROPERTY()
	FBox LocalBox; // 0x0090
};

// size 0xD0
USTRUCT(BlueprintType)
struct A2INSTANCEDRENDERING_API FA2InstancedStaticMeshSection
{
	GENERATED_BODY()

	// Shipping UScriptStruct ops Construct 0x1451e8b10 (ICF-shared by both section structs, ops vtable 0x1483ef628, size 0xD0):
	// mesh pointer null, Transform = identity (constants 0x1494bc450..), LocalBox zeroed with IsValid 0.
	FA2InstancedStaticMeshSection()
		: Transform(FMatrix::Identity)
		, LocalBox(ForceInit)
	{
	}

	UPROPERTY()
	TObjectPtr<UStaticMesh> MeshAsset; // 0x0000
	UPROPERTY()
	FMatrix Transform; // 0x0010
	UPROPERTY()
	FBox LocalBox; // 0x0090
};
