// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "Engine/EngineTypes.h"
#include "Engine/LatentActionManager.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UObject/NoExportTypes.h"
#include "WwiseObjectUtilsTypes.h"
#include "UAkGameplayStatics.generated.h"

class AActor;
class UAkAudioEvent;
class UAkAudioType;
class UAkAuxBus;
class UAkComponent;
class UAkEffectShareSet;
class UAkPortalComponent;
class UAkRtpc;
class UAkStateValue;
class UAkSwitchValue;
class UAkTrigger;
class UObject;
class USceneComponent;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class AKAUDIO_API UAkGameplayStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static void AddOutput(const FAkOutputSettings& in_Settings, FAkOutputDeviceID& out_DeviceID, TArray<UAkComponent*>& in_ListenerIDs); // thunk 0x145244b30
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void AddOutputCaptureMarker(const FString& MarkerText); // thunk 0x145244c90
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void CancelEventCallback(const FOnAkPostEventCallback& PostEventCallback); // thunk 0x145244d20
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void ClearSoundBanksAndMedia(); // thunk 0x145244dc0
	UFUNCTION(BlueprintCallable, Category="A2")
	static UObject* GetAkAudioTypeUserData(const UAkAudioType* Instance, const UClass* Type); // thunk 0x145244de0
	UFUNCTION(BlueprintCallable, Category="A2")
	static UAkComponent* GetAkComponent(USceneComponent* AttachToComponent, bool& ComponentCreated, FName AttachPointName, const FVector& Location, EAttachLocation::Type LocationType); // thunk 0x145244eb0
	UFUNCTION(BlueprintCallable, Category="A2")
	static TArray<FString> GetAvailableAudioCultures(); // thunk 0x145245050
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString GetCurrentAudioCulture(); // thunk 0x145245130
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void GetRTPCValue(UAkRtpc* RTPCValue, int32 PlayingID, ERTPCValueType InputValueType, float& Value, ERTPCValueType& OutputValueType, AActor* Actor, FName RTPC); // thunk 0x145245400
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GetSpeakerAngles(TArray<float>& SpeakerAngles, float& HeightAngle, const FString& DeviceShareSet); // thunk 0x145245640
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool IsEditor(); // thunk 0x1452457a0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool IsGame(UObject* WorldContextObject); // thunk 0x1452457d0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void LoadInitBank(); // thunk 0x145245860
	UFUNCTION(BlueprintCallable, Category="A2")
	static int32 PostAndWaitForEndOfEvent(UAkAudioEvent* AkEvent, AActor* Actor, bool bStopWhenAttachedToDestroyed, const FLatentActionInfo& LatentInfo); // thunk 0x145245c20
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static int32 PostEvent(UAkAudioEvent* AkEvent, AActor* Actor, int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback, bool bStopWhenAttachedToDestroyed); // thunk 0x1452460c0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static int32 PostEventAtLocation(UAkAudioEvent* AkEvent, const FVector& Location, const FRotator& Orientation, UObject* WorldContextObject); // thunk 0x145246270
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void PostTrigger(UAkTrigger* TriggerValue, AActor* Actor, FName Trigger); // thunk 0x145246410
	UFUNCTION(BlueprintCallable, Category="A2")
	static void RemoveOutput(const FAkOutputDeviceID& in_OutputDeviceId); // thunk 0x145246510
	UFUNCTION(BlueprintCallable, Category="A2")
	static void ReplaceMainOutput(const FAkOutputSettings& MainOutputSettings); // thunk 0x145246590
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void ResetRTPCValue(UAkRtpc* RTPCValue, int32 InterpolationTimeMs, AActor* Actor, FName RTPC); // thunk 0x145246620
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool SetActorMixerEffect(const FAkUniqueID& InAudioNodeID, const int32 InEffectIndex, const UAkEffectShareSet* InEffectShareSet); // thunk 0x145246760
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool SetAuxBusEffect(const UAkAuxBus* InAuxBus, const int32 InEffectIndex, const UAkEffectShareSet* InEffectShareSet); // thunk 0x145246860
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetBusConfig(const FString& BusName, AkChannelConfiguration ChannelConfiguration); // thunk 0x145246960
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool SetBusEffectByID(const FAkUniqueID& InBusID, const int32 InEffectIndex, const UAkEffectShareSet* InEffectShareSet); // thunk 0x145246a30
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool SetBusEffectByName(const FString& InBusName, const int32 InEffectIndex, const UAkEffectShareSet* InEffectShareSet); // thunk 0x145246b30
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetCurrentAudioCulture(const FString& AudioCulture, const FLatentActionInfo& LatentInfo, UObject* WorldContextObject); // thunk 0x145246cb0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetCurrentAudioCultureAsync(const FString& AudioCulture, const FOnSetCurrentAudioCultureCallback& Completed); // thunk 0x145246e10
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetDiffractionOrder(int32 InDiffractionOrder, bool bInUpdatePaths); // thunk 0x145246f10
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetDistanceProbe(AActor* Listener, AActor* DistanceProbe); // thunk 0x145246fd0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetGameObjectToPortalObstruction(UAkComponent* GameObjectAkComponent, UAkPortalComponent* PortalComponent, float ObstructionValue); // thunk 0x145247090
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetLoadBalancingSpread(int32 InNbFrames); // thunk 0x145247190
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetMaxEmitterRoomAuxSends(int32 InMaxEmitterRoomAuxSends); // thunk 0x145247210
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetMultipleChannelEmitterPositions(UAkComponent* GameObjectAkComponent, const TArray<AkChannelConfiguration>& ChannelMasks, const TArray<FTransform>& Positions, AkMultiPositionType MultiPositionType); // thunk 0x145247290
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetMultipleChannelMaskEmitterPositions(UAkComponent* GameObjectAkComponent, const TArray<FAkChannelMask>& ChannelMasks, const TArray<FTransform>& Positions, AkMultiPositionType MultiPositionType); // thunk 0x145247480
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetMultiplePositions(UAkComponent* GameObjectAkComponent, const TArray<FTransform>& Positions, AkMultiPositionType MultiPositionType); // thunk 0x145247670
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetNumberOfPrimaryRays(int32 InNbPrimaryRays); // thunk 0x1452477d0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void SetOcclusionRefreshInterval(float RefreshInterval, AActor* Actor); // thunk 0x145247850
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void SetOutputBusVolume(float BusVolume, AActor* Actor); // thunk 0x145247910
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool SetOutputDeviceEffect(const FAkOutputDeviceID& InDeviceID, const int32 InEffectIndex, const UAkEffectShareSet* InEffectShareSet); // thunk 0x1452479d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetPanningRule(PanningRule PanRule); // thunk 0x145247ad0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetPortalObstructionAndOcclusion(UAkPortalComponent* PortalComponent, float ObstructionValue, float OcclusionValue); // thunk 0x145247b40
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetPortalToPortalObstruction(UAkPortalComponent* PortalComponent0, UAkPortalComponent* PortalComponent1, float ObstructionValue); // thunk 0x145247c40
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetReflectionsOrder(int32 Order, bool RefreshPaths); // thunk 0x145248070
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void SetRTPCValue(UAkRtpc* RTPCValue, float Value, int32 InterpolationTimeMs, AActor* Actor, FName RTPC); // thunk 0x145247ee0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetSpeakerAngles(const TArray<float>& SpeakerAngles, float HeightAngle, const FString& DeviceShareSet); // thunk 0x145248130
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void SetState(UAkStateValue* StateValue, FName StateGroup, FName State); // thunk 0x145248270
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void SetSwitch(UAkSwitchValue* SwitchValue, AActor* Actor, FName SwitchGroup, FName SwitchState); // thunk 0x145248370
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static UAkComponent* SpawnAkComponentAtLocation(UObject* WorldContextObject, UAkAudioEvent* AkEvent, const FVector& Location, const FRotator& Orientation, bool AutoPost, const FString& EventName, bool AutoDestroy); // thunk 0x1452484c0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void StartAllAmbientSounds(UObject* WorldContextObject); // thunk 0x145248710
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void StartOutputCapture(const FString& Filename); // thunk 0x145248790
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void StartProfilerCapture(const FString& Filename); // thunk 0x145248820
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void StopActor(AActor* Actor); // thunk 0x1452488b0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void StopAll(); // thunk 0x145248930
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void StopAllAmbientSounds(UObject* WorldContextObject); // thunk 0x145248950
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void StopOutputCapture(); // thunk 0x1452489d0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void StopProfilerCapture(); // thunk 0x1452489f0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void UnloadInitBank(); // thunk 0x145248a10
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	static void UseReverbVolumes(bool inUseReverbVolumes, AActor* Actor); // thunk 0x145248a30

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
