#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "SlowingItem.generated.h"

/**
 * 
 */
UCLASS()
class CH05_PROJECT_API ASlowingItem : public ABaseItem
{
	GENERATED_BODY()
	
public:
	ASlowingItem();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Slowing")
	float SlowDuration;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Slowing")
	float SlowFactor;

	virtual void ActivateItem(AActor* Activator) override;
};
