// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/ManCharacter.h"

// Sets default values
AManCharacter::AManCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AManCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AManCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AManCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

