// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameplayTagContainer.h"
#include "GameplayTagsManager.h"
#include "NativeGameplayTags.h"
#include "GameplayTagAssetInterface.h"
#include "EnemyCharacter.generated.h"

UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_IsEnemyAlive)


UCLASS()
class NEONCITY_API AEnemyCharacter : public ACharacter, public IGameplayTagAssetInterface
{
    GENERATED_BODY()

  public:
    // Sets default values for this character's properties
    AEnemyCharacter();

  protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;

  public:
    // Called every frame
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Death();

    virtual void Respawn(UClass* Class);

    UFUNCTION(BlueprintImplementableEvent)
    void ForgetPlayer();

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FGameplayTagContainer CharacterTags;

	FVector DefaultLocation;
	FRotator DefaultRotation;

    virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
};
