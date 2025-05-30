// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Week9/Data/ProgressStatus.h"
#include "QuestData.generated.h" // Must be last!

// Custom logging category
DECLARE_LOG_CATEGORY_EXTERN(QuestLog, Log, All);

// Event that broadcasts when objective progress changes
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestProgressChanged, EProgressStatus, NewProgress);

class UObjectiveData;
/**
 * 
 */
UCLASS()
class UQuestData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Quest")
	FOnQuestProgressChanged OnProgressChanged;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest")
	FText QuestName;

public:
	UFUNCTION(Category = "Quest")
	void ResetQuest();

	UFUNCTION(Category = "Quest")
	void StartQuest();

	UFUNCTION(BlueprintPure, Category = "Quest")
	virtual TArray<UObjectiveData*> GetObjectives() const { return Objectives; }

private:
	UPROPERTY(EditDefaultsOnly, Category = "Quest")
	EProgressStatus QuestProgress = EProgressStatus::Inactive;

	UPROPERTY(EditDefaultsOnly, Category = "Quest")
	TArray < TObjectPtr<UObjectiveData> > Objectives;

	// Which Objective is currently in progress
	int32 CurrentObjectiveIndex = -1;

private:
	UFUNCTION(Category = "Quest")
	void UpdateProgressStatus(EProgressStatus NewProgress);

	UFUNCTION(Category = "Quest")
	void FinishQuest(); // Because some external factors can start quest, but the quest starts its own objectives, 
	// and while other objects can complete objectives, we want our quest to start its next objective

	// Helper function to advance to next objective and start it
	UFUNCTION(Category = "Quest")
	void StartNextObjective();
	
	// Callback function that will subscribe to current objective's OnProgressChanged
	UFUNCTION(Category = "Quest")
	void OnObjectiveCompleted(EProgressStatus NewProgress);
};
