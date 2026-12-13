// @reconstructed
// NOTE: Real vtable 0x1483e8f30 overrides the dtor, BeginDestroy, OnRegister, CreateRenderState_Concurrent, SendRenderDynamicData_Concurrent and DestroyRenderState_Concurrent.
// NOTE: DestroyRenderState_Concurrent (0x1451d9b70) is a bare Super tail-call, so it is omitted. Unmodeled native member at +0x2D0 (render-side pointer).
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the AActor/USceneComponent parent ctor; the real vtable was diffed with vtdiff.py from the InternalConstructor.
#include "UA2VisibilityRoomManagerComponent.h"

// 0x1451d4440
void UA2VisibilityRoomManagerComponent::BeginDestroy()
{
	// TODO(ida 0x1451d4446): 0x141114ca0(&global 0x1495C1590, member +0x2D0), which releases the render-side object.
	Super::BeginDestroy();
}

// 0x1451de270
void UA2VisibilityRoomManagerComponent::OnRegister()
{
	Super::OnRegister();
	// TODO(ida 0x1451de27e): looks up GetWorld() in a static per-world TMap and binds this component to the world's visibility manager.
}

// 0x1451d71b0
void UA2VisibilityRoomManagerComponent::CreateRenderState_Concurrent(FRegisterComponentContext* Context)
{
	// TODO(ida 0x1451df150): creates the render-side object (+0x2D0) before Super. Shipping evaluates GetWorld() first when +0x2D0 is null.
	Super::CreateRenderState_Concurrent(Context);
}

// 0x1451e0a60
void UA2VisibilityRoomManagerComponent::SendRenderDynamicData_Concurrent()
{
	// TODO(ida 0x1451e08d0): pushes dynamic visibility data to the render-side object.
	Super::SendRenderDynamicData_Concurrent();
}
