// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.h"
#include "GameFramework/Actor.h"
#include "AA2VisibilityRoomVolume.generated.h"

class UA2VisibilityRoomManagerComponent;
class UShapeComponent;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Abstract, Config=Engine)
class A2RENDERING_API AA2VisibilityRoomVolume : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaxDrawDistance = 0.f; // 0x0298
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UShapeComponent> TriggerShape; // 0x02A0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2VisibilityRoomManagerComponent> RoomManager; // 0x02A8

	virtual void BeginPlay() override;                                 // 0x1451d4470
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x1451da140
};
