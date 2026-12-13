// @reconstructed
// NOTE: Done: GetGravityDir (0x145370480), GetGravityImpulse (0x1453704A0), GetGravityModifier (0x1453704F0), GetGravityScale /
// LuauGetStrength (0x143507C80), GetOrientationGravityTargetUpVector (0x145370CB0), GetTotalGravity (0x1453716A0), HasGravityModifiers
// (0x1440DAD10), IsZeroG (0x145373B10), LuauGetGravity (0x145373B30), LuauGetUpDirection (0x145373B80), LuauGetUpRotation (0x145373BD0),
// RemoveGravityModifier (0x145377300), SetGravityEnabled (0x145378DF0), SetGravityModifier (0x145378E10), UpdateTotalGravity (0x14537DD30).
// NOTE: Done: BindLuauClasses 0x1453644f0, ctor 0x14535fca0.
// Push-model dirtying: shipping sub_143E93770(this, Class, RepIndex) with indices 2..5 = the four replicated properties in declaration order.
#include "UA2GravityComponent.h"
#include "A2LuauClasses.h"
#include "AVRPawn.h"
#include "GameFramework/Pawn.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"

UA2GravityComponent::UA2GravityComponent()
{
	// ctor 0x14535fca0 (verified): the two maps / arrays and the vectors (+0x170, +0x198) are zero-initialised by their member
	// initialisers; bGravityEnabled (+0x190) = 1; tick byte +0x42 &= 0xF1 (no tick); SetIsReplicatedByDefault(true) (0x145788090).
	bGravityEnabled = true;
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.bAllowTickOnDedicatedServer = false;
	SetIsReplicatedByDefault(true);
}

// vtable slot 62, shipping 0x145370a80
void UA2GravityComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2GravityComponent, bIsAffectedByGravityModifiers);
	DOREPLIFETIME(UA2GravityComponent, TotalGravity);
	DOREPLIFETIME(UA2GravityComponent, bGravityEnabled);
	DOREPLIFETIME(UA2GravityComponent, OrientationGravityTargetUpVector);
}

// native thunk 0x1452e81b0
void UA2GravityComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// impl 0x1453644f0: _G.GravityComponent (class builder 0x14535c040) with four read-only properties whose getters are the Luau
	// accessors: "gravity" (0x145356ad0 -> LuauGetGravity), "strength" (LuauGetStrength), "upDirection" (0x145356b20 -> LuauGetUpDirection),
	// "upRotation" (0x145356b70 -> LuauGetUpRotation); the setter closures (0x14535bd20 / bd50 / bcf0) only raise read-only errors.
	if (lua_State* L = A2LuauClasses::StateOf(luauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "GravityComponent");
	}
	const UClass* Class = UA2GravityComponent::StaticClass();
	LuauBinding::RegisterNativeProperty(Class, "gravity", [](lua_State* L, UObject* Self) { LuauBinding::PushVector(L, static_cast<UA2GravityComponent*>(Self)->LuauGetGravity()); return 1; });
	LuauBinding::RegisterNativeProperty(Class, "strength", [](lua_State* L, UObject* Self) { lua_pushnumber(L, static_cast<UA2GravityComponent*>(Self)->LuauGetStrength()); return 1; });
	LuauBinding::RegisterNativeProperty(Class, "upDirection", [](lua_State* L, UObject* Self) { LuauBinding::PushVector(L, static_cast<UA2GravityComponent*>(Self)->LuauGetUpDirection()); return 1; });
	LuauBinding::RegisterNativeProperty(Class, "upRotation", [](lua_State* L, UObject* Self) { LuauBinding::PushQuat(L, static_cast<UA2GravityComponent*>(Self)->LuauGetUpRotation()); return 1; });
}

// native thunk 0x1452e8750
// impl 0x145370480 (25 callers; AVRPawn calls it directly)
FVector UA2GravityComponent::GetGravityDir() const
{
	return TotalGravity.GravityDir; // +0x170
}

