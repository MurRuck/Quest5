#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MyGameInstance.generated.h"

UCLASS()
class MYPROJECT_API UMyGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Game Progress")
	int32 GetCurrentStageIndex() const { return CurrentStageIndex; }

	UFUNCTION(BlueprintCallable, Category = "Game Progress")
	void SetCurrentStageIndex(int32 NewStageIndex);

	UFUNCTION(BlueprintPure, Category = "Game Progress")
	int32 GetTotalScore() const { return TotalScore; }

	UFUNCTION(BlueprintCallable, Category = "Game Progress")
	void SetTotalScore(int32 NewTotalScore);

private:
	UPROPERTY()
	int32 CurrentStageIndex = 0;

	UPROPERTY()
	int32 TotalScore = 0;
};
