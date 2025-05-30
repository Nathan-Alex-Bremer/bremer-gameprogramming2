// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "QuestGameMode.generated.h"

class UQuestData;
/**
 * 
 */
UCLASS()
class AQuestGameMode : public AGameModeBase
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

public:
	UFUNCTION(BlueprintCallable, Category = "Quest")
	void ResetAllQuests();

private:
	UPROPERTY(EditDefaultsOnly, Category = "Quest")
	TArray<TObjectPtr<UQuestData>> Quests;
	
};
