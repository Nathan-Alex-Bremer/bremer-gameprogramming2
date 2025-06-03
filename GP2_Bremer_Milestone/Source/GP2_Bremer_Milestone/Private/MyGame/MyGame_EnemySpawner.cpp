// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_EnemySpawner.h"

// Sets default values
AMyGame_EnemySpawner::AMyGame_EnemySpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyGame_EnemySpawner::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyGame_EnemySpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

