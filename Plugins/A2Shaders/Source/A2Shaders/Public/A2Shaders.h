// @reconstructed
// Shipping source: C:\p4\a2-ugs-ci\A2\Plugins\A2Shaders\Source\Private\A2Shaders.cpp (from the UE_LOG record at 0x1483f2558).
// Module registrant init 0x140eedbe0 constructs the log category "A2Shaders" (0x149c4f140). The only non-default module slot
// is StartupModule 0x1451f3500. The class name is inferred from the "A2ShadersModule" string near the module data.
#pragma once

#include "Modules/ModuleManager.h"

DECLARE_LOG_CATEGORY_EXTERN(A2Shaders, Log, All);

class FA2ShadersModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
};
