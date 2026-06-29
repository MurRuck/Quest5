#include "MyHUDWidget.h"

#include "MyGameInstance.h"
#include "MyGameModeBase.h"
#include "MyGameState.h"
#include "Components/Button.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

void UMyHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ShowInGameUI();
	EnsureStatusTextWidgets();
	UpdateStatusText();

	if (Button_0)
	{
		Button_0->OnClicked.AddUniqueDynamic(this, &UMyHUDWidget::HandleStartButtonClicked);
	}

	if (Button_1)
	{
		Button_1->OnClicked.AddUniqueDynamic(this, &UMyHUDWidget::HandleReturnToMainButtonClicked);
	}

	if (Button)
	{
		Button->OnClicked.AddUniqueDynamic(this, &UMyHUDWidget::HandleReturnToMainButtonClicked);
	}

	if (const UMyGameInstance* MyGameInstance = Cast<UMyGameInstance>(GetGameInstance()))
	{
		if (Button_0 && MyGameInstance->GetCurrentStageIndex() > 0)
		{
			Button_0->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

void UMyHUDWidget::NativeTick(const FGeometry& MyGeometry, const float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	UpdateStatusText();
}

void UMyHUDWidget::EnsureStatusTextWidgets()
{
	UPanelWidget* InGamePanel = Cast<UPanelWidget>(InGameUI);
	if (!InGamePanel)
	{
		return;
	}

	auto AddStatusText = [this, InGamePanel](
		TObjectPtr<UTextBlock>& TextBlock,
		const FName Name,
		const FString& DefaultText,
		const FVector2D Position,
		const FVector2D Size)
	{
		if (TextBlock)
		{
			return;
		}

		TextBlock = NewObject<UTextBlock>(this, Name);
		TextBlock->SetText(FText::FromString(DefaultText));
		TextBlock->SetColorAndOpacity(FSlateColor(FLinearColor::White));
		TextBlock->SetShadowOffset(FVector2D(1.0f, 1.0f));
		TextBlock->SetShadowColorAndOpacity(FLinearColor::Black);

		UPanelSlot* PanelSlot = InGamePanel->AddChild(TextBlock);
		if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(PanelSlot))
		{
			CanvasSlot->SetPosition(Position);
			CanvasSlot->SetSize(Size);
		}
	};

	AddStatusText(WaveText, TEXT("WaveText"), TEXT("Wave: 0"), FVector2D(40.0f, 132.0f), FVector2D(220.0f, 32.0f));
	AddStatusText(DebuffText, TEXT("DebuffText"), TEXT("Debuff: None"), FVector2D(40.0f, 168.0f), FVector2D(280.0f, 80.0f));
}

void UMyHUDWidget::UpdateStatusText()
{
	const AMyGameState* MyGameState = GetWorld() ? GetWorld()->GetGameState<AMyGameState>() : nullptr;
	if (!MyGameState)
	{
		return;
	}

	if (WaveText)
	{
		WaveText->SetText(FText::FromString(FString::Printf(
			TEXT("Wave: %d"),
			MyGameState->GetCurrentWave())));
	}

	if (DebuffText)
	{
		DebuffText->SetText(MyGameState->GetDebuffText());
	}
}

void UMyHUDWidget::ShowInGameUI()
{
	SetUiState(true, false, false);
}

void UMyHUDWidget::ShowGameOverUI()
{
	SetUiState(false, true, false);
}

void UMyHUDWidget::ShowGameClearUI()
{
	SetUiState(false, false, true);
}

void UMyHUDWidget::HandleStartButtonClicked()
{
	UE_LOG(LogTemp, Warning, TEXT("button"));
	if (AMyGameModeBase* GameMode = GetWorld()->GetAuthGameMode<AMyGameModeBase>())
	{
		GameMode->StartWave();
		if (Button_0)
		{
			Button_0->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

void UMyHUDWidget::HandleReturnToMainButtonClicked()
{
	if (UMyGameInstance* MyGameInstance = Cast<UMyGameInstance>(GetGameInstance()))
	{
		MyGameInstance->SetCurrentStageIndex(0);
		MyGameInstance->SetTotalScore(0);
	}

	UGameplayStatics::OpenLevel(this, FName(TEXT("ThirdPersonMap")));
}

void UMyHUDWidget::SetUiState(const bool bShowInGame, const bool bShowGameOver, const bool bShowGameClear)
{
	if (InGameUI)
	{
		InGameUI->SetVisibility(bShowInGame ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	if (GameOverUI)
	{
		GameOverUI->SetVisibility(bShowGameOver ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	if (GameClearUI)
	{
		GameClearUI->SetVisibility(bShowGameClear ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}
