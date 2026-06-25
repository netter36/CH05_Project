#include "ReverseControlItem.h"

#include "Ch05Character.h"

AReverseControlItem::AReverseControlItem()
{
	ReverseDuration = 5.0f;
	ItemType = "ReverseControl";
}

void AReverseControlItem::ActivateItem(AActor* Activator)
{
	if (!Activator || !Activator->ActorHasTag("Player")) return;

	Super::ActivateItem(Activator);

	if (ACh05Character* PlayerCharacter = Cast<ACh05Character>(Activator))
	{
		PlayerCharacter->ReverseControls(ItemType, ReverseDuration);
	}

	DestroyItem();
}
