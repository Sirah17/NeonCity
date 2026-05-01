// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Animations/PlayersAnimInstance.h"

void UPlayersAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();

	Player = Cast<APlayerCharacter>(TryGetPawnOwner());
}

void UPlayersAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	if (TryGetPawnOwner())
	{
		bIsInAir = Cast<UCharacterMovementComponent, UPawnMovementComponent>(TryGetPawnOwner()->GetMovementComponent())->
			IsFalling();
		if (Player)
		{
			bIsWallRunning = Player->GetIsWallRunning();       
		}

		GEngine->AddOnScreenDebugMessage(3, 1.0f, FColor::Red, FString::Printf(TEXT("IsWallRunning: %s"), bIsWallRunning ? TEXT("true") : TEXT("false")));
		
		
		if (bIsWallRunning)
		{
			FPlayerSpeed = 800.f;
		}
		else
		{
			FPlayerSpeed = TryGetPawnOwner()->GetVelocity().Length();
		}
	}
}
