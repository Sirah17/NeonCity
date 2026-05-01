// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemyCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"  

UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_IsEnemyAlive, "Enemy.States.IsAlive", "Is character alive")

// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
    // Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need
    // it.
    PrimaryActorTick.bCanEverTick = true;
    CharacterTags.AddTag(TAG_IsEnemyAlive);
}

// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();

	DefaultLocation = GetActorLocation();
	DefaultRotation = GetActorRotation();
}

// Called every frame
void AEnemyCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AEnemyCharacter::Death()
{
	CharacterTags.RemoveTag(TAG_IsEnemyAlive);
    USkeletalMeshComponent* MeshComp = GetMesh();
    if (MeshComp)
    {
        GetCharacterMovement()->SetMovementMode(MOVE_None);

        GetCharacterMovement()->StopMovementImmediately();

        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        MeshComp->SetCollisionProfileName(TEXT("Ragdoll"));
        MeshComp->SetSimulatePhysics(true);
        MeshComp->WakeAllRigidBodies();
        MeshComp->bBlendPhysics = true;
    }
}

void AEnemyCharacter::Respawn(UClass* Class)
{
}

void AEnemyCharacter::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	TagContainer = CharacterTags;
}
