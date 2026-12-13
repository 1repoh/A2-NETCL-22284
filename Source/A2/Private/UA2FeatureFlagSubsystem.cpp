// @reconstructed
// NOTE: done: AddFeatureFlag (0x145361f40), AddFeatureFlagWithValue (0x145362010), GetFeatureFlag (0x145370290), Initialize (0x145373730),
// NOTE:   GetWorld (slot 49, 0x140fe1300), BindToWorld (0x145379f90: "config"/"featureFlags" FindOrAddObject 0x145358380 + Subscribe 0x145358dd0),
// NOTE:   the subscription callback 0x145374750, ApplyFeatureFlagValue 0x145372580 + its helpers 0x145372990 (default value) / 0x145372700 (command line).
// NOTE: ctor 0x1452e1b30 is the implicit one (member initializers; +0x108 = FString("") is FNetVarSubscriptionHandle's default).
// NOTE: Finding: 0x145374750 does not rebuild FeatureFlagsByName; it re-applies every definition (same body as Initialize's third loop).
// NOTE: Finding: ApplyFeatureFlagValue's NetVars part only looks "config" -> "featureFlags" up and releases the refs (no value is read in shipping).
// NOTE: Runtime: the subscription registers only once UNetVarSystem's ctor 0x14464c430 builds the registry/manager (bin0 #10); no null guards added.
#include "UA2FeatureFlagSubsystem.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "Engine/World.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

namespace
{
	// Shipping: one shared A2-module FName global each (dynamic initializers 0x140efb466 / 0x140efbb46, ANSI FName ctor 0x14113a1b0), also read
	// by AVRPawn, AAxGameState and UA2OutOfBoundsComponent. File-local here until a shared key header is reconstructed.
	const FName NAME_NetVarConfig("config");             // 0x149C545F0
	const FName NAME_NetVarFeatureFlags("featureFlags"); // 0x149C54BC8
}

void UA2FeatureFlagSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	// All three loops iterate by-value copies (FString copy per element) in shipping.
	for (FA2FeatureFlag Def : FeatureFlagDefinitions)
	{
		FeatureFlagsByName.Add(Def.Name, Def); // 0x145357920
	}
	for (FA2FeatureFlagValue Value : FeatureFlagValues)
	{
		FeatureFlagValuesByName.Add(Value.Name, Value); // 0x145357b10
	}
	// Inlined in shipping: the same body as 0x145374750 (by-value copy, unchecked FeatureFlagsByName lookup, ApplyFeatureFlagValue 0x145372580).
	OnFeatureFlagsNetVarChanged();
}

// slot 49, 0x140fe1300
UWorld* UA2FeatureFlagSubsystem::GetWorld() const
{
	return BoundWorld; // +0x118
}

// native thunk 0x1452e2f60
void UA2FeatureFlagSubsystem::AddFeatureFlag(const FA2FeatureFlag& NewFlag)
{
	FeatureFlagsByName.Add(NewFlag.Name, NewFlag);
	ApplyFeatureFlagValue(FeatureFlagsByName.FindChecked(NewFlag.Name));
}

// native thunk 0x1452e3080
void UA2FeatureFlagSubsystem::AddFeatureFlagWithValue(const FA2FeatureFlag& NewFlag, const FA2FeatureFlagValue& NewValue)
{
	FA2FeatureFlag Flag;
	Flag.Name = NewFlag.Name;
	Flag.Type = NewFlag.Type;
	Flag.Defined = true;
	switch (NewFlag.Type)
	{
	case EA2FeatureFlagValueType::Bool:
		Flag.BoolVal = NewValue.BoolVal;
		break;
	case EA2FeatureFlagValueType::String:
		Flag.StringVal = NewValue.StringVal;
		break;
	case EA2FeatureFlagValueType::Int:
		Flag.IntVal = NewValue.IntVal;
		break;
	case EA2FeatureFlagValueType::Float:
		Flag.FloatVal = NewValue.FloatVal;
		break;
	}
	FeatureFlagsByName.Add(NewFlag.Name, Flag);
}

