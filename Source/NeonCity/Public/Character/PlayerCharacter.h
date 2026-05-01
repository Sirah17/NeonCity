// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include "InputMappingContext.h"
#include <Camera/CameraComponent.h>
#include "GameplayTagContainer.h"
#include "GameplayTagsManager.h"
#include "NativeGameplayTags.h"
#include <GameFramework/SpringArmComponent.h>
#include "Components/PlayerMovementComponent.h"
#include "PlayerCharacter.generated.h"

UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_IsPlayerAlive)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_IsPlayerActivateSensoryBoost)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_CanPlayerActivateSensoryBoost)

class UACSensoryBoostComponent;
// Player character
UCLASS()
class NEONCITY_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerCharacter(const FObjectInitializer& ObjectInitializer);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void PostInitializeComponents() override;
	
	// Custom player movement component
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPlayerMovementComponent* PlayerMovementComponent;

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UACSensoryBoostComponent* SensoryBoostComponent;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Camera component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	bool bIsAlive = true;
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	bool GetIsWallRunning();

	UFUNCTION(BlueprintImplementableEvent)
	void DisableEffects();

	UFUNCTION(BlueprintImplementableEvent)
	void EnableEffects();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTagContainer PlayersTags;

};
