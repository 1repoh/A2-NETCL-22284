#include "UAkGameplayStatics.h"

// native thunk 0x145244b30
void UAkGameplayStatics::AddOutput(const FAkOutputSettings& in_Settings, FAkOutputDeviceID& out_DeviceID, TArray<UAkComponent*>& in_ListenerIDs)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145244c90
void UAkGameplayStatics::AddOutputCaptureMarker(const FString& MarkerText)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145244d20
void UAkGameplayStatics::CancelEventCallback(const FOnAkPostEventCallback& PostEventCallback)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145244dc0
void UAkGameplayStatics::ClearSoundBanksAndMedia()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145244de0
UObject* UAkGameplayStatics::GetAkAudioTypeUserData(const UAkAudioType* Instance, const UClass* Type)
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x145244eb0
UAkComponent* UAkGameplayStatics::GetAkComponent(USceneComponent* AttachToComponent, bool& ComponentCreated, FName AttachPointName, const FVector& Location, EAttachLocation::Type LocationType)
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x145245050
TArray<FString> UAkGameplayStatics::GetAvailableAudioCultures()
{
	// TODO: reconstruct from IDA
	return TArray<FString>();
}

// native thunk 0x145245130
FString UAkGameplayStatics::GetCurrentAudioCulture()
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x145245400
void UAkGameplayStatics::GetRTPCValue(UAkRtpc* RTPCValue, int32 PlayingID, ERTPCValueType InputValueType, float& Value, ERTPCValueType& OutputValueType, AActor* Actor, FName RTPC)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145245640
void UAkGameplayStatics::GetSpeakerAngles(TArray<float>& SpeakerAngles, float& HeightAngle, const FString& DeviceShareSet)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452457a0
bool UAkGameplayStatics::IsEditor()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x1452457d0
bool UAkGameplayStatics::IsGame(UObject* WorldContextObject)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145245860
void UAkGameplayStatics::LoadInitBank()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145245c20
int32 UAkGameplayStatics::PostAndWaitForEndOfEvent(UAkAudioEvent* AkEvent, AActor* Actor, bool bStopWhenAttachedToDestroyed, const FLatentActionInfo& LatentInfo)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x1452460c0
int32 UAkGameplayStatics::PostEvent(UAkAudioEvent* AkEvent, AActor* Actor, int32 CallbackMask, const FOnAkPostEventCallback& PostEventCallback, bool bStopWhenAttachedToDestroyed)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145246270
int32 UAkGameplayStatics::PostEventAtLocation(UAkAudioEvent* AkEvent, const FVector& Location, const FRotator& Orientation, UObject* WorldContextObject)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145246410
void UAkGameplayStatics::PostTrigger(UAkTrigger* TriggerValue, AActor* Actor, FName Trigger)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145246510
void UAkGameplayStatics::RemoveOutput(const FAkOutputDeviceID& in_OutputDeviceId)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145246590
void UAkGameplayStatics::ReplaceMainOutput(const FAkOutputSettings& MainOutputSettings)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145246620
void UAkGameplayStatics::ResetRTPCValue(UAkRtpc* RTPCValue, int32 InterpolationTimeMs, AActor* Actor, FName RTPC)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145246760
bool UAkGameplayStatics::SetActorMixerEffect(const FAkUniqueID& InAudioNodeID, const int32 InEffectIndex, const UAkEffectShareSet* InEffectShareSet)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145246860
bool UAkGameplayStatics::SetAuxBusEffect(const UAkAuxBus* InAuxBus, const int32 InEffectIndex, const UAkEffectShareSet* InEffectShareSet)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145246960
void UAkGameplayStatics::SetBusConfig(const FString& BusName, AkChannelConfiguration ChannelConfiguration)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145246a30
bool UAkGameplayStatics::SetBusEffectByID(const FAkUniqueID& InBusID, const int32 InEffectIndex, const UAkEffectShareSet* InEffectShareSet)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145246b30
bool UAkGameplayStatics::SetBusEffectByName(const FString& InBusName, const int32 InEffectIndex, const UAkEffectShareSet* InEffectShareSet)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145246cb0
void UAkGameplayStatics::SetCurrentAudioCulture(const FString& AudioCulture, const FLatentActionInfo& LatentInfo, UObject* WorldContextObject)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145246e10
void UAkGameplayStatics::SetCurrentAudioCultureAsync(const FString& AudioCulture, const FOnSetCurrentAudioCultureCallback& Completed)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145246f10
void UAkGameplayStatics::SetDiffractionOrder(int32 InDiffractionOrder, bool bInUpdatePaths)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145246fd0
void UAkGameplayStatics::SetDistanceProbe(AActor* Listener, AActor* DistanceProbe)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247090
void UAkGameplayStatics::SetGameObjectToPortalObstruction(UAkComponent* GameObjectAkComponent, UAkPortalComponent* PortalComponent, float ObstructionValue)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247190
void UAkGameplayStatics::SetLoadBalancingSpread(int32 InNbFrames)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247210
void UAkGameplayStatics::SetMaxEmitterRoomAuxSends(int32 InMaxEmitterRoomAuxSends)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247290
void UAkGameplayStatics::SetMultipleChannelEmitterPositions(UAkComponent* GameObjectAkComponent, const TArray<AkChannelConfiguration>& ChannelMasks, const TArray<FTransform>& Positions, AkMultiPositionType MultiPositionType)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247480
void UAkGameplayStatics::SetMultipleChannelMaskEmitterPositions(UAkComponent* GameObjectAkComponent, const TArray<FAkChannelMask>& ChannelMasks, const TArray<FTransform>& Positions, AkMultiPositionType MultiPositionType)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247670
void UAkGameplayStatics::SetMultiplePositions(UAkComponent* GameObjectAkComponent, const TArray<FTransform>& Positions, AkMultiPositionType MultiPositionType)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452477d0
void UAkGameplayStatics::SetNumberOfPrimaryRays(int32 InNbPrimaryRays)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247850
void UAkGameplayStatics::SetOcclusionRefreshInterval(float RefreshInterval, AActor* Actor)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247910
void UAkGameplayStatics::SetOutputBusVolume(float BusVolume, AActor* Actor)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452479d0
bool UAkGameplayStatics::SetOutputDeviceEffect(const FAkOutputDeviceID& InDeviceID, const int32 InEffectIndex, const UAkEffectShareSet* InEffectShareSet)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145247ad0
void UAkGameplayStatics::SetPanningRule(PanningRule PanRule)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247b40
void UAkGameplayStatics::SetPortalObstructionAndOcclusion(UAkPortalComponent* PortalComponent, float ObstructionValue, float OcclusionValue)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247c40
void UAkGameplayStatics::SetPortalToPortalObstruction(UAkPortalComponent* PortalComponent0, UAkPortalComponent* PortalComponent1, float ObstructionValue)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145248070
void UAkGameplayStatics::SetReflectionsOrder(int32 Order, bool RefreshPaths)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145247ee0
void UAkGameplayStatics::SetRTPCValue(UAkRtpc* RTPCValue, float Value, int32 InterpolationTimeMs, AActor* Actor, FName RTPC)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145248130
void UAkGameplayStatics::SetSpeakerAngles(const TArray<float>& SpeakerAngles, float HeightAngle, const FString& DeviceShareSet)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145248270
void UAkGameplayStatics::SetState(UAkStateValue* StateValue, FName StateGroup, FName State)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145248370
void UAkGameplayStatics::SetSwitch(UAkSwitchValue* SwitchValue, AActor* Actor, FName SwitchGroup, FName SwitchState)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452484c0
UAkComponent* UAkGameplayStatics::SpawnAkComponentAtLocation(UObject* WorldContextObject, UAkAudioEvent* AkEvent, const FVector& Location, const FRotator& Orientation, bool AutoPost, const FString& EventName, bool AutoDestroy)
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x145248710
void UAkGameplayStatics::StartAllAmbientSounds(UObject* WorldContextObject)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145248790
void UAkGameplayStatics::StartOutputCapture(const FString& Filename)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145248820
void UAkGameplayStatics::StartProfilerCapture(const FString& Filename)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452488b0
void UAkGameplayStatics::StopActor(AActor* Actor)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145248930
void UAkGameplayStatics::StopAll()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145248950
void UAkGameplayStatics::StopAllAmbientSounds(UObject* WorldContextObject)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452489d0
void UAkGameplayStatics::StopOutputCapture()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452489f0
void UAkGameplayStatics::StopProfilerCapture()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145248a10
void UAkGameplayStatics::UnloadInitBank()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145248a30
void UAkGameplayStatics::UseReverbVolumes(bool inUseReverbVolumes, AActor* Actor)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UAkGameplayStatics::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}
