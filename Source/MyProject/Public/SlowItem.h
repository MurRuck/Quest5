#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "SlowItem.generated.h"

class ACharacter;
class UCharacterMovementComponent;

UCLASS()
class MYPROJECT_API ASlowItem : public AItem
{
	GENERATED_BODY()

public:
	ASlowItem();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Slow")
	float SlowMultiplier = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Slow")
	float SlowDuration = 5.0f;

	virtual void ApplyItemEffect(ACharacter* CollectingCharacter) override;

private:
};
