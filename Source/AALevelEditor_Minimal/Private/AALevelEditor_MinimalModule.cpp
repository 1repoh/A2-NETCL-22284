// @reconstructed (no own code: verified registrant init 0x140ef6320, FStaticallyLinkedModuleRegistrant<FDefaultModuleImpl> ctor 0x141181e60, InitializeModule 0x141191c70, vtable 0x14738b520)
// NOTE: mc helper #33 verify sweep. The static initializer 0x140ef6320 builds FLazyName(L"AALevelEditor_Minimal") and calls the shared
// NOTE:   registrant ctor 0x141181e60 (RegisterStaticallyLinkedModule), whose delegate method InitializeModule 0x141191c70
// NOTE:   does `new` of an 8-byte object with vtable 0x14738b520: ~dtor 0x140fc04e0, StartupModule/PreUnloadCallback/
// NOTE:   PostLoadCallback/ShutdownModule = empty 0x140f9a450, SupportsDynamicReloading/SupportsAutomaticShutdown = true
// NOTE:   0x140b9c1f0, IsGameModule = false 0x140f9a580. All IModuleInterface defaults, i.e. FDefaultModuleImpl (an empty
// NOTE:   custom module class would fold to the same code and vtable). Same registrant/vtable as 7 other game modules.
#include "Modules/ModuleManager.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, AALevelEditor_Minimal);
