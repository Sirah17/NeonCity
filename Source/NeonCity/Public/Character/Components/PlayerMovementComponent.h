// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include <InputAction.h>
#include "Components/PostProcessComponent.h"
#include "PlayerMovementComponent.generated.h"

/**
 * Custom player's character movement component
 */
class APlayerCharacter;
UCLASS()
class NEONCITY_API UPlayerMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	// Constructor
	UPlayerMovementComponent();

	// Begin Play
	virtual void BeginPlay() override;
												/*Input actions*/
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* SlidingAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* SensoryBoostAction;

	/********************************************
	* Sliding works as follows:
	* When the slide button is pressed, the character's hitbox is reduced by half,
	* the mesh and camera are lowered, and the speed is gradually reduced.
	* Through SlidingSecondsToFullStop, the character comes to a
	* complete stop and stands up.
	********************************************/
	UPROPERTY(EditAnywhere, Category = "Sliding")
	float SlidingSecondsToFullStop;

	UPROPERTY(EditAnywhere, Category = "Speed")
	float MaxRunSpeed;
	
	UPROPERTY(EditAnywhere, Category = "Speed")
	float MaxSlightSpeed;

	UPROPERTY(EditAnywhere, Category = "Wall Jump")
	float WallJumpOffForce = 500.0f;

	UPROPERTY(EditAnywhere, Category = "Wall Jump")
	float WallJumpUpForce = 600.0f;

	// Move function
	UFUNCTION()
	void Move(const FInputActionValue& Value);

	// Move function
	UFUNCTION()
	void Look(const FInputActionValue& Value);

	// Start jump function
	UFUNCTION()
	void StartJump();

	// Stop jump function
	UFUNCTION()
	void StopJump();

	// Start sliding function
	UFUNCTION()
	void StartSliding();

	// Sliding function
	UFUNCTION()
	void Sliding();

	// Stop sliding function
	UFUNCTION()
	void StopSliding();

	/*******************************************************************************************
	 *Wall running works as follows: Each tick is checked to see if the character has jumped or not.
	 *If so, a sphere trace is thrown and checked to see if there is a wall nearby.
	 *If so, the direction of movement and speed are determined,
	 *and the character moves along the wall.
	 ******************************************************************************************/
	UFUNCTION()
	void CheckForWall();
	
	UFUNCTION()
	FVector CalculateWallRunDirection(FVector Normal);

	UFUNCTION()
	void WallRun();

	UFUNCTION()
	void IfWallFounded(FVector Normal);

	UFUNCTION()
	void StopWallRun();

	UFUNCTION()
	void SetWallRunDelay();
	
	bool bIsWallRunning = false;
	
	UPROPERTY(EditAnywhere, Category = "WallRun")
	float MaxTiltAngle = 15.0f; 

	UPROPERTY(EditAnywhere, Category = "WallRun")
	float TiltSpeed = 1.0f; 

	UPROPERTY(EditAnywhere, Category = "WallRun")
	TArray<TSubclassOf<AActor>> ClassesToIgnore;
	
protected:

	FTimerHandle THSlidingTimer;
	FTimerHandle THWallRunTimer;
	FTimerHandle THWallRunDelayTimer;

	bool CanStand();

	float CurrentOffset;

	bool bIsSliding;

	float SlidingTime;
	float DefaultCapsuleHalfHeight = 0.f;
	float DefaultCapsuleRadius = 0.f;

	float ToSubtractEvenSlidingFunction;
	const float Radius = 40.0f;
	const FCollisionShape ColShape = FCollisionShape::MakeSphere(Radius);
	
	bool bCanWallRun = true;

	float WallRunDelay = 0.8f;

	FVector GlobalNormal;

	float TargetRoll = 38.0f;
	float CurrentRoll = 0.0f;

	TArray<AActor*> ActorsToIgnore;
	FRotator CurrentRotation;
	APlayerCharacter* PlayersCharacter;
	float WallRunningSpeed;
};
