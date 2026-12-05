// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "UObject/NoExportTypes.h"
#include "UAkAudioType.generated.h"

class UObject;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType, Abstract)
class AKAUDIO_API UAkAudioType : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	bool bAutoLoad = false; // 0x0028
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<UObject>> UserData; // 0x0030

	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetWwiseShortID() const; // thunk 0x1434c6760
	UFUNCTION(BlueprintCallable, Category="A2")
	void LoadData(); // thunk 0x143404ca0
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnloadData(bool bAsync); // thunk 0x1432dab40

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
