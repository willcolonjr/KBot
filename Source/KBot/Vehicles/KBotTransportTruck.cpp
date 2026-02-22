#include "Vehicles/KBotTransportTruck.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AKBotTransportTruck::AKBotTransportTruck()
{
	VehicleType = EVehicleType::TransportTruck;
	MaxHealth = 1500.f;

	SupplyCratesRemaining = MaxSupplyCrates;

	// Driver
	FVehicleSeatInfo DriverSeat;
	DriverSeat.SeatSocket = FName("DriverSeat");
	DriverSeat.bIsDriver = true;
	Seats.Add(DriverSeat);

	// 5 Passengers
	for (int32 i = 0; i < 5; i++)
	{
		FVehicleSeatInfo PassSeat;
		PassSeat.SeatSocket = FName(*FString::Printf(TEXT("PassengerSeat_%d"), i));
		Seats.Add(PassSeat);
	}
}

void AKBotTransportTruck::DropSupplyCrate()
{
	if (!HasAuthority()) return;
	if (SupplyCratesRemaining <= 0 || !bCanDropCrate || !SupplyCrateClass) return;

	FVector SpawnLoc = GetActorLocation() - GetActorForwardVector() * 300.f;
	SpawnLoc.Z += 50.f;
	FRotator SpawnRot = GetActorRotation();

	GetWorld()->SpawnActor<AActor>(SupplyCrateClass, SpawnLoc, SpawnRot);
	SupplyCratesRemaining--;
	bCanDropCrate = false;

	GetWorldTimerManager().SetTimer(CrateCooldownHandle, [this]()
	{
		bCanDropCrate = true;
	}, SupplyCrateCooldown, false);
}

void AKBotTransportTruck::HonkHorn()
{
	if (HornSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, HornSound, GetActorLocation());
	}
}
