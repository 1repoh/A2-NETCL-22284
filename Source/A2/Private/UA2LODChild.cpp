// @reconstructed
// NOTE: UA2LODChild is a UInterface; the native IA2LODChild has one virtual (slot 2, OnLODUpdated) and two data members (+0x8 / +0xC),
// NOTE:   added by mc helper #23 from RegisterChild 0x1454bebe0 and the implementers' slot-2 bodies.
#include "UA2LODChild.h"

// IA2LODChild vtable slot 2, shipping 0x1452ee230 (default body; float store then bool store).
void IA2LODChild::OnLODUpdated(float Distance, bool bInView)
{
	LODDistance = Distance;
	bLODInView = bInView;
}
