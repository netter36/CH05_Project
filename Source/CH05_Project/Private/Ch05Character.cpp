#include "Ch05Character.h"

#include "Ch05GameState.h"
#include "Ch05PlayerController.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

ACh05Character::ACh05Character()
{
	PrimaryActorTick.bCanEverTick = false;

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(GetRootComponent());
	SpringArmComponent->TargetArmLength = 300.0f;
	SpringArmComponent->bUsePawnControlRotation = true;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);
	CameraComponent->bUsePawnControlRotation = false;

	OverheadWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("OverheadWidget"));
	OverheadWidget->SetupAttachment(GetMesh());
	OverheadWidget->SetWidgetSpace(EWidgetSpace::Screen);

	NormalSpeed = 600.0f;
	SprintSpeedMultiplier = 1.5f;
	SprintSpeed = NormalSpeed * SprintSpeedMultiplier;
	SlowSpeedFactor = 1.0f;

	GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;

	MaxHealth = 100.0f;
	Health = MaxHealth;
}

void ACh05Character::BeginPlay()
{
	Super::BeginPlay();
	UpdateOverheadHP();
}

void ACh05Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInputComponent) return;

	ACh05PlayerController* PlayerController = Cast<ACh05PlayerController>(GetController());
	if (!PlayerController) return;

	if (PlayerController->MoveAction)
	{
		EnhancedInputComponent->BindAction(
			PlayerController->MoveAction,
			ETriggerEvent::Triggered,
			this,
			&ACh05Character::Move
		);
	}

	if (PlayerController->LookAction)
	{
		EnhancedInputComponent->BindAction(
			PlayerController->LookAction,
			ETriggerEvent::Triggered,
			this,
			&ACh05Character::Look
		);
	}

	if (PlayerController->JumpAction)
	{
		EnhancedInputComponent->BindAction(
			PlayerController->JumpAction,
			ETriggerEvent::Triggered,
			this,
			&ACh05Character::StartJump
		);

		EnhancedInputComponent->BindAction(
			PlayerController->JumpAction,
			ETriggerEvent::Completed,
			this,
			&ACh05Character::StopJump
		);
	}

	if (PlayerController->SprintAction)
	{
		EnhancedInputComponent->BindAction(
			PlayerController->SprintAction,
			ETriggerEvent::Triggered,
			this,
			&ACh05Character::StartSprint
		);

		EnhancedInputComponent->BindAction(
			PlayerController->SprintAction,
			ETriggerEvent::Completed,
			this,
			&ACh05Character::StopSprint
		);
	}
}

void ACh05Character::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	MovementVector *= bIsControlReversed ? -1.0f : 1.0f;

	if (!FMath::IsNearlyZero(MovementVector.X))
		AddMovementInput(GetActorForwardVector(), MovementVector.X);

	if (!FMath::IsNearlyZero(MovementVector.Y))
		AddMovementInput(GetActorRightVector(), MovementVector.Y);
}

void ACh05Character::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}

void ACh05Character::StartJump(const FInputActionValue& Value)
{
	if (Value.Get<bool>())
		Jump();
}

void ACh05Character::StopJump(const FInputActionValue& Value)
{
	if (!Value.Get<bool>())
		StopJumping();
}

void ACh05Character::StartSprint(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		const bool bIsSlowEffectActive = GetWorldTimerManager().IsTimerActive(SlowEffectTimerHandle);
		GetCharacterMovement()->MaxWalkSpeed = !bIsSlowEffectActive ? SprintSpeed : SprintSpeed * SlowSpeedFactor;
	}
}

void ACh05Character::StopSprint(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		const bool bIsSlowEffectActive = GetWorldTimerManager().IsTimerActive(SlowEffectTimerHandle);
		GetCharacterMovement()->MaxWalkSpeed = !bIsSlowEffectActive ? NormalSpeed : NormalSpeed * SlowSpeedFactor;
	}
}

int32 ACh05Character::GetHealth() const
{
	return Health;
}

void ACh05Character::AddHealth(const float Amount)
{
	Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
	UpdateOverheadHP();
}

float ACh05Character::TakeDamage(const float DamageAmount, FDamageEvent const& DamageEvent,
                                 AController* EventInstigator, AActor* DamageCauser)
{
	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	Health = FMath::Clamp(Health - DamageAmount, 0.0f, MaxHealth);
	UpdateOverheadHP();

	if (Health <= 0.0f)
	{
		OnDeath();
	}

	return ActualDamage;
}

void ACh05Character::ApplySlowEffect(FName BuffName, float SlowFactor, float Duration)
{
	if (!GetCharacterMovement()) return;
	
	if (!GetWorldTimerManager().IsTimerActive(SlowEffectTimerHandle))
	{
		SlowSpeedFactor *= SlowFactor;
		GetCharacterMovement()->MaxWalkSpeed *= SlowFactor;
	}
	
	if (ACh05PlayerController* PlayerController = Cast<ACh05PlayerController>(GetController()))
	{
		PlayerController->ShowBuffHUD(BuffName, Duration);
	}

	GetWorldTimerManager().SetTimer(SlowEffectTimerHandle, [this, SlowFactor]()
	{
		if (GetCharacterMovement())
		{
			SlowSpeedFactor /= SlowFactor;
			GetCharacterMovement()->MaxWalkSpeed /= SlowFactor;
		}
	}, Duration, false);
}

void ACh05Character::ReverseControls(FName BuffName, float Duration)
{
	if (!GetWorldTimerManager().IsTimerActive(ReverseControlTimerHandle))
	{
		bIsControlReversed = true;
	}

	if (ACh05PlayerController* PlayerController = Cast<ACh05PlayerController>(GetController()))
	{
		PlayerController->ShowBuffHUD(BuffName, Duration);
	}

	GetWorldTimerManager().SetTimer(ReverseControlTimerHandle, [this]()
	{
		bIsControlReversed = false;
	}, Duration, false);
}


void ACh05Character::OnDeath()
{
	ACh05GameState* Ch05GameState = GetWorld() ? GetWorld()->GetGameState<ACh05GameState>() : nullptr;
	if (Ch05GameState)
	{
		Ch05GameState->OnGameOver();
	}
}

void ACh05Character::UpdateOverheadHP()
{
	if (!OverheadWidget) return;

	UUserWidget* OverheadWidgetInstance = OverheadWidget->GetUserWidgetObject();
	if (!OverheadWidgetInstance) return;

	if (UProgressBar* HPBar = Cast<UProgressBar>(OverheadWidgetInstance->GetWidgetFromName(TEXT("ProgressBar_OverHP"))))
	{
		HPBar->SetPercent(Health / MaxHealth);
	}
}
