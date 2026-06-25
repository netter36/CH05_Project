#include "HealingItem.h"

#include "Ch05Character.h"

AHealingItem::AHealingItem()
{
	HealAmount = 20;
	ItemType = "Healing";
}

void AHealingItem::ActivateItem(AActor* Activator)
{
	if (!Activator || !Activator->ActorHasTag("Player")) return;
	
	Super::ActivateItem(Activator);
	
	if (ACh05Character* PlayerCharacter = Cast<ACh05Character>(Activator))
	{
		PlayerCharacter->AddHealth(HealAmount);
	}

	DestroyItem();
}