// native thunk 0x1452e8790
// impl 0x1453704A0 (6 callers; AVRPawn calls it directly): dt clamped to 0.1 in double, then narrowed to float
FVector UA2GravityComponent::GetGravityImpulse(float deltaTime) const
{
	const float ClampedDeltaTime = (float)FMath::Min((double)deltaTime, 0.1);
	return TotalGravity.GravityDir * (double)TotalGravity.GravityScale * (double)ClampedDeltaTime; // +0x170, +0x188
}

// native thunk 0x1452e8840, impl 0x1453704F0: the modifier stored under ownerName (TMap +0x120), or a zeroed FA2Gravity
FA2Gravity UA2GravityComponent::GetGravityModifier(const FString& ownerName)
{
	if (const FA2Gravity* Found = GravityModifiers.Find(ownerName))
	{
		return *Found;
	}
	return FA2Gravity();
}

// native thunk 0x1452e8950 (ICF-shared with LuauGetStrength), impl 0x143507C80
float UA2GravityComponent::GetGravityScale() const
{
	return TotalGravity.GravityScale; // +0x188
}

// native thunk 0x1452e8ab0, impl 0x145370CB0
FVector UA2GravityComponent::GetOrientationGravityTargetUpVector() const
{
	return OrientationGravityTargetUpVector; // +0x198
}

// native thunk 0x1452e8af0, impl 0x1453716A0
FA2Gravity UA2GravityComponent::GetTotalGravity() const
{
	return TotalGravity;
}

// native thunk 0x1452e8b30, impl 0x1440DAD10
bool UA2GravityComponent::HasGravityModifiers() const
{
	return bIsAffectedByGravityModifiers; // +0xB0
}

// native thunk 0x1452e8b60, impl 0x145373B10
bool UA2GravityComponent::IsZeroG() const
{
	return FMath::Abs(TotalGravity.GravityScale) <= 1e-8f;
}

// native thunk 0x1452e8b90, impl 0x145373B30
FVector UA2GravityComponent::LuauGetGravity()
{
	return TotalGravity.GravityDir * (double)TotalGravity.GravityScale;
}

// native thunk 0x1452e8950 (ICF-shared with GetGravityScale), impl 0x143507C80
float UA2GravityComponent::LuauGetStrength()
{
	return TotalGravity.GravityScale;
}

// native thunk 0x1452e8bd0, impl 0x145373B80
FVector UA2GravityComponent::LuauGetUpDirection()
{
	return -TotalGravity.GravityDir;
}

// native thunk 0x1452e8c10, impl 0x145373BD0: rotation from world up (global 0x14B51C310 = FVector::UpVector) to -GravityDir
FQuat UA2GravityComponent::LuauGetUpRotation()
{
	return UKismetMathLibrary::Quat_FindBetweenVectors(FVector::UpVector, -TotalGravity.GravityDir);
}

// native thunk 0x1452e9380, impl 0x145377300
void UA2GravityComponent::RemoveGravityModifier(const FString& ownerName)
{
	TotalGravity.bInitialized = false; // +0x18D
	if (GravityModifiers.Remove(ownerName) > 0)
	{
		if (GravityModifiers.Num() == 0)
		{
			// Leaving the last gravity zone queues the pawn's default rotation mode (+0xA18) when it differs from the current one.
			if (AVRPawn* Pawn = Cast<AVRPawn>(GetOwner()))
			{
				const TEnumAsByte<ERotationMode> DefaultMode = Pawn->defaultRotationMode;
				if (Pawn->rotationMode != DefaultMode)
				{
					Pawn->bQueuedToUpdateRotationMode = true; // +0x1C20
					Pawn->QueuedRotationMode = DefaultMode;   // +0x1C21
				}
			}
		}
		UpdateTotalGravity();
		TArray<FA2Gravity> Values;
		GravityModifiers.GenerateValueArray(Values); // 0x1453181D0
		OnGravityModifiersChanged.Broadcast(Values); // +0xB8
	}
}

// native thunk 0x1452e9490, impl 0x145378DF0
void UA2GravityComponent::SetGravityEnabled(bool bIsAffected)
{
	bGravityEnabled = bIsAffected; // +0x190
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, bGravityEnabled, this); // rep index 4
}

