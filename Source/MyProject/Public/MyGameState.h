#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MyGameState.generated.h"

UCLASS()
class MYPROJECT_API AMyGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Game")
	int32 GetRemainingTime() const { return RemainingTime; }

	UFUNCTION(BlueprintPure, Category = "Game")
	int32 GetScore() const { return Score; }

	UFUNCTION(BlueprintPure, Category = "Game")
	int32 GetCurrentWave() const { return CurrentWave; }

	UFUNCTION(BlueprintPure, Category = "Game")
	int32 GetHealth() const { return Health; }

	UFUNCTION(BlueprintPure, Category = "Game")
	int32 GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "Debuff")
	FText GetDebuffText() const;

	void SetRemainingTime(int32 NewRemainingTime);
	void DecreaseRemainingTime();
	void AddRemainingTime(int32 Amount);
	void AddScore(int32 Amount);
	void SetCurrentWave(int32 NewCurrentWave);
	void SetHealth(int32 NewHealth);
	void AddOrRefreshDebuff(const FName& DebuffName, int32 DurationSeconds);
	void DecreaseDebuffDurations();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(BlueprintGetter = GetRemainingTime, Category = "Game")
	int32 RemainingTime = 0;

	UPROPERTY(BlueprintGetter = GetScore, Category = "Game")
	int32 Score = 0;

	UPROPERTY(BlueprintGetter = GetCurrentWave, Category = "Game")
	int32 CurrentWave = 0;

	UPROPERTY(BlueprintGetter = GetHealth, Category = "Game")
	int32 Health = 100;

	UPROPERTY(BlueprintGetter = GetMaxHealth, Category = "Game")
	int32 MaxHealth = 100;

	UPROPERTY()
	TMap<FName, int32> ActiveDebuffs;
};
