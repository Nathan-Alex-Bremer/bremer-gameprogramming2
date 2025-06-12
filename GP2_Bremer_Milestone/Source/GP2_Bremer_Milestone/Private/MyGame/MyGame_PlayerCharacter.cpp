// Fill out your copyright notice in the Description page of Project Settings.
// This is all basically taken from in-class stuff for now, I'll be playing with it more later!


#include "MyGame/MyGame_PlayerCharacter.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "MyGame/MyGame_GameModeBase.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Components/AudioComponent.h"

// Sets default values
AMyGame_PlayerCharacter::AMyGame_PlayerCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	/*
	// Create SpringArm, attach it to Root, and rotate it with Pawn control rotation
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->bUsePawnControlRotation = true; // TODO: Did I do this in milestone

	// Create Camera and attach it to SpringArm
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	*/

	// Create stimuli source so enemies can detect
	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("Stimuli Source"));

	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("Audio Component"));
	AudioComponent->SetupAttachment(GetRootComponent());

}

// Called when the game starts or when spawned
void AMyGame_PlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	// Boilerplate code we can basically just copy-paste
	// To get a referense to local subsystem
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller)) {
		if (UEnhancedInputLocalPlayerSubsystem* EILPSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {
			EILPSubsystem->AddMappingContext(PawnContext, 0);
		}

	}

	// Get reference to GameMode for cooldown stuff mainly
	
}

// Called every frame
void AMyGame_PlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Handle general cooldown stuff

	if (Cooldown > 0.f) {
		Cooldown -= DeltaTime;

		if (Cooldown < 0.f) {
			Cooldown = 0.f;
		}

		// Update Cooldown in PlayerState
		if (AMyGame_GameModeBase* GameMode = Cast<AMyGame_GameModeBase>(GetWorld()->GetAuthGameMode())) {
			GameMode->PlayerSetCooldown(CharacterID, Cooldown);
		}
	}

	// Handle Attack timing
	if (CurrentAttack > 0) {
		AttackTimer -= DeltaTime;
		if (AttackTimer <= 0.f) {
			AttackTimer = 0.f;
			ResetAttack(CurrentAttack);
			CurrentAttack = 0;
			
		}
	}
}

// Called to bind functionality to input
void AMyGame_PlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		// Binding input actions to callback functions
		// Input action binding to, event to trigger on, object to execute function on, pointer to function
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyGame_PlayerCharacter::MoveCallback);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyGame_PlayerCharacter::LookCallback);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &AMyGame_PlayerCharacter::JumpCallback);
		EnhancedInputComponent->BindAction(Attack1Action, ETriggerEvent::Triggered, this, &AMyGame_PlayerCharacter::Attack1Callback);
		EnhancedInputComponent->BindAction(Attack2Action, ETriggerEvent::Triggered, this, &AMyGame_PlayerCharacter::Attack2Callback);
		EnhancedInputComponent->BindAction(Attack3Action, ETriggerEvent::Triggered, this, &AMyGame_PlayerCharacter::Attack3Callback);
		EnhancedInputComponent->BindAction(Attack3Action, ETriggerEvent::Ongoing, this, &AMyGame_PlayerCharacter::Attack3OngoingCallback);
	}
}

void AMyGame_PlayerCharacter::ChangeHealth(int32 HealthChange)
{
	CurrentHealth += HealthChange;

	// Prevent overheal
	if (CurrentHealth > BaseHealth) {
		CurrentHealth = BaseHealth;
	}

	// Play hurt sound if damaged
	if (HealthChange < 0) {
		// Play attack sound
		if (HurtSound != nullptr) {
			AudioComponent->SetSound(HurtSound);
			AudioComponent->Play();
		}
	}
}

void AMyGame_PlayerCharacter::ChangeState(int32 StateChange)
{
	State = StateChange;
}

void AMyGame_PlayerCharacter::ChangeCooldown(float NewCooldown)
{
	Cooldown += NewCooldown;
}

void AMyGame_PlayerCharacter::SetCharacterID(int32 NewID)
{
	CharacterID = NewID;
}

int32 AMyGame_PlayerCharacter::GetHealth()
{
	return CurrentHealth;
}

int32 AMyGame_PlayerCharacter::GetState()
{
	return State;
}

float AMyGame_PlayerCharacter::GetCooldown()
{
	return Cooldown;
}

int32 AMyGame_PlayerCharacter::GetCharacterID()
{
	return CharacterID;
}

void AMyGame_PlayerCharacter::SetClass(FString NewClass)
{
	PlayerClass = NewClass;
}

FString AMyGame_PlayerCharacter::GetClass()
{
	return PlayerClass;
}

void AMyGame_PlayerCharacter::MoveCallback(const FInputActionValue& Value)
{
	FVector2D MoveInput = Value.Get<FVector2D>();

	// Get the relative forward and right axes of ControlRotation
	if (IsValid(Controller)) {
		FVector ForwardDirection = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X);
		FVector RightDirection = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::Y);

		// Add movement
	// Since right is Y axis, we're using A and D to move along right axis, but we stored that in X axis of our movement vector, so there's a bit of a swap!
		AddMovementInput(FVector(1.f, 0.f, 0.f), MoveInput.Y);
		AddMovementInput(FVector(0.f, 1.f, 0.f), MoveInput.X);
	}
	
}

void AMyGame_PlayerCharacter::LookCallback(const FInputActionValue& Value)
{
	// Get Vector2D value from input
	FVector2D LookInput = Value.Get<FVector2D>();
	UE_LOG(LogTemp, Display, TEXT("Look Input: %s"), *LookInput.ToString());

	// Pass values onto controller, to ask it to add them to the control input
	AddControllerPitchInput(LookInput.Y); // Look up/down
	AddControllerYawInput(LookInput.X); // Look left/right
}

void AMyGame_PlayerCharacter::JumpCallback(const FInputActionValue& Value)
{
	// ACharacter has a jump function already!
	Jump(); // ACharacter::Jump();
}

void AMyGame_PlayerCharacter::Attack1Callback(const FInputActionValue& Value)
{
}

void AMyGame_PlayerCharacter::Attack2Callback(const FInputActionValue& Value)
{
}

void AMyGame_PlayerCharacter::Attack3Callback(const FInputActionValue& Value)
{
}

void AMyGame_PlayerCharacter::Attack3OngoingCallback(const FInputActionValue& Value)
{
}

void AMyGame_PlayerCharacter::ResetAttack(int32 AttackValue)
{
}

