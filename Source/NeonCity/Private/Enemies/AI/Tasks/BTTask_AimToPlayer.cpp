// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/AI/Tasks/BTTask_AimToPlayer.h"
#include "Enemies/ShooterEnemy.h"
#include "Kismet/KismetMathLibrary.h"
#include <algorithm>
#include <BehaviorTree/BlackboardComponent.h>
#include <Kismet/GameplayStatics.h>


UBTTask_AimToPlayer::UBTTask_AimToPlayer()
{
	NodeName = "Aim to player";
}

EBTNodeResult::Type UBTTask_AimToPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp,
													uint8* NodeMemory) 
{
	FVector Direction;

	PlayerLocation = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)->GetActorLocation();

	AShooterEnemy* Enemy = Cast<AShooterEnemy>(OwnerComp.GetBlackboardComponent()->GetValueAsObject("SelfActor"));

	if (!Enemy) return EBTNodeResult::Failed;

	Direction = PlayerLocation - Enemy->GetActorLocation();

	Direction = UKismetMathLibrary::InverseTransformDirection(Enemy->GetActorTransform(), Direction);

	FRotator Rotation = UKismetMathLibrary::MakeRotFromX(Direction);
	Enemy->SetBackAngle(std::clamp<float>(Rotation.Pitch, 0.0f, 55.0f));
	return EBTNodeResult::Succeeded;

}