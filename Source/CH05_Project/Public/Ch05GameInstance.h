#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Ch05GameInstance.generated.h"

/**
 * 
 */
UCLASS()
class CH05_PROJECT_API UCh05GameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UCh05GameInstance();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 TotalScore;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 CurrentLevelIndex;

	UFUNCTION(BlueprintCallable, Category = "GameData")
	void AddToScore(int32 Amount);
};
