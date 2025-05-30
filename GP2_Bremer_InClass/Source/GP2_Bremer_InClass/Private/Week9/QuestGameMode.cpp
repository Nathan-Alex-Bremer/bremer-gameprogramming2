// Fill out your copyright notice in the Description page of Project Settings.


#include "Week9/QuestGameMode.h"
#include "Week9/Data/QuestData.h"
#include "Week9/Data/ObjectiveData.h"

void AQuestGameMode::BeginPlay()
{
	Super::BeginPlay();

	ResetAllQuests();
}

void AQuestGameMode::ResetAllQuests()
{
	// For each Quest
	for (UQuestData* Quest : Quests) {
		// Reset this quest
		UE_LOG(QuestLog, Display, TEXT("Resetting Quest %s"), *Quest->QuestName.ToString());
		Quest->ResetQuest();

		for (UObjectiveData* Objective : Quest->GetObjectives()) {
			UE_LOG(ObjectiveLog, Display, TEXT("Resetting Objective %s"), *Objective->ObjectiveName.ToString());
			Objective->ResetObjective();
		}
	}
}
