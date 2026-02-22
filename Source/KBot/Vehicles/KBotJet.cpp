#include "Vehicles/KBotJet.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AKBotJet::AKBotJet()
{
	VehicleType = EVehicleType::Jet;

	MissilesRemaining = MissileCount;
	FlaresRemaining = FlareCount;

	// Pilot seat only
	FVehicleSeatInfo PilotSeat;
	PilotSeat.SeatSocket = FName("PilotSeat");
	PilotSeat.bIsDriver = true;
	PilotSeat.bHasWeapon = true;
	PilotSeat.WeaponName = "Cannon";
	Seats.Add(PilotSeat);
}

void AKBotJet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!VehicleMesh->IsSimulatingPhysics()) return;

	float ActiveThrust = bAfterburnerActive ? AfterburnerThrust : BaseThrust;
	FVector ThrustForce = GetActorForwardVector() * ActiveThrust * CurrentThrottle;
	VehicleMesh->AddForce(ThrustForce, NAME_None, true);

	// Lift based on speed
	float Speed = VehicleMesh->GetComponentVelocity().Size();
	float SpeedRatio = FMath::Clamp(Speed / MaxSpeed, 0.f, 1.f);
	FVector Lift = GetActorUpVector() * LiftCoefficient * Speed * SpeedRatio;
	VehicleMesh->AddForce(Lift, NAME_None, true);

	// Drag
	FVector Velocity = VehicleMesh->GetComponentVelocity();
	FVector Drag = -Velocity.GetSafeNormal() * DragCoefficient * Speed * Speed;
	VehicleMesh->AddForce(Drag, NAME_None, true);
}

void AKBotJet::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AKBotJet::ThrottleInput(float Value)
{
	CurrentThrottle = FMath::Clamp(CurrentThrottle + Value * GetWorld()->GetDeltaSeconds(), 0.f, 1.f);
}

void AKBotJet::AfterburnerOn()
{
	bAfterburnerActive = true;
}

void AKBotJet::AfterburnerOff()
{
	bAfterburnerActive = false;
}

void AKBotJet::YawInput(float Value)
{
	AddActorLocalRotation(FRotator(0.f, Value * YawSpeed * GetWorld()->GetDeltaSeconds(), 0.f));
}

void AKBotJet::PitchInput(float Value)
{
	AddActorLocalRotation(FRotator(Value * PitchSpeed * GetWorld()->GetDeltaSeconds(), 0.f, 0.f));
}

void AKBotJet::RollInput(float Value)
{
	AddActorLocalRotation(FRotator(0.f, 0.f, Value * RollSpeed * GetWorld()->GetDeltaSeconds()));
}

void AKBotJet::FireWeapon(int32 SeatIndex)
{
	if (!HasAuthority()) return;

	if (SeatIndex == 0)
	{
		// Primary: cannon hitscan
		APawn* OwnerPawn = Cast<APawn>(Driver);
		if (!OwnerPawn || !OwnerPawn->GetController()) return;

		FVector MuzzleLoc = VehicleMesh->GetSocketLocation(FName("CannonMuzzle"));
		FVector AimDir = GetActorForwardVector();
		FVector TraceEnd = MuzzleLoc + AimDir * 15000.f;

		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);

		if (GetWorld()->LineTraceSingleByChannel(Hit, MuzzleLoc, TraceEnd, ECC_GameTraceChannel1, Params))
		{
			UGameplayStatics::ApplyDamage(Hit.GetActor(), CannonDamage,
				OwnerPawn->GetController(), this, nullptr);
		}
	}
}

void AKBotJet::DeployCountermeasures()
{
	if (FlaresRemaining <= 0 || !bCanDeployFlares) return;

	FlaresRemaining--;
	bCanDeployFlares = false;

	// Spawn flare effect at flare socket
	// Flares break missile locks in a radius

	GetWorldTimerManager().SetTimer(FlareCooldownHandle, [this]()
	{
		bCanDeployFlares = true;
	}, FlareCooldown, false);
}
