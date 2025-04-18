// Fill out your copyright notice in the Description page of Project Settings.


#include "Week3/PawnExample.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

// Sets default values
APawnExample::APawnExample()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create and setup StaticMesh
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	SetRootComponent(StaticMesh);

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Turret Mesh"));
	TurretMesh->SetupAttachment(StaticMesh);

	// Create Spring Arm, attach to root, and rotate with Control Rotation
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->bUsePawnControlRotation = true;

	// Create camera and attach it to the Spring Arm
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
}

// Called when the game starts or when spawned
void APawnExample::BeginPlay()
{
	Super::BeginPlay();
	
	// Boilerplate code we can basically just copy-paste
	// To get a referense to local subsystem
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller)) {
		if (UEnhancedInputLocalPlayerSubsystem* EILPSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
			EILPSubsystem->AddMappingContext(PawnContext, 0);
		}
		
	}

}

// Called every frame
void APawnExample::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void APawnExample::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		// Binding input actions to callback functions
		// Input action binding to, event to trigger on, object to execute function on, pointer to function
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APawnExample::MoveCallback);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APawnExample::LookCallback);
	}

}

void APawnExample::MoveCallback(const FInputActionValue& Value)
{
	// Retrieving our input values from our Value object
	FVector2D MoveInput = Value.Get<FVector2D>();

	UE_LOG(LogTemp, Display, TEXT("Move Input: %s"), *MoveInput.ToString()); // Don't forget that *
	
	// Get DeltaTime from the World object
	float DeltaTime = GetWorld()->GetDeltaSeconds();

	//Pawn Movement
	// GetActorForwardVector tells us actor's forward direction
	FVector MoveDirection = (GetActorForwardVector() * MoveInput.Y * MoveSpeed * DeltaTime);
	AddActorWorldOffset(MoveDirection, true); // Second arg is bSweep, which when true checks for nearby physics objects to stop clipping and such

	// Pawn Rotation
	FQuat RotationAmount = FQuat(GetActorUpVector(), FMath::DegreesToRadians(RotationSpeed) * MoveInput.X * DeltaTime);
	AddActorWorldRotation(RotationAmount, true);

	// Update rotation of tank turret
	RotateTurret();
}

void APawnExample::LookCallback(const FInputActionValue& Value) 
{
	FVector2D LookInput = Value.Get<FVector2D>();
	UE_LOG(LogTemp, Display, TEXT("Look Input: %s"), *LookInput.ToString());

	AddControllerPitchInput(LookInput.Y); // Look up/down
	AddControllerYawInput(LookInput.X); // Look left/right

	// Update rotation of tank turret
	RotateTurret();
}

void APawnExample::RotateTurret()
{
	// Do nothing if not possessed by a controller
	if (Controller == nullptr) {
		return;
	}

	// Treat Rotator as Matrix, get the X axis from that Matrix
	// Getting forward direction of control rotation (without vertical offset)
	FVector ForwardDirection = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X);
	ForwardDirection.Z = 0.f; // Get rid of vector's verticality
	ForwardDirection.Normalize();

	TurretMesh->SetWorldRotation(ForwardDirection.Rotation());

}