// native thunk 0x1452e34d0, impl 0x145370290
bool UA2FeatureFlagSubsystem::GetFeatureFlag(FName FlagName, FA2FeatureFlag& OutFlag)
{
	if (const FA2FeatureFlag* Found = FeatureFlagsByName.Find(FlagName))
	{
		OutFlag = *Found;
		return true;
	}
	return false;
}

// 0x145379f90
void UA2FeatureFlagSubsystem::BindToWorld(UWorld* InWorld)
{
#if !WITH_CASE_PRESERVING_NAME
	// Layout checks (inside a member for access to the protected members). Shipping offsets from 0x1452e1b30 / 0x145379f90 / 0x140fe1300.
	static_assert(STRUCT_OFFSET(UA2FeatureFlagSubsystem, FeatureFlagsByName) == 0x40, "shipping +0x40");
	static_assert(STRUCT_OFFSET(UA2FeatureFlagSubsystem, FeatureFlagValuesByName) == 0xA0, "shipping +0xA0");
	static_assert(STRUCT_OFFSET(UA2FeatureFlagSubsystem, bBoundToWorld) == 0xF0, "shipping +0xF0");
	static_assert(STRUCT_OFFSET(UA2FeatureFlagSubsystem, FeatureFlagsSubscription) == 0xF8, "shipping +0xF8");
	static_assert(STRUCT_OFFSET(UA2FeatureFlagSubsystem, BoundWorld) == 0x118, "shipping +0x118");
	static_assert(sizeof(UA2FeatureFlagSubsystem) == 0x120, "shipping size 0x120");
#endif

	BoundWorld = InWorld; // +0x118
	// Shipping order: subscribe into a temporary handle, run the callback once, release the path ref (0x144675a60), and only then move-assign the
	// handle into +0xF8 (0x14537a031). The immediately-invoked lambda keeps that order without default-constructing a local handle (shipping has
	// no FString ctor call here). INFERRED source shape.
	FeatureFlagsSubscription = [this]()
	{
		// UNetVarsManager::Get 0x144664960 on GetWorld() (vtable +0x188), netVarSystem (+0x58), GetRootRef 0x1411918e0.
		FNetVarRef FeatureFlagsRef = FNetVarRef::FindOrAddObject(UNetVarsManager::Get(GetWorld())->netVarSystem->GetRootRef(),
			NAME_NetVarConfig, NAME_NetVarFeatureFlags); // 0x145358380
		// Holder +0x30 = the subscription manager; template instance 0x145358dd0 bound to 0x145374750.
		FNetVarSubscriptionHandle NewSubscription = FeatureFlagsRef.Holder->SubscriptionManager->Subscribe(FeatureFlagsRef, this,
			&UA2FeatureFlagSubsystem::OnFeatureFlagsNetVarChanged);
		OnFeatureFlagsNetVarChanged(); // 0x145374750
		return NewSubscription;
	}();
	bBoundToWorld = true; // +0xF0
	OnFeatureFlagsNetVarChanged(); // 0x145374750 (tail call)
}

// 0x145374750
void UA2FeatureFlagSubsystem::OnFeatureFlagsNetVarChanged()
{
	for (FA2FeatureFlag Def : FeatureFlagDefinitions) // by-value copy (FString copy 0x140fbd730)
	{
		// No null check in shipping: a miss passes address 8 (pair + 8 with a null pair).
		ApplyFeatureFlagValue(FeatureFlagsByName.FindChecked(Def.Name)); // 0x145372580
	}
}

