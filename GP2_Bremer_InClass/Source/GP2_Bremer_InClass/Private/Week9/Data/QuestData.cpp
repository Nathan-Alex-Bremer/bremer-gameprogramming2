// Fill out your copyright notice in the Description page of Project Settings.


#include "Week9/Data/QuestData.h"
#include "Week9/Data/ObjectiveData.h"

// Custom log category
DEFINE_LOG_CATEGORY(QuestLog);

void UQuestData::ResetQuest()
{
	// Hard reset quest and any other values that may change
	UpdateProgressStatus(EProgressStatus::Inactive);
	CurrentObjectiveIndex = -1;
}

void UQuestData::StartQuest()
{
	// If we have no objectives set, we can't start
	if (Objectives.Num() <= 0) { return; }

	// Don't start if quest is in progress
	if (QuestProgress != EProgressStatus::Inactive) { return; }

	UE_LOG(QuestLog, Display, TEXT("Quest Started!"));

	// Start
	UpdateProgressStatus(EProgressStatus::InProgress);

	// Start first Objective
	StartNextObjective();
}

void UQuestData::UpdateProgressStatus(EProgressStatus NewProgress)
{
	// Do nothing if trying to change to a status we're in
	if (QuestProgress == NewProgress) { return; }

	// Update our progress
	QuestProgress = NewProgress;

	// Broadcast delegate for any listeners
	OnProgressChanged.Broadcast(QuestProgress);
}

void UQuestData::FinishQuest()
{
	UE_LOG(QuestLog, Display, TEXT("Quest Complete!"));

	// Finish quest
	UpdateProgressStatus(EProgressStatus::Complete);
}

void UQuestData::StartNextObjective()
{
	// Increment to next objective
	CurrentObjectiveIndex++;

	// If all our objectives are complete, finish
	if (CurrentObjectiveIndex >= Objectives.Num()) {
		FinishQuest();
	}
	else {
		// Else, start next objective
		Objectives[CurrentObjectiveIndex]->StartObjective();

		Objectives[CurrentObjectiveIndex]->OnProgressChanged.AddUniqueDynamic(this, &UQuestData::OnObjectiveCompleted);
	}


}

void UQuestData::OnObjectiveCompleted(EProgressStatus NewProgress)
{
	// We only care if a status change happens if it's completed
	if (NewProgress != EProgressStatus::Complete) { return; }

	// Stop listening for completed Objective's progress events
	Objectives[CurrentObjectiveIndex]->OnProgressChanged.RemoveDynamic(this, &UQuestData::OnObjectiveCompleted);

	StartNextObjective();
}
