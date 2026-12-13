// @reconstructed
// NOTE: Done: all 5 UFUNCTIONs (RTPC values 0/1/2 confirmed via disassembly of 0x145379390), ctor (named members), BeginPlay,
// NOTE:   EndPlay control flow. SubscribeToPlayerEnterExitArena binds AVRPawn +0x1250/+0x1268 native delegates.
// NOTE: Left: Wwise sound-engine calls through qword_149C4F1F0 (vtable +528 register game object with name, +560 set position
// NOTE:   with 3 = ?), UA2AudioSubsystem register/unregister (0x1453F2E90 / 0x145404120), EndPlay vtable +1560 call,
// NOTE:   slot 102 override (thunk 0x1436A56E0 -> 0x1437E6B70), ctor defaults for +0x250..+0x2BF and the initial position entry.
// NOTE: bin3 #5: UpdateMultiplePositions (0x14537d510) reconstructed with the Wwise SetMultiplePositions call; it returns false
// NOTE:   when the sound engine is unavailable (for example -nosound). Layout fixed from the ctor: +0x241 is
// NOTE:   MultiPositionType (not the registered flag, which is the parent's +0x239), +0x260 LastSyncedTransform,
// NOTE:   +0x2D0 is TArray<FString> (not TSet), +0x2E0 LastSyncedPositionCount.
// NOTE: Findings: sub_145358500 = World->GetSubsystem<UA2AudioSubsystem>(); sub_1410307B0 = TSet<FString>::Contains.
#include "UA2SoundComponent.h"
#include "AVRPawn.h"
#include "UA2AudioSubsystem.h"
#include "Engine/World.h"
#include "Wwise/API/WwiseSoundEngineAPI.h"

// ctor 0x1453609e0
UA2SoundComponent::UA2SoundComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	isStationary = true;
	MultiPositionType = 1; // one 16-bit store 0x0101 covers +0x240/+0x241
	OccludingZones = {
		TEXT("TKB_Prime"), TEXT("TKB_PlazaFront"), TEXT("TKB_PlazaEast"), TEXT("TKB_PlazaWest"),
		TEXT("TKB_ComplexEast"), TEXT("TKB_ComplexWest"), TEXT("TKB_Basement") };
	PrimaryComponentTick.bCanEverTick = false;
	bUseAttachParentBound = true;
	StationarySoundPositions.Reserve(4);
	// +0x260..+0x2BF = FTransform::Identity (LastSyncedTransform default), +0x2E0 = 0 (LastSyncedPositionCount default).
	// Shipping adds one entry copied from never-initialized stack temps (a default-constructed AkSoundPosition); it is
	// overwritten by the first UpdateMultiplePositions push.
	StationarySoundPositions.AddDefaulted();
}

namespace
{
	// shipping 0x1451f7410: forces the WwiseSoundEngine module to load and returns the global API instance (qword_149C4F1F0);
	// null when Wwise is not initialized (for example with -nosound).
	IWwiseSoundEngineAPI* A2GetWwiseSoundEngine()
	{
		return IWwiseSoundEngineAPI::Get();
	}
}

static_assert(sizeof(UA2SoundComponent::FA2StationarySoundPosition) == sizeof(AkSoundPosition), "FA2StationarySoundPosition must match AkSoundPosition");

void UA2SoundComponent::RegisterWwiseGameObject(const UAkGameObject* Component, const char* Name)
{
	if (IWwiseSoundEngineAPI* SoundEngine = A2GetWwiseSoundEngine())
	{
		SoundEngine->RegisterGameObj(Component->GetAkGameObjectID(), Name); // vtable +0x210; 0x140f9d3f0 = GetAkGameObjectID (identity)
	}
}

void UA2SoundComponent::UnregisterWwiseGameObject(const UAkGameObject* Component)
{
	if (IWwiseSoundEngineAPI* SoundEngine = A2GetWwiseSoundEngine())
	{
		SoundEngine->UnregisterGameObj(Component->GetAkGameObjectID()); // vtable +0x220
	}
}

// 0x14537d510
bool UA2SoundComponent::UpdateMultiplePositions()
{
	const FTransform CurrentTransform = GetComponentTransform();
	if (CurrentTransform.TranslationEquals(LastSyncedTransform, 0.1) && StationarySoundPositions.Num() <= LastSyncedPositionCount)
	{
		return false;
	}

	const FVector Up = GetUpVector();           // 0x1437e1420
	const FVector Forward = GetForwardVector(); // 0x143791400
	const FVector Location = CurrentTransform.GetTranslation();

	IWwiseSoundEngineAPI* SoundEngine = A2GetWwiseSoundEngine(); // 0x1451f7410
	if (SoundEngine == nullptr)
	{
		return false;
	}

	LastSyncedTransform = CurrentTransform;
	FA2StationarySoundPosition& Primary = StationarySoundPositions[0];
	Primary.OrientationFront = FVector3f(Forward);
	Primary.OrientationTop = FVector3f(Up);
	Primary.Position = FVector(FVector3f(Location)); // shipping rounds the location through float
	SoundEngine->SetMultiplePositions(GetAkGameObjectID(), reinterpret_cast<const AkSoundPosition*>(StationarySoundPositions.GetData()),
		(AkUInt16)StationarySoundPositions.Num(), (AK::SoundEngine::MultiPositionType)MultiPositionType, AkSetPositionFlags_Default); // vtable +0x240
	LastSyncedPositionCount = StationarySoundPositions.Num();
	return true;
}

