#include "Ch05PlayerController.h"

#include "Ch05GameInstance.h"
#include "Ch05GameState.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void ACh05PlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (const ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
		if (!Subsystem) return;

		if (!InputMappingContext) return;

		Subsystem->AddMappingContext(InputMappingContext, 0);
	}

	const FString CurrentMapName = GetWorld()->GetMapName();
	if (CurrentMapName.Contains("MenuLevel"))
	{
		ShowMainMenu(false);
	}

	GetWorld()->GetTimerManager().SetTimer(
		BuffHUDTimerHandle,
		this,
		&ACh05PlayerController::UpdateBuffHUD,
		0.1f,
		true
	);
}

UUserWidget* ACh05PlayerController::GetHUDWidget() const
{
	return HUDWidgetInstance;
}

void ACh05PlayerController::ShowMainMenu(bool bIsRestart)
{
	if (HUDWidgetInstance)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}

	if (MainMenuWidgetInstance)
	{
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}

	if (MainMenuWidgetClass)
	{
		MainMenuWidgetInstance = CreateWidget<UUserWidget>(this, MainMenuWidgetClass);
		if (MainMenuWidgetInstance)
		{
			MainMenuWidgetInstance->AddToViewport();

			bShowMouseCursor = true;
			SetInputMode(FInputModeUIOnly());
		}

		if (UTextBlock* ButtonText = Cast<UTextBlock>(
			MainMenuWidgetInstance->GetWidgetFromName(TEXT("Text_StartButton"))))
		{
			if (bIsRestart)
			{
				ButtonText->SetText(FText::FromString(TEXT("Restart")));
			}
			else
			{
				ButtonText->SetText(FText::FromString(TEXT("Start")));
			}
		}

		if (bIsRestart)
		{
			UFunction* PlayAnimFunc = MainMenuWidgetInstance->FindFunction(FName("PlayGameOverAnim"));
			if (PlayAnimFunc)
			{
				MainMenuWidgetInstance->ProcessEvent(PlayAnimFunc, nullptr);
			}

			if (UTextBlock* TotalScoreText = Cast<UTextBlock>(
				MainMenuWidgetInstance->GetWidgetFromName("Text_TotalScore")))
			{
				if (UCh05GameInstance* Ch05GameInstance = Cast<UCh05GameInstance>(
					UGameplayStatics::GetGameInstance(this)))
				{
					TotalScoreText->SetText(FText::FromString(
						FString::Printf(TEXT("Total Score: %d"), Ch05GameInstance->TotalScore)
					));
				}
			}
		}
	}
}

void ACh05PlayerController::ShowGameHUD()
{
	if (HUDWidgetInstance)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}

	if (MainMenuWidgetInstance)
	{
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}

	if (HUDWidgetClass)
	{
		HUDWidgetInstance = CreateWidget<UUserWidget>(this, HUDWidgetClass);
		if (HUDWidgetInstance)
		{
			HUDWidgetInstance->AddToViewport();

			bShowMouseCursor = false;
			SetInputMode(FInputModeGameOnly());

			ACh05GameState* Ch05GameState = GetWorld() ? GetWorld()->GetGameState<ACh05GameState>() : nullptr;
			if (Ch05GameState)
			{
				Ch05GameState->UpdateHUD();
			}
		}
	}
}

void ACh05PlayerController::StartGame()
{
	if (UCh05GameInstance* Ch05GameInstance = Cast<UCh05GameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		Ch05GameInstance->CurrentLevelIndex = 0;
		Ch05GameInstance->TotalScore = 0;
	}

	UGameplayStatics::OpenLevel(GetWorld(), FName("BasicLevel"));
	SetPause(false);
}

void ACh05PlayerController::ShowBuffHUD(const FName& BuffName, const float Duration)
{
	if (BuffDurations.Contains(BuffName))
	{
		BuffDurations[BuffName] = FMath::Max(BuffDurations[BuffName], Duration);
	}
	else
	{
		BuffDurations.Add(BuffName, Duration);
	}
}

void ACh05PlayerController::UpdateBuffHUD()
{
	FString BuffsString;

	for (auto& Pair : BuffDurations)
	{
		Pair.Value -= 0.1f;
		if (Pair.Value > 0.0f)
		{
			BuffsString += FString::Printf(TEXT("%s: %.1f\n"), *Pair.Key.ToString(), Pair.Value);
		}
	}

	if (!HUDWidgetInstance) return;

	if (UTextBlock* BuffsText = Cast<UTextBlock>(HUDWidgetInstance->GetWidgetFromName("Text_Buffs")))
	{
		BuffsText->SetText(FText::FromString(BuffsString));
	}
}
