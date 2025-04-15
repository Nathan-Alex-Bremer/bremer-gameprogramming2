// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab3/Lab03SceneComponent.h"
#include "Lab3/Lab03Actor.h"

// Sets default values for this component's properties
ULab03SceneComponent::ULab03SceneComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void ULab03SceneComponent::BeginPlay()
{
	Super::BeginPlay();

	BaseRotation = GetComponentRotation();
	// ...
	
}


// Called every frame
void ULab03SceneComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor* OwningActor = GetOwner();

	FRotator CompRotation = GetComponentRotation();

	CompRotation.Add(0, 0, MoveSpeed * DeltaTime);
	TotalRotation += (MoveSpeed * DeltaTime);

	// If a full orbit has been completed (rotation is none), 
	// FRotator ZeroRotator = FRotator(0.0, 0.0, 0.0);
	if (TotalRotation > 360.f) {
		UE_LOG(LogTemp, Display, TEXT("Testing 1!"))
		ALab03Actor* OwningLabActor = Cast<ALab03Actor>(OwningActor);
		if (IsValid(OwningLabActor)) {
			UE_LOG(LogTemp, Display, TEXT("Testing 2!"))
			OwningLabActor->OrbitCompletionEvent();
			TotalRotation -= 360.f;
		}
		
	}

	SetWorldRotation(CompRotation);
}

