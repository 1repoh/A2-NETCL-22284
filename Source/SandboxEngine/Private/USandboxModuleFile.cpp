// @reconstructed
// NOTE: Done: GetDataFilePath (slot 87) and GetDataFolderPath (slot 89). Slot 88 is the base's. No native UFUNCTIONs.
// NOTE: finding: the suffixes are appended without a separator ("<FullPath>_a2level/level.json"); IFileManager vslot +0xF8 is
// NOTE:   ConvertToAbsolutePathForExternalAppForRead (CreateDebugFileWriter is compiled out of shipping, shifting the slots by one).
#include "USandboxModuleFile.h"
#include "HAL/FileManager.h"

// slot 87, 0x1446dbb00
FString USandboxModuleFile::GetDataFilePath()
{
	FString Path = FullPath; // +0x30
	Path = IFileManager::Get().ConvertToAbsolutePathForExternalAppForRead(*Path);
	Path += "_a2level/level.json";
	return Path;
}

// slot 89, 0x1446dbc60
FString USandboxModuleFile::GetDataFolderPath()
{
	FString Path = FullPath;
	Path = IFileManager::Get().ConvertToAbsolutePathForExternalAppForRead(*Path);
	return Path + FString("_a2level");
}
