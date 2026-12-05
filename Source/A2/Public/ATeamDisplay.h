// NOTE: (mc #55) hand-edited; NOT complete (UpdateColors 0x1453caf60 and BindLuauClasses are TODO in the .cpp), so no @reconstructed marker.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// (mc #55) Non-reflected members +0x2C0..+0x2D8, +0x2E8/+0x2F0, +0x318..+0x370 added (ctor 0x14538a0d0); layout asserted in the .cpp.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "ATeamDisplay.generated.h"

class AActor;
class ATicketManager;
class UAxTextRenderComponent;
class ULuauVM;
class UPrefabComponent;

// shipping size 0x380
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ATeamDisplay : public AActor, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// Shipping +0x2A0..+0x2BF: IImGuiDebuggable base (0x20 bytes, after the ILuauPlugin vptr +0x298). See UImGuiDebuggable.h.
	const char* LuauClassName = "teamDisplay";      // shipping +0x2C0 (ctor)
	// shipping +0x2C8 / +0x2D0 / +0x2D8: ModuleState subscriptions made by the BeginPlay ModuleState-ready lambda 0x14538eac0, removed in
	// EndPlay 0x14539eb80 (ModuleState +0x760 / +0x6E8 / +0x700). Names INFERRED.
	FDelegateHandle TeamDisplayStringsChangedHandle; // +0x2C8
	FDelegateHandle TicketManagerSpawnedHandle;      // +0x2D0
	FDelegateHandle TicketManagerRemovedHandle;      // +0x2D8
	UPROPERTY(VisibleDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UPrefabComponent> ObjectPrefabComp; // 0x02E0
	uint64 Unknown2E8 = 0;            // shipping +0x2E8 zeroed by the ctor; use unknown
	uint64 Unknown2F0 = 0;            // shipping +0x2F0 zeroed by the ctor; use unknown
	UPROPERTY()
	TObjectPtr<ATicketManager> TicketManager; // 0x02F8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> DisplayText; // 0x0300
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> TeamNameText; // 0x0308
	UPROPERTY()
	TObjectPtr<AActor> TeamDisplay; // 0x0310
	uint64 Unknown318 = 0;            // shipping +0x318 zeroed by the ctor; use unknown
	// shipping +0x320..+0x36F: a TSet/TMap (ctor: MaxBits 128 at +0x34C, FirstFree -1 at +0x350, i.e. a default-constructed TSet).
	// TODO(ida 0x14538a0d0): element type unknown; uint64 is a placeholder with the shipping layout (as ULuauBehavior::Unknown3D8).
	TSet<uint64> Unknown320;
	bool Unknown370 = false;          // shipping +0x370 zeroed by the ctor; use unknown
	uint8 Pad_0371[0x07] = {};
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamIndex = 0; // 0x0378

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x14534d900
	UFUNCTION()
	void UpdateColors(); // thunk 0x1453563c0


	ATeamDisplay(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override; // 0x145395180
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x14539eb80
};
