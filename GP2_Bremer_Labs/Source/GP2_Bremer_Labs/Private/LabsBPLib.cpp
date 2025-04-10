// Fill out your copyright notice in the Description page of Project Settings.


#include "LabsBPLib.h"

FVector ULabsBPLib::MoveTowards(const FVector& startPos, const FVector& endPos, float maxDistance)
{
	if (startPos == endPos) {
		return endPos;
	}
	FVector NewDirection = (endPos - startPos).GetSafeNormal();
	FVector NewPosition = startPos + (NewDirection * maxDistance);
	
	return NewPosition;
}
