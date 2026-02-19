// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "../Components/PlayerMovementComponent.h"
#include "../PlayerCharacter.h"
#include "PlayersAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class NEONCITY_API UPlayersAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

	friend class APlayerCharacter;
	public:
		UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
		float FPlayerSpeed;

		UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
		bool bIsInAir;

		UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
		bool bIsWallRunning;
	
		APlayerCharacter *Player;

		virtual void NativeBeginPlay() override;
		virtual void NativeUpdateAnimation(float DeltaSeconds) override;
};
