#include "Ch05GameState.h"

#include "Ch05GameInstance.h"
#include "Ch05PlayerController.h"
#include "CoinItem.h"
#include "SpawnVolume.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

ACh05GameState::ACh05GameState()
{
	Score = 0;
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	LevelDuration = 30.0f; // 한 레벨당 30초
	CurrentLevelIndex = 0;
	MaxLevels = 3;
}

void ACh05GameState::BeginPlay()
{
	Super::BeginPlay();

	UpdateHUD();
	StartLevel();

	GetWorldTimerManager().SetTimer(
		HUDUpdateTimerHandle,
		this,
		&ACh05GameState::UpdateHUD,
		0.1f,
		true
	);
}

int32 ACh05GameState::GetScore() const
{
	return Score;
}

void ACh05GameState::AddScore(const int32 Amount)
{
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UCh05GameInstance* Ch05GameInstance = Cast<UCh05GameInstance>(GameInstance);
		if (Ch05GameInstance)
		{
			Ch05GameInstance->AddToScore(Amount);
		}
	}
}

void ACh05GameState::StartLevel()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ACh05PlayerController* Ch05PlayerController = Cast<ACh05PlayerController>(PlayerController))
		{
			Ch05PlayerController->ShowGameHUD();
		}
	}

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UCh05GameInstance* Ch05GameInstance = Cast<UCh05GameInstance>(GameInstance);
		if (Ch05GameInstance)
		{
			CurrentLevelIndex = Ch05GameInstance->CurrentLevelIndex;
		}
	}

	const FString LevelName = FString::Printf(TEXT("Wave %d 시작!"), CurrentLevelIndex + 1);
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, LevelName);

	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;

	TArray<AActor*> FoundVolumes;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes);

	constexpr int32 ItemToSpawn = 40;

	if (FoundVolumes.Num() > 0)
	{
		ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
		if (SpawnVolume)
		{
			for (int32 i = 0; i < ItemToSpawn; i++)
			{
				AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
				if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
				{
					SpawnedCoinCount++;
				}
			}
		}
	}

	GetWorldTimerManager().SetTimer(
		LevelTimerHandle,
		this,
		&ACh05GameState::OnLevelTimeUp,
		LevelDuration,
		false
	);
}

void ACh05GameState::OnLevelTimeUp()
{
	EndLevel();
}

void ACh05GameState::OnCoinCollected()
{
	CollectedCoinCount++;

	if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount)
	{
		EndLevel();
	}
}

void ACh05GameState::EndLevel()
{
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UCh05GameInstance* Ch05GameInstance = Cast<UCh05GameInstance>(GameInstance);
		if (Ch05GameInstance)
		{
			AddScore(Score);
			CurrentLevelIndex++;
			Ch05GameInstance->CurrentLevelIndex = CurrentLevelIndex;

			if (CurrentLevelIndex >= MaxLevels)
			{
				OnGameOver();
				return;
			}

			if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
			{
				UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
			}
			else
			{
				OnGameOver();
			}
		}
	}
}

void ACh05GameState::OnGameOver()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ACh05PlayerController* Ch05PlayerController = Cast<ACh05PlayerController>(PlayerController))
		{
			Ch05PlayerController->SetPause(true);
			Ch05PlayerController->ShowMainMenu(true);
		}
	}
}

void ACh05GameState::UpdateHUD()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		ACh05PlayerController* Ch05PlayerController = Cast<ACh05PlayerController>(PlayerController);
		{
			if (const UUserWidget* HUDWidget = Ch05PlayerController->GetHUDWidget())
			{
				if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("TextBlock_Time"))))
				{
					const float RemainingTime = GetWorldTimerManager().GetTimerRemaining(LevelTimerHandle);
					TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time: %.1f"), RemainingTime)));
				}

				if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("TextBlock_Score"))))
				{
					if (UGameInstance* GameInstance = GetGameInstance())
					{
						if (const UCh05GameInstance* Ch05GameInstance = Cast<UCh05GameInstance>(GameInstance))
						{
							const FString ScoreString =
								FString::Printf(TEXT("Score: %d"), Ch05GameInstance->TotalScore);
							ScoreText->SetText(FText::FromString(ScoreString));
						}
					}
				}

				if (UTextBlock* LevelIndexText = Cast<
					UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("TextBlock_Level"))))
				{
					const FString LevelString = FString::Printf(TEXT("Level: %d"), CurrentLevelIndex + 1);
					LevelIndexText->SetText(FText::FromString(LevelString));
				}
			}
		}
	}
}
