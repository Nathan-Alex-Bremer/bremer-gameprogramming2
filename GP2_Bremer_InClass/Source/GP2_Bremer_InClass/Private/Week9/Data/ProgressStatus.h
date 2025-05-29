// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "ProgressStatus.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EProgressStatus : uint8 // How much space, in this case 2^8 bytes?
{
	Inactive		UMETA(DisplayName = "Inactive"),
	InProgress		UMETA(DisplayName = "In Progress"),
	Complete		UMETA(DisplayName = "Complete")
};
