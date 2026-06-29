#include "Item.h"

#include "MyGameModeBase.h"
#include "Components/SphereComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"

AItem::AItem()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	SetRootComponent(CollisionSphere);
	CollisionSphere->InitSphereRadius(75.0f);
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionSphere->SetCollisionObjectType(ECC_WorldDynamic);
	CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	CollisionSphere->SetGenerateOverlapEvents(true);
	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &AItem::HandleBeginOverlap);
}

void AItem::BeginPlay()
{
	Super::BeginPlay();
}

void AItem::HandleBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	ACharacter* CollectingCharacter = Cast<ACharacter>(OtherActor);
	if (!CollectingCharacter)
	{
		return;
	}

	if (AMyGameModeBase* GameMode = GetWorld()->GetAuthGameMode<AMyGameModeBase>())
	{
		if (GameMode->HandleItemCollectedFromItem(this, ScoreAmount, bCountsTowardWaveCompletion))
		{
			ApplyItemEffect(CollectingCharacter);
			Destroy();
		}
	}
}

void AItem::ApplyItemEffect(ACharacter* CollectingCharacter)
{
}

void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
