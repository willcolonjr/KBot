#include "Vehicles/KBotBoat.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AKBotBoat::AKBotBoat()
{
	VehicleType = EVehicleType::Boat;

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretMesh"));
	TurretMesh->SetupAttachment(VehicleMesh);

	// Driver, Gunner, Passenger
	FVehicleSeatInfo DriverSeat;
	DriverSeat.SeatSocket = FName("DriverSeat");
	DriverSeat.bIsDriver = true;
	Seats.Add(DriverSeat);

	FVehicleSeatInfo GunnerSeat;
	GunnerSeat.SeatSocket = FName("GunnerSeat");
	GunnerSeat.bHasWeapon = true;
	GunnerSeat.WeaponName = "MountedGun";
	Seats.Add(GunnerSeat);

	FVehicleSeatInfo PassengerSeat;
	PassengerSeat.SeatSocket = FName("PassengerSeat");
	Seats.Add(PassengerSeat);
}

void AKBotBoat::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!VehicleMesh->IsSimulatingPhysics()) return;

	ApplyBuoyancy(DeltaTime);

	// Forward thrust
	FVector Thrust = GetActorForwardVector() * ThrustForce * CurrentThrottle;
	VehicleMesh->AddForce(Thrust, NAME_None, true);

	// Steering
	if (FMath::Abs(CurrentSteering) > 0.01f)
	{
		AddActorLocalRotation(FRotator(0.f, CurrentSteering * TurnSpeed * DeltaTime, 0.f));
	}

	// Water drag
	FVector Velocity = VehicleMesh->GetComponentVelocity();
	FVector Drag = -Velocity * WaterDrag;
	VehicleMesh->AddForce(Drag, NAME_None, true);
}

void AKBotBoat::ApplyBuoyancy(float DeltaTime)
{
	float ActorZ = GetActorLocation().Z;
	float Depth = WaterSurfaceZ - ActorZ;

	if (Depth > 0.f)
	{
		// Below water: apply upward buoyancy force
		float BuoyancyStrength = FMath::Clamp(Depth / 100.f, 0.f, 2.f) * BuoyancyForce;
		VehicleMesh->AddForce(FVector(0.f, 0.f, BuoyancyStrength), NAME_None, true);

		// Dampen vertical velocity to simulate water resistance
		FVector Vel = VehicleMesh->GetComponentVelocity();
		if (Vel.Z < 0.f)
		{
			VehicleMesh->AddForce(FVector(0.f, 0.f, -Vel.Z * 5.f), NAME_None, true);
		}
	}
}

void AKBotBoat::ThrottleInput(float Value)
{
	CurrentThrottle = FMath::Clamp(Value, -0.5f, 1.f);
}

void AKBotBoat::SteeringInput(float Value)
{
	CurrentSteering = FMath::Clamp(Value, -1.f, 1.f);
}

void AKBotBoat::FireWeapon(int32 SeatIndex)
{
	if (!HasAuthority()) return;

	if (SeatIndex == 1) // Gunner
	{
		FVector MuzzleLoc = TurretMesh->GetSocketLocation(FName("GunMuzzle"));
		FVector AimDir = TurretMesh->GetForwardVector();
		FVector TraceEnd = MuzzleLoc + AimDir * 10000.f;

		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);

		if (GetWorld()->LineTraceSingleByChannel(Hit, MuzzleLoc, TraceEnd, ECC_GameTraceChannel1, Params))
		{
			APawn* OwnerPawn = Cast<APawn>(Seats[SeatIndex].Occupant);
			AController* Ctrl = OwnerPawn ? OwnerPawn->GetController() : nullptr;
			UGameplayStatics::ApplyDamage(Hit.GetActor(), MountedGunDamage, Ctrl, this, nullptr);
		}
	}
}
