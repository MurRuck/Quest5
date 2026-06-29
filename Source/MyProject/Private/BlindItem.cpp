#include "BlindItem.h"

#include "MyGameState.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"

ABlindItem::ABlindItem()
{
	ScoreAmount = 0;
	bCountsTowardWaveCompletion = false;
}

void ABlindItem::ApplyItemEffect(ACharacter* CollectingCharacter)
{
	if (!CollectingCharacter)
	{
		return;
	}

	UCameraComponent* CameraComponent = CollectingCharacter->FindComponentByClass<UCameraComponent>();
	if (!CameraComponent)
	{
		return;
	}

	const float OriginalFOV = CameraComponent->FieldOfView;
	CameraComponent->SetFieldOfView(BlindFOV);

	const TWeakObjectPtr<UCameraComponent> CameraComponentWeak = CameraComponent;
	FTimerDelegate RestoreDelegate = FTimerDelegate::CreateLambda([CameraComponentWeak, OriginalFOV]()
	{
		if (CameraComponentWeak.IsValid())
		{
			CameraComponentWeak->SetFieldOfView(OriginalFOV);
			UE_LOG(LogTemp, Warning, TEXT("Blind item ended"));
		}
	});

	FTimerHandle RestoreTimerHandle;
	GetWorldTimerManager().SetTimer(RestoreTimerHandle, RestoreDelegate, BlindDuration, false);

	if (AMyGameState* MyGameState = GetWorld()->GetGameState<AMyGameState>())
	{
		MyGameState->AddOrRefreshDebuff(TEXT("Blind"), FMath::CeilToInt(BlindDuration));
	}

	UE_LOG(LogTemp, Warning, TEXT("Blind item applied for %.1f seconds"), BlindDuration);
}
