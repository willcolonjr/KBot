#include "Vehicles/KBotTank.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AKBotTank::AKBotTank()
{
	VehicleType = EVehicleType::Tank;

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretMesh"));
	TurretMesh->SetupAttachment(VehicleMesh);

	BarrelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrelMesh"));
	BarrelMesh->SetupAttachment(TurretMesh);

	// Default seats: Driver, Gunner, Commander
	FVehicleSeatInfo DriverSeat;
	DriverSeat.SeatSocket = FName("DriverSeat");
	DriverSeat.bIsDriver = true;
	Seats.Add(DriverSeat);

	FVehicleSeatInfo GunnerSeat;
	GunnerSeat.SeatSocket = FName("GunnerSeat");
	GunnerSeat.bHasWeapon = true;
	GunnerSeat.WeaponName = "MainCannon";
	Seats.Add(GunnerSeat);

	FVehicleSeatInfo CommanderSeat;
	CommanderSeat.SeatSocket = FName("CommanderSeat");
	CommanderSeat.bHasWeapon = true;
	CommanderSeat.WeaponName = "Coaxial";
	Seats.Add(CommanderSeat);
}

void AKBotTank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AKBotTank::RotateTurret(float YawInput, float PitchInput)
{
	CurrentTurretYaw += YawInput * TurretRotationSpeed * GetWorld()->GetDeltaSeconds();
	CurrentBarrelPitch = FMath::Clamp(
		CurrentBarrelPitch + PitchInput * TurretRotationSpeed * GetWorld()->GetDeltaSeconds(),
		-10.f, 25.f);

	TurretMesh->SetRelativeRotation(FRotator(0.f, CurrentTurretYaw, 0.f));
	BarrelMesh->SetRelativeRotation(FRotator(CurrentBarrelPitch, 0.f, 0.f));
}

void AKBotTank::FireWeapon(int32 SeatIndex)
{
	if (!HasAuthority()) return;

	if (SeatIndex == 1 && bCanFireCannon && CannonProjectileClass)
	{
		// Fire main cannon
		FVector SpawnLoc = BarrelMesh->GetSocketLocation(FName("MuzzleEnd"));
		FRotator SpawnRot = BarrelMesh->GetSocketRotation(FName("MuzzleEnd"));

		GetWorld()->SpawnActor<AActor>(CannonProjectileClass, SpawnLoc, SpawnRot);

		bCanFireCannon = false;
		GetWorldTimerManager().SetTimer(CannonCooldownHandle, [this]()
		{
			bCanFireCannon = true;
		}, CannonReloadTime, false);
	}
}
