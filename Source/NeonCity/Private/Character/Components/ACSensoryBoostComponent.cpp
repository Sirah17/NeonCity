// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Components/ACSensoryBoostComponent.h"
#include <Kismet/GameplayStatics.h>

// Sets default values for this component's properties
UACSensoryBoostComponent::UACSensoryBoostComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UACSensoryBoostComponent::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void UACSensoryBoostComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UACSensoryBoostComponent::StartSensoryBoost()
{
	if (PlayersCharacter->GetMovementComponent()->IsFalling())
	{
		PlayersCharacter->PlayersTags.RemoveTag(TAG_CanPlayerActivateSensoryBoost);
		if (PlayersCharacter->PlayersTags.HasTag(TAG_IsPlayerAlive)) 
		{
			UGameplayStatics::SetGlobalTimeDilation(GetWorld(), std::clamp<float>(SensoryBoostTimeDilation, 0.0f, 1.0f));
		}
		PlayersCharacter->PlayersTags.AddTag(TAG_IsPlayerActivateSensoryBoost);
		PlayersCharacter->GetWorldTimerManager().SetTimer(THSensoryBoost, this, &UACSensoryBoostComponent::SensoryBoost, 0.05f, true);
		PlayersCharacter->CustomTimeDilation = 2.3f;	
		PlayersCharacter->EnableEffects();
	}
}

void UACSensoryBoostComponent::StopSensoryBoost()
{
	PlayersCharacter->GetWorldTimerManager().PauseTimer(THSensoryBoost);
	PlayersCharacter->GetWorldTimerManager().ClearTimer(THSensoryBoost);
	if (PlayersCharacter->PlayersTags.HasTag(TAG_IsPlayerAlive))
	{
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
	}
	PlayersCharacter->PlayersTags.RemoveTag(TAG_IsPlayerActivateSensoryBoost);
	PlayersCharacter->CustomTimeDilation = 1;	
	PlayersCharacter->DisableEffects();
	PlayersCharacter->GetWorldTimerManager().SetTimer(THSensoryBoostRecovery, this, &UACSensoryBoostComponent::SensoryBoostRecovery, 0.05f, true);
}

void UACSensoryBoostComponent::SensoryBoostRecoveryComplete()
{
	PlayersCharacter->PlayersTags.AddTag(TAG_CanPlayerActivateSensoryBoost);
	PlayersCharacter->GetWorldTimerManager().PauseTimer(THSensoryBoostRecovery);
	PlayersCharacter->GetWorldTimerManager().ClearTimer(THSensoryBoostRecovery);
	PlayersCharacter->DisableEffects();
}

void UACSensoryBoostComponent::SensoryBoost()
{
	if (CurrentSensoryBoostPercent > 0.0f)
	{
		CurrentSensoryBoostPercent = CurrentSensoryBoostPercent - (SensoryBoostDuration * 0.05f);
	}
	else 
	{
		StopSensoryBoost();
	}
}

void UACSensoryBoostComponent::SensoryBoostRecovery()
{
	if (CurrentSensoryBoostPercent < 1.0f)
	{
		CurrentSensoryBoostPercent = CurrentSensoryBoostPercent + (SensoryBoostDuration * 0.05f);
	}
	else
	{
		SensoryBoostRecoveryComplete();
	}
}
