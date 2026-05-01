// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/Animation/EnemyAnimInstance.h"

void UEnemyAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();

	if (TryGetPawnOwner())
	{
		Enemy = Cast<AEnemyCharacter>(TryGetPawnOwner());
	}
}

void UEnemyAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	if (Enemy && TryGetPawnOwner())
	{
		bIsInAir = Enemy->GetCharacterMovement()->IsFalling();

		FEnemySpeed = TryGetPawnOwner()->GetVelocity().Length();

		bIsAlive = Enemy->CharacterTags.HasTag(TAG_IsEnemyAlive);
	}
}
