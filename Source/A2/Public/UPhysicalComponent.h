// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UPhysicalComponent.generated.h"

class AActor;
class ADiscEntity;
class UPrimitiveComponent;
class UStaticMeshComponent;

// shipping size 0x510
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UPhysicalComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UPhysicalComponent(); // ctor 0x14538c030
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOverlapByPlayerServer, int32, PlayerIndex);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverlapEndByPlayerSimple);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverlapByPlayerClientside);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverlapByPlayerSimple);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTwoWayOverlapByDisc, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverlapEndByDiscSimple);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverlapByDiscSimple);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOverlapByPlayer, int32, PlayerIndex);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOverlapByDisc, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHitByDisc, ADiscEntity*, Disc);
	UPROPERTY(BlueprintAssignable)
	FOnHitByDisc OnHitByDisc; // 0x0450
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByDisc OnOverlapByDisc; // 0x0460
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByPlayer OnOverlapByPlayer; // 0x0470
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByDiscSimple OnOverlapByDiscSimple; // 0x0480
	UPROPERTY(BlueprintAssignable)
	FOnOverlapEndByDiscSimple OnOverlapEndByDiscSimple; // 0x0490
	UPROPERTY(BlueprintAssignable)
	FOnTwoWayOverlapByDisc OnTwoWayOverlapByDisc; // 0x04A0
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByPlayerSimple OnOverlapByPlayerSimple; // 0x04B0
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByPlayerClientside OnOverlapByPlayerClientside; // 0x04C0
	UPROPERTY(BlueprintAssignable)
	FOnOverlapEndByPlayerSimple OnOverlapEndByPlayerSimple; // 0x04D0
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByPlayerServer OnOverlapByPlayerServer; // 0x04E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPrimitiveComponent> collider; // 0x04F0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> meshComponent; // 0x04F8
	UPROPERTY()
	bool bIsVisibleClientside = false; // 0x0500
	UPROPERTY()
	bool bClientsideOverride = false; // 0x0501

	UFUNCTION(BlueprintCallable, Category="A2")
	void DisableCollisionLua(); // thunk 0x145330660
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetLocalPosition(); // thunk 0x14531e4f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void HideLua(); // thunk 0x145330a00
	UFUNCTION(BlueprintCallable, Category="A2")
	void HideLuaClientside(); // thunk 0x145330a20
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, const FVector& NormalImpulse, const FHitResult& Hit); // thunk 0x1453310b0
	UFUNCTION()
	void OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult); // thunk 0x145331d10
	UFUNCTION()
	void OverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1453320d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetDefaultCollision(); // thunk 0x145332780
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTriggerCollision(); // thunk 0x1453327a0

	virtual void BeginPlay() override; // slot 118, 0x145395e10
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowLua(); // thunk 0x1453327c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowLuaClientside(); // thunk 0x1453327e0


protected:
	// 0x1453be1f0 (non-UFUNCTION; ProfileName by value). Writes the Luau properties "collisionProfile" and, if bAlsoSetDefault, "default__collisionProfile".
	void SetCollisionProfileProperty(FString ProfileName, bool bAlsoSetDefault);

	virtual void LuauSlot195_OnGameDataChanged() override;                       // slot 195, 0x1453ac180
	virtual void LuauSlot199_BindGameData() override;                            // slot 199, 0x145392900
	virtual void LuauSlot200_UnbindNetVars() override;                           // slot 200, 0x145398290
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override; // slot 203, 0x1453a7ef0 (206 = ImGui panel 0x1453b8d00)

private:
	/** 0x1453b0bb0: the "_PhysicalComponent_OnServer" server listener: OnOverlapByPlayerServer.Broadcast(PlayerIndex). */
	void HandleOverlapOnServer(int32 PlayerIndex);
};
