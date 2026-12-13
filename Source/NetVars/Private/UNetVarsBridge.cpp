// @reconstructed
// NOTE: mc helper #33 verify sweep. Done: ctor. The class has no other own code.
// NOTE:   ictor 0x144641f70 ignores the incoming initializer and calls FObjectInitializer::Get() 0x1413785e0 for the
// NOTE:   UActorComponent ctor 0x143702c00, so the source declared the default ctor UNetVarsBridge(). Its body clears
// NOTE:   +0x42 bit 1 = PrimaryComponentTick.bCanEverTick (FTickFunction at +0x38, bitfield byte +0xA, bit 0 is
// NOTE:   bTickEvenWhenPaused). vtables: primary 0x148021988 (149 slots) and IInterface_AssetUserData 0x148021e30 both equal
// NOTE:   UActorComponent's (0x147c947a0 / 0x147c94c48) except slot 0 (dtors 0x1446511e0 / thunk 0x144650190).
// NOTE:   0 UFUNCTIONs, 0 properties, size 0xA8 = UActorComponent, no hidden members. StaticClass 0x14463b0d0 call sites
// NOTE:   0x1452d7105 (ALevelEditorPawn ctor) and 0x1454d9e91 (AVRPawn ctor) are their CreateDefaultSubobject("Net Var Bridge").
#include "UNetVarsBridge.h"

UNetVarsBridge::UNetVarsBridge()
{
	PrimaryComponentTick.bCanEverTick = false;
}
