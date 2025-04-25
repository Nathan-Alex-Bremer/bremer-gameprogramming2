// Fill out your copyright notice in the Description page of Project Settings.


#include "Week4/CharacterExample.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

// Sets default values
ACharacterExample::ACharacterExample()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create SpringArm, attach it to Root, and rotate it with Pawn control rotation
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->bUsePawnControlRotation = true; // TODO: Did I do this in milestone

	// Create Camera and attach it to SpringArm
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
}

// Called when the game starts or when spawned
void ACharacterExample::BeginPlay()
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
void ACharacterExample::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACharacterExample::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		// Binding input actions to callback functions
		// Input action binding to, event to trigger on, object to execute function on, pointer to function
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACharacterExample::MoveCallback);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ACharacterExample::LookCallback);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacterExample::JumpCallback);
	}
}

void ACharacterExample::MoveCallback(const FInputActionValue& Value)
{
	FVector2D MoveInput = Value.Get<FVector2D>();

	// Get the relative forward and right axes of ControlRotation
	FVector ForwardDirection = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X);
	FVector RightDirection = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::Y);

	// Add movement
	// Since right is Y axis, we're using A and D to move along right axis, but we stored that in X axis of our movement vector, so there's a bit of a swap!
	AddMovementInput(ForwardDirection, MoveInput.Y);
	AddMovementInput(RightDirection, MoveInput.X);
}

void ACharacterExample::LookCallback(const FInputActionValue& Value)
{
	// Get Vector2D value from input
	FVector2D LookInput = Value.Get<FVector2D>();
	UE_LOG(LogTemp, Display, TEXT("Look Input: %s"), *LookInput.ToString());

	// Pass values onto controller, to ask it to add them to the control input
	AddControllerPitchInput(LookInput.Y); // Look up/down
	AddControllerYawInput(LookInput.X); // Look left/right
}

void ACharacterExample::JumpCallback(const FInputActionValue& Value)
{
	// ACharacter has a jump function already!
	Jump(); // ACharacter::Jump();
}

