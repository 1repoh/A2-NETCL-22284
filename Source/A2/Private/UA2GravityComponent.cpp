// @reconstructed
// NOTE: Done (pawn helper #8): GetGravityDir (impl 0x145370480), GetGravityImpulse (impl 0x1453704A0); both called directly by AVRPawn.
// NOTE: Left: every other UFUNCTION body (TODO stubs from the generator).
#include "UA2GravityComponent.h"
#include "Net/UnrealNetwork.h"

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
	// TODO: reconstruct from IDA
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

// native thunk 0x1452e8840
FA2Gravity UA2GravityComponent::GetGravityModifier(const FString& ownerName)
{
	// TODO: reconstruct from IDA
	return FA2Gravity();
}

// native thunk 0x1452e8950
float UA2GravityComponent::GetGravityScale() const
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x1452e8ab0
FVector UA2GravityComponent::GetOrientationGravityTargetUpVector() const
{
	// TODO: reconstruct from IDA
	return FVector();
}

// native thunk 0x1452e8af0
FA2Gravity UA2GravityComponent::GetTotalGravity() const
{
	// TODO: reconstruct from IDA
	return FA2Gravity();
}

// native thunk 0x1452e8b30
bool UA2GravityComponent::HasGravityModifiers() const
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x1452e8b60
bool UA2GravityComponent::IsZeroG() const
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x1452e8b90
FVector UA2GravityComponent::LuauGetGravity()
{
	// TODO: reconstruct from IDA
	return FVector();
}

// native thunk 0x1452e8950
float UA2GravityComponent::LuauGetStrength()
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x1452e8bd0
FVector UA2GravityComponent::LuauGetUpDirection()
{
	// TODO: reconstruct from IDA
	return FVector();
}

// native thunk 0x1452e8c10
FQuat UA2GravityComponent::LuauGetUpRotation()
{
	// TODO: reconstruct from IDA
	return FQuat();
}

// native thunk 0x1452e9380
void UA2GravityComponent::RemoveGravityModifier(const FString& ownerName)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452e9490
void UA2GravityComponent::SetGravityEnabled(bool bIsAffected)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452e9520
void UA2GravityComponent::SetGravityModifier(const FString& ownerName, const FA2Gravity& gravity)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452e9720
void UA2GravityComponent::UpdateTotalGravity()
{
	// TODO: reconstruct from IDA
}

