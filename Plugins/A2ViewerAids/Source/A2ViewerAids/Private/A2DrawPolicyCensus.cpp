// Viewer aid (owner: Maya). Not part of the 1:1 reconstruction.
//
// a2.DrawPolicyCensus [PassName=BasePass]
//   Observes, on the render thread, which shaders the scene's cached mesh draw commands actually use, and therefore
//   which lightmap policy each draw selected (the policy is part of the base-pass shader type name, e.g.
//   TBasePassPSTLightMapPolicyLQ / ...HQ / ...A2LQ / FNoLightMapPolicy). Reads FMeshDrawCommand::DebugData, which exists
//   in Development editor builds (MESH_DRAW_COMMAND_DEBUG_DATA). Covers both the per-primitive cached draw list and the
//   dynamic-instancing state buckets (counted once per bucket and once per instance).

#include "CoreMinimal.h"
#include "HAL/IConsoleManager.h"
#include "Editor.h"
#include "Engine/World.h"
#include "SceneInterface.h"
#include "RenderingThread.h"
#include "MeshPassProcessor.h"
#include "ScenePrivate.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2DrawPolicyCensus, Log, All);

#if MESH_DRAW_COMMAND_DEBUG_DATA
// FMeshDrawCommand::DebugData is private (friend FMeshDrawEvent only). Standard explicit-instantiation member-pointer
// access, so the engine header stays untouched.
template<typename Tag, typename Tag::Type M> struct TA2PrivateAccess { friend typename Tag::Type A2Get(Tag) { return M; } };
struct FA2DebugDataTag { using Type = FMeshDrawCommandDebugData FMeshDrawCommand::*; friend Type A2Get(FA2DebugDataTag); };
template struct TA2PrivateAccess<FA2DebugDataTag, &FMeshDrawCommand::DebugData>;

struct FA2PolicyRow
{
	int32 Commands = 0;   // distinct cached commands (cached list entries + state buckets)
	int32 Instances = 0;  // cached list entries + state bucket instance counts
	TSet<FName> Examples;
};

static void A2TallyCommand(TMap<FString, FA2PolicyRow>& Rows, const FMeshDrawCommand& Cmd, int32 Count)
{
	const FMeshDrawCommandDebugData& D = Cmd.*A2Get(FA2DebugDataTag());
	const FShaderType* PSType = D.PixelShader.IsValid() ? D.PixelShader.GetType() : nullptr;
	const FShaderType* VSType = D.VertexShader.IsValid() ? D.VertexShader.GetType() : nullptr;
	const FString Key = FString::Printf(TEXT("%s | %s | %s"),
		PSType ? PSType->GetName() : TEXT("(no PS)"),
		VSType ? VSType->GetName() : TEXT("(no VS)"),
		D.VertexFactoryType ? D.VertexFactoryType->GetName() : TEXT("(no VF)"));
	FA2PolicyRow& Row = Rows.FindOrAdd(Key);
	Row.Commands++;
	Row.Instances += Count;
	if (Row.Examples.Num() < 3 && !D.ResourceName.IsNone()) { Row.Examples.Add(D.ResourceName); }
}
#endif

static void A2DrawPolicyCensus(const TArray<FString>& Args)
{
#if MESH_DRAW_COMMAND_DEBUG_DATA
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	FScene* Scene = (World && World->Scene) ? World->Scene->GetRenderScene() : nullptr;
	if (!Scene) { UE_LOG(LogA2DrawPolicyCensus, Warning, TEXT("a2.DrawPolicyCensus: no render scene")); return; }

	EMeshPass::Type Pass = EMeshPass::BasePass;
	if (Args.Num() > 0)
	{
		for (int32 P = 0; P < EMeshPass::Num; ++P)
		{
			if (Args[0].Equals(GetMeshPassName((EMeshPass::Type)P), ESearchCase::IgnoreCase)) { Pass = (EMeshPass::Type)P; }
		}
	}

	ENQUEUE_RENDER_COMMAND(A2DrawPolicyCensus)([Scene, Pass](FRHICommandListImmediate&)
	{
		TMap<FString, FA2PolicyRow> Rows;
		int32 ListCmds = 0, BucketCmds = 0;
		for (const FMeshDrawCommand& Cmd : Scene->CachedDrawLists[Pass].MeshDrawCommands)
		{
			A2TallyCommand(Rows, Cmd, 1);
			ListCmds++;
		}
		for (auto It = Scene->CachedMeshDrawCommandStateBuckets[Pass].begin(); It != Scene->CachedMeshDrawCommandStateBuckets[Pass].end(); ++It)
		{
			const auto& Pair = *It;
			A2TallyCommand(Rows, Pair.Key, (int32)Pair.Value.Num);
			BucketCmds++;
		}
		Rows.ValueSort([](const FA2PolicyRow& A, const FA2PolicyRow& B) { return A.Instances > B.Instances; });
		UE_LOG(LogA2DrawPolicyCensus, Display, TEXT("drawpolicy pass %s: %d cached-list commands, %d state buckets, %d distinct PS|VS|VF"),
			GetMeshPassName(Pass), ListCmds, BucketCmds, Rows.Num());
		TMap<FString, int32> ByPolicy;
		for (const TPair<FString, FA2PolicyRow>& R : Rows)
		{
			FString Examples;
			for (const FName& N : R.Value.Examples) { Examples += N.ToString() + TEXT(" "); }
			UE_LOG(LogA2DrawPolicyCensus, Display, TEXT("drawpolicy %6d inst %5d cmds  %s  e.g. %s"), R.Value.Instances, R.Value.Commands, *R.Key, *Examples);
			// Policy = the part of the PS name after the base-pass prefix (TBasePassPS<Policy>[Skylight]).
			FString PS, Rest;
			R.Key.Split(TEXT(" | "), &PS, &Rest);
			FString Policy = PS;
			Policy.RemoveFromStart(TEXT("TBasePassPS"));
			Policy.RemoveFromEnd(TEXT("Skylight"));
			ByPolicy.FindOrAdd(Policy) += R.Value.Instances;
		}
		ByPolicy.ValueSort([](int32 A, int32 B) { return A > B; });
		for (const TPair<FString, int32>& P : ByPolicy)
		{
			UE_LOG(LogA2DrawPolicyCensus, Display, TEXT("drawpolicy POLICY %6d  %s"), P.Value, *P.Key);
		}
	});
	FlushRenderingCommands();
#else
	UE_LOG(LogA2DrawPolicyCensus, Warning, TEXT("a2.DrawPolicyCensus needs MESH_DRAW_COMMAND_DEBUG_DATA (Development editor)"));
#endif
}

static FAutoConsoleCommand GA2DrawPolicyCensusCmd(TEXT("a2.DrawPolicyCensus"), TEXT("a2.DrawPolicyCensus [MeshPassName=BasePass]: tally of cached draw commands by PS|VS|VF type (lightmap policy per draw)"),
	FConsoleCommandWithArgsDelegate::CreateStatic(&A2DrawPolicyCensus));
