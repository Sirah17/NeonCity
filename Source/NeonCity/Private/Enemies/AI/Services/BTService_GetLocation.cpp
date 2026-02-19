// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemies/AI/Services/BTService_GetLocation.h"
#include "GameFramework/Character.h"
#include <BehaviorTree/BTFunctionLibrary.h>
#include <BehaviorTree/BlackboardComponent.h>
#include <Kismet/GameplayStatics.h>

UBTService_GetLocation::UBTService_GetLocation()
{
    NodeName = "Get Players Location";
    bNotifyBecomeRelevant = true;
}

void UBTService_GetLocation::OnBecomeRelevant(UBehaviorTreeComponent &OwnerComp, uint8 *NodeMemory)
{
    ACharacter *PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!PlayerCharacter)
        return;

    FVector PlayerLocation = PlayerCharacter->GetActorLocation();

    UBlackboardComponent *BlackboardComp = OwnerComp.GetBlackboardComponent();
    if (BlackboardComp)
    {
        BlackboardComp->SetValueAsVector(GetSelectedBlackboardKey(), PlayerLocation);
    }
    UE_LOG(LogTemp, Warning, TEXT("Player Location: %s"), *PlayerLocation.ToString());
}
