// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/Components/PlayerMovementComponent.h"
#include "../../../Public/Character/PlayerCharacter.h"
#include <Kismet/GameplayStatics.h>
#include <MathUtil.h>
#include "Engine/StaticMeshActor.h"

UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_IsPlayerActivateSensoryBoost, "Player.States.IsActivateSensoryBoost", "Is character alredy activate sensory boost")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_CanPlayerActivateSensoryBoost, "Player.States.CanPlayerActivateSensoryBoost", "Is character can activate sensory boost")


UPlayerMovementComponent::UPlayerMovementComponent()
{
}

void UPlayerMovementComponent::BeginPlay()
{
    Super::BeginPlay();

    if (CharacterOwner)
    {
        // Cache the default capsule size for later use when sliding/standing up.
        // We use unscaled values to avoid issues if the component or actor is scaled.
        DefaultCapsuleHalfHeight = CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
        DefaultCapsuleRadius = CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleRadius();

        // Ignore self for traces used by movement (e.g., wall checks)
        ActorsToIgnore.Add(CharacterOwner);
        for (TSubclassOf<AActor> Class : ClassesToIgnore)
        {
            TArray<AActor*> FoundActors;
            UGameplayStatics::GetAllActorsOfClass(GetWorld(), Class, FoundActors);
            ActorsToIgnore.Append(FoundActors);
		}

        // Store a typed pointer to the player actor; used when adjusting camera roll during wallrun.
        // Note: this will be nullptr if CharacterOwner is not APlayerCharacter.
        PlayersCharacter = Cast<APlayerCharacter>(CharacterOwner);
    }
}

void UPlayerMovementComponent::Move(const FInputActionValue &Value)
{
    // InputActionValue packs different possible input shapes. Here we expect a 2D axis.
    FVector2D MovementVector = Value.Get<FVector2D>();

    // Use control rotation yaw so movement is relative to camera yaw (typical for 3rd/1st person controls).
    const FRotator Rotation = CharacterOwner->GetControlRotation();
    const FRotator YawRotation(0, Rotation.Yaw, 0);

    // Get forward/right directions from yaw only (ignore pitch)
    const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    // Note: MovementVector.Y is applied to forward, MovementVector.X to right.
    // This ordering matches typical mapping where input.X is horizontal, input.Y is forward/back.
    CharacterOwner->AddMovementInput(ForwardDirection, MovementVector.Y);
    CharacterOwner->AddMovementInput(RightDirection, MovementVector.X);
}

void UPlayerMovementComponent::Look(const FInputActionValue &Value)
{
    FVector2D LookAxisVector = Value.Get<FVector2D>();

    if (GetController())
    {
        // pass the rotation inputs
        // IMPORTANT: Pitch is multiplied by -1 because the input axis is inverted relative to AddControllerPitchInput.
        // This is a common inversion to make "look up" input positive.
        CharacterOwner->AddControllerYawInput(LookAxisVector.X);
        CharacterOwner->AddControllerPitchInput(LookAxisVector.Y * -1);
    }
}

void UPlayerMovementComponent::StartJump()
{
    // If currently wall-running, perform a walljump with a custom direction.
    if (bIsWallRunning)
    {
        // Jump direction combines pushing off from wall normal and upward force.
        FVector JumpDirection = (GlobalNormal * WallJumpOffForce) + (FVector::UpVector * WallJumpUpForce);

        // Stop wall run state before launching to avoid conflicting velocity updates.
        StopWallRun();

        // LaunchCharacter ignores root motion and applies a single impulse to the pawn.
        // Parameters (XYOverride=false, ZOverride=true) preserve XY velocity and override Z.
        CharacterOwner->LaunchCharacter(JumpDirection, false, true);

        // Prevent immediate re-entry into wallrun; use timer to re-enable.
        bCanWallRun = false;
        CharacterOwner->GetWorldTimerManager().SetTimer(THWallRunDelayTimer, this,
                                                        &UPlayerMovementComponent::SetWallRunDelay, 0.8, false);
    }
    else
    {
        // Normal jump uses Character::Jump which interacts with the CharacterMovementComponent.
        CharacterOwner->Jump();
    }
}

