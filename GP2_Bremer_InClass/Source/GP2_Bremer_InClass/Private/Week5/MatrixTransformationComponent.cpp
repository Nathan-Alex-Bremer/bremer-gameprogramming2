// Fill out your copyright notice in the Description page of Project Settings.


#include "Week5/MatrixTransformationComponent.h"

// Sets default values for this component's properties
UMatrixTransformationComponent::UMatrixTransformationComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UMatrixTransformationComponent::BeginPlay()
{
	Super::BeginPlay();

	// Get our starting Transform
	StartMatrix = GetOwner()->GetActorTransform();
	
}


// Called every frame
void UMatrixTransformationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Our model matrix, calculated out, times our start matrix
	// Applying the Translation, Scale, and Rotation matrices in that order
	FTransform ModifiedTransform = ((RotationMatrix * ScaleMatrix) * TranslationMatrix) * StartMatrix;

	GetOwner()->SetActorTransform(ModifiedTransform);
}

