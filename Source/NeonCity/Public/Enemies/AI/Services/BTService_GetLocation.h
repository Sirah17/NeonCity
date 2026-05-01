// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include <BehaviorTree/Services/BTService_BlackboardBase.h>
#include "BTService_GetLocation.generated.h"

UCLASS()
class NEONCITY_API UBTService_GetLocation : public UBTService_BlackboardBase
{
	GENERATED_BODY()

public:
	
	UBTService_GetLocation();

protected:

	virtual void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
