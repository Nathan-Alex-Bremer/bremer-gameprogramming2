// Fill out your copyright notice in the Description page of Project Settings.


#include "Lab10/CollectibleActor.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Lab10/BP_Lab10Enemy.h"
#include "Lab10/Lab10EnemyController.h"

// Sets default values
ACollectibleActor::ACollectibleActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);
	StaticMesh->SetCollisionProfileName(TEXT("Trigger"));

	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("Stimuli Source"));
}

// Called when the game starts or when spawned
void ACollectibleActor::BeginPlay()
{
	Super::BeginPlay();

	StaticMesh->OnComponentBeginOverlap.AddDynamic(this, &ACollectibleActor::OnPrimitiveComponentBeginOverlapCallback);
	
}

// Called every frame
void ACollectibleActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACollectibleActor::OnActorBeginOverlapCallback(AActor* OverlappedActor, AActor* OtherActor)
{
	UE_LOG(LogTemp, Display, TEXT("Component %s overlapped Collectible"), *OtherActor->GetName());
	// If the overlapping actor is enemy
	if (ABP_Lab10Enemy* EnemyActor = Cast<ABP_Lab10Enemy>(OtherActor)) {

		UE_LOG(LogTemp, Display, TEXT("Component %s is EnemyActor"), *OtherActor->GetName());

		// Clear references
		if (ALab10EnemyController* EnemyController = Cast<ALab10EnemyController>(EnemyActor->GetController())) {
			EnemyController->bHasLineOfSight = false;
			EnemyController->CollectibleActor = nullptr;
		}
		Destroy();

		/*
		if (OverlappedComponent->GetName() == TEXT("Static Mesh")) { // TODO: Does this even work
			// Clear references
			if (ALab10EnemyController* EnemyController = Cast<ALab10EnemyController>(EnemyActor->GetController())) {
				EnemyController->bHasLineOfSight = false;
				EnemyController->CollectibleActor = nullptr;
			}
			Destroy();
		}
		*/

	}
}

void ACollectibleActor::OnPrimitiveComponentBeginOverlapCallback(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Display, TEXT("Component %s overlapped Collectible"), *OtherActor->GetName());
	// If the overlapping actor is enemy
	if (ABP_Lab10Enemy* EnemyActor = Cast<ABP_Lab10Enemy>(OtherActor)) {

		UE_LOG(LogTemp, Display, TEXT("Component %s is EnemyActor"), *OtherActor->GetName());

		// Clear references
		if (ALab10EnemyController* EnemyController = Cast<ALab10EnemyController>(EnemyActor->GetController())) {
			EnemyController->bHasLineOfSight = false;
			EnemyController->CollectibleActor = nullptr;
		}
		Destroy();

		/*
		if (OverlappedComponent->GetName() == TEXT("Static Mesh")) { // TODO: Does this even work
			// Clear references
			if (ALab10EnemyController* EnemyController = Cast<ALab10EnemyController>(EnemyActor->GetController())) {
				EnemyController->bHasLineOfSight = false;
				EnemyController->CollectibleActor = nullptr;
			}
			Destroy();
		}
		*/
		
	}
}

