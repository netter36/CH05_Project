#include "Ch05GameInstance.h"

UCh05GameInstance::UCh05GameInstance()
{
	TotalScore = 0;
	CurrentLevelIndex = 0;
}

void UCh05GameInstance::AddToScore(int32 Amount)
{
	TotalScore += Amount;
	UE_LOG(LogTemp, Warning, TEXT("Total Score Updated: %d"), TotalScore);
}