// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"
#include "UReplayBuffer.generated.h"

/*
 * Replay frame archive format (original source A2/Private/Replays/ReplayFormat/FReplayXxx.cpp, per their log records).
 * Shipping free functions; the names are inferred (the operator<< ones return the archive like UE serializers do).
 * Frame layout: uint16 FrameSize (patched after writing), uint8 ReplayVersion (1..10), then version-specific fields.
 */
/** 0x145457110 (FReplayFrame.cpp). Loading: ReplayVersion is 0 when the frame could not be read. */
A2_API FArchive& operator<<(FArchive& Ar, FReplayFrame& Frame);
/** 0x145457960. */
A2_API FArchive& operator<<(FArchive& Ar, FReplayGameState& GameState);
/** 0x145478020 (FReplayPlayer.cpp). */
A2_API void SerializeReplayPlayer(FArchive& Ar, FReplayPlayer& Player, uint8 ReplayVersion);
/** Inlined into 0x145457110 (FReplaySpectator.cpp:63). */
A2_API void SerializeReplaySpectator(FArchive& Ar, FReplaySpectator& Spectator, uint8 ReplayVersion);
/** 0x145477ca0 (FReplayBall.cpp). */
A2_API void SerializeReplayBall(FArchive& Ar, FReplayBall& Ball, uint8 ReplayVersion);
/** 0x14547abb0 (FReplayTeamColor.cpp). */
A2_API void SerializeReplayTeamColor(FArchive& Ar, FReplayTeamColor& TeamColor, uint8 ReplayVersion);
/** 0x145477fc0 (the version argument is unused). */
A2_API void SerializeReplayCosmeticMaterialMetadata(FArchive& Ar, FReplayCosmeticMaterialMetadata& Metadata, uint8 ReplayVersion);
/** 0x145482e70: an FName as its string (saving: ToString; loading: FName(Len, Chars, FNAME_Add)). */
A2_API void SerializeReplayName(FArchive& Ar, FName& Name);

/**
 * Non-reflected playback options embedded in UReplayBuffer at +0x2F0 (ctor 0x1453382e0 writes +0x2F0/+0x2F1 = 1,
 * +0x2F8/+0x300 = 0, +0x308 = 1, +0x30C = 0, +0x310 word = 0). Passed as a whole to UA2ReplaySystem::ApplyFrame 0x145483e50.
 * Field names are inferred from how ApplyFrame uses them.
 */
struct FReplayPlaybackOptions
{
	bool bShowSpectators = true;        // +0x00 (ApplyFrame: Frame.Spectators are applied only when set)
	bool bShowBalls = true;             // +0x01 (ApplyFrame: Frame.Balls are applied only when set)
	TArray<FString> HiddenPlayerNames;  // +0x08 (ApplyFrame: players whose PlayerName matches, case-insensitive, are skipped)
	bool bInterpolate = true;           // +0x18 (UReplayBuffer +0x308; the replay tick passes it to GetFrameAtTimestamp)
	int32 Unknown1C = 0;                // +0x1C (zeroed by the ctor; no reader found yet)
	bool bClearCosmetics = false;       // +0x20 (ApplyFrame: clears the cosmetic name, zeroes 4 colours)
	bool bColorsFromPlayerName = false; // +0x21 (ApplyFrame: 4 colours derived from the CRC of PlayerName)
};

// shipping size 0x320
UCLASS(Blueprintable, BlueprintType)
class A2_API UReplayBuffer : public UObject
{
	GENERATED_BODY()

public:
	// TUniquePtr in shipping: InitInMemory 0x14547ec30 does Close() (vtable +0x1F8) then Reset(); StartRecordingToFile 0x145484e50
	// move-assigns IFileManager::CreateFileWriter's result with the self-assignment check.
	TUniquePtr<FArchive> FileReader; // +0x28 (file-based replays; DecodeFrameAtPosition 0x145477ad0)
	TUniquePtr<FArchive> FileWriter; // +0x30 (file-based recording; RecordFrame 0x145490290; DecodeFrameAtPosition falls back to it for TotalSize)

	UPROPERTY()
	TArray<FDateTime> FrameTimestampList; // 0x0038
	UPROPERTY()
	TArray<uint32> FramePositionList; // 0x0048
	UPROPERTY()
	TArray<uint32> KeyframeIndexList; // 0x0058
	UPROPERTY()
	TArray<uint8> Buffer; // 0x0068

	uint32 MaxBufferSize = 10000000;          // +0x78 (ctor 0x1453382e0: 0x989680)
	FMemoryReader MemoryReader = FMemoryReader(Buffer); // +0x80 (ctor: FMemoryReader 0x14176cd50(Buffer, false); Offset at +0x110)
	FMemoryWriter MemoryWriter = FMemoryWriter(Buffer); // +0x128 (ctor: inlined TMemoryWriter(Buffer): SetIsSaving(true), SetIsPersistent(false))
	int32 Unknown1D0 = 0;                     // +0x1D0 (ctor zeroes it; no reader found yet)
	FDateTime PlaybackTimestamp; // +0x1D8 (SetPlaybackTimestamp 0x1454837f0, GetPlaybackTimestamp 0x145468230)
	FDateTime StartTimestamp;    // +0x1E0 (GetStartTime 0x145468de0)
	FDateTime EndTimestamp;      // +0x1E8 (GetEndTime 0x145465ae0)
	FString FileName;            // +0x1F0 (StartRecordingToFile 0x145484e50 sets it; InitInMemory 0x14547ec30 empties it)
	// +0x200: a plain FArchive (ctor 0x1453382e0 inlines FArchive(): FArchiveState ctor 0x141121be0, then the FArchive vtable
	// 0x147350268, which differs from the FArchiveState one only in the dtor). No reader found.
	FArchive Pad_0200; // name kept for Generated/A2LayoutAsserts.cpp
	FReplayFrame CachedFrame;          // +0x290 (ctor 0x145454e10; GetFrameAtTimestamp 0x145465ba0 cache)
	FDateTime CachedFrameTimestamp;    // +0x2E0 (GetFrameAtTimestamp cache key)
	bool bCachedFrameInterpolated = false; // +0x2E8 (GetFrameAtTimestamp cache key)
	bool bIsInMemory = true;           // +0x2E9 (ctor sets 1; CopyFrom 0x145464400 refuses a source with 0: "Cannot copy from a file-based replay")

