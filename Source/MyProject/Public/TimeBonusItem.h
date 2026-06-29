#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "TimeBonusItem.generated.h"

class ACharacter;

UCLASS()
class MYPROJECT_API ATimeBonusItem : public AItem
{
	GENERATED_BODY()

public:
	ATimeBonusItem();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Time Bonus")
	int32 BonusTime = 10;

	virtual void ApplyItemEffect(ACharacter* CollectingCharacter) override;
};
