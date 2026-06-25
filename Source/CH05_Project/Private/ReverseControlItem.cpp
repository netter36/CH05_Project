#include "ReverseControlItem.h"

#include "Ch05Character.h"
#include "Ch05PlayerController.h"

AReverseControlItem::AReverseControlItem()
{
	ReverseDuration = 5.0f;
	ItemType = "ReverseControl";
}

void AReverseControlItem::ActivateItem(AActor* Activator)
{
	if (!Activator || !Activator->ActorHasTag("Player")) return;

	if (ACh05Character* PlayerCharacter = Cast<ACh05Character>(Activator))
	{
		if (ACh05PlayerController* PlayerController = Cast<ACh05PlayerController>(PlayerCharacter->GetController()))
		{
			PlayerController->ReverseControls(ReverseDuration);
		}
	}

	DestroyItem();
}