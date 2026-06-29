#include "SlowItem.h"

#include "MyGameState.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

ASlowItem::ASlowItem()
{
	ScoreAmount = 0;
	bCountsTowardWaveCompletion = false;
}

void ASlowItem::ApplyItemEffect(ACharacter* CollectingCharacter)
{
	if (!CollectingCharacter)
	{
		return;
	}

	UCharacterMovementComponent* MovementComponent = CollectingCharacter->GetCharacterMovement();
	if (!MovementComponent)
	{
		return;
	}

	const float OriginalWalkSpeed = MovementComponent->MaxWalkSpeed;
	MovementComponent->MaxWalkSpeed = OriginalWalkSpeed * FMath::Clamp(SlowMultiplier, 0.0f, 1.0f);

	const TWeakObjectPtr<UCharacterMovementComponent> MovementComponentWeak = MovementComponent;
	FTimerDelegate RestoreDelegate = FTimerDelegate::CreateLambda([MovementComponentWeak, OriginalWalkSpeed]()
	{
		if (MovementComponentWeak.IsValid())
		{
			MovementComponentWeak->MaxWalkSpeed = OriginalWalkSpeed;
			UE_LOG(LogTemp, Warning, TEXT("Slow item ended"));
		}
	});

	FTimerHandle RestoreTimerHandle;
	GetWorldTimerManager().SetTimer(RestoreTimerHandle, RestoreDelegate, SlowDuration, false);

	if (AMyGameState* MyGameState = GetWorld()->GetGameState<AMyGameState>())
	{
		MyGameState->AddOrRefreshDebuff(TEXT("Slow"), FMath::CeilToInt(SlowDuration));
	}

	UE_LOG(LogTemp, Warning, TEXT("Slow item applied for %.1f seconds"), SlowDuration);
}
