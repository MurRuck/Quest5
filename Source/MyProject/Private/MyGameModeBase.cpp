#include "MyGameModeBase.h"

#include "Item.h"
#include "MyGameInstance.h"
#include "MyGameState.h"
#include "MyHUDWidget.h"
#include "BlindItem.h"
#include "SlowItem.h"
#include "SpawnVolume.h"
#include "TimeBonusItem.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AMyGameModeBase::AMyGameModeBase()
{
	GameStateClass = AMyGameState::StaticClass();
	SlowItemClass = ASlowItem::StaticClass();
	TimeBonusItemClass = ATimeBonusItem::StaticClass();
	BlindItemClass = ABlindItem::StaticClass();

	static ConstructorHelpers::FClassFinder<AActor> SlowItemBlueprint(TEXT("/Game/BP/BP_SlowItem"));
	if (SlowItemBlueprint.Succeeded())
	{
		SlowItemClass = SlowItemBlueprint.Class;
	}

	static ConstructorHelpers::FClassFinder<AActor> TimeBonusItemBlueprint(TEXT("/Game/BP/BP_TimeBonusItem"));
	if (TimeBonusItemBlueprint.Succeeded())
	{
		TimeBonusItemClass = TimeBonusItemBlueprint.Class;
	}

	static ConstructorHelpers::FClassFinder<AActor> BlindItemBlueprint(TEXT("/Game/BP/BP_BlindItem"));
	if (BlindItemBlueprint.Succeeded())
	{
		BlindItemClass = BlindItemBlueprint.Class;
	}
}

void AMyGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	if (const UMyGameInstance* MyGameInstance = GetMyGameInstance())
	{
		CurrentStageIndex = MyGameInstance->GetCurrentStageIndex();
	}

	CacheSpawnVolume();
	CreateHUD();
	
	if (CurrentStageIndex > 0)
	{
		StartWave();
	}
}

void AMyGameModeBase::StartWave()
{
	if (bWaveActive)
	{
		return;
	}

	if (!Waves.IsValidIndex(CurrentStageIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("No wave data for stage %d"), CurrentStageIndex + 1);
		return;
	}

	const FWaveData& StageData = Waves[CurrentStageIndex];
	if (!StageData.SpawnCount.IsValidIndex(CurrentWaveIndex) ||
		!StageData.TimeLimit.IsValidIndex(CurrentWaveIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("No data for wave %d"), CurrentWaveIndex + 1);
		return;
	}

	ClearActiveWaveItems();

	SpawnedItemCount = 0;
	bWaveActive = true;
	SpawnedItemCount = SpawnItems(ItemClass, StageData.SpawnCount[CurrentWaveIndex]);

	TSubclassOf<AActor> SlowClassToSpawn = SlowItemClass;
	if (!SlowClassToSpawn)
	{
		SlowClassToSpawn = ASlowItem::StaticClass();
	}

	TSubclassOf<AActor> TimeBonusClassToSpawn = TimeBonusItemClass;
	if (!TimeBonusClassToSpawn)
	{
		TimeBonusClassToSpawn = ATimeBonusItem::StaticClass();
	}

	TSubclassOf<AActor> BlindClassToSpawn = BlindItemClass;
	if (!BlindClassToSpawn)
	{
		BlindClassToSpawn = ABlindItem::StaticClass();
	}

	SpawnItems(SlowClassToSpawn, SpecialItemSpawnCount);
	SpawnItems(TimeBonusClassToSpawn, SpecialItemSpawnCount);
	SpawnItems(BlindClassToSpawn, SpecialItemSpawnCount);

	if (SpawnedItemCount == 0)
	{
		bWaveActive = false;
		ClearActiveWaveItems();
		UE_LOG(LogTemp, Warning, TEXT("Wave could not start because no items were spawned"));
		return;
	}

	if (AMyGameState* MyGameState = GetMyGameState())
	{
		MyGameState->SetCurrentWave(CurrentWaveIndex + 1);
		MyGameState->SetRemainingTime(StageData.TimeLimit[CurrentWaveIndex]);
	}

	UE_LOG(LogTemp, Warning, TEXT("Wave %d Start"), CurrentWaveIndex + 1);
	StartCountDown();
}

AItem* AMyGameModeBase::SpawnItem(TSubclassOf<AActor> ItemClassToSpawn)
{
	if (!ItemClassToSpawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("ItemClass is not set"));
		return nullptr;
	}

	const FVector Location = SpawnVolume
		? SpawnVolume->GetRandomSpawnLocation()
		: FVector(FMath::RandRange(400, 2000), FMath::RandRange(100, 2500), FMath::RandRange(0, 250));

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AItem* SpawnedItem = GetWorld()->SpawnActor<AItem>(
		ItemClassToSpawn,
		Location,
		FRotator::ZeroRotator,
		SpawnParameters);

	if (SpawnedItem)
	{
		ActiveWaveItems.Add(SpawnedItem);
	}

	return SpawnedItem;
}

