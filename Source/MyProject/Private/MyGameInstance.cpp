#include "MyGameInstance.h"

void UMyGameInstance::SetCurrentStageIndex(const int32 NewStageIndex)
{
	CurrentStageIndex = FMath::Max(0, NewStageIndex);
}

void UMyGameInstance::SetTotalScore(const int32 NewTotalScore)
{
	TotalScore = FMath::Max(0, NewTotalScore);
}
