// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MatrixTransformationComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UMatrixTransformationComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMatrixTransformationComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(EditAnywhere, Category = "Matrix Transformations")
	FTransform StartMatrix; // Representing our starting transform

	UPROPERTY(EditAnywhere, Category = "Matrix Transformations")
	FTransform TranslationMatrix = FTransform::Identity;

	UPROPERTY(EditAnywhere, Category = "Matrix Transformations")
	FTransform RotationMatrix = FTransform::Identity;

	UPROPERTY(EditAnywhere, Category = "Matrix Transformations")
	FTransform ScaleMatrix = FTransform::Identity;


};
