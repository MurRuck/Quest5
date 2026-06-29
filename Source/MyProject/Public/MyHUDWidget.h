#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MyHUDWidget.generated.h"

class UButton;
class UTextBlock;
class UWidget;

UCLASS()
class MYPROJECT_API UMyHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowInGameUI();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowGameOverUI();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowGameClearUI();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UWidget> InGameUI;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UWidget> GameOverUI;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UWidget> GameClearUI;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Button_0;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Button_1;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Button;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowPrivateAccess = "true"))
	TObjectPtr<UTextBlock> Score;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowPrivateAccess = "true"))
	TObjectPtr<UTextBlock> RemainingTimeText;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowPrivateAccess = "true"))
	TObjectPtr<UTextBlock> HealthText;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowPrivateAccess = "true"))
	TObjectPtr<UTextBlock> WaveText;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowPrivateAccess = "true"))
	TObjectPtr<UTextBlock> DebuffText;

	UFUNCTION()
	void HandleStartButtonClicked();

	UFUNCTION()
	void HandleReturnToMainButtonClicked();

	void SetUiState(bool bShowInGame, bool bShowGameOver, bool bShowGameClear);
	void EnsureStatusTextWidgets();
	void UpdateStatusText();
};
