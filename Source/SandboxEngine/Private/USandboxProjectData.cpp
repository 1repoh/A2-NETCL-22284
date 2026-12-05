// @reconstructed
// NOTE: done: ctor defaults (via member initializers), SerializeProjectData (slot 87), RegisterWithProjectManager (slot 88, partial).
// NOTE: left: slot 88 inserts (DataSource -> Settings) into a native TMap in USandboxProjectManager at shipping +0x418 (0x1446AF210);
// NOTE:   that map isn't modeled yet. Slot 88 always returns false in shipping.
// NOTE: finding: binary layout: uint16 version (always 2), int32 ProjectType, int32 FormatVersion, [int32 if FormatVersion>=9], FGuid,
// NOTE:   then FProjectDataInstance as tagged properties. The read GUID is copied into DataSource.ProjectID.
#include "USandboxProjectData.h"
#include "USandboxEngine.h"
#include "USandboxProjectManager.h"

// slot 87, 0x1446d2120
void USandboxProjectData::SerializeProjectData(FArchive& Ar)
{
	SerializedVersion = 2;
	Ar << SerializedVersion;
	Ar << (int32&)ProjectType;
	Ar << FormatVersion;
	if (FormatVersion >= 9)
	{
		Ar << FormatSubVersion;
	}
	Ar << ProjectGuid;
	DataSource.ProjectID = ProjectGuid;
	FProjectDataInstance::StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)&Settings, FProjectDataInstance::StaticStruct(), nullptr);
}

// slot 88, 0x1447023c0
bool USandboxProjectData::RegisterWithProjectManager()
{
	if (SandboxEngine != nullptr)
	{
		USandboxProjectManager* ProjectManager = SandboxEngine->SandboxProjectManager;
		// TODO(ida 0x1446AF210): ProjectManager native TMap<FProjectSource, FProjectDataInstance> (shipping +0x418).Add(DataSource, Settings)
		(void)ProjectManager;
	}
	return false;
}
