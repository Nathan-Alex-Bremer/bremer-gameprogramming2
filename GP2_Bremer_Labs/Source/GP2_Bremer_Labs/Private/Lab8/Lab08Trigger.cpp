// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab8/Lab08Trigger.h"
#include "Components/BoxComponent.h"
#include "Lab8/Lab08Actor.h"

// Sets default values
ALab08Trigger::ALab08Trigger()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	SetRootComponent(BoxComponent);
	BoxComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

// Called when the game starts or when spawned
void ALab08Trigger::BeginPlay()
{
	Super::BeginPlay();
	
	OnActorBeginOverlap.AddDynamic(this, &ALab08Trigger::OnActorBeginOverlapCallback);
}

// Called every frame
void ALab08Trigger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ALab08Trigger::OnActorBeginOverlapCallback(AActor* OverlappedActor, AActor* OtherActor)
{
	if (ALab08Actor* LabActor = Cast<ALab08Actor>(OtherActor)) {
		UE_LOG(LogTemp, Display, TEXT("Lab08Actor %s overlapped %s"), *OtherActor->GetName(), *OverlappedActor->GetName());
	}
}

