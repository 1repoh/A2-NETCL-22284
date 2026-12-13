// @reconstructed
// NOTE: Complete: BuildTemplate (slot 87, 0x145419660). ctor is inlined into the ictor (initializer forwarded, nothing else).
// NOTE: Findings: 0x144754a50 = UE::Mass::Utils::GetEntityManagerChecked(World) (result unused here);
// NOTE:   0x1411aed60 + 0x1447448b0 = inlined FMassEntityTemplateBuildContext::AddFragment<T>() (TypeAdded + Fragments bitset add);
// NOTE:   0x1453d0270 / 0x145408270 = FMassFragmentBitSet struct-tracker index of FA2EntityFragment / FA2PhysicsSyncFragment.
#include "UA2MassPhysicsEntityTrait.h"
#include "MassEntityTemplateRegistry.h"
#include "MassEntityUtils.h"

// slot 87, shipping 0x145419660
void UA2MassPhysicsEntityTrait::BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const
{
	FMassEntityManager& EntityManager = UE::Mass::Utils::GetEntityManagerChecked(World);
	(void)EntityManager;

	BuildContext.AddFragment<FA2EntityFragment>();
	BuildContext.AddFragment<FA2PhysicsSyncFragment>();
}
