// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AkAudioTypes.h"
#include "MovieSceneTrack.h"
#include "UMovieSceneAkTrack.generated.h"

class UMovieSceneSection;

// shipping size 0xB0
UCLASS(Blueprintable, BlueprintType, Abstract)
class AKAUDIO_API UMovieSceneAkTrack : public UMovieSceneTrack
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UMovieSceneSection>> Sections; // 0x0098
	UPROPERTY()
	bool bIsAMasterTrack = false; // 0x00A8

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;

	// engine pure virtuals (bodies to reconstruct)
	virtual bool IsEmpty() const override;
	virtual bool SupportsType(TSubclassOf<UMovieSceneSection> SectionClass) const override;
	virtual void AddSection(UMovieSceneSection& Section) override;
	virtual class UMovieSceneSection* CreateNewSection() override;
	virtual const TArray<UMovieSceneSection*>& GetAllSections() const override;
	virtual bool HasSection(const UMovieSceneSection& Section) const override;
	virtual void RemoveSection(UMovieSceneSection& Section) override;
	virtual void RemoveSectionAt(int32 SectionIndex) override;
	virtual FText GetDisplayName() const override;
};
