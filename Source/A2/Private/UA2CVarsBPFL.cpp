// @reconstructed
// NOTE: Complete. GetHUDScale caches IConsoleManager::FindTConsoleVariableDataFloat("a2.HUD.Scale") in a function-static and
// NOTE:   returns its game-thread value, or 1.0 when the cvar doesn't exist. The Context parameter is unused. Ctor/dtor are defaults.
#include "UA2CVarsBPFL.h"
#include "HAL/IConsoleManager.h"

// native thunk 0x1452e35e0, impl 0x1453705d0
float UA2CVarsBPFL::GetHUDScale(const UObject* Context)
{
	static TConsoleVariableData<float>* HUDScaleCVar = IConsoleManager::Get().FindTConsoleVariableDataFloat(TEXT("a2.HUD.Scale"));
	if (HUDScaleCVar != nullptr)
	{
		return HUDScaleCVar->GetValueOnGameThread();
	}
	return 1.0f;
}
