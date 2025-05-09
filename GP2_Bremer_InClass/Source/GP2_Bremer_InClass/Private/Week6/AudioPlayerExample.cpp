// Fill out your copyright notice in the Description page of Project Settings.


#include "Week6/AudioPlayerExample.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AAudioPlayerExample::AAudioPlayerExample()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("Audio Component"));
	SetRootComponent(AudioComponent);
}

// Called when the game starts or when spawned
void AAudioPlayerExample::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AAudioPlayerExample::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Counter += DeltaTime;

	// Execute if statement once per second
	if (Counter > 1.f) {
		Counter -= 1.f;

		// Don't bother if there is no sound to play
		if (SoundToPlay == nullptr) { return; }

		// Play audio using the AudioComponent
		if (bPlayFromComponent) {
			AudioComponent->SetSound(SoundToPlay);

			AudioComponent->Play();
		}

		// Play audio from spawned AudioComponent attached to some other object
		if (bPlayAttached) {
			UGameplayStatics::SpawnSoundAttached(SoundToPlay, GetRootComponent());
		}

		// Play audio at a specified, fixed location
		if (bPlayAtLocation) {
			UGameplayStatics::PlaySoundAtLocation(this, SoundToPlay, FVector(1000.f, 1000.f, 1000.f), 1.f, 1.f, 0.f, AttenuationSettings);
		}
	}
}

