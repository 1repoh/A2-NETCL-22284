// @reconstructed
// NOTE: Complete: BuildTemplate (slot 87, 0x145419720; real vtable 0x1484958f0, the decomp\virtuals entry is a sibling's).
// NOTE: Same shape as UA2MassPhysicsEntityTrait: 0x144754a50 = UE::Mass::Utils::GetEntityManagerChecked(World) (result unused);
// NOTE:   each 0x1411aed60 (TypeAdded) + 0x1447448b0 (Fragments bitset add) pair is an inlined FMassEntityTemplateBuildContext::AddFragment<T>().
// NOTE:   Bit-index getters (FMassFragmentBitSet struct tracker): FA2EntityFragment 0x1453d0270, FA2PlayerReplicatedDataFragment 0x1453d0350,
// NOTE:   FA2PlayerCosmeticsFragment 0x145408350, FA2PlayerTransformsFragment 0x1453d03c0, FA2PlayerStateFragment 0x1454083c0.
#include "UA2MassPlayerEntityTrait.h"
#include "MassEntityTemplateRegistry.h"
#include "MassEntityUtils.h"

// slot 87, shipping 0x145419720
void UA2MassPlayerEntityTrait::BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const
{
	FMassEntityManager& EntityManager = UE::Mass::Utils::GetEntityManagerChecked(World);
	(void)EntityManager;

	BuildContext.AddFragment<FA2EntityFragment>();
	BuildContext.AddFragment<FA2PlayerReplicatedDataFragment>();
	BuildContext.AddFragment<FA2PlayerCosmeticsFragment>();
	BuildContext.AddFragment<FA2PlayerTransformsFragment>();
	BuildContext.AddFragment<FA2PlayerStateFragment>();
}
