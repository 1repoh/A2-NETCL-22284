// @reconstructed
// NOTE: done: ctor defaults (via member initializers), SerializeProjectData (slot 87), SaveToFolder (slot 88; the base only registers with the project manager).
// NOTE: Slot 88 inserts (DataSource -> Settings) into USandboxProjectManager::ProjectDataBySource (+0x418, 0x1446AF210) and always
// NOTE:   returns false in shipping.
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

// slot 88, 0x1447023c0 (FolderPath is unused by the base)
bool USandboxProjectData::SaveToFolder(const FString& FolderPath)
{
	if (SandboxEngine != nullptr)
	{
		USandboxProjectManager* ProjectManager = SandboxEngine->SandboxProjectManager;
		// 0x1447023c0: SandboxEngine (+0x28) -> SandboxProjectManager (+0xD0) -> ProjectDataBySource (+0x418).Add(copy of DataSource (+0xA8),
		// copy of Settings (+0x50)) (0x1446AF210). Returns false either way.
		ProjectManager->ProjectDataBySource.Add(DataSource, Settings);
	}
	return false;
}

// ctor 0x1446aa300 (shipping; UObject() first). DataSource.ProjectLinkVersion = 1 comes from the FProjectSource initializer.
USandboxProjectData::USandboxProjectData()
{
	FormatVersion = 1; // +0x34
}
