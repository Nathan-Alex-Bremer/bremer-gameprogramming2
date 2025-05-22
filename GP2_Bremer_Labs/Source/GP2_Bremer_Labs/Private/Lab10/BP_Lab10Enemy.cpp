// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab10/BP_Lab10Enemy.h"
#include "Components/StateTreeComponent.h"

// Sets default values
ABP_Lab10Enemy::ABP_Lab10Enemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// CreateDefaultSubobject<UStateTreeComponent>(TEXT("State Tree"));
}

// Called when the game starts or when spawned
void ABP_Lab10Enemy::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABP_Lab10Enemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABP_Lab10Enemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

