// Fill out your copyright notice in the Description page of Project Settings.


#include "Week5/QuatRotationComponent.h"

// Sets default values for this component's properties
UQuatRotationComponent::UQuatRotationComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UQuatRotationComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UQuatRotationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Get the current rotation as a Quaternion
	FQuat CurrentQuat = GetOwner()->GetActorQuat();

	// Define a new rotation (in radians)
	//FQuat RotQuat = FQuat(FVector::UpVector, (UE_PI / 2.f) * DeltaTime);
	FQuat RotQuat = FQuat(FVector::UpVector, FMath::DegreesToRadians(90.f) * DeltaTime);

	// Multiply the Quaternions - order matters!
	// This is the proper order!
	FQuat Result = RotQuat * CurrentQuat;

	// Update Actor rotation
	GetOwner()->SetActorRotation(Result);
}

