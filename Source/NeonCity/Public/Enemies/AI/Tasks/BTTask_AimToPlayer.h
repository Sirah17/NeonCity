// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "CoreMinimal.h"
#include "BTTask_AimToPlayer.generated.h"

/**
 *
 */

UCLASS()
class NEONCITY_API UBTTask_AimToPlayer : public UBTTask_BlackboardBase
{
    GENERATED_BODY()

  public:
    UBTTask_AimToPlayer();

  protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent &OwnerComp, uint8 *NodeMemory) override;

    UPROPERTY()
    FVector PlayerLocation;
};