	UPROPERTY()
	bool bIsPlaying = false; // 0x02EA

	FReplayPlaybackOptions PlaybackOptions; // +0x2F0 (ApplyFrame 0x145483e50 third argument)
	float PlaybackRate = 1.f;               // +0x318 (ctor 1.0f; TickPlayback 0x145488810)

	UFUNCTION()
	FReplayFrame GetCurrentFrameCopy(bool bInterpolate); // thunk 0x145339320
	UFUNCTION()
	float GetDurationSeconds() const; // thunk 0x1453393e0
	UFUNCTION()
	FDateTime GetEndTime() const; // thunk 0x145339410
	UFUNCTION()
	FReplayFrame GetFrameAtTimeSecondsCopy(float TimeInSeconds, bool bInterpolate); // thunk 0x145339450
	UFUNCTION()
	FReplayFrame GetFrameAtTimestampCopy(const FDateTime& Time, bool bInterpolate); // thunk 0x145339560
	UFUNCTION()
	float GetPlaybackTimeSeconds() const; // thunk 0x1453396d0
	UFUNCTION()
	FDateTime GetPlaybackTimestamp() const; // thunk 0x145339700
	UFUNCTION()
	FDateTime GetStartTime() const; // thunk 0x145339740
	UFUNCTION()
	void LuauSetPlaybackTimestamp(const FDateTime& Time); // thunk 0x145339780
	UFUNCTION()
	void SetPlaybackTimeSeconds(float TimeInSeconds); // thunk 0x14533a600
	UFUNCTION()
	void SetPlaybackTimestamp(const FDateTime& Time, bool bClampToStartEnd); // thunk 0x14533a680

	/** 0x145465ba0: decodes (and optionally interpolates) the frame at Time into OutFrame; caches the result. */
	bool GetFrameAtTimestamp(FDateTime Time, FReplayFrame& OutFrame, bool bInterpolate);
	/** 0x145488810: advances PlaybackTimestamp while bIsPlaying; stops at either end. */
	void TickPlayback(float DeltaTime);
	/** 0x145464400: copies the recorded data of an in-memory replay (ReplayBuffer.cpp:604). */
	void CopyFrom(const UReplayBuffer* Source);
	/** 0x14547ec30: resets to an empty in-memory ring buffer (start/end = UtcNow) and closes any file archives. Name inferred. */
	void InitInMemory();
	/** 0x145490290: appends Frame (memory ring buffer or file writer) and records its position/timestamp. Name inferred. */
	void RecordFrame(FReplayFrame& Frame);
	/** 0x14546d5e0: loads a replay file (inflating a compressed one first) into memory or as a file reader, then indexes its frames. */
	bool LoadFromFile(const FString& Path, bool bLoadIntoMemory, float MinFrameInterval);
	/** Inlined into UInstantReplaySubsystem 0x145482840 (ReplayBuffer.cpp:408/415): writes Buffer to Path; in-memory buffers only. Name inferred. */
	void SaveToFile(const FString& Path);

private:
	/** 0x145477ad0 (ReplayBuffer.cpp:10-50): deserializes the frame at Position (in/out: advanced to the next frame). */
	bool DecodeFrameAtPosition(uint32& Position, FReplayFrame& OutFrame);
	/** 0x145473160: builds FramePositionList / FrameTimestampList and the start / end timestamps. Name inferred. */
	bool BuildFrameIndex(float MinFrameInterval);
	/** 0x14546c0f0: interpolates A towards B by Alpha IN PLACE (A is modified) and returns a copy of A. */
	static FReplayFrame InterpolateFrames(FReplayFrame& A, const FReplayFrame& B, float Alpha);
};

#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UReplayBuffer, FileReader) == 0x28, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, FileWriter) == 0x30, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, FrameTimestampList) == 0x38, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, Buffer) == 0x68, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, MaxBufferSize) == 0x78, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, MemoryReader) == 0x80, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, MemoryWriter) == 0x128, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, Unknown1D0) == 0x1D0, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, FileName) == 0x1F0, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, PlaybackTimestamp) == 0x1D8, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, StartTimestamp) == 0x1E0, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, EndTimestamp) == 0x1E8, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, Pad_0200) == 0x200, "UReplayBuffer layout");
static_assert(sizeof(FArchive) == 0x90, "UReplayBuffer +0x200 FArchive size");
static_assert(STRUCT_OFFSET(UReplayBuffer, CachedFrame) == 0x290, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, CachedFrameTimestamp) == 0x2E0, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, bCachedFrameInterpolated) == 0x2E8, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, bIsInMemory) == 0x2E9, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, bIsPlaying) == 0x2EA, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, PlaybackOptions) == 0x2F0, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, PlaybackOptions) + STRUCT_OFFSET(FReplayPlaybackOptions, bInterpolate) == 0x308, "UReplayBuffer layout");
static_assert(STRUCT_OFFSET(UReplayBuffer, PlaybackRate) == 0x318, "UReplayBuffer layout");
static_assert(sizeof(UReplayBuffer) == 0x320, "UReplayBuffer size");
#endif
