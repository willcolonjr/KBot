#include "Player/KBotCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Systems/KBotHealthComponent.h"
#include "Weapons/KBotWeaponBase.h"
#include "KBotGameModeBase.h"
#include "Player/KBotPlayerController.h"
#include "Player/KBotPlayerState.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Net/UnrealNetwork.h"

AKBotCharacter::AKBotCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	// Visible body mesh (cylinder placeholder) — hidden for local player
	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyMesh"));
	BodyMesh->SetupAttachment(GetCapsuleComponent());
	BodyMesh->SetRelativeLocation(FVector(0.f, 0.f, 0.f));
	BodyMesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 1.8f));
	BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		BodyMesh->SetStaticMesh(CylinderMesh.Object);
	}

	HealthComponent = CreateDefaultSubobject<UKBotHealthComponent>(TEXT("HealthComponent"));

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->NavAgentProps.bCanCrouch = true;
	GetCharacterMovement()->bCanWalkOffLedgesWhenCrouching = true;

	CurrentWeaponIndex = 0;
	bIsAiming = false;
	bIsSprinting = false;
	bIsProne = false;
	SoldierClass = EKBotSoldierClass::Assault;
}

void AKBotCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (HealthComponent)
	{
		HealthComponent->OnDeath.AddDynamic(this, &AKBotCharacter::OnCharacterDeath);
	}

	// Hide body mesh for local player (first person — you shouldn't see your own body)
	if (IsLocallyControlled() && BodyMesh)
	{
		BodyMesh->SetVisibility(false);
	}

	// ── Apply team-colored sci-fi armor material ──
	if (BodyMesh)
	{
		int32 Team = 0;
		if (AKBotPlayerState* PS = GetPlayerState<AKBotPlayerState>())
		{
			Team = PS->GetTeamID();
		}

		FString MatPath = (Team == 1)
			? TEXT("/Game/Materials/MI_Armor_Team1")
			: TEXT("/Game/Materials/MI_Armor_Team0");

		UMaterialInterface* ArmorMat = LoadObject<UMaterialInterface>(nullptr, *MatPath);
		if (ArmorMat)
		{
			ArmorDynMat = UMaterialInstanceDynamic::Create(ArmorMat, this);
			BodyMesh->SetMaterial(0, ArmorDynMat);
		}
	}
}

void AKBotCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AKBotCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Create default input actions if none were assigned via Blueprint
	if (!MoveAction)
	{
		CreateDefaultInputActions();
	}

	// Register the mapping context
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}

	UEnhancedInputComponent* EIC = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	if (MoveAction) EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AKBotCharacter::Move);
	if (LookAction) EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AKBotCharacter::Look);
	if (JumpAction)
	{
		EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	}
	if (SprintAction)
	{
		EIC->BindAction(SprintAction, ETriggerEvent::Started, this, &AKBotCharacter::StartSprint);
		EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &AKBotCharacter::StopSprint);
	}
	if (CrouchAction)
	{
		EIC->BindAction(CrouchAction, ETriggerEvent::Started, this, &AKBotCharacter::StartCrouch);
		EIC->BindAction(CrouchAction, ETriggerEvent::Completed, this, &AKBotCharacter::StopCrouch);
	}
	if (ProneAction) EIC->BindAction(ProneAction, ETriggerEvent::Started, this, &AKBotCharacter::StartProne);
	if (FireAction)
	{
		EIC->BindAction(FireAction, ETriggerEvent::Started, this, &AKBotCharacter::FirePressed);
		EIC->BindAction(FireAction, ETriggerEvent::Completed, this, &AKBotCharacter::FireReleased);
	}
	if (AimAction)
	{
		EIC->BindAction(AimAction, ETriggerEvent::Started, this, &AKBotCharacter::AimDownSights);
		EIC->BindAction(AimAction, ETriggerEvent::Completed, this, &AKBotCharacter::StopAiming);
	}
	if (ReloadAction) EIC->BindAction(ReloadAction, ETriggerEvent::Started, this, &AKBotCharacter::Reload);
	if (SwitchWeaponAction) EIC->BindAction(SwitchWeaponAction, ETriggerEvent::Started, this, &AKBotCharacter::SwitchWeapon);
	if (InteractAction) EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &AKBotCharacter::Interact);
	if (GrenadeAction) EIC->BindAction(GrenadeAction, ETriggerEvent::Started, this, &AKBotCharacter::ThrowGrenade);
	if (MeleeAction) EIC->BindAction(MeleeAction, ETriggerEvent::Started, this, &AKBotCharacter::Melee);
	if (ScoreboardAction)
	{
		EIC->BindAction(ScoreboardAction, ETriggerEvent::Started, this, &AKBotCharacter::ScoreboardPressed);
		EIC->BindAction(ScoreboardAction, ETriggerEvent::Completed, this, &AKBotCharacter::ScoreboardReleased);
	}
}

void AKBotCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AKBotCharacter, CurrentWeapon);
	DOREPLIFETIME(AKBotCharacter, WeaponInventory);
	DOREPLIFETIME(AKBotCharacter, CurrentWeaponIndex);
	DOREPLIFETIME(AKBotCharacter, bIsAiming);
	DOREPLIFETIME(AKBotCharacter, bIsSprinting);
	DOREPLIFETIME(AKBotCharacter, bIsProne);
	DOREPLIFETIME(AKBotCharacter, SoldierClass);
}

float AKBotCharacter::TakeDamage(float Damage, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);
	if (HealthComponent)
	{
		HealthComponent->TakeDamage(ActualDamage, EventInstigator);
	}
	return ActualDamage;
}

void AKBotCharacter::Move(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	if (Controller)
	{
		const FRotator Rot = Controller->GetControlRotation();
		const FRotator YawRot(0, Rot.Yaw, 0);
		const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
		AddMovementInput(Forward, Input.Y);
		AddMovementInput(Right, Input.X);
	}
}

void AKBotCharacter::Look(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	AddControllerYawInput(Input.X);
	AddControllerPitchInput(Input.Y);
}

void AKBotCharacter::StartSprint()
{
	bIsSprinting = true;
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AKBotCharacter::StopSprint()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = bIsAiming ? AimSpeed : WalkSpeed;
}

void AKBotCharacter::StartCrouch()
{
	Crouch();
}

void AKBotCharacter::StopCrouch()
{
	UnCrouch();
}

void AKBotCharacter::StartProne()
{
	bIsProne = !bIsProne;
	// Prone implementation handled in animation Blueprint
}

void AKBotCharacter::FirePressed()
{
	UE_LOG(LogTemp, Warning, TEXT("FirePressed: CurrentWeapon=%s"), CurrentWeapon ? *CurrentWeapon->GetName() : TEXT("NULL"));
	if (CurrentWeapon)
	{
		CurrentWeapon->StartFire();
		Server_Fire();
	}
}

void AKBotCharacter::FireReleased()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StopFire();
	}
}

void AKBotCharacter::Server_Fire_Implementation()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StartFire();
		Multicast_FireEffects();
	}
}

void AKBotCharacter::Multicast_FireEffects_Implementation()
{
	if (CurrentWeapon && !IsLocallyControlled())
	{
		CurrentWeapon->PlayFireEffects();
	}
}

void AKBotCharacter::Reload()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->Reload();
	}
}

void AKBotCharacter::AimDownSights()
{
	bIsAiming = true;
	GetCharacterMovement()->MaxWalkSpeed = AimSpeed;
}

void AKBotCharacter::StopAiming()
{
	bIsAiming = false;
	GetCharacterMovement()->MaxWalkSpeed = bIsSprinting ? SprintSpeed : WalkSpeed;
}

void AKBotCharacter::SwitchWeapon()
{
	if (WeaponInventory.Num() > 1)
	{
		CurrentWeaponIndex = (CurrentWeaponIndex + 1) % WeaponInventory.Num();
		CurrentWeapon = WeaponInventory[CurrentWeaponIndex];
	}
}

void AKBotCharacter::Interact()
{
	// Interact with vehicles, pickups, objectives — extend in Blueprint
}

void AKBotCharacter::ThrowGrenade()
{
	// Grenade logic — extend in Blueprint
}

void AKBotCharacter::Melee()
{
	// Melee logic — extend in Blueprint
}

void AKBotCharacter::ScoreboardPressed()
{
	if (AKBotPlayerController* PC = Cast<AKBotPlayerController>(GetController()))
	{
		PC->ShowScoreboard();
	}
}

void AKBotCharacter::ScoreboardReleased()
{
	if (AKBotPlayerController* PC = Cast<AKBotPlayerController>(GetController()))
	{
		PC->HideScoreboard();
	}
}

void AKBotCharacter::OnCharacterDeath(AController* KillerController)
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StopFire();
	}

	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	if (HasAuthority())
	{
		if (AKBotGameModeBase* GM = GetWorld()->GetAuthGameMode<AKBotGameModeBase>())
		{
			GM->HandlePlayerDeath(GetController(), KillerController);
		}
	}
}

