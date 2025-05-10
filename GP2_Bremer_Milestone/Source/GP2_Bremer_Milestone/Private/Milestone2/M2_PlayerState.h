// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "M2_PlayerState.generated.h"

/**
 * 
 */
UCLASS()
class AM2_PlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	int32 AmmoRemaining = -1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game Rules")
	float GasRemaining = -1.f;
};
