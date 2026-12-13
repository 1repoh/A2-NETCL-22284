// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.h"
#include "Components/SceneComponent.h"
#include "UA2VisibilityRoomManagerComponent.generated.h"


// shipping size 0x340
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2RENDERING_API UA2VisibilityRoomManagerComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	virtual void BeginDestroy() override;                                                  // 0x1451d4440
	virtual void OnRegister() override;                                                    // 0x1451de270
	virtual void CreateRenderState_Concurrent(FRegisterComponentContext* Context) override; // 0x1451d71b0
	virtual void SendRenderDynamicData_Concurrent() override;                              // 0x1451e0a60
};