int32 AMyGameModeBase::SpawnItems(TSubclassOf<AActor> ItemClassToSpawn, const int32 Count)
{
	int32 SpawnedCount = 0;
	for (int32 Index = 0; Index < Count; ++Index)
	{
		if (SpawnItem(ItemClassToSpawn))
		{
			++SpawnedCount;
		}
	}

	return SpawnedCount;
}

bool AMyGameModeBase::HandleItemCollected(const int32 ScoreAmount)
{
	return HandleItemCollectedFromItem(nullptr, ScoreAmount, true);
}

bool AMyGameModeBase::HandleItemCollectedFromItem(
	AItem* CollectedItem,
	const int32 ScoreAmount,
	const bool bCountsTowardWaveCompletion)
{
	if (!bWaveActive)
	{
		UE_LOG(LogTemp, Warning, TEXT("Item collection ignored because no wave is active"));
		return false;
	}

	AMyGameState* MyGameState = GetMyGameState();
	if (!MyGameState)
	{
		UE_LOG(LogTemp, Error, TEXT("Item collection failed because MyGameState is not active"));
		return false;
	}

	MyGameState->AddScore(ScoreAmount);
	if (CollectedItem)
	{
		ActiveWaveItems.Remove(CollectedItem);
	}

	if (bCountsTowardWaveCompletion)
	{
		SpawnedItemCount = FMath::Max(0, SpawnedItemCount - 1);
	}

	UE_LOG(LogTemp, Warning, TEXT("Item collected. Score: %d, Remaining items: %d"),
		MyGameState->GetScore(), SpawnedItemCount);

	if (bCountsTowardWaveCompletion && SpawnedItemCount == 0)
	{
		FinishWave();
	}

	return true;
}

void AMyGameModeBase::FinishWave()
{
	bWaveActive = false;
	GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
	ClearActiveWaveItems();
	++CurrentWaveIndex;

	const FWaveData& StageData = Waves[CurrentStageIndex];
	const int32 WaveCount = FMath::Min(StageData.SpawnCount.Num(), StageData.TimeLimit.Num());
	if (CurrentWaveIndex < WaveCount)
	{
		StartWave();
		return;
	}

	CurrentWaveIndex = 0;
	++CurrentStageIndex;

	if (UMyGameInstance* MyGameInstance = GetMyGameInstance())
	{
		MyGameInstance->SetCurrentStageIndex(CurrentStageIndex);
		if (const AMyGameState* MyGameState = GetMyGameState())
		{
			MyGameInstance->SetTotalScore(MyGameState->GetScore());
		}
	}

	if (CurrentStageIndex >= Waves.Num())
	{
		if (HUDWidget)
		{
			HUDWidget->ShowGameClearUI();
		}

		UE_LOG(LogTemp, Warning, TEXT("Game Clear"));
		return;
	}

	NextLevel();
}

void AMyGameModeBase::StartCountDown()
{
	GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
	GetWorldTimerManager().SetTimer(
		CountdownTimerHandle,
		this,
		&AMyGameModeBase::CountDown,
		1.0f,
		true);
}

void AMyGameModeBase::CountDown()
{
	AMyGameState* MyGameState = GetMyGameState();
	if (!MyGameState)
	{
		return;
	}

	MyGameState->DecreaseRemainingTime();
	MyGameState->DecreaseDebuffDurations();
	if (MyGameState->GetRemainingTime() == 0)
	{
		GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
		GameOver();
	}
}

void AMyGameModeBase::GameOver()
{
	bWaveActive = false;
	ClearActiveWaveItems();
	if (HUDWidget)
	{
		HUDWidget->ShowGameOverUI();
	}

	UE_LOG(LogTemp, Warning, TEXT("Game Over"));
}

void AMyGameModeBase::NextLevel()
{
	const FName LevelName(*FString::Printf(TEXT("Stage%d"), CurrentStageIndex));
	UGameplayStatics::OpenLevel(GetWorld(), LevelName);
}

void AMyGameModeBase::CacheSpawnVolume()
{
	for (TActorIterator<ASpawnVolume> It(GetWorld()); It; ++It)
	{
		SpawnVolume = *It;
		break;
	}
}

void AMyGameModeBase::CreateHUD()
{
	if (!HUDWidgetClass)
	{
		return;
	}

	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		HUDWidget = CreateWidget<UMyHUDWidget>(PlayerController, HUDWidgetClass);
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}
}

void AMyGameModeBase::ClearActiveWaveItems()
{
	for (AItem* Item : ActiveWaveItems)
	{
		if (IsValid(Item))
		{
			Item->Destroy();
		}
	}

	ActiveWaveItems.Reset();
}

AMyGameState* AMyGameModeBase::GetMyGameState() const
{
	return GetGameState<AMyGameState>();
}

UMyGameInstance* AMyGameModeBase::GetMyGameInstance() const
{
	return Cast<UMyGameInstance>(GetGameInstance());
}
