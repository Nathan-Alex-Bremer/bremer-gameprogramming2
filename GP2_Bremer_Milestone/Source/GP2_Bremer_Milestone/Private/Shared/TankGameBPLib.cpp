// Fill out your copyright notice in the Description page of Project Settings.


#include "Shared/TankGameBPLib.h"

FVector UTankGameBPLib::MoveTowards(const FVector& StartPos, const FVector& EndPos, float MaxDistance)
{
	// If we've reached our target, we'll just stop moving
	if (StartPos == EndPos) {
		return EndPos;
	}

	FVector NewDirection = (EndPos - StartPos).GetSafeNormal();
	FVector NewPosition = StartPos + (NewDirection * MaxDistance);

	return NewPosition;
}