// native thunk 0x1452e9520, impl 0x145378E10
void UA2GravityComponent::SetGravityModifier(const FString& ownerName, const FA2Gravity& gravity)
{
	TotalGravity.bInitialized = false;
	FA2Gravity* Existing = GravityModifiers.Find(ownerName);
	if (Existing != nullptr)
	{
		// field-wise copy: GravityDir, GravityScale, bAffectsOrientation (bInitialized/bIsAdditive of the stored entry are kept)
		Existing->GravityDir = gravity.GravityDir;
		Existing->GravityScale = gravity.GravityScale;
		Existing->bAffectsOrientation = gravity.bAffectsOrientation;
	}
	else
	{
		GravityModifiers.Add(ownerName, gravity);
	}
	UpdateTotalGravity();
	bIsAffectedByGravityModifiers = true; // +0xB0
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, bIsAffectedByGravityModifiers, this); // rep index 2
	if (Existing == nullptr)
	{
		TArray<FA2Gravity> Values;
		GravityModifiers.GenerateValueArray(Values);
		OnGravityModifiersChanged.Broadcast(Values);
	}
}

// native thunk 0x1452e9720, impl 0x14537DD30
// Only the authority over the movement recomputes: a pawn owner must be locally controlled; any other owner must not be on a client.
// Non-additive modifiers: the first non-zero one wins. Additive modifiers are summed on top. Modifiers flagged bAffectsOrientation
// are summed separately into the orientation target up vector (negated, normalised).
void UA2GravityComponent::UpdateTotalGravity()
{
	AActor* Owner = GetOwner();
	if (APawn* Pawn = Cast<APawn>(Owner))
	{
		if (!Pawn->IsLocallyControlled()) // vtable +0x7D8
		{
			return;
		}
	}
	else if (UWorld* World = GetWorld())
	{
		if (World->GetNetMode() == NM_Client)
		{
			return;
		}
	}

	FVector Additive = FVector::ZeroVector;
	FVector FirstNonAdditive = FVector::ZeroVector;
	bool bHaveNonAdditive = false;
	FVector Orientation = FVector::ZeroVector;
	for (const TPair<FString, FA2Gravity>& Pair : GravityModifiers)
	{
		const FA2Gravity& Gravity = Pair.Value;
		const FVector Scaled = Gravity.GravityDir * (double)Gravity.GravityScale;
		if (Gravity.bAffectsOrientation) // +0x1C
		{
			Orientation += Scaled;
		}
		if (Gravity.bIsAdditive) // +0x1E
		{
			Additive += Scaled;
		}
		else if (!bHaveNonAdditive)
		{
			FirstNonAdditive = Scaled;
			bHaveNonAdditive = !Scaled.Equals(FVector::ZeroVector, 0.0); // exact compare against FVector::ZeroVector
		}
	}

	float Strength = 0.f;
	if (Additive == FVector::ZeroVector && FirstNonAdditive == FVector::ZeroVector && GravityModifiers.Num() == 0)
	{
		TotalGravity.GravityDir = FVector::ZeroVector;
	}
	else
	{
		const FVector Total = FirstNonAdditive + Additive;
		const double SizeSquared = Total.SizeSquared();
		if (SizeSquared == 1.0)
		{
			TotalGravity.GravityDir = Total;
		}
		else if (SizeSquared >= 1e-8)
		{
			TotalGravity.GravityDir = Total * (1.0 / FMath::Sqrt(SizeSquared));
		}
		else
		{
			TotalGravity.GravityDir = FVector::ZeroVector;
		}
		Strength = (float)FMath::Sqrt(SizeSquared);
	}
	TotalGravity.GravityScale = Strength; // +0x188

	if (FMath::Abs(Orientation.X) > 1e-4 || FMath::Abs(Orientation.Y) > 1e-4 || FMath::Abs(Orientation.Z) > 1e-4)
	{
		OrientationGravityTargetUpVector = -Orientation.GetSafeNormal(1e-8); // GetSafeNormal also returns 1-length input unchanged
	}
	else
	{
		OrientationGravityTargetUpVector = FVector::ZeroVector;
	}

	if (!bGravityEnabled)
	{
		TotalGravity.GravityScale = 0.f;
	}
	TotalGravity.bInitialized = true; // +0x18D
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, OrientationGravityTargetUpVector, this); // rep index 5
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, TotalGravity, this);                     // rep index 3
}
