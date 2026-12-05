// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SlateWrapperTypes.h"
#include "GameFramework/Actor.h"
#include "Styling/SlateColor.h"
#include "ULuauPlugin.h"
#include "AScoreboard.generated.h"

class UAxTextRenderComponent;
class UGameTimeComponent;
class UMaterialInstance;
class UPrefabComponent;
class USceneComponent;
class UScoreComponent;
class UScoreboardUI;
class UStaticMeshComponent;
class UTackleballScoreboardWidget;
class UTexture2D;
class UTexture2DArray;
class UWidgetComponent;

// shipping size 0x388
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AScoreboard : public AActor, public ILuauPlugin
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bPlayersInArena = false; // 0x02A0
	UPROPERTY()
	FString StoredHomeTeamImageURL; // 0x02A8
	UPROPERTY()
	FString StoredAwayTeamImageURL; // 0x02B8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TObjectPtr<UTexture2D> HomeTeamImage; // 0x02C8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TObjectPtr<UTexture2D> AwayTeamImage; // 0x02D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UTexture2DArray> TeamLogos2DArray; // 0x02D8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstance> DefaultLogosMaterial; // 0x02E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPrefabComponent> PrefabComponent; // 0x02E8
	UPROPERTY(VisibleDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> SceneRoot; // 0x02F0
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UScoreboardUI> ScoreboardUI; // 0x02F8
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTackleballScoreboardWidget> ScoreboardParentWidget; // 0x0300
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> WidgetComponent; // 0x0308
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> ScoreboardMesh; // 0x0310
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> GameTimeText; // 0x0318
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGameTimeComponent> GameTimeComponent; // 0x0320
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UScoreComponent> ScoreComponent; // 0x0328
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 StoredHomeScore = 0; // 0x0330
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 StoredAwayScore = 0; // 0x0334
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FText StoredCountdownSeconds; // 0x0338
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float StoredGameTime = 0.f; // 0x0348
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 StoredHomeTeamSize = 0; // 0x034C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 StoredAwayTeamSize = 0; // 0x0350

	UFUNCTION(BlueprintPure, Category="A2")
	FSlateColor GetAwayTeamColors() const; // thunk 0x1453392e0
	UFUNCTION(BlueprintPure, Category="A2")
	FSlateColor GetHomeTeamColors() const; // thunk 0x145339660
	UFUNCTION()
	void OnConfigChanged(); // thunk 0x1453399b0
	UFUNCTION()
	void RecordForReplay(int32 HomeScore, int32 AwayScore); // thunk 0x145339ee0
	UFUNCTION()
	void ResetGoalInfoText(); // thunk 0x145339fd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayTeamColors(const FSlateColor& Color); // thunk 0x14533a030
	UFUNCTION()
	void SetAwayTeamImage(UTexture2D* Texture); // thunk 0x14533a0d0
	UFUNCTION()
	void SetAwayTeamImageByLogoIndex(uint8 Index); // thunk 0x14533a160
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeTeamColors(const FSlateColor& Color) const; // thunk 0x14533a1e0
	UFUNCTION()
	void SetHomeTeamImage(UTexture2D* Texture); // thunk 0x14533a280
	UFUNCTION()
	void SetHomeTeamImageByLogoIndex(uint8 Index); // thunk 0x14533a310
	UFUNCTION()
	void SetTeamImageFromURL(const int32 TeamIndex, const FString& URL); // thunk 0x14533a800
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetWidgetIndex(int32 Index); // thunk 0x14533a8e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateScoreboardGoalInfoText(const FText& GoalInfo, const int32 TeamWhoScored); // thunk 0x14533aa60
	UFUNCTION()
	void UpdateScoreboardTeamSizesText(const TArray<int32>& NewTeamSizes); // thunk 0x14533ab60
	UFUNCTION()
	void UpdateSideboardTeamRoster(const TArray<FString>& NewTeamRoster); // thunk 0x14533ac50
	UFUNCTION()
	void WidgetVisibilityChanged(ESlateVisibility NewVis); // thunk 0x14533ad30

	virtual void BeginPlay() override;                                      // 0x1453946b0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x14539e830
	virtual void Tick(float DeltaSeconds) override;                          // 0x1453c76a0
};
