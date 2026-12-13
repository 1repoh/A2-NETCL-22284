// @reconstructed
// NOTE: Complete per the binary: the ctor (inlined in ictor 0x1452e6ce0) only forwards the initializer; GetLifetimeReplicatedProps
// NOTE:   (slot 62), BeginPlay (114), EndPlay (115) and PreInitializeComponents (163) all point at the shared empty body 0x140f9a450,
// NOTE:   i.e. the original overrides were `{}` WITHOUT Super calls (a PURE_VIRTUAL would be a fatal-error body in shipping).
// NOTE:   Kept faithful. Editor caveat: AActor::DispatchBeginPlay ensures that BeginPlay was routed, so Blueprint subclasses
// NOTE:   of this abstract class will hit that ensure and never get ReceiveBeginPlay, exactly as in shipping.
#include "AA2ItemBase.h"

// slot 62 (empty in shipping)
void AA2ItemBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
}

// slot 114 (empty in shipping)
void AA2ItemBase::BeginPlay()
{
}

// slot 115 (empty in shipping)
void AA2ItemBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
}

// slot 163 (empty in shipping)
void AA2ItemBase::PreInitializeComponents()
{
}
