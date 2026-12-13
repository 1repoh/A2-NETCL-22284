#include "SandboxSerializationVersion.h"
#include "Misc/EngineVersion.h"
#include "UObject/ObjectVersion.h"

namespace
{
	// 0x140ea3a60 entries (32 bytes: key, FPackageFileVersion +4, FEngineVersionBase +16)
	struct FSandboxBlobVersion
	{
		FPackageFileVersion PackageVersion;
		FEngineVersionBase EngineVersion;
	};

	const TMap<uint8, FSandboxBlobVersion>& BlobVersions()
	{
		static const TMap<uint8, FSandboxBlobVersion> Versions = {
			{ 1, { FPackageFileVersion(522, (EUnrealEngineObjectUE5Version)1008), FEngineVersionBase(5, 1, 1, 0x80000000u) } },
			{ 2, { FPackageFileVersion(522, (EUnrealEngineObjectUE5Version)1012), FEngineVersionBase(5, 4, 1, 0x80000000u) } },
		};
		return Versions;
	}
}

void SandboxApplySerializationVersion(FArchive& Ar, uint8 Version)
{
	if (Version == GSandboxSerializationVersion)
	{
		return;
	}
	const FSandboxBlobVersion* Found = BlobVersions().Find(Version);
	if (Found == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Unknown serialization version %d"), (int32)Version); // log record 0x14a0b02f8
		return;
	}
	Ar.SetUEVer(Found->PackageVersion);         // vtable +0x108
	Ar.SetEngineVer(Found->EngineVersion);      // vtable +0xF8
}