void UPlayerMovementComponent::StopJump()
{
    CharacterOwner->StopJumping();
}

void UPlayerMovementComponent::StartSliding()
{
    if (!bIsSliding)
    {
        bIsSliding = true;

        // Save previous half-height for mesh offset calculation.
        float OldHalfHeight = CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();

        // Reduce capsule half-height to create a "crouched/sliding" collision profile.
        // Note: SetCapsuleSize takes (Radius, HalfHeight).
        CharacterOwner->GetCapsuleComponent()->SetCapsuleSize(
            CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleRadius(),
            CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight() / 2.5);

        // Compute how much the capsule shrank so we can adjust the mesh downwards,
        // avoiding visual popping through the floor.
        float Delta = OldHalfHeight - CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();

        FVector MeshLocation = CharacterOwner->GetMesh()->GetRelativeLocation();
        MeshLocation.Z -= Delta;
        CharacterOwner->GetMesh()->SetRelativeLocation(MeshLocation);

        // Increase speed for slide and start a repeating timer to reduce speed over time.
        MaxWalkSpeed = MaxSlightSpeed;
        CharacterOwner->GetWorldTimerManager().SetTimer(THSlidingTimer, this, &UPlayerMovementComponent::Sliding, 0.1,
                                                        true);

        // Reset sliding timers/values.
        SlidingTime = 0;
        // Compute how much to subtract each tick so slide decelerates smoothly to full stop over configured seconds.
        ToSubtractEvenSlidingFunction = MaxWalkSpeed / (SlidingSecondsToFullStop * 10);
    }
    else
    {
        return;
    }
}

void UPlayerMovementComponent::Sliding()
{
    if (bIsSliding)
    {
        // Debug message - useful during development. Remove or gate behind a define for production.
        GEngine->AddOnScreenDebugMessage(3, 1.0f, FColor::Green, TEXT("Sliding"));

        // Stop sliding when speed falls below threshold.
        // Note: Magic number 100 here is an arbitrary threshold; consider making it a property.
        if (MaxWalkSpeed <= 100)
        {
            StopSliding();
        }
        else
        {
            // Gradually reduce the movement speed each tick.
            MaxWalkSpeed -= ToSubtractEvenSlidingFunction;
        }
    }
}

void UPlayerMovementComponent::StopSliding()
{
    // Early out if not sliding.
    if (!bIsSliding)
        return;

    // NOTE: This check looks suspicious: if CanStand() returns true we return immediately,
    // which means we DO NOT stop sliding when there's room to stand. That is counter-intuitive.
    // Likely intent was: if (!CanStand()) return; i.e. only stop sliding when there's space to stand.
    // Keep an eye on this behavior; it may be a bug.
    if (CanStand())
        return;

    // Mark sliding as finished.
    bIsSliding = false;

    // Calculate the delta to move the mesh back up when restoring original capsule size.
    float Delta = CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight() * 2.5 -
                  CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();

    // Restore capsule to original size. Multiplying by 2.5 here reverses the earlier division.
    CharacterOwner->GetCapsuleComponent()->SetCapsuleSize(
        CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleRadius(),
        CharacterOwner->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight() * 2.5);

    FVector MeshLocation = CharacterOwner->GetMesh()->GetRelativeLocation();
    MeshLocation.Z += Delta;
    CharacterOwner->GetMesh()->SetRelativeLocation(MeshLocation);

    // Reset speed back to run speed.
    MaxWalkSpeed = MaxRunSpeed;

    // Stop and clear the sliding timer.
    CharacterOwner->GetWorldTimerManager().PauseTimer(THSlidingTimer);
    CharacterOwner->GetWorldTimerManager().ClearTimer(THSlidingTimer);
}

