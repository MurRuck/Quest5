#include "SpawnVolume.h"

#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"

ASpawnVolume::ASpawnVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	SpawnBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnBox"));
	SetRootComponent(SpawnBox);
	SpawnBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

FVector ASpawnVolume::GetRandomSpawnLocation() const
{
	return UKismetMathLibrary::RandomPointInBoundingBox(
		SpawnBox->Bounds.Origin,
		SpawnBox->Bounds.BoxExtent);
}
