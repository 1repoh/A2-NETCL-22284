// @reconstructed
// NOTE: Done: SerializeCompiledData (NEW slot 87, 0x1446d1da0) and the FProjectSource string form it uses: ProjectSourceToString
// NOTE:   0x1446fda30 and ParseProjectSource 0x1446d5690 (with its inlined FProjectSource::IsValidChecked logs, LogTemp).
#include "USandboxCompiledProjectData.h"

namespace
{
	// 0x1495801b8 (byte, 1): the ProjectLinkVersion a parsed source starts with.
	constexpr uint8 SandboxProjectLinkVersion = 1;
}

// 0x1446fda30
FString USandboxCompiledProjectData::ProjectSourceToString(const FProjectSource& Source)
{
	FString Result;
	Result += "1;";
	switch (Source.DataSource) // +0x14
	{
	case EProjectSource::BakedFile: Result += "f;"; break;
	case EProjectSource::LiveFile:  Result += "l;"; break;
	case EProjectSource::Cloud:     Result += "c;"; break;
	default: break;
	}
	switch ((int32)Source.Type) // +0x18: 1 g, 2 q, 3 p (Unknown writes nothing)
	{
	case 1: Result += "g;"; break;
	case 2: Result += "q;"; break;
	case 3: Result += "p;"; break;
	default: break;
	}
	Result += Source.ProjectID.ToString(EGuidFormats::Digits); // 0x1410d96c0

	if (Source.DataSource == EProjectSource::BakedFile || Source.DataSource == EProjectSource::LiveFile)
	{
		Result += FString(TEXT(";")) + Source.SaveTime.ToString(TEXT("%Y-%m-%d-%H-%M-%S")); // 0x1410f41f0, format 0x1495e0e08
	}
	else if (Source.DataSource == EProjectSource::Cloud)
	{
		if (Source.VersionIdentifier.DigestString.Len() > 0) // FString ArrayNum (+0x30) > 1
		{
			// 0x14472b980: "%08d-%s"
			Result += FString(TEXT(";")) + FString::Printf(TEXT("%08d-%s"), Source.VersionIdentifier.VersionNumber, *Source.VersionIdentifier.DigestString);
		}
		else
		{
			Result += TEXT(";");
		}
		if (Source.VersionRange.IsSet()) // +0x68
		{
			Result += FString(TEXT(";")) + Source.VersionRange.GetValue().ToString(); // 0x1446fdc90
		}
	}
	return Result;
}

// 0x1446d5690
FProjectSource USandboxCompiledProjectData::ParseProjectSource(const FString& String)
{
	FProjectSource Result;
	Result.ProjectLinkVersion = SandboxProjectLinkVersion;

	TArray<FString> Fields;
	String.ParseIntoArray(Fields, TEXT(";"), false); // 0x140fc7ec0
	const int32 Num = Fields.Num();
	if (Num != 3 && Num != 5 && Num != 6)
	{
		return Result;
	}

	FString SourceField, KindField, IdField, VersionField, RangeField;
	if (Num == 3)
	{
		// Legacy form "<source>;<kind>;<id>-<rest>" (field 0 is the source; there is no leading version field).
		SourceField = Fields[0];
		KindField = Fields[1];
		FString Rest = Fields[2];
		Rest.Split(TEXT("-"), &IdField, &VersionField); // 0x140fcdd90
	}
	else
	{
		SourceField = Fields[1];
		KindField = Fields[2];
		IdField = Fields[3];
		VersionField = Fields[4];
		if (Num == 6)
		{
			RangeField = Fields[5];
		}
	}

	if (FCString::Stricmp(*KindField, TEXT("g")) == 0) { Result.Type = (EProjectType)1; } // 0x140ff4540
	if (FCString::Stricmp(*KindField, TEXT("q")) == 0) { Result.Type = (EProjectType)2; }
	if (FCString::Stricmp(*KindField, TEXT("p")) == 0) { Result.Type = (EProjectType)3; }

	const bool bBaked = FCString::Stricmp(*SourceField, TEXT("f")) == 0;
	const bool bLive = !bBaked && FCString::Stricmp(*SourceField, TEXT("l")) == 0;
	if (bBaked || bLive)
	{
		Result.DataSource = bBaked ? EProjectSource::BakedFile : EProjectSource::LiveFile;
		FDateTime::Parse(VersionField, Result.SaveTime); // 0x1410eb720
		FGuid::Parse(IdField, Result.ProjectID);         // 0x1410eb9a0
		Result.VersionIdentifier.VersionNumber = 0;
	}
	else if (FCString::Stricmp(*SourceField, TEXT("c")) == 0)
	{
		Result.DataSource = EProjectSource::Cloud;
		FGuid::Parse(IdField, Result.ProjectID);
		if (VersionField.Len() > 0)
		{
			FString NumberString, Digest;
			VersionField.Split(TEXT("-"), &NumberString, &Digest);
			Result.VersionIdentifier.VersionNumber = FCString::Atoi(*NumberString); // _wtoi
			Result.VersionIdentifier.DigestString = Digest;
		}
		if (RangeField.Len() > 0)
		{
			// 0x1446f17f0 per " || " part (a leading letter makes it a channel name); a failing part leaves VersionRange unset (0x1446c2f50)
			Result.VersionRange = FReleaseVersionRange::Parse(RangeField);
			// TODO(mothership 0x1446d5690): resolving the range to a concrete cloud release is the Mothership side's job (not implemented).
		}
	}
	else
	{
		return Result;
	}

	// Inlined FProjectSource::IsValidChecked (LogTemp)
	if (!Result.ProjectID.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("FProjectSource::IsValidChecked ProjectID.IsValid()")); // 0x14804dbf0
	}
	else if (Result.Type == EProjectType::Unknown)
	{
		UE_LOG(LogTemp, Error, TEXT("FProjectSource::IsValidChecked Type == EProjectType::Unknown")); // 0x14804dcd0
	}
	else if (Result.DataSource == EProjectSource::Cloud)
	{
		if (!Result.VersionRange.IsSet() && Result.VersionIdentifier.VersionNumber == 0)
		{
			UE_LOG(LogTemp, Error, TEXT("FProjectSource::IsValidChecked DataSource == EProjectSource::Cloud && VersionIdentifier.VersionNumber == 0")); // 0x14804dd70
		}
	}
	else if (Result.VersionIdentifier.VersionNumber != 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("FProjectSource::IsValidChecked DataSource != EProjectSource::Cloud && VersionIdentifier.VersionNumber != 0")); // 0x14804de68
	}
	return Result;
}

// slot 87, 0x1446d1da0
void USandboxCompiledProjectData::SerializeCompiledData(FArchive& Ar)
{
	uint16 Version = 2; // a local in shipping (not stored)
	Ar << Version;
	Ar << (int32&)ProjectType; // +0x44
	Ar << FormatVersion;       // +0x30
	Ar << ProjectGuid;         // +0x34 (0x1410d5760)
	if (Version <= 1)
	{
		DataSource.ProjectID = ProjectGuid; // +0xA4
	}
	else
	{
		FString SourceString = ProjectSourceToString(DataSource); // +0xA0
		Ar << SourceString;                                       // 0x140fbec70
		if (Ar.IsLoading())
		{
			DataSource = ParseProjectSource(SourceString); // move-assign 0x1446c3af0
		}
	}
	FProjectDataInstance::StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)&Settings, FProjectDataInstance::StaticStruct(), nullptr); // +0x48, 0x1411fb2a0
}

// ctor 0x1446a2ed0 (shipping; UObject() first). DataSource.ProjectLinkVersion = 1 comes from the FProjectSource initializer.
USandboxCompiledProjectData::USandboxCompiledProjectData()
{
	FormatVersion = 1; // +0x30 (qword store 1: also zeroes +0x34)
}
