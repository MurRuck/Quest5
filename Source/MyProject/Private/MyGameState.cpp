#include "MyGameState.h"

#include "MyGameInstance.h"

void AMyGameState::BeginPlay()
{
	Super::BeginPlay();

	if (const UMyGameInstance* MyGameInstance = Cast<UMyGameInstance>(GetGameInstance()))
	{
		Score = MyGameInstance->GetTotalScore();
	}
}

void AMyGameState::SetRemainingTime(const int32 NewRemainingTime)
{
	RemainingTime = FMath::Max(0, NewRemainingTime);
}

void AMyGameState::DecreaseRemainingTime()
{
	RemainingTime = FMath::Max(0, RemainingTime - 1);
}

void AMyGameState::AddRemainingTime(const int32 Amount)
{
	RemainingTime = FMath::Max(0, RemainingTime + Amount);
}

void AMyGameState::AddScore(const int32 Amount)
{
	Score = FMath::Max(0, Score + Amount);
}

void AMyGameState::SetCurrentWave(const int32 NewCurrentWave)
{
	CurrentWave = FMath::Max(0, NewCurrentWave);
}

void AMyGameState::SetHealth(const int32 NewHealth)
{
	Health = FMath::Clamp(NewHealth, 0, MaxHealth);
}

void AMyGameState::AddOrRefreshDebuff(const FName& DebuffName, const int32 DurationSeconds)
{
	if (DebuffName.IsNone() || DurationSeconds <= 0)
	{
		return;
	}

	ActiveDebuffs.FindOrAdd(DebuffName) = DurationSeconds;
}

void AMyGameState::DecreaseDebuffDurations()
{
	TArray<FName> ExpiredDebuffs;
	for (TPair<FName, int32>& Debuff : ActiveDebuffs)
	{
		--Debuff.Value;
		if (Debuff.Value <= 0)
		{
			ExpiredDebuffs.Add(Debuff.Key);
		}
	}

	for (const FName& DebuffName : ExpiredDebuffs)
	{
		ActiveDebuffs.Remove(DebuffName);
	}
}

FText AMyGameState::GetDebuffText() const
{
	if (ActiveDebuffs.IsEmpty())
	{
		return FText::FromString(TEXT("Debuff: None"));
	}

	FString DebuffText;
	for (const TPair<FName, int32>& Debuff : ActiveDebuffs)
	{
		if (!DebuffText.IsEmpty())
		{
			DebuffText.Append(TEXT("\n"));
		}

		DebuffText.Append(FString::Printf(TEXT("%s: %ds"), *Debuff.Key.ToString(), Debuff.Value));
	}

	return FText::FromString(DebuffText);
}
