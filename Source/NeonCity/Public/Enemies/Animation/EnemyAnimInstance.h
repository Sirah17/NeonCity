// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "../ShooterEnemy.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnemyAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class NEONCITY_API UEnemyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	friend class AEnemyCharacter;
	public:
		UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
		float FEnemySpeed;

		UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
		bool bIsInAir;
	
		AEnemyCharacter *Enemy;
		virtual void NativeBeginPlay() override;
		virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	
		UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
		bool bIsAlive;
};
