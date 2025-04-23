// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameInstanceExample.generated.h"

/**
 * 
 */
UCLASS()
class UGameInstanceExample : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(VisibleAnywhere, Category = "Game Rules")
	int32 PersistentPlayerLives = -1; // Used to persist player life data across levels
};
