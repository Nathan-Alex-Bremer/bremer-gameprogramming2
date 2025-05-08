// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab7/Lab07RotationComponent.h"

// Sets default values for this component's properties
ULab07RotationComponent::ULab07RotationComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void ULab07RotationComponent::BeginPlay()
{
	Super::BeginPlay();

	/*
	if (AActor* OwningActor = GetOwner()) {
		RotationAxis = OwningActor->GetActorUpVector();
	}
	*/

	// ...
	
}


// Called every frame
void ULab07RotationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (AActor* OwningActor = GetOwner()) {
		FQuat RotationChange = FQuat(RotationAxis.GetSafeNormal(), RotationSpeed * DeltaTime);

		OwningActor->AddActorWorldRotation(RotationChange, true);
	}
}

