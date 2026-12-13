// @reconstructed
// NOTE: done: ctor, GetLifetimeReplicatedProps, BeginPlay, Client_StartSound_Implementation, Client_StopSound_Implementation,
// NOTE: MuteSound, OnRep_SoundPlaying, RestartSound, UnmuteSound (all of it). mc helper #4, offline capstone (pedis).
// NOTE: ictor 0x145338260 -> ctor 0x14540d280 (FObjectInitializer forwarded to AActor(const FObjectInitializer&) 0x1434ee930).
// NOTE: Own overrides (overrides.json): slot 62 GLRP 0x145425500, 84 ValidateGeneratedRepEnums 0x145339010 (UHT-generated),
// NOTE: 114 BeginPlay 0x145417ef0; new slots 227 Client_StopSound_Implementation 0x14541b270, 228 Client_StartSound_Implementation 0x14541b190.
// NOTE: UHT callers: 0x145338dd0 Client_StartSound (IDA had it misnamed "UnmuteSound"), 0x145338e10 DelayOnGameStartBeforeStartingSound,
// NOTE: 0x145338e50 StartSound. UnmuteSound impl is 0x1454488a0 (thunk tail-jump). 0x1437291c0 = UAudioComponent::SetSound.
// NOTE: UWorld+0x160 = GameState; GameState vslot 228 (+0x720) = AGameStateBase::GetServerWorldTimeSeconds.
// NOTE: No non-reflected members (AActor ends 0x298, reflected members cover 0x298..0x2C8). No tick settings in the ctor.
// NOTE: Header default initializers on soundStartTime/playOnStart/shouldLoop/muted (generated) emit zero-stores the shipping ctor
// NOTE: lacks (it only zeroes sounds and isSoundPlaying); left as-is because they sit on UPROPERTY lines (rule 2).
#include "AReplicatedSoundPlayer.h"
#include "Net/UnrealNetwork.h"
#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "Sound/SoundWave.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, sound) == 0x298, "AReplicatedSoundPlayer::sound +0x298");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, soundWave) == 0x2A0, "AReplicatedSoundPlayer::soundWave +0x2A0");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, sounds) == 0x2A8, "AReplicatedSoundPlayer::sounds +0x2A8");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, mesh) == 0x2B8, "AReplicatedSoundPlayer::mesh +0x2B8");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, soundStartTime) == 0x2C0, "AReplicatedSoundPlayer::soundStartTime +0x2C0");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, isSoundPlaying) == 0x2C4, "AReplicatedSoundPlayer::isSoundPlaying +0x2C4");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, playOnStart) == 0x2C5, "AReplicatedSoundPlayer::playOnStart +0x2C5");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, shouldLoop) == 0x2C6, "AReplicatedSoundPlayer::shouldLoop +0x2C6");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, muted) == 0x2C7, "AReplicatedSoundPlayer::muted +0x2C7");
static_assert(sizeof(AReplicatedSoundPlayer) == 0x2C8, "AReplicatedSoundPlayer size 0x2C8");
#endif

// ctor 0x14540d280. Subobject names are ANSI literals (FName ctor 0x14113a1b0).
AReplicatedSoundPlayer::AReplicatedSoundPlayer(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("mesh");
	sound = CreateDefaultSubobject<UAudioComponent>("soundComponent");
	SetRootComponent(mesh); // 0x14351e670
	bReplicates = true; // direct bitfield write: AActor+0x63 |= 8
}

// 0x145425500. Registration order as in shipping.
void AReplicatedSoundPlayer::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps); // AActor 0x143507d10
	DOREPLIFETIME(AReplicatedSoundPlayer, soundStartTime);
	DOREPLIFETIME(AReplicatedSoundPlayer, isSoundPlaying);
	DOREPLIFETIME(AReplicatedSoundPlayer, sound);
	DOREPLIFETIME(AReplicatedSoundPlayer, sounds);
	DOREPLIFETIME(AReplicatedSoundPlayer, soundWave);
}

// 0x145417ef0
void AReplicatedSoundPlayer::BeginPlay()
{
	Super::BeginPlay(); // AActor 0x1434f65a0
	// Shipping tests this for null (test rbx,rbx @0x145417efe) before the inlined HasAuthority() (Role +0x158 == 3).
	if (this != nullptr && HasAuthority() && playOnStart && !isSoundPlaying)
	{
		soundStartTime = static_cast<float>(GetWorld()->GetGameState()->GetServerWorldTimeSeconds());
		isSoundPlaying = true;
		StartSound();
	}
}

// native thunk 0x1453036d0 -> vslot 228, 0x14541b190
void AReplicatedSoundPlayer::Client_StartSound_Implementation(USoundWave* soundWaveArg)
{
	if (!muted && isSoundPlaying && sound && GetWorld() && GetWorld()->GetGameState())
	{
		sound->SetSound(soundWaveArg);
		// FadeIn(5.0f @0x147388294, 1.0f @0x14733d7ec, StartTime computed in double then cvtsd2ss, Linear)
		sound->FadeIn(5.0f, 1.0f, static_cast<float>(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() - soundStartTime));
	}
}

// native thunk 0x14345ff20 -> vslot 227, 0x14541b270
void AReplicatedSoundPlayer::Client_StopSound_Implementation()
{
	sound->Stop();
}

// native thunk 0x145339990 -> 0x145433e70
void AReplicatedSoundPlayer::MuteSound()
{
	sound->Stop();
	muted = true;
}

// native thunk 0x145339d90 -> 0x145437b40
void AReplicatedSoundPlayer::OnRep_SoundPlaying()
{
	if (isSoundPlaying && sound && GetWorld() && GetWorld()->GetGameState())
	{
		Client_StartSound(soundWave);
	}
	else if (isSoundPlaying && sound)
	{
		DelayOnGameStartBeforeStartingSound();
	}
}

// native thunk 0x145339ff0 -> 0x14543c8c0
void AReplicatedSoundPlayer::RestartSound()
{
	soundStartTime = static_cast<float>(GetWorld()->GetGameState()->GetServerWorldTimeSeconds());
	StartSound();
}

// native thunk 0x14533aa40 -> 0x1454488a0
void AReplicatedSoundPlayer::UnmuteSound()
{
	muted = false;
	if (isSoundPlaying)
	{
		Client_StartSound(soundWave);
	}
}
