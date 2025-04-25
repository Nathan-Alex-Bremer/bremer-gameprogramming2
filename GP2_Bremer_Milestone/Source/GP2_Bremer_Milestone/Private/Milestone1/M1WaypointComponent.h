// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "M1WaypointComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UM1WaypointComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UM1WaypointComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


private:
	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveSpeed = 10.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	TArray<FVector> Waypoints;

	FVector Destination;
	int WaypointCount;

	UPROPERTY(VisibleAnywhere, Category = "Movement")
	int CurrentWaypoint = 0;
};
