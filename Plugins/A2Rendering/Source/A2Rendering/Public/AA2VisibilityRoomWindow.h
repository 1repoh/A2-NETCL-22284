// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.h"
#include "GameFramework/Actor.h"
#include "AA2VisibilityRoomWindow.generated.h"

class AA2VisibilityRoomVolume;
class UShapeComponent;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2RENDERING_API AA2VisibilityRoomWindow : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UShapeComponent> Shape; // 0x0298
	UPROPERTY(VisibleAnywhere, Category="A2")
	TObjectPtr<AA2VisibilityRoomVolume> RoomA; // 0x02A0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TObjectPtr<AA2VisibilityRoomVolume> RoomB; // 0x02A8

	virtual void BeginPlay() override;                                 // 0x1451d44a0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x1451da180
};
