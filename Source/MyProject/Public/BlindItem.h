#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "BlindItem.generated.h"

class ACharacter;
class UCameraComponent;

UCLASS()
class MYPROJECT_API ABlindItem : public AItem
{
	GENERATED_BODY()

public:
	ABlindItem();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blind")
	float BlindDuration = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blind")
	float BlindFOV = 45.0f;

	virtual void ApplyItemEffect(ACharacter* CollectingCharacter) override;
};
