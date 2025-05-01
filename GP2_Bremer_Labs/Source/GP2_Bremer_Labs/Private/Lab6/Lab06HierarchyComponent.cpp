// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab6/Lab06HierarchyComponent.h"

// Sets default values for this component's properties
ULab06HierarchyComponent::ULab06HierarchyComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void ULab06HierarchyComponent::BeginPlay()
{
	Super::BeginPlay();

	if (!Parent) {
		LocalTransform = GetOwner()->GetActorTransform();
	}
	else {
		LocalTransform = FTransform::Identity;
	}
	
}


// Called every frame
void ULab06HierarchyComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (Parent) {
		if (ULab06HierarchyComponent* ParentTransform = Parent->FindComponentByClass<ULab06HierarchyComponent>()) {
			FTransform NewActorTransform = GetOwner()->GetActorTransform();

			NewActorTransform = ParentTransform->LocalTransform * NewActorTransform;
			GetOwner()->SetActorTransform(NewActorTransform);
		}
	}
}

void ULab06HierarchyComponent::TransformScale(FTransform ScaleMatrix)
{
	LocalTransform = ScaleMatrix * LocalTransform;
}

void ULab06HierarchyComponent::TransformRotation(FTransform RotationMatrix)
{
	LocalTransform = RotationMatrix * LocalTransform;
}

void ULab06HierarchyComponent::TransformTranslation(FTransform TranslationMatrix)
{
	LocalTransform = TranslationMatrix * LocalTransform;
}

