// @reconstructed
// NOTE: Done: the 4 view-frustum UFUNCTIONs, Init, Shutdown, StartGameInstance/OverrideGameModeClass/ReturnToMainMenu (parent
// NOTE:   only), ctor partially (members that have names). Log text from A2GameInstance.cpp:83 (category LogA2).
// NOTE: ctor defaults (bin3): unnamed members +0x428..+0xC10 added to the header with their shipping defaults (names = offsets).
// NOTE: Init binds UA2SessionSubsystem::OnA2SessionJoinComplete (+0x80) to HandleSessionJoinComplete 0x1453ec500 (mc #37).
// NOTE: ViewFrustum/ViewOrigin/ProjectionMatrix are written outside this class (not in its virtuals).
#include "UA2GameInstance.h"
#include "UA2GameUserSettings.h"
#include "UA2SessionSubsystem.h"
#include "Engine/Engine.h"
#include "SceneManagement.h"

#include "A2Log.h"

// ctor 0x1453d7650 (default ctor via FObjectInitializer::Get)
UA2GameInstance::UA2GameInstance()
{
	ViewOrigin = FVector::ZeroVector;
	ProjectionMatrix = FMatrix::Identity;
	// The remaining defaults are member initializers in the header (0x428..0xC10); only the +0x490 bitfield is set here.
	bUnknownFlag490_0 = false;
	bUnknownFlag490_1 = true;
}

// slot 91, 0x1453ed660
void UA2GameInstance::Init()
{
	Super::Init();

	UA2SessionSubsystem* SessionSubsystem = GetSubsystem<UA2SessionSubsystem>(); // 0x1453d00f0
	// 0x1453ce3f0 = TMulticastDelegate::AddUObject (method ptr {0x1453ec500, adj 0}); delegate at subsystem +0x80
	SessionSubsystemDelegateHandle = SessionSubsystem->OnA2SessionJoinComplete.AddUObject(this, &UA2GameInstance::HandleSessionJoinComplete);

	GEngine->GameUserSettingsClass = UA2GameUserSettings::StaticClass();
	GEngine->GetGameUserSettings()->LoadSettings(false);
	if (Cast<UA2GameUserSettings>(GEngine->GetGameUserSettings()) == nullptr)
	{
		UE_LOG(LogA2, Error, TEXT("Failed to set up game user settings"));
	}
}

// 0x1453ec500 (non-reflected; name inferred)
void UA2GameInstance::HandleSessionJoinComplete(bool bWasSuccessful, const FA2SessionSearchResult& JoinedSession)
{
	if (bWasSuccessful)
	{
		FURL URL(nullptr, *JoinedSession.ConnectString, TRAVEL_Absolute); // 0x143feb660
		FString Error;
		// GEngine vtable +0x4D0 = UEngine::Browse (FURL passed by value); 0x143921120 = UGameInstance::GetWorld,
		// 0x143fc2c50 = UEngine::GetWorldContextFromWorldChecked
		if (GEngine->Browse(GEngine->GetWorldContextFromWorldChecked(GetWorld()), URL, Error) == EBrowseReturnVal::Failure)
		{
			UE_LOG(LogA2SessionSubsystem, Error, TEXT("Failed to browse for dedicated server. Error is: %s"), *Error);
		}
	}
}

// slot 92, 0x1453f7d40
void UA2GameInstance::Shutdown()
{
	Super::Shutdown();
	// Shipping tail-calls GetSubsystem<UA2SessionSubsystem>() here and discards the result (the delegate removal that
	// presumably followed was compiled out or inlined away).
	GetSubsystem<UA2SessionSubsystem>();
}

// slot 96, 0x1453f8780 (thunk to parent)
void UA2GameInstance::StartGameInstance()
{
	Super::StartGameInstance();
}

// slot 122, 0x1453f19b0 (forwards to parent)
TSubclassOf<AGameModeBase> UA2GameInstance::OverrideGameModeClass(TSubclassOf<AGameModeBase> GameModeClass, const FString& MapName, const FString& Options, const FString& Portal) const
{
	return Super::OverrideGameModeClass(GameModeClass, MapName, Options, Portal);
}

// slot 129, 0x1453f49e0 (thunk to parent)
void UA2GameInstance::ReturnToMainMenu()
{
	Super::ReturnToMainMenu();
}

// native thunk 0x1452e3260, impl 0x1453e61b0
float UA2GameInstance::ComputeSphereScreenRadiusSquared(const FVector& SphereOrigin, const float SphereRadius) const
{
	return ComputeBoundsScreenRadiusSquared(FVector4(SphereOrigin, 1.0), SphereRadius, FVector4(ViewOrigin, 1.0), ProjectionMatrix);
}

// native thunk 0x1452e3350, impl 0x1453e6210
float UA2GameInstance::ComputeSphereScreenSize(const FVector& SphereOrigin, const float SphereRadius) const
{
	return ComputeBoundsScreenSize(FVector4(SphereOrigin, 1.0), SphereRadius, FVector4(ViewOrigin, 1.0), ProjectionMatrix);
}

// native thunk 0x1452e3cf0, impl 0x1453ee960
bool UA2GameInstance::IsLocationInViewFrustum(const FVector& Location) const
{
	return ViewFrustum.IntersectSphere(Location, 0.0);
}

// native thunk 0x1452e3d90, impl 0x1453ee990
bool UA2GameInstance::IsSphereInViewFrustum(const FVector& Center, float Radius) const
{
	return ViewFrustum.IntersectSphere(Center, Radius);
}
