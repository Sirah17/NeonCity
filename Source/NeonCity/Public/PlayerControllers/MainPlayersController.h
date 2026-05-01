// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include <InputMappingContext.h>
#include "EnhancedInputComponent.h"
#include <InputActionValue.h>
#include <EnhancedInputSubsystems.h>
#include "MainPlayersController.generated.h"

/**
 * Main character gameplay player controller
 */
UCLASS()
class NEONCITY_API AMainPlayersController : public APlayerController
{
	GENERATED_BODY()
	

protected:
	// Mapping Context
	UPROPERTY(EditAnywhere,BlueprintReadWrite,  Category = "Input")	
	UInputMappingContext* PlayersMappingContext;

public:
	// Constructor
	AMainPlayersController();

protected:

	virtual void OnPossess(APawn* InPawn) override;
};
