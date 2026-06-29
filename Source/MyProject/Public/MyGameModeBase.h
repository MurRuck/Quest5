#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"

class AItem;
class AMyGameState;
class ASpawnVolume;
class UMyGameInstance;
class UMyHUDWidget;

USTRUCT(BlueprintType)
struct FWaveData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wave", meta = (ClampMin = "1"))
	TArray<int32> SpawnCount;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wave", meta = (ClampMin = "0"))
	TArray<int32> TimeLimit;
};

UCLASS()
class MYPROJECT_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMyGameModeBase();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wave")
	TSubclassOf<AActor> ItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wave|Special Items")
	TSubclassOf<AActor> SlowItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wave|Special Items")
	TSubclassOf<AActor> TimeBonusItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wave|Special Items")
	TSubclassOf<AActor> BlindItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wave|Special Items", meta = (ClampMin = "0"))
	int32 SpecialItemSpawnCount = 5;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wave")
	TArray<FWaveData> Waves;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UMyHUDWidget> HUDWidgetClass;
	
	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartWave();

	UFUNCTION(BlueprintCallable, Category = "Game")
	bool HandleItemCollected(int32 ScoreAmount = 100);

	bool HandleItemCollectedFromItem(AItem* CollectedItem, int32 ScoreAmount = 100, bool bCountsTowardWaveCompletion = true);

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<ASpawnVolume> SpawnVolume;

	UPROPERTY()
	TObjectPtr<UMyHUDWidget> HUDWidget;

	UPROPERTY()
	TArray<TObjectPtr<AItem>> ActiveWaveItems;

	int32 CurrentStageIndex = 0;
	int32 CurrentWaveIndex = 0;
	int32 SpawnedItemCount = 0;
	bool bWaveActive = false;
	FTimerHandle CountdownTimerHandle;

	AItem* SpawnItem(TSubclassOf<AActor> ItemClassToSpawn);
	int32 SpawnItems(TSubclassOf<AActor> ItemClassToSpawn, int32 Count);
	void ClearActiveWaveItems();
	void FinishWave();
	void GameOver();
	void NextLevel();
	void StartCountDown();
	void CountDown();
	void CacheSpawnVolume();
	void CreateHUD();

	AMyGameState* GetMyGameState() const;
	UMyGameInstance* GetMyGameInstance() const;
};
