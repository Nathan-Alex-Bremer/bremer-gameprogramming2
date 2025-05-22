// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/StateTreeEvaluatorBlueprintBase.h"
#include "STE_MyGame_FindPlayer.generated.h"

/**
 * 
 */
UCLASS()
class USTE_MyGame_FindPlayer : public UStateTreeEvaluatorBlueprintBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> ThisActor;

	UPROPERTY(EditAnywhere, Category = "Output")
	bool bPlayerFound;

	UPROPERTY(EditAnywhere, Category = "Output")
	TObjectPtr<AActor> FoundPlayer;

	UPROPERTY(EditAnywhere, Category = "Output")
	FVector FoundPlayerLocation;


public:
	virtual void Tick(FStateTreeExecutionContext& Context, const float DeltaTime) override;
};
