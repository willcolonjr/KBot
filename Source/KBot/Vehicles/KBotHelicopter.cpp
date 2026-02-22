#include "Vehicles/KBotHelicopter.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Kismet/GameplayStatics.h"

AKBotHelicopter::AKBotHelicopter()
{
	VehicleType = EVehicleType::AttackHelicopter;

	MainRotor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MainRotor"));
	MainRotor->SetupAttachment(VehicleMesh);

	TailRotor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TailRotor"));
	TailRotor->SetupAttachment(VehicleMesh);

	RocketsRemaining = RocketCount;

	// Seats: Pilot, Gunner
	FVehicleSeatInfo PilotSeat;
	PilotSeat.SeatSocket = FName("PilotSeat");
	PilotSeat.bIsDriver = true;
	PilotSeat.bHasWeapon = true;
	PilotSeat.WeaponName = "Rockets";
	Seats.Add(PilotSeat);

	FVehicleSeatInfo GunnerSeat;
	GunnerSeat.SeatSocket = FName("GunnerSeat");
	GunnerSeat.bHasWeapon = true;
	GunnerSeat.WeaponName = "Minigun";
	Seats.Add(GunnerSeat);
}

void AKBotHelicopter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Spin rotors
	RotorSpeed = FMath::FInterpTo(RotorSpeed, CurrentThrottle > 0.1f ? 2000.f : 0.f, DeltaTime, 2.f);
	MainRotor->AddLocalRotation(FRotator(0.f, RotorSpeed * DeltaTime, 0.f));
	TailRotor->AddLocalRotation(FRotator(RotorSpeed * DeltaTime, 0.f, 0.f));

	// Apply lift
	if (VehicleMesh->IsSimulatingPhysics())
	{
		FVector Lift = GetActorUpVector() * LiftForce * CurrentThrottle;
		VehicleMesh->AddForce(Lift, NAME_None, true);
	}
}

void AKBotHelicopter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	// Bind flight controls via Enhanced Input in Blueprint
}

void AKBotHelicopter::ThrottleInput(float Value)
{
	CurrentThrottle = FMath::Clamp(CurrentThrottle + Value * GetWorld()->GetDeltaSeconds(), 0.f, 1.f);
}

void AKBotHelicopter::YawInput(float Value)
{
	AddActorLocalRotation(FRotator(0.f, Value * YawSpeed * GetWorld()->GetDeltaSeconds(), 0.f));
}

void AKBotHelicopter::PitchInput(float Value)
{
	AddActorLocalRotation(FRotator(Value * PitchSpeed * GetWorld()->GetDeltaSeconds(), 0.f, 0.f));
}

void AKBotHelicopter::RollInput(float Value)
{
	AddActorLocalRotation(FRotator(0.f, 0.f, Value * RollSpeed * GetWorld()->GetDeltaSeconds()));
}

void AKBotHelicopter::FireWeapon(int32 SeatIndex)
{
	if (!HasAuthority()) return;

	if (SeatIndex == 0 && RocketsRemaining > 0 && RocketProjectileClass)
	{
		FVector SpawnLoc = VehicleMesh->GetSocketLocation(FName("RocketPod"));
		FRotator SpawnRot = GetActorRotation();
		GetWorld()->SpawnActor<AActor>(RocketProjectileClass, SpawnLoc, SpawnRot);
		RocketsRemaining--;
	}
}
