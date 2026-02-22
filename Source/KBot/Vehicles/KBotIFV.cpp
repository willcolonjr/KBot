#include "Vehicles/KBotIFV.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AKBotIFV::AKBotIFV()
{
	VehicleType = EVehicleType::IFV;

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretMesh"));
	TurretMesh->SetupAttachment(VehicleMesh);

	BarrelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrelMesh"));
	BarrelMesh->SetupAttachment(TurretMesh);

	// Driver
	FVehicleSeatInfo DriverSeat;
	DriverSeat.SeatSocket = FName("DriverSeat");
	DriverSeat.bIsDriver = true;
	Seats.Add(DriverSeat);

	// Gunner (autocannon + TOW)
	FVehicleSeatInfo GunnerSeat;
	GunnerSeat.SeatSocket = FName("GunnerSeat");
	GunnerSeat.bHasWeapon = true;
	GunnerSeat.WeaponName = "Autocannon";
	Seats.Add(GunnerSeat);

	// 4 Passengers
	for (int32 i = 0; i < 4; i++)
	{
		FVehicleSeatInfo PassSeat;
		PassSeat.SeatSocket = FName(*FString::Printf(TEXT("PassengerSeat_%d"), i));
		Seats.Add(PassSeat);
	}
}

void AKBotIFV::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AKBotIFV::RotateTurret(float YawInput, float PitchInput)
{
	CurrentTurretYaw += YawInput * TurretRotationSpeed * GetWorld()->GetDeltaSeconds();
	CurrentBarrelPitch = FMath::Clamp(
		CurrentBarrelPitch + PitchInput * TurretRotationSpeed * GetWorld()->GetDeltaSeconds(),
		-10.f, 30.f);

	TurretMesh->SetRelativeRotation(FRotator(0.f, CurrentTurretYaw, 0.f));
	BarrelMesh->SetRelativeRotation(FRotator(CurrentBarrelPitch, 0.f, 0.f));
}

void AKBotIFV::FireWeapon(int32 SeatIndex)
{
	if (!HasAuthority()) return;

	if (SeatIndex == 1)
	{
		// Autocannon hitscan
		FVector MuzzleLoc = BarrelMesh->GetSocketLocation(FName("MuzzleEnd"));
		FRotator MuzzleRot = BarrelMesh->GetSocketRotation(FName("MuzzleEnd"));
		FVector TraceEnd = MuzzleLoc + MuzzleRot.Vector() * 8000.f;

		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);

		if (GetWorld()->LineTraceSingleByChannel(Hit, MuzzleLoc, TraceEnd, ECC_GameTraceChannel1, Params))
		{
			APawn* Gunner = Cast<APawn>(Seats[1].Occupant);
			AController* Ctrl = Gunner ? Gunner->GetController() : nullptr;
			UGameplayStatics::ApplyDamage(Hit.GetActor(), AutocannonDamage, Ctrl, this, nullptr);
		}
	}
}
