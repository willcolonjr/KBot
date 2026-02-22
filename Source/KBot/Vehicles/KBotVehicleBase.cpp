#include "Vehicles/KBotVehicleBase.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Systems/KBotHealthComponent.h"
#include "Net/UnrealNetwork.h"

AKBotVehicleBase::AKBotVehicleBase()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	VehicleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VehicleMesh"));
	RootComponent = VehicleMesh;
	VehicleMesh->SetSimulatePhysics(true);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 800.f;
	SpringArm->bUsePawnControlRotation = true;

	VehicleCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("VehicleCamera"));
	VehicleCamera->SetupAttachment(SpringArm);

	HealthComponent = CreateDefaultSubobject<UKBotHealthComponent>(TEXT("HealthComponent"));

	VehicleType = EVehicleType::Tank;
}

void AKBotVehicleBase::BeginPlay()
{
	Super::BeginPlay();
}

void AKBotVehicleBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AKBotVehicleBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AKBotVehicleBase, Driver);
}

bool AKBotVehicleBase::EnterVehicle(APawn* Passenger)
{
	if (!Passenger) return false;
	int32 SeatIndex = FindEmptySeat();
	if (SeatIndex == -1) return false;

	Seats[SeatIndex].Occupant = Passenger;
	if (Seats[SeatIndex].bIsDriver)
	{
		Driver = Passenger;
	}

	Passenger->AttachToComponent(VehicleMesh,
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		Seats[SeatIndex].SeatSocket);

	return true;
}

void AKBotVehicleBase::ExitVehicle(APawn* Passenger)
{
	int32 SeatIndex = FindOccupantSeat(Passenger);
	if (SeatIndex == -1) return;

	Seats[SeatIndex].Occupant = nullptr;
	if (Seats[SeatIndex].bIsDriver)
	{
		Driver = nullptr;
	}

	Passenger->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	FVector ExitLocation = GetActorLocation() + GetActorRightVector() * 300.f;
	Passenger->SetActorLocation(ExitLocation);
}

void AKBotVehicleBase::SwitchSeat(APawn* Passenger, int32 NewSeatIndex)
{
	int32 CurrentSeat = FindOccupantSeat(Passenger);
	if (CurrentSeat == -1 || NewSeatIndex >= Seats.Num()) return;
	if (Seats[NewSeatIndex].Occupant != nullptr) return;

	Seats[CurrentSeat].Occupant = nullptr;
	Seats[NewSeatIndex].Occupant = Passenger;

	if (Seats[CurrentSeat].bIsDriver) Driver = nullptr;
	if (Seats[NewSeatIndex].bIsDriver) Driver = Passenger;
}

void AKBotVehicleBase::FireWeapon(int32 SeatIndex)
{
	// Override in child classes (Tank cannon, helicopter rockets, etc.)
}

bool AKBotVehicleBase::HasAvailableSeat() const
{
	return FindEmptySeat() != -1;
}

int32 AKBotVehicleBase::GetOccupantCount() const
{
	int32 Count = 0;
	for (const auto& Seat : Seats)
	{
		if (Seat.Occupant) Count++;
	}
	return Count;
}

int32 AKBotVehicleBase::FindEmptySeat() const
{
	for (int32 i = 0; i < Seats.Num(); i++)
	{
		if (!Seats[i].Occupant) return i;
	}
	return -1;
}

int32 AKBotVehicleBase::FindOccupantSeat(APawn* Passenger) const
{
	for (int32 i = 0; i < Seats.Num(); i++)
	{
		if (Seats[i].Occupant == Passenger) return i;
	}
	return -1;
}

void AKBotVehicleBase::Server_EnterVehicle_Implementation(APawn* Passenger)
{
	EnterVehicle(Passenger);
}

void AKBotVehicleBase::Server_ExitVehicle_Implementation(APawn* Passenger)
{
	ExitVehicle(Passenger);
}
