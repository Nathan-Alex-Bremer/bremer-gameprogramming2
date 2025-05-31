// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Lab13/Data/ObjectiveData.h"
#include "AnyObjectiveData.generated.h"

/**
 * 
 */
UCLASS()
class UAnyObjectiveData : public UObjectiveData
{
	GENERATED_BODY()

public:
	void ResetObjective();

	void StartObjective();

	void CompleteObjective();
	
};