void AKBotCharacter::CreateDefaultInputActions()
{
	// --- Create Input Actions ---
	MoveAction = NewObject<UInputAction>(this, TEXT("IA_Move"));
	MoveAction->ValueType = EInputActionValueType::Axis2D;

	LookAction = NewObject<UInputAction>(this, TEXT("IA_Look"));
	LookAction->ValueType = EInputActionValueType::Axis2D;

	JumpAction = NewObject<UInputAction>(this, TEXT("IA_Jump"));
	JumpAction->ValueType = EInputActionValueType::Boolean;

	SprintAction = NewObject<UInputAction>(this, TEXT("IA_Sprint"));
	SprintAction->ValueType = EInputActionValueType::Boolean;

	CrouchAction = NewObject<UInputAction>(this, TEXT("IA_Crouch"));
	CrouchAction->ValueType = EInputActionValueType::Boolean;

	ProneAction = NewObject<UInputAction>(this, TEXT("IA_Prone"));
	ProneAction->ValueType = EInputActionValueType::Boolean;

	FireAction = NewObject<UInputAction>(this, TEXT("IA_Fire"));
	FireAction->ValueType = EInputActionValueType::Boolean;

	AimAction = NewObject<UInputAction>(this, TEXT("IA_Aim"));
	AimAction->ValueType = EInputActionValueType::Boolean;

	ReloadAction = NewObject<UInputAction>(this, TEXT("IA_Reload"));
	ReloadAction->ValueType = EInputActionValueType::Boolean;

	SwitchWeaponAction = NewObject<UInputAction>(this, TEXT("IA_SwitchWeapon"));
	SwitchWeaponAction->ValueType = EInputActionValueType::Boolean;

	InteractAction = NewObject<UInputAction>(this, TEXT("IA_Interact"));
	InteractAction->ValueType = EInputActionValueType::Boolean;

	GrenadeAction = NewObject<UInputAction>(this, TEXT("IA_Grenade"));
	GrenadeAction->ValueType = EInputActionValueType::Boolean;

	MeleeAction = NewObject<UInputAction>(this, TEXT("IA_Melee"));
	MeleeAction->ValueType = EInputActionValueType::Boolean;

	ScoreboardAction = NewObject<UInputAction>(this, TEXT("IA_Scoreboard"));
	ScoreboardAction->ValueType = EInputActionValueType::Boolean;

	// --- Create Mapping Context with key bindings ---
	DefaultMappingContext = NewObject<UInputMappingContext>(this, TEXT("IMC_Default"));

	// W = Forward (swap X→Y axis)
	{
		FEnhancedActionKeyMapping& Mapping = DefaultMappingContext->MapKey(MoveAction, EKeys::W);
		UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(this);
		Swizzle->Order = EInputAxisSwizzle::YXZ;
		Mapping.Modifiers.Add(Swizzle);
	}
	// S = Backward (swap X→Y, then negate)
	{
		FEnhancedActionKeyMapping& Mapping = DefaultMappingContext->MapKey(MoveAction, EKeys::S);
		UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(this);
		Swizzle->Order = EInputAxisSwizzle::YXZ;
		Mapping.Modifiers.Add(Swizzle);
		UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(this);
		Mapping.Modifiers.Add(Negate);
	}
	// A = Strafe left (negate X)
	{
		FEnhancedActionKeyMapping& Mapping = DefaultMappingContext->MapKey(MoveAction, EKeys::A);
		UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(this);
		Mapping.Modifiers.Add(Negate);
	}
	// D = Strafe right
	DefaultMappingContext->MapKey(MoveAction, EKeys::D);

	// Mouse look (negate Y for correct pitch direction)
	{
		FEnhancedActionKeyMapping& Mapping = DefaultMappingContext->MapKey(LookAction, EKeys::Mouse2D);
		UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(this);
		Negate->bX = false;
		Negate->bY = true;
		Negate->bZ = false;
		Mapping.Modifiers.Add(Negate);
	}

	// Jump = Space
	DefaultMappingContext->MapKey(JumpAction, EKeys::SpaceBar);
	// Sprint = Left Shift
	DefaultMappingContext->MapKey(SprintAction, EKeys::LeftShift);
	// Crouch = Left Ctrl
	DefaultMappingContext->MapKey(CrouchAction, EKeys::LeftControl);
	// Prone = Z
	DefaultMappingContext->MapKey(ProneAction, EKeys::Z);
	// Fire = Left Mouse
	DefaultMappingContext->MapKey(FireAction, EKeys::LeftMouseButton);
	// Aim = Right Mouse
	DefaultMappingContext->MapKey(AimAction, EKeys::RightMouseButton);
	// Reload = R
	DefaultMappingContext->MapKey(ReloadAction, EKeys::R);
	// Switch weapon = 1
	DefaultMappingContext->MapKey(SwitchWeaponAction, EKeys::One);
	// Interact = E
	DefaultMappingContext->MapKey(InteractAction, EKeys::E);
	// Grenade = G
	DefaultMappingContext->MapKey(GrenadeAction, EKeys::G);
	// Melee = V
	DefaultMappingContext->MapKey(MeleeAction, EKeys::V);
	// Scoreboard = Tab
	DefaultMappingContext->MapKey(ScoreboardAction, EKeys::Tab);
}

void AKBotCharacter::EquipWeapon(TSubclassOf<AKBotWeaponBase> WeaponClass)
{
	if (!HasAuthority()) return;

	UE_LOG(LogTemp, Warning, TEXT("EquipWeapon called on %s with class %s"), *GetName(), WeaponClass ? *WeaponClass->GetName() : TEXT("NULL"));

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.Instigator = this;

	AKBotWeaponBase* NewWeapon = GetWorld()->SpawnActor<AKBotWeaponBase>(WeaponClass, Params);
	UE_LOG(LogTemp, Warning, TEXT("EquipWeapon: SpawnActor result=%s"), NewWeapon ? *NewWeapon->GetName() : TEXT("NULL"));
	if (NewWeapon)
	{
		NewWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName("weapon_r"));
		WeaponInventory.Add(NewWeapon);
		CurrentWeapon = NewWeapon;
		CurrentWeaponIndex = WeaponInventory.Num() - 1;
	}
}
