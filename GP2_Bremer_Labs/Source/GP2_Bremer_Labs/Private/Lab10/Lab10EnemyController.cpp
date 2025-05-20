// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab10/Lab10EnemyController.h"
#include "Perception/AIPerceptionComponent.h"


ALab10EnemyController::ALab10EnemyController()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Perception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AI Perception"));
}
