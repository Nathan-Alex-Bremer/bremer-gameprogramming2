// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Lab8_PhysicsActor.generated.h"

UCLASS()
class ALab8_PhysicsActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALab8_PhysicsActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


private:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> StaticMesh;

	UPROPERTY(EditAnywhere, Category = "Movement")
	FVector MoveDirection = FVector(0.f, 0.f, 1.f);

	UPROPERTY(EditAnywhere, Category = "Movement")
	float MovePower = 1000.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveDelay = 3.f;

	UPROPERTY(VisibleAnywhere, Category = "Movement")
	float CurrentMoveDelay = -1.f;

};
