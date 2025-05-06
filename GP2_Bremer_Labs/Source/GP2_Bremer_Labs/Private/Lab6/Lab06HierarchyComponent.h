// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Lab06HierarchyComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ULab06HierarchyComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ULab06HierarchyComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(EditAnywhere, Category = "Hierarchy")
	TObjectPtr<AActor> Parent;

	UPROPERTY(EditAnywhere, Category = "Hierarchy")
	TArray<TObjectPtr<AActor>> Children;

	UPROPERTY(EditAnywhere, Category = "Transforms")
	FTransform LocalTransform;

private:
	void TransformScale(FTransform ScaleMatrix);

	void TransformRotation(FTransform RotationMatrix);

	void TransformTranslation(FTransform TranslationMatrix);

public:
	FTransform GetLocalTransform();
};
