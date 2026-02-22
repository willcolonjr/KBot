#include "Vehicles/KBotQuadbike.h"
#include "Components/StaticMeshComponent.h"

AKBotQuadbike::AKBotQuadbike()
{
	VehicleType = EVehicleType::Quadbike;
	MaxHealth = 300.f;

	// Driver + Passenger
	FVehicleSeatInfo DriverSeat;
	DriverSeat.SeatSocket = FName("DriverSeat");
	DriverSeat.bIsDriver = true;
	Seats.Add(DriverSeat);

	FVehicleSeatInfo PassengerSeat;
	PassengerSeat.SeatSocket = FName("PassengerSeat");
	Seats.Add(PassengerSeat);
}

void AKBotQuadbike::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!VehicleMesh->IsSimulatingPhysics()) return;

	// Engine thrust
	FVector Thrust = GetActorForwardVector() * EngineForce * CurrentThrottle;
	VehicleMesh->AddForce(Thrust, NAME_None, true);

	// Steering (only when moving)
	float Speed = VehicleMesh->GetComponentVelocity().Size();
	if (Speed > 100.f && FMath::Abs(CurrentSteering) > 0.01f)
	{
		float SteerFactor = FMath::Clamp(Speed / MaxSpeed, 0.2f, 1.f);
		AddActorLocalRotation(FRotator(0.f, CurrentSteering * TurnSpeed * SteerFactor * DeltaTime, 0.f));
	}

	// Braking
	if (CurrentBrake > 0.f)
	{
		FVector Velocity = VehicleMesh->GetComponentVelocity();
		FVector BrakingForce = -Velocity.GetSafeNormal() * BrakeForce * CurrentBrake;
		VehicleMesh->AddForce(BrakingForce, NAME_None, true);
	}

	// Drag
	FVector Velocity = VehicleMesh->GetComponentVelocity();
	FVector Drag = -Velocity * DragCoefficient * Speed;
	VehicleMesh->AddForce(Drag, NAME_None, true);
}

void AKBotQuadbike::ThrottleInput(float Value)
{
	CurrentThrottle = FMath::Clamp(Value, -0.3f, 1.f);
}

void AKBotQuadbike::SteeringInput(float Value)
{
	CurrentSteering = FMath::Clamp(Value, -1.f, 1.f);
}

void AKBotQuadbike::BrakeInput(float Value)
{
	CurrentBrake = FMath::Clamp(Value, 0.f, 1.f);
}
