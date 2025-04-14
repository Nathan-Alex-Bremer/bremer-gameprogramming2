// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BounceComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UBounceComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBounceComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveSpeed = 1.f;

	// Positions to move between
	UPROPERTY(VisibleAnywhere, Category = "Movement")
	FVector Position1 = FVector(100.f, 200.f, 100.f);

	UPROPERTY(VisibleAnywhere, Category = "Movement")
	// FVector Position2 = FVector(100.f, 200.f, 1000.f);
	FVector Position2;

	UPROPERTY(VisibleAnywhere, Category = "Movement")
	float BounceDistance = 500.f;

	UPROPERTY(VisibleAnywhere, Category = "Movement")
	FVector Destination;
		
};
