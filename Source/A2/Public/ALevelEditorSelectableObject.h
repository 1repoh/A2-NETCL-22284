// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ALevelEditorGizmoParent.h"
#include "ALevelEditorSelectableObject.generated.h"

class UActorComponent;
class UBillboardComponent;
class UBoxComponent;
class UStaticMeshComponent;

// shipping size 0x2C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ALevelEditorSelectableObject : public ALevelEditorGizmoParent
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UActorComponent> Selectable; // 0x02B8

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x145421c70

	UFUNCTION(BlueprintCallable, Category="A2")
	void AssignPointers(UBoxComponent* Box, UBillboardComponent* LockBill, UBillboardComponent* PreviewBill, UStaticMeshComponent* PreviewMesh); // thunk 0x14532be30
};
