// Fill out your copyright notice in the Description page of Project Settings.


#include "Week9/Components/ObjectiveComponent.h"
#include "Week9/Data/ObjectiveData.h"

// Sets default values for this component's properties
UObjectiveComponent::UObjectiveComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UObjectiveComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UObjectiveComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UObjectiveComponent::CompleteObjective()
{
	// Don't end an objective if there is none
	if (!TargetObjective) { return; }

	// Finish target objective
	TargetObjective->CompleteObjective();
}

