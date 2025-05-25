// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/StateTreeEvaluatorBlueprintBase.h"
#include "STE_MyGame_IsStunned.generated.h"

/**
 * 
 */
UCLASS()
class USTE_MyGame_IsStunned : public UStateTreeEvaluatorBlueprintBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> ThisActor;

	UPROPERTY(EditAnywhere, Category = "Output")
	bool bEnemyIsStunned;

	UPROPERTY(EditAnywhere, Category = "Output")
	float EnemyStunLength;


public:
	virtual void Tick(FStateTreeExecutionContext& Context, const float DeltaTime) override;
	
};
