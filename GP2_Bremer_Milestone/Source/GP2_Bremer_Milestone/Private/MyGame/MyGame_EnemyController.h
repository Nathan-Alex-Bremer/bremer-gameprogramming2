// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "MyGame_EnemyController.generated.h"

/**
 * 
 */
UCLASS()
class AMyGame_EnemyController : public AAIController
{
	GENERATED_BODY()

public:
	AMyGame_EnemyController();

private:
	UPROPERTY(EditAnywhere, Category = "Perception")
	TObjectPtr<UAIPerceptionComponent> Perception;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variables")
	bool bHasLineOfSight = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variables")
	TObjectPtr<AActor> PlayerActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variables")
	float LineOfSightTimer = 5.f;
	
};
