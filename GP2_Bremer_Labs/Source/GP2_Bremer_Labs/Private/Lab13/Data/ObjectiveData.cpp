// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab13/Data/ObjectiveData.h"

// Custom log category
DEFINE_LOG_CATEGORY(ObjectiveLog);

void UObjectiveData::ResetObjective()
{
	// Hard reset objective progress
	UpdateProgressStatus(EProgressStatus::Inactive);
}

void UObjectiveData::StartObjective()
{
	// DO nothing if objective is started
	if (ObjectiveProgress != EProgressStatus::Inactive) { return; }

	UE_LOG(ObjectiveLog, Display, TEXT("Objective \"%s\"Started!"), *ObjectiveName.ToString());
	UpdateProgressStatus(EProgressStatus::InProgress);
}

void UObjectiveData::CompleteObjective()
{
	// DO nothing if objective is completed or not started
	if (ObjectiveProgress != EProgressStatus::InProgress) { return; }

	UE_LOG(ObjectiveLog, Display, TEXT("Objective \"%s\"Complete!"), *ObjectiveName.ToString());
	UpdateProgressStatus(EProgressStatus::Complete);
}

void UObjectiveData::UpdateProgressStatus(EProgressStatus NewProgress)
{
	// Do nothing if we're trying to change to the status we're in
	if (ObjectiveProgress == NewProgress) { return; }

	ObjectiveProgress = NewProgress;

	// Broadcast delegate for listeners
	OnProgressChanged.Broadcast(ObjectiveProgress);
}
