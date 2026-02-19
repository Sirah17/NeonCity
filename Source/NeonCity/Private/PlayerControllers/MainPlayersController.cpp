// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerControllers/MainPlayersController.h"

AMainPlayersController::AMainPlayersController()
{
}

void AMainPlayersController::SetupInputComponent()
{
}

void AMainPlayersController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(PlayersMappingContext, 0);
	}
}
