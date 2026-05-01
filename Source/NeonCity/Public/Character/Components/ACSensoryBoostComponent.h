// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Character/PlayerCharacter.h"
#include "ACSensoryBoostComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEONCITY_API UACSensoryBoostComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UACSensoryBoostComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SensoryBoostTimeDilation = 0.5f;

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	float CurrentSensoryBoostPercent = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SensoryBoostDuration = 3.0f;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	FTimerHandle THSensoryBoost;
	FTimerHandle THSensoryBoostRecovery;

	APlayerCharacter* PlayersCharacter = Cast<APlayerCharacter>(GetOwner());
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Sensory Boost Ability")
	void StartSensoryBoost();

	UFUNCTION(BlueprintCallable, Category = "Sensory Boost Ability")
	void StopSensoryBoost();

	UFUNCTION()
	void SensoryBoostRecoveryComplete();

	UFUNCTION()
	void SensoryBoost();

	UFUNCTION()
	void SensoryBoostRecovery();

	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetSensoryBoostPercent() const 
	{ 
		return CurrentSensoryBoostPercent; 
	}
};
