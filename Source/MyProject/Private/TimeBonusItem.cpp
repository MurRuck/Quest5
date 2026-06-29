#include "TimeBonusItem.h"

#include "MyGameState.h"
#include "Engine/World.h"

ATimeBonusItem::ATimeBonusItem()
{
	ScoreAmount = 0;
	bCountsTowardWaveCompletion = false;
}

void ATimeBonusItem::ApplyItemEffect(ACharacter* CollectingCharacter)
{
	if (AMyGameState* MyGameState = GetWorld()->GetGameState<AMyGameState>())
	{
		MyGameState->AddRemainingTime(BonusTime);
		UE_LOG(LogTemp, Warning, TEXT("Time bonus item added %d seconds"), BonusTime);
	}
}