// 0x145372990
void UA2FeatureFlagSubsystem::ApplyFeatureFlagDefaultValue(FA2FeatureFlag& Flag)
{
	if (FeatureFlagValuesByName.Contains(Flag.Name))
	{
		// Shipping copies the value (non-const local), so the FString assignment below is the range assign (AssignRange 0x140fc1250).
		FA2FeatureFlagValue Value = FeatureFlagValuesByName.FindChecked(Flag.Name); // second lookup, no null check
		switch (Flag.Type)
		{
		case EA2FeatureFlagValueType::Bool:
			Flag.BoolVal = Value.BoolVal;
			Flag.Defined = true;
			break;
		case EA2FeatureFlagValueType::String:
			Flag.Defined = true;
			Flag.StringVal = Value.StringVal;
			break;
		case EA2FeatureFlagValueType::Int:
			Flag.IntVal = Value.IntVal;
			Flag.Defined = true;
			break;
		case EA2FeatureFlagValueType::Float:
			Flag.Defined = true;
			Flag.FloatVal = Value.FloatVal;
			break;
		}
	}
	else
	{
		// record 0x148552288, A2\Source\A2\Private\A2FeatureFlagSubsystem.cpp:108, LogTemp Warning
		UE_LOG(LogTemp, Warning, TEXT("Feature Flag %s wasn't provided a default value. It might still get a value through other means"), *Flag.Name.ToString());
	}
}

// 0x145372700 (this is not read)
void UA2FeatureFlagSubsystem::ApplyFeatureFlagCommandLineValue(FA2FeatureFlag& Flag)
{
	FString StringValue; // zeroed at entry, freed at exit
	switch (Flag.Type)
	{
	case EA2FeatureFlagValueType::Bool:
	{
		bool BoolValue;
		if (FParse::Bool(FCommandLine::Get(), *FString::Printf(TEXT("%s="), *Flag.Name.ToString()), BoolValue)) // 0x1410ba460, 0x141100070
		{
			Flag.BoolVal = BoolValue;
			Flag.Defined = true;
		}
		break;
	}
	case EA2FeatureFlagValueType::String:
		if (FParse::Value(FCommandLine::Get(), *FString::Printf(TEXT("%s="), *Flag.Name.ToString()), StringValue, true, nullptr)) // 0x141120f60
		{
			Flag.Defined = true;
			Flag.StringVal = StringValue; // non-const lvalue: range assign 0x140fc1250
		}
		break;
	case EA2FeatureFlagValueType::Int:
	{
		int32 IntValue;
		if (FParse::Value(FCommandLine::Get(), *FString::Printf(TEXT("%s="), *Flag.Name.ToString()), IntValue)) // 0x141120a30
		{
			Flag.IntVal = IntValue;
			Flag.Defined = true;
		}
		break;
	}
	case EA2FeatureFlagValueType::Float:
	{
		float FloatValue;
		if (FParse::Value(FCommandLine::Get(), *FString::Printf(TEXT("%s="), *Flag.Name.ToString()), FloatValue)) // 0x141120c80
		{
			Flag.FloatVal = FloatValue;
			Flag.Defined = true;
		}
		break;
	}
	}
}

// 0x145372580
void UA2FeatureFlagSubsystem::ApplyFeatureFlagValue(FA2FeatureFlag& Flag)
{
	ApplyFeatureFlagDefaultValue(Flag);     // 0x145372990
	ApplyFeatureFlagCommandLineValue(Flag); // 0x145372700
	if (UWorld* World = GetWorld()) // vtable +0x188
	{
		UNetVarsManager* NetVarsManager = UNetVarsManager::Get(World); // 0x144664960
		// NOTE: shipping also has three more TOptional<FNetVarRef> stack slots (bIsSet cleared at 0x1453725de..0x1453725e6) that are
		// never set and only run their (no-op, unset) destructors at 0x145372677..0x1453726c8. They read and write nothing, so there is
		// no behaviour to reconstruct (compiler stack slots of unset optionals).
		TOptional<FNetVarRef> ConfigRef = NetVarsManager->netVarSystem->GetRootRef().FindChild(NAME_NetVarConfig, false); // 0x1411918e0, 0x1446401d0
		if (ConfigRef.IsSet())
		{
			// Looked up and released at once; no value is read in shipping.
			TOptional<FNetVarRef> FeatureFlagsRef = ConfigRef.GetValue().FindChild(NAME_NetVarFeatureFlags, false); // 0x1446401d0
		}
	}
}