bool UPlayerMovementComponent::CanStand()
{
    // Sweep upward from current actor location to check if there is space to stand.
    // We sweep for twice the default half-height (so full capsule height). If something blocks, we cannot stand.
    FVector Start = CharacterOwner->GetActorLocation();
    FVector End = Start + FVector(0, 0, DefaultCapsuleHalfHeight * 2.f); // sweep up

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(CharacterOwner);

    FHitResult Hit;

    // Using GetCollisionObjectType() as the trace channel is non-standard: this returns the object's type,
    // not a collision channel. It can work but is easy to misconfigure. Usually you would use a fixed channel
    // like ECC_WorldStatic or ECC_Pawn for the sweep.
    return !CharacterOwner->GetWorld()->SweepSingleByChannel(
        Hit, Start, End, FQuat::Identity, CharacterOwner->GetCapsuleComponent()->GetCollisionObjectType(),
        FCollisionShape::MakeCapsule(DefaultCapsuleRadius, DefaultCapsuleHalfHeight), Params);
}

void UPlayerMovementComponent::CheckForWall()
{
    if(!PlayersCharacter)
		return;
    // Only check for wall if player is falling (i.e. in-air), typical for wallrun triggers.
    if (IsFalling())
    {
        FVector CharacterLocation = GetCharacterOwner()->GetActorLocation();
        FVector StartLocation = CharacterLocation;
        StartLocation.Z = StartLocation.Z + 40;

        FVector EndLocation = CharacterLocation;
        EndLocation.Z = EndLocation.Z - 40;

        // Simple debug that CheckForWall was invoked
        GEngine->AddOnScreenDebugMessage(3, 1.0f, FColor::Red, TEXT("Checked"));

        // Build object types for the sphere trace to hit world geometry.
        TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypesArray;
        ObjectTypesArray.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_WorldStatic));
        ObjectTypesArray.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_WorldDynamic));
        FHitResult Hit;

        // SphereTraceSingleForObjects performs a sphere sweep and returns the first hit.
        bool bHasHit = UKismetSystemLibrary::SphereTraceSingleForObjects(GetWorld(), StartLocation, EndLocation, 70.f,
                                                                         ObjectTypesArray, false, ActorsToIgnore,
                                                                         EDrawDebugTrace::None, Hit, true);

        AActor* HitActor = Hit.GetActor();
        // The hit normal Z component is used to filter out floors (too horizontal) and ceilings.
        // The numeric thresholds (0.71 and -0.20) define acceptable wall slopes for wallrun.

        if (HitActor)
        {
            if (bHasHit && (Hit.Normal.Z <= 0.71 && Hit.Normal.Z >= -0.20) && Hit.GetActor()->IsA(AStaticMeshActor::StaticClass()))
            {
                if (!bIsWallRunning)
                {
                    IfWallFounded(Hit.Normal);
                }
            }
            else if (!bHasHit || !(Hit.Normal.Z <= 0.71 && Hit.Normal.Z >= -0.20))
            {
                // If nothing hit or normal is outside allowed range, stop wallrun (if active).
                StopWallRun();
            }
        }
    }
}

FVector UPlayerMovementComponent::CalculateWallRunDirection(FVector Normal)
{
    // This function derives a direction vector parallel to a wall surface for running.
    FVector Direction;

    // Zero out vertical component to ensure we get a mostly horizontal direction along the wall.
    Direction.X = Normal.X;
    Direction.Y = Normal.Y;
    Direction.Z = 0.0;

    // The following uses FindLookAtRotation from a zero vector to compute orientations.
    // Using a zero origin is a bit unconventional: we only care about yaw differences between the velocity and the
    // normal.
    FVector VectorForRotation;
    VectorForRotation.X = 0.0;
    VectorForRotation.Y = 0.0;
    VectorForRotation.Z = 0.0;

    // Rotation pointing in the current velocity direction (from origin to Velocity).
    FRotator A = UKismetMathLibrary::FindLookAtRotation(VectorForRotation, Velocity);
    // Rotation pointing in the normal direction (from origin to Normal).
    FRotator B = UKismetMathLibrary::FindLookAtRotation(VectorForRotation, Normal);

    // Get shortest delta rotation between velocity and normal.
    FRotator Result = UKismetMathLibrary::NormalizedDeltaRotator(A, B);

    // Decide yaw sign and force a 90-degree yaw to align along the wall (left or right).
    FRotator DirectionRotator;
    DirectionRotator.Roll = 0.0;
    DirectionRotator.Pitch = 0.0;
    DirectionRotator.Yaw = UKismetMathLibrary::SignOfFloat(Result.Yaw) * 90.0f;

    // Rotate the horizontal normal vector to obtain a running direction along the wall.
    Direction = DirectionRotator.RotateVector(Direction);

    return Direction;
}

