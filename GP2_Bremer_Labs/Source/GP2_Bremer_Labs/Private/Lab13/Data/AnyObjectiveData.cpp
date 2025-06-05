// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab13/Data/AnyObjectiveData.h"
#include "Lab13/Data/ObjectiveData.h"

void UAnyObjectiveData::ResetObjective()
{
	Super::ResetObjective();

	for (UObjectiveData* Objective : Objectives) {
		Objective->ResetObjective();
	}
}

void UAnyObjectiveData::StartObjective()
{
	Super::StartObjective();

	UE_LOG(LogTemp, Display, TEXT("Any Objective Start call"));

	for (UObjectiveData* Objective : Objectives) {
		UE_LOG(LogTemp, Display, TEXT("Trying to start objective"));
		Objective->StartObjective();

		Objective->OnProgressChanged.AddDynamic(this, &UAnyObjectiveData::OnObjectiveCompleted);
	}
}

void UAnyObjectiveData::CompleteObjective()
{
	Super::CompleteObjective();

	for (UObjectiveData* Objective : Objectives) {
		Objective->CompleteObjective();

		Objective->OnProgressChanged.RemoveDynamic(this, &UAnyObjectiveData::OnObjectiveCompleted);
	}
}

void UAnyObjectiveData::OnObjectiveCompleted(EProgressStatus NewProgress)
{
	CompleteObjective();
}
