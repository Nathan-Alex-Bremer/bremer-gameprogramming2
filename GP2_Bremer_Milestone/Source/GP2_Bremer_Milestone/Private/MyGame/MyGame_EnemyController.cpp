// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGame/MyGame_EnemyController.h"
#include "Perception/AIPerceptionComponent.h"

AMyGame_EnemyController::AMyGame_EnemyController()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Perception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AI Perception"));
}
