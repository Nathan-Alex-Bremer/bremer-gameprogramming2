// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Lab13/Data/ObjectiveData.h"
#include "AnyObjectiveData.generated.h"

class UObjectiveData;
/**
 * 
 */
UCLASS()
class UAnyObjectiveData : public UObjectiveData
{
	GENERATED_BODY()

public:
	void ResetObjective() override;

	void StartObjective() override;

	void CompleteObjective() override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Objective")
	TArray < TObjectPtr<UObjectiveData> > Objectives;

private:
	// Callback function that will subscribe to current objective's OnProgressChanged
	UFUNCTION(Category = "Objective")
	void OnObjectiveCompleted(EProgressStatus NewProgress);
	
};