void UPlayerMovementComponent::WallRun()
{
    // Apply wallrun velocity along the computed direction.
    FVector Direction = CalculateWallRunDirection(GlobalNormal);
    Velocity = Direction * WallRunningSpeed;
}

void UPlayerMovementComponent::IfWallFounded(FVector Normal)
{
    // Start wallrun only if allowed by cooldown/flags.
    if (bCanWallRun)
    {
        bIsWallRunning = true;

        // Compute horizontal speed magnitude to use as initial wallrun speed.
        FVector XYSpeedVector;
        XYSpeedVector.X = Velocity.X;
        XYSpeedVector.Y = Velocity.Y;
        XYSpeedVector.Z = 0.0;

        WallRunningSpeed = XYSpeedVector.Length();

        GlobalNormal = Normal;

        // Start a high-frequency timer to keep updating wallrun velocity.
        // Using 0.01s tick makes wallrun feel responsive but can be costly; consider using Tick instead.
        CharacterOwner->GetWorldTimerManager().SetTimer(THWallRunTimer, this, &UPlayerMovementComponent::WallRun, 0.01,
                                                        true);

        // Determine which side of the player the wall is on by dotting actor right and normal.
        FVector ActorRight = CharacterOwner->GetActorRightVector();
        float WallSide = FVector::DotProduct(ActorRight, GlobalNormal);

        // Set target camera roll depending on wall side to give tilt effect.
        TargetRoll = (WallSide < 0) ? MaxTiltAngle : -MaxTiltAngle;

        // Cache current camera rotation to interpolate roll and restore later.
        CurrentRotation = PlayersCharacter->Camera->GetRelativeRotation();
        CurrentRotation.Roll = CurrentRoll;

        // Smooth interpolation towards target roll. Note: using FApp::GetDeltaTime() here relies on global app delta.
        float NewRoll = FMath::FInterpTo(CurrentRotation.Roll, TargetRoll, FApp::GetDeltaTime(), 1.0f);
        FRotator WallRunRotation;
        WallRunRotation = CurrentRotation;
        WallRunRotation.Roll = NewRoll;

        // Update camera local rotation. Ensure PlayersCharacter and Camera pointers are valid.
        PlayersCharacter->Camera->SetRelativeRotation(WallRunRotation);
    }
}

void UPlayerMovementComponent::StopWallRun()
{
    // End wallrun and clear the repeating timer.
    bIsWallRunning = false;
    CharacterOwner->GetWorldTimerManager().PauseTimer(THWallRunTimer);
    CharacterOwner->GetWorldTimerManager().ClearTimer(THWallRunTimer);

    // Restore camera rotation that was cached at the start of the wallrun.
    PlayersCharacter->Camera->SetRelativeRotation(CurrentRotation);
}

void UPlayerMovementComponent::SetWallRunDelay()
{
    // Re-enable wall-running after delay and clear delay timer.
    bCanWallRun = true;
    CharacterOwner->GetWorldTimerManager().PauseTimer(THWallRunDelayTimer);
    CharacterOwner->GetWorldTimerManager().ClearTimer(THWallRunDelayTimer);
}