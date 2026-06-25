#include "SpawnVolume.h"

#include "ItemSpawnRow.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"

ASpawnVolume::ASpawnVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(SceneComponent);

	SpawningBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawningBox"));
	SpawningBoxComponent->SetupAttachment(SceneComponent);
}

AActor* ASpawnVolume::SpawnRandomItem()
{
	const FItemSpawnRow* SelectedRow = GetRandomItem();
	if (!SelectedRow) return nullptr;

	UClass* ActualClass = SelectedRow->ItemClass.Get();
	if (!ActualClass) return nullptr;

	return SpawnItem(ActualClass);
}

FVector ASpawnVolume::GetRandomPointInVolume() const
{
	const FVector BoxExtent = SpawningBoxComponent->GetScaledBoxExtent();
	const FVector BoxOrigin = SpawningBoxComponent->GetComponentLocation();

	return UKismetMathLibrary::RandomPointInBoundingBox(BoxOrigin, BoxExtent);
}

FItemSpawnRow* ASpawnVolume::GetRandomItem() const
{
	if (!ItemDataTable) return nullptr;

	TArray<FItemSpawnRow*> AllRows;
	static const FString ContextString(TEXT("ItemSpawnContext"));
	ItemDataTable->GetAllRows(ContextString, AllRows);

	if (AllRows.IsEmpty()) return nullptr;

	float TotalChance = 0.0f;
	for (const FItemSpawnRow* Row : AllRows)
	{
		if (Row)
		{
			TotalChance += Row->SpawnChance;
		}
	}

	const float RandValue = FMath::FRandRange(0.0f, TotalChance);
	float AccumulateChance = 0.0f;

	for (FItemSpawnRow* Row : AllRows)
	{
		AccumulateChance += Row->SpawnChance;
		if (RandValue <= AccumulateChance)
		{
			return Row;
		}
	}

	return nullptr;
}

AActor* ASpawnVolume::SpawnItem(TSubclassOf<AActor> ItemClass) const
{
	if (!ItemClass) return nullptr;

	const FVector SpawnLocation = GetRandomPointInVolume();
	const FRotator SpawnRotation = FRotator::ZeroRotator;

	return GetWorld()->SpawnActor<AActor>(ItemClass, SpawnLocation, SpawnRotation);
}
