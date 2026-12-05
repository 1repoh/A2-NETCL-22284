#include "UMovieSceneAkTrack.h"


// engine pure virtual
bool UMovieSceneAkTrack::IsEmpty() const
{
	// TODO: reconstruct from IDA
	return {};
}

// engine pure virtual
bool UMovieSceneAkTrack::SupportsType(TSubclassOf<UMovieSceneSection> SectionClass) const
{
	// TODO: reconstruct from IDA
	return {};
}

// engine pure virtual
void UMovieSceneAkTrack::AddSection(UMovieSceneSection& Section)
{
	// TODO: reconstruct from IDA
}

// engine pure virtual
class UMovieSceneSection* UMovieSceneAkTrack::CreateNewSection()
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// engine pure virtual
const TArray<UMovieSceneSection*>& UMovieSceneAkTrack::GetAllSections() const
{
	// TODO: reconstruct from IDA
	static std::decay_t<const TArray<UMovieSceneSection*>&> Dummy;
	return Dummy;
}

// engine pure virtual
bool UMovieSceneAkTrack::HasSection(const UMovieSceneSection& Section) const
{
	// TODO: reconstruct from IDA
	return {};
}

// engine pure virtual
void UMovieSceneAkTrack::RemoveSection(UMovieSceneSection& Section)
{
	// TODO: reconstruct from IDA
}

// engine pure virtual
void UMovieSceneAkTrack::RemoveSectionAt(int32 SectionIndex)
{
	// TODO: reconstruct from IDA
}

// engine pure virtual
FText UMovieSceneAkTrack::GetDisplayName() const
{
	// TODO: reconstruct from IDA
	return {};
}

#include "UObject/LinkerLoad.h"
void UMovieSceneAkTrack::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}
