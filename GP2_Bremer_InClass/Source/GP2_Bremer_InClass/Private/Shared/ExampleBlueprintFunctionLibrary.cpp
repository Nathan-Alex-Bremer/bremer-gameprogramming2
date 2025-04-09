// Fill out your copyright notice in the Description page of Project Settings.


#include "Shared/ExampleBlueprintFunctionLibrary.h"

FVector UExampleBlueprintFunctionLibrary::GetRandomUnitVector()
{
	// Get a random directiom, then normalize the random vector
	return FVector(FMath::RandRange(-1.f, 1.f), 
			FMath::RandRange(-1.f, 1.f), 
			FMath::RandRange(-1.f, 1.f)).GetSafeNormal();
	// Avoids needing to actually allocate memory for the vector lmao
}
