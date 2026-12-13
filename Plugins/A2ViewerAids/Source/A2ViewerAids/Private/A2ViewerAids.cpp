// Viewer-only aids (owner: Maya). Not part of the 1:1 reconstruction; see A2ProxyMaterials.cpp.
#include "Modules/ModuleManager.h"

void A2ProxyMaterials_Register();

class FA2ViewerAidsModule : public IModuleInterface
{
	virtual void StartupModule() override { A2ProxyMaterials_Register(); }
};
IMPLEMENT_MODULE(FA2ViewerAidsModule, A2ViewerAids);
