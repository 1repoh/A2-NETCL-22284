// @reconstructed
// NOTE: Real vtable 0x148492350 (decomp\virtuals entry is a sibling's). Overrides: Initialize 0x14542ea80, Deinitialize 0x145420e80.
// NOTE: Left (TODO ida): the two global native delegates at 0x1495DFA50 / 0x1495DFA68 (both bound to handler 0x145436D70),
// NOTE:   the GameInstance-side object from 0x14470DC80 (delegate at +0x38, or at (+0x58)+0x48 when +0x58 is set; handlers
// NOTE:   0x145436390 / 0x1454363D0), and Deinitialize's first call 0x1454488C0(this).
#include "UA2NetFilteringSubsystem.h"
#include "UNetVarsManager.h"
#include "Subsystems/SubsystemCollection.h"

// slot 88, 0x14542ea80
void UA2NetFilteringSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UNetVarsManager::StaticClass());
	// TODO(ida 0x143900890): <global delegate 0x1495DFA50>.AddUObject(this, <0x145436D70>);
	// TODO(ida 0x143900890): <global delegate 0x1495DFA68>.AddUObject(this, <0x145436D70>);
	// TODO(ida 0x14470DC80): bind to the GameInstance-side delegate (see NOTE).
}

// slot 89, 0x145420e80
void UA2NetFilteringSubsystem::Deinitialize()
{
	// TODO(ida 0x1454488C0): called with this first.
	// TODO(ida 0x1410F0BE0): <global delegate 0x1495DFA50>.RemoveAll(this); <global delegate 0x1495DFA68>.RemoveAll(this);
}
