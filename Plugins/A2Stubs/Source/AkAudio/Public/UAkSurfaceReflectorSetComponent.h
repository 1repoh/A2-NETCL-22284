// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UAkAcousticTextureSetComponent.h"
#include "UAkSurfaceReflectorSetComponent.generated.h"

class AActor;

// shipping size 0x280
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AKAUDIO_API UAkSurfaceReflectorSetComponent : public UAkAcousticTextureSetComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableSurfaceReflectors = false; // 0x0248
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<FAkSurfacePoly> AcousticPolys; // 0x0250
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableDiffraction = false; // 0x0260
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableDiffractionOnBoundaryEdges = false; // 0x0261
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<AActor> AssociatedRoom; // 0x0268

	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveSurfaceReflectorSet(); // thunk 0x14524c770
	UFUNCTION(BlueprintCallable, Category="A2")
	void SendSurfaceReflectorSet(); // thunk 0x145254a10
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateAcousticProperties(const TArray<FAkSurfacePoly>& in_AcousticPolys); // thunk 0x145256070
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateSurfaceReflectorSet(); // thunk 0x145256160

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
