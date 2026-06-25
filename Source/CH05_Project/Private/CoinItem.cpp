#include "CoinItem.h"

#include "Ch05GameState.h"

ACoinItem::ACoinItem()
{
	PointValue = 0;
	ItemType = "DefaultCoin";
}

void ACoinItem::ActivateItem(AActor* Activator)
{
	if (!Activator || !Activator->ActorHasTag("Player")) return;
	
	Super::ActivateItem(Activator);
	
	if (UWorld* World = GetWorld())
	{
		if (ACh05GameState* GameState = World->GetGameState<ACh05GameState>())
		{
			GameState->AddScore(PointValue);
			GameState->OnCoinCollected();
		}
	}

	DestroyItem();
}
