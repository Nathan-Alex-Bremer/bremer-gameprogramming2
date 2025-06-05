// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Lab13/Data/ProgressStatus.h" // Since we want the enum itself and not a pointer to it
#include "ObjectiveData.generated.h"

// Custom logging category
DECLARE_LOG_CATEGORY_EXTERN(ObjectiveLog, Log, All);

// Event that broadcasts when objective progress changes
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnObjectiveProgressChanged, EProgressStatus, NewProgress);

/**
 *
 */


UCLASS()
class UObjectiveData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Objective")
	FOnObjectiveProgressChanged OnProgressChanged;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objective")
	FText ObjectiveName; // name of Objective

public:
	UFUNCTION(Category = "Objective")
	virtual void ResetObjective();

	UFUNCTION(Category = "Objective")
	virtual void StartObjective();

	UFUNCTION(Category = "Objective")
	virtual void CompleteObjective();

private:
	UPROPERTY(EditDefaultsOnly, Category = "Objective")
	EProgressStatus ObjectiveProgress = EProgressStatus::Inactive;

private:
	UFUNCTION(Category = "Objective")
	void UpdateProgressStatus(EProgressStatus NewProgress);
};