// slot 118, 0x145363f60
void UA2SoundComponent::BeginPlay()
{
	Super::BeginPlay();
	RegisterWwiseGameObject(this, TCHAR_TO_ANSI(*GetFName().ToString())); // vtable +0x210, name = the object name
	bRegisteredWithAudioSubsystem = true;
	if (UWorld* World = GetWorld())
	{
		if (UA2AudioSubsystem* AudioSubsystem = World->GetSubsystem<UA2AudioSubsystem>())
		{
			AudioSubsystem->RegisterSoundComponent(this); // 0x1453F2E90
		}
	}
	OcclusionZone = TEXT("Default_Zone");
	if (IWwiseSoundEngineAPI* SoundEngine = A2GetWwiseSoundEngine())
	{
		// Raw component axes and location, no Wwise axis conversion (as shipping).
		AkSoundPosition Position;
		const FVector Forward = GetForwardVector();
		const FVector Up = GetUpVector();
		const FVector Location = GetComponentLocation();
		Position.SetOrientation(AkVector{ (float)Forward.X, (float)Forward.Y, (float)Forward.Z }, AkVector{ (float)Up.X, (float)Up.Y, (float)Up.Z });
		Position.SetPosition((float)Location.X, (float)Location.Y, (float)Location.Z);
		SoundEngine->SetPosition(GetAkGameObjectID(), Position, AkSetPositionFlags_Default); // vtable +0x230 (flags 3)
	}
}

// slot 119, 0x14536eeb0
void UA2SoundComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	Stop(); // UAkGameObject slot 195 (vtable +1560)
	if (UWorld* World = GetWorld())
	{
		if (UA2AudioSubsystem* AudioSubsystem = World->GetSubsystem<UA2AudioSubsystem>())
		{
			AudioSubsystem->UnregisterSoundComponent(this); // 0x145404120
			bRegisteredWithAudioSubsystem = false;
		}
	}
}

// native thunk 0x1452ff2f0, impl 0x145361d60
void UA2SoundComponent::AddAdditionalStationarySoundPosition(const FVector& positionRelativeToWorld, const FVector& fwdVector, const FVector& upVector)
{
	// Positions are compared/stored at float precision.
	const FVector Position = FVector(FVector3f(positionRelativeToWorld));

	// Drop duplicates of this position (never the first entry).
	for (int32 Index = StationarySoundPositions.Num() - 1; Index > 0; --Index)
	{
		if (StationarySoundPositions[Index].Position == Position)
		{
			StationarySoundPositions.RemoveAt(Index);
		}
	}

	if (StationarySoundPositions[0].Position != Position)
	{
		StationarySoundPositions.Add(FA2StationarySoundPosition{ FVector3f(fwdVector), FVector3f(upVector), Position });
	}
}

// native thunk 0x1452ff740, impl 0x145370c80
FString UA2SoundComponent::GetOcclusionZone()
{
	return OcclusionZone;
}

// native thunk 0x1453001d0, impl 0x145379190
void UA2SoundComponent::SetOcclusionZone(const FString& zoneName)
{
	OcclusionZone = zoneName;
}

// native thunk 0x145300340, impl 0x145379390
void UA2SoundComponent::SetShouldOccludeUsingListenerZone(const FString& listenerOcclusionZone)
{
	float OcclusionType = 0.0f;
	if (!listenerOcclusionZone.Equals(OcclusionZone, ESearchCase::CaseSensitive))
	{
		if (OccludingZones.Contains(listenerOcclusionZone))
		{
			OcclusionType = 1.0f;
		}
		else if (listenerOcclusionZone.Equals(FString("Default_Zone"), ESearchCase::CaseSensitive) && OccludingZones.Contains(OcclusionZone))
		{
			OcclusionType = 2.0f;
		}
		else
		{
			return;
		}
	}
	SetRTPCValue(nullptr, OcclusionType, 0, TEXT("RTPC_OcclusionType"));
}

// native thunk 0x1453003e0, impl 0x14537a0c0
void UA2SoundComponent::SubscribeToPlayerEnterExitArena(AVRPawn* Player)
{
	if (Player != nullptr)
	{
		Player->OnPlayerEnteredArenaNative.AddUObject(this, &UA2SoundComponent::SetShouldOccludeUsingListenerZone);
		Player->OnPlayerLeftArenaNative.AddUObject(this, &UA2SoundComponent::SetShouldOccludeUsingListenerZone);
	}
}
