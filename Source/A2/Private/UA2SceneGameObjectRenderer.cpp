// @reconstructed
// NOTE: (mc #60) Done: ctor 0x1453d7da0 (and its non-reflected members). The destructor 0x1452e27b0 only destroys members.
#include "UA2SceneGameObjectRenderer.h"

// Shipping layout; editor builds grow UObject (case-preserving FName), as in the other A2 classes.
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2SceneGameObjectRenderer, ISMComponent) == 0x28, "UA2SceneGameObjectRenderer::ISMComponent (shipping +0x28)");
static_assert(STRUCT_OFFSET(UA2SceneGameObjectRenderer, StaticMesh) == 0x30, "UA2SceneGameObjectRenderer::StaticMesh (shipping +0x30)");
static_assert(STRUCT_OFFSET(UA2SceneGameObjectRenderer, Material) == 0x38, "UA2SceneGameObjectRenderer::Material (shipping +0x38)");
static_assert(STRUCT_OFFSET(UA2SceneGameObjectRenderer, SourceComponent) == 0x40, "UA2SceneGameObjectRenderer::SourceComponent (shipping +0x40)");
static_assert(STRUCT_OFFSET(UA2SceneGameObjectRenderer, Bounds) == 0x48, "UA2SceneGameObjectRenderer::Bounds (shipping +0x48)");
static_assert(STRUCT_OFFSET(UA2SceneGameObjectRenderer, BoundsRadius) == 0x80, "UA2SceneGameObjectRenderer::BoundsRadius (shipping +0x80)");
static_assert(STRUCT_OFFSET(UA2SceneGameObjectRenderer, bHasCosmetic) == 0x84, "UA2SceneGameObjectRenderer::bHasCosmetic (shipping +0x84)");
static_assert(STRUCT_OFFSET(UA2SceneGameObjectRenderer, bIsBatchable) == 0x85, "UA2SceneGameObjectRenderer::bIsBatchable (shipping +0x85)");
static_assert(STRUCT_OFFSET(UA2SceneGameObjectRenderer, InstanceCountPerLOD) == 0x88, "UA2SceneGameObjectRenderer::InstanceCountPerLOD (shipping +0x88)");
static_assert(STRUCT_OFFSET(UA2SceneGameObjectRenderer, LODStats) == 0x98, "UA2SceneGameObjectRenderer::LODStats (shipping +0x98)");
static_assert(sizeof(UA2SceneGameObjectRenderer) == 0xA8, "UA2SceneGameObjectRenderer shipping size 0xA8");
#endif

// 0x1453d7da0: ISMComponent = nullptr, the three weak pointers reset, BoundsRadius = 1.0f, both flags (one uint16 store) false,
// both arrays empty. Bounds (+0x48..+0x7F) is left as is.
UA2SceneGameObjectRenderer::UA2SceneGameObjectRenderer()
{
}
