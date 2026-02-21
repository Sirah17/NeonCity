// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/PlayerCharacter.h"

// Sets default values
APlayerCharacter::APlayerCharacter(const FObjectInitializer& ObjectInitializer) :
	Super(ObjectInitializer.SetDefaultSubobjectClass<UPlayerMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 0;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	Camera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;
	PlayerMovementComponent = Cast<UPlayerMovementComponent>(GetCharacterMovement());

	if (!PlayerMovementComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("%s: PlayerMovementComponent is null in BeginPlay. Check that UPlayerMovementComponent inherits from UCharacterMovementComponent and that the Pawn's MovementComponentClass is set to your class (BP defaults)."), *GetName());
	}

}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	PlayerMovementComponent->CheckForWall();
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (!PlayerMovementComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("APlayerCharacter::SetupPlayerInputComponent: PlayerMovementComponent is null — input bindings skipped."));
		return;
	}


	if (UEnhancedInputComponent* EIComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EIComponent->BindAction(PlayerMovementComponent->MoveAction, ETriggerEvent::Triggered, PlayerMovementComponent,
		                        &UPlayerMovementComponent::Move);
		EIComponent->BindAction(PlayerMovementComponent->LookAction, ETriggerEvent::Triggered,PlayerMovementComponent ,
								&UPlayerMovementComponent::Look);
		EIComponent->BindAction(PlayerMovementComponent->JumpAction, ETriggerEvent::Started,PlayerMovementComponent ,
		                        &UPlayerMovementComponent::StartJump);
		EIComponent->BindAction(PlayerMovementComponent->JumpAction, ETriggerEvent::Completed,PlayerMovementComponent ,
								&UPlayerMovementComponent::StopJump);
		EIComponent->BindAction(PlayerMovementComponent->SlidingAction, ETriggerEvent::Started,PlayerMovementComponent ,
								&UPlayerMovementComponent::StartSliding);
		EIComponent->BindAction(PlayerMovementComponent->SlidingAction, ETriggerEvent::Completed,PlayerMovementComponent ,
								&UPlayerMovementComponent::StopSliding);
	}
	else 
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerCharacter: Failed to cast PlayerInputComponent to UEnhancedInputComponent."));
	}
}

bool APlayerCharacter::GetIsWallRunning()
{
	return PlayerMovementComponent->bIsWallRunning;
}

