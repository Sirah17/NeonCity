// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyCharacter.h"
#include "ShooterEnemy.generated.h"

/**
 * 
 */
UCLASS()
class NEONCITY_API AShooterEnemy : public AEnemyCharacter
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Animations")
	void SetBackAngle(float Angle);

	UFUNCTION(BlueprintCallable, Category = "Animations")
	float GetBackAngel() const;

private:
	UPROPERTY()
	float BackAngle;
};
