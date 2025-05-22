// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Lab10EnemyController.generated.h"

class UAIPerceptionComponent;
/**
 * 
 */
UCLASS()
class ALab10EnemyController : public AAIController
{
	GENERATED_BODY()

public:
	ALab10EnemyController();
	
public:
	// virtual void UAIPerceptionComponent::OnTargetPerceptionUpdated()

private:
	UPROPERTY(EditAnywhere, Category = "Perception")
	TObjectPtr<UAIPerceptionComponent> Perception;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variables")
	bool bHasLineOfSight = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variables")
	TObjectPtr<AActor> CollectibleActor;
};
