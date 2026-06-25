#include "SlowingItem.h"

#include "Ch05Character.h"

ASlowingItem::ASlowingItem()
{
	SlowDuration = 5.0f;
	SlowFactor = 0.5f;
	ItemType = "Slowing";
}

void ASlowingItem::ActivateItem(AActor* Activator)
{
	if (!Activator || !Activator->ActorHasTag("Player")) return;
	
	Super::ActivateItem(Activator);

	if (ACh05Character* PlayerCharacter = Cast<ACh05Character>(Activator))
	{
		PlayerCharacter->ApplySlowEffect(ItemType, SlowFactor, SlowDuration);
	}

	DestroyItem();
}