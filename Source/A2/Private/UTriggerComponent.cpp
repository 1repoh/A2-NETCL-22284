// NOTE: (mc helper #27) done: ctor 0x14538cb80, BeginPlay (slot 118) 0x145395300; layout asserted.
// NOTE: Left (why the class is not marked): slot 206 0x1453ba310 (LuauSlot206_DrawImGuiDebug) is an ImGui panel and the project has no
// NOTE:   ImGui library (ImGui::Button 0x144440d30, same blocker as UBasicButtonComponent slot 206). The visibility check is real, the
// NOTE:   two buttons are a TODO.
// NOTE: Slots verified against the ULuauBehavior vtable 0x148036720: only 0 (implicit dtor 0x14534a230), 118 and 206 differ. No UFUNCTIONs.
// NOTE: The shipping class tail +0x458..+0x45F is alignment padding (USceneComponent is 16-byte aligned); the ctor never writes it.
#include "UTriggerComponent.h"
#include "Components/StaticMeshComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(ULuauBehavior) == 0x450, "ULuauBehavior shipping size 0x450");
static_assert(STRUCT_OFFSET(UTriggerComponent, meshComponent) == 0x450, "shipping +0x450");
static_assert(sizeof(UTriggerComponent) == 0x460, "UTriggerComponent shipping size 0x460");
#endif

// 0x14538cb80: default ctor (ULuauBehavior() 0x1446c0250 without an initializer). ComponentName (+0x360) is move-assigned from a
// temporary FString built from the ANSI literal (FString_Ansi).
UTriggerComponent::UTriggerComponent()
{
	ComponentName = FString("trigger");
}

// slot 118, 0x145395300: jmp 0x1446cc040 (ULuauBehavior::BeginPlay, itself a folded jmp to UActorComponent::BeginPlay)
void UTriggerComponent::BeginPlay()
{
	Super::BeginPlay();
}

// slot 206, 0x1453ba310. meshComponent is read directly each time (+0x450); IsVisible = vtable +0x510 (USceneComponent slot 162).
void UTriggerComponent::LuauSlot206_DrawImGuiDebug()
{
	if (meshComponent)
	{
		const bool bMeshVisible = meshComponent->IsVisible();
		// TODO(ida 0x144440d30): ImGui::Button(label, ImVec2(0, 0)); the project has no ImGui library. Shipping:
		//   if (bMeshVisible) { if (ImGui::Button("Hide Trigger")) meshComponent->SetVisibility(false, true); }  // 0x1437f2740
		//   else if (ImGui::Button("Show Trigger")) meshComponent->SetVisibility(true, true);
		(void)bMeshVisible;
	}
}
