// @reconstructed (header) Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/HitResult.h"
#include "Engine/TimerHandle.h"
#include "UObject/NoExportTypes.h"
#include "UGrabbableSocketComponent.generated.h"

class AActor;
class UGrabComponent;
class UGrabbableComponent;
class UMaterialInstanceDynamic;
class UPrimitiveComponent;

// shipping size 0x640
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UGrabbableSocketComponent : public UStaticMeshComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName SocketName; // 0x05E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EGrabbableSocketFullBehavior> FullSocketBehavior; // 0x05E8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor EmptyHighlightColor; // 0x05EC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor FullHighlightColor; // 0x05FC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor GrabbableHighlightColor; // 0x060C
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> SocketedGrabbable; // 0x0620
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UMaterialInstanceDynamic> ZoneMaterial; // 0x0628
	UPROPERTY()
	FTimerHandle HighlightTimer; // 0x0630

	UFUNCTION()
	void DoThingLater(); // thunk 0x1453267e0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool DropOnSocket(UGrabbableComponent* Grabbable); // thunk 0x145326800
	UFUNCTION(BlueprintCallable, Category="A2")
	void HighlightZone(); // thunk 0x145326ae0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsInRange(const FVector& Location); // thunk 0x145326b40
	UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category="A2")
	void Multicast_DropOnSocket(UGrabbableComponent* Grabbable); // thunk 0x145326be0
	UFUNCTION()
	void OnSocketedGrabbableGrabbed(UGrabComponent* Grabbable); // thunk 0x145327180
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145327470
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnZoneEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1453276d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnhighlightZone(); // thunk 0x1453281b0

	UGrabbableSocketComponent(); // ctor 0x145499de0 (FObjectInitializer::Get() form)
	virtual void BeginPlay() override; // vslot 118, 0x1454a2370
};
