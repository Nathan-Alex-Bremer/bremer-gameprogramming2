// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AudioPlayerExample.generated.h"

UCLASS()
class AAudioPlayerExample : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAudioPlayerExample();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UAudioComponent> AudioComponent;

	UPROPERTY(EditAnywhere, Category = "Audio")
	bool bPlayFromComponent = false;

	UPROPERTY(EditAnywhere, Category = "Audio")
	bool bPlayAttached = false;

	UPROPERTY(EditAnywhere, Category = "Audio")
	bool bPlayAtLocation = false;

	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<USoundBase> SoundToPlay;

	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<USoundAttenuation> AttenuationSettings;

	// Used to play a sound every second
	float Counter = 0.f;

};
