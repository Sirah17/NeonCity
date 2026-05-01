// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemies/ShooterEnemy.h"



void AShooterEnemy::SetBackAngle(float Angle)
{
    BackAngle = Angle;
}

float AShooterEnemy::GetBackAngel() const
{
    return BackAngle;
}

void AShooterEnemy::Respawn(UClass* Class)
{
	AShooterEnemy* Self = GetWorld()->SpawnActor<AShooterEnemy>(Class, DefaultLocation, DefaultRotation);
    Self->SpawnDefaultController();
    Destroy();
}
