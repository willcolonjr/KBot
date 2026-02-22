"""
KBot - Generate Missing C++ Systems
Run this script to add: Jet, Boat, IFV, Transport Truck, Quadbike,
Breakthrough game mode, and Weapon Attachment system.

Usage: python generate_missing_systems.py
"""

import os

PROJECT_ROOT = os.path.dirname(os.path.abspath(__file__))
SOURCE_ROOT = os.path.join(PROJECT_ROOT, "Source", "KBot")

files_created = []
files_modified = []


def write_file(relative_path, content):
    """Write a file relative to Source/KBot/, creating directories as needed."""
    full_path = os.path.join(SOURCE_ROOT, relative_path)
    os.makedirs(os.path.dirname(full_path), exist_ok=True)
    with open(full_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(content)
    files_created.append(relative_path)
    print(f"  Created: Source/KBot/{relative_path}")


def patch_file(relative_path, old_text, new_text):
    """Replace text in an existing file relative to Source/KBot/."""
    full_path = os.path.join(SOURCE_ROOT, relative_path)
    with open(full_path, "r", encoding="utf-8") as f:
        content = f.read()
    if old_text not in content:
        print(f"  WARNING: Could not find patch target in {relative_path}")
        return False
    content = content.replace(old_text, new_text, 1)
    with open(full_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(content)
    files_modified.append(relative_path)
    print(f"  Patched: Source/KBot/{relative_path}")
    return True


# =============================================================================
# VEHICLES
# =============================================================================

print("\n[1/5] Generating Vehicle Classes...")

# --- KBotJet ---
write_file("Vehicles/KBotJet.h", r"""#pragma once

#include "CoreMinimal.h"
#include "Vehicles/KBotVehicleBase.h"
#include "KBotJet.generated.h"

UCLASS(Blueprintable)
class KBOT_API AKBotJet : public AKBotVehicleBase
{
	GENERATED_BODY()

public:
	AKBotJet();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void FireWeapon(int32 SeatIndex) override;

	void ThrottleInput(float Value);
	void AfterburnerOn();
	void AfterburnerOff();
	void YawInput(float Value);
	void PitchInput(float Value);
	void RollInput(float Value);

	UFUNCTION(BlueprintCallable)
	void DeployCountermeasures();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float BaseThrust = 8000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float AfterburnerThrust = 15000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float MaxSpeed = 12000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float YawSpeed = 60.f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float PitchSpeed = 90.f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float RollSpeed = 120.f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float LiftCoefficient = 0.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float DragCoefficient = 0.02f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	float MissileFireRate = 1.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	int32 MissileCount = 4;

	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	float MissileLockTime = 2.f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	TSubclassOf<AActor> MissileProjectileClass;

	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	float CannonFireRate = 0.05f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	float CannonDamage = 30.f;

	UPROPERTY(EditDefaultsOnly, Category = "Countermeasures")
	int32 FlareCount = 2;

	UPROPERTY(EditDefaultsOnly, Category = "Countermeasures")
	float FlareCooldown = 15.f;

	float CurrentThrottle = 0.f;
	bool bAfterburnerActive = false;
	int32 MissilesRemaining;
	int32 FlaresRemaining;
	float CurrentLockTime = 0.f;
	bool bCanFireMissile = true;
	bool bCanDeployFlares = true;
	FTimerHandle MissileCooldownHandle;
	FTimerHandle FlareCooldownHandle;
};
""")

write_file("Vehicles/KBotJet.cpp", r"""#include "Vehicles/KBotJet.h"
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
""")

# --- KBotBoat ---
write_file("Vehicles/KBotBoat.h", r"""#pragma once

#include "CoreMinimal.h"
#include "Vehicles/KBotVehicleBase.h"
#include "KBotBoat.generated.h"

UCLASS(Blueprintable)
class KBOT_API AKBotBoat : public AKBotVehicleBase
{
	GENERATED_BODY()

public:
	AKBotBoat();

	virtual void Tick(float DeltaTime) override;
	virtual void FireWeapon(int32 SeatIndex) override;

	void ThrottleInput(float Value);
	void SteeringInput(float Value);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> TurretMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Boat")
	float ThrustForce = 3000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Boat")
	float MaxSpeed = 3000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Boat")
	float TurnSpeed = 50.f;

	UPROPERTY(EditDefaultsOnly, Category = "Boat")
	float WaterSurfaceZ = 0.f;

	UPROPERTY(EditDefaultsOnly, Category = "Boat")
	float BuoyancyForce = 3000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Boat")
	float WaterDrag = 0.05f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float MountedGunDamage = 20.f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float MountedGunFireRate = 0.1f;

	float CurrentThrottle = 0.f;
	float CurrentSteering = 0.f;
	float TurretYaw = 0.f;

	void ApplyBuoyancy(float DeltaTime);
};
""")

write_file("Vehicles/KBotBoat.cpp", r"""#include "Vehicles/KBotBoat.h"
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
""")

# --- KBotIFV ---
write_file("Vehicles/KBotIFV.h", r"""#pragma once

#include "CoreMinimal.h"
#include "Vehicles/KBotVehicleBase.h"
#include "KBotIFV.generated.h"

UCLASS(Blueprintable)
class KBOT_API AKBotIFV : public AKBotVehicleBase
{
	GENERATED_BODY()

public:
	AKBotIFV();

	virtual void Tick(float DeltaTime) override;
	virtual void FireWeapon(int32 SeatIndex) override;

	UFUNCTION(BlueprintCallable)
	void RotateTurret(float YawInput, float PitchInput);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> TurretMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> BarrelMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float AutocannonDamage = 35.f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float AutocannonFireRate = 0.15f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float TurretRotationSpeed = 40.f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSubclassOf<AActor> TOWMissileClass;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float TOWReloadTime = 8.f;

	float CurrentTurretYaw = 0.f;
	float CurrentBarrelPitch = 0.f;
	bool bCanFireTOW = true;
	FTimerHandle TOWCooldownHandle;
	FTimerHandle AutocannonTimerHandle;
};
""")

write_file("Vehicles/KBotIFV.cpp", r"""#include "Vehicles/KBotIFV.h"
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
""")

# --- KBotTransportTruck ---
write_file("Vehicles/KBotTransportTruck.h", r"""#pragma once

#include "CoreMinimal.h"
#include "Vehicles/KBotVehicleBase.h"
#include "KBotTransportTruck.generated.h"

UCLASS(Blueprintable)
class KBOT_API AKBotTransportTruck : public AKBotVehicleBase
{
	GENERATED_BODY()

public:
	AKBotTransportTruck();

	UFUNCTION(BlueprintCallable)
	void DropSupplyCrate();

	UFUNCTION(BlueprintCallable)
	void HonkHorn();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Transport")
	TSubclassOf<AActor> SupplyCrateClass;

	UPROPERTY(EditDefaultsOnly, Category = "Transport")
	int32 MaxSupplyCrates = 3;

	UPROPERTY(EditDefaultsOnly, Category = "Transport")
	float SupplyCrateCooldown = 30.f;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TObjectPtr<USoundBase> HornSound;

	int32 SupplyCratesRemaining;
	bool bCanDropCrate = true;
	FTimerHandle CrateCooldownHandle;
};
""")

write_file("Vehicles/KBotTransportTruck.cpp", r"""#include "Vehicles/KBotTransportTruck.h"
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
""")

# --- KBotQuadbike ---
write_file("Vehicles/KBotQuadbike.h", r"""#pragma once

#include "CoreMinimal.h"
#include "Vehicles/KBotVehicleBase.h"
#include "KBotQuadbike.generated.h"

UCLASS(Blueprintable)
class KBOT_API AKBotQuadbike : public AKBotVehicleBase
{
	GENERATED_BODY()

public:
	AKBotQuadbike();

	virtual void Tick(float DeltaTime) override;

	void ThrottleInput(float Value);
	void SteeringInput(float Value);
	void BrakeInput(float Value);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Quadbike")
	float EngineForce = 4000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Quadbike")
	float MaxSpeed = 4000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Quadbike")
	float TurnSpeed = 80.f;

	UPROPERTY(EditDefaultsOnly, Category = "Quadbike")
	float BrakeForce = 3000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Quadbike")
	float DragCoefficient = 0.01f;

	float CurrentThrottle = 0.f;
	float CurrentSteering = 0.f;
	float CurrentBrake = 0.f;
};
""")

write_file("Vehicles/KBotQuadbike.cpp", r"""#include "Vehicles/KBotQuadbike.h"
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
""")

print("  Vehicle classes complete.")

# =============================================================================
# BREAKTHROUGH GAME MODE
# =============================================================================

print("\n[2/5] Generating Breakthrough Game Mode...")

write_file("GameModes/KBotBreakthroughSector.h", r"""#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KBotBreakthroughSector.generated.h"

class AKBotCapturePoint;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSectorCaptured, int32, SectorIndex);

UCLASS(Blueprintable)
class KBOT_API AKBotBreakthroughSector : public AActor
{
	GENERATED_BODY()

public:
	AKBotBreakthroughSector();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure)
	int32 GetSectorIndex() const { return SectorIndex; }

	UFUNCTION(BlueprintPure)
	bool IsSectorActive() const { return bIsActive; }

	UFUNCTION(BlueprintPure)
	bool IsSectorCaptured() const { return bIsCaptured; }

	UFUNCTION(BlueprintPure)
	int32 GetObjectivesCaptured() const;

	UFUNCTION(BlueprintPure)
	int32 GetTotalObjectives() const { return Objectives.Num(); }

	void ActivateSector();
	void DeactivateSector();

	UPROPERTY(BlueprintAssignable)
	FOnSectorCaptured OnSectorCaptured;

protected:
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Sector")
	int32 SectorIndex = 0;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Sector")
	TArray<TObjectPtr<AKBotCapturePoint>> Objectives;

	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bIsActive = false;

	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bIsCaptured = false;

	void CheckSectorCaptured();
};
""")

write_file("GameModes/KBotBreakthroughSector.cpp", r"""#include "GameModes/KBotBreakthroughSector.h"
#include "GameModes/KBotCapturePoint.h"
#include "Net/UnrealNetwork.h"

AKBotBreakthroughSector::AKBotBreakthroughSector()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
}

void AKBotBreakthroughSector::BeginPlay()
{
	Super::BeginPlay();
}

void AKBotBreakthroughSector::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (HasAuthority() && bIsActive && !bIsCaptured)
	{
		CheckSectorCaptured();
	}
}

void AKBotBreakthroughSector::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AKBotBreakthroughSector, bIsActive);
	DOREPLIFETIME(AKBotBreakthroughSector, bIsCaptured);
}

int32 AKBotBreakthroughSector::GetObjectivesCaptured() const
{
	int32 Count = 0;
	for (const auto& Obj : Objectives)
	{
		if (Obj && Obj->GetOwningTeam() == 0) // Attackers are team 0
		{
			Count++;
		}
	}
	return Count;
}

void AKBotBreakthroughSector::ActivateSector()
{
	bIsActive = true;
}

void AKBotBreakthroughSector::DeactivateSector()
{
	bIsActive = false;
}

void AKBotBreakthroughSector::CheckSectorCaptured()
{
	if (GetObjectivesCaptured() >= Objectives.Num() && Objectives.Num() > 0)
	{
		bIsCaptured = true;
		bIsActive = false;
		OnSectorCaptured.Broadcast(SectorIndex);
	}
}
""")

write_file("GameModes/KBotBreakthroughGameMode.h", r"""#pragma once

#include "CoreMinimal.h"
#include "KBotGameModeBase.h"
#include "KBotBreakthroughGameMode.generated.h"

class AKBotBreakthroughSector;

UCLASS()
class KBOT_API AKBotBreakthroughGameMode : public AKBotGameModeBase
{
	GENERATED_BODY()

public:
	AKBotBreakthroughGameMode();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintPure)
	int32 GetAttackerTickets() const { return AttackerTickets; }

	UFUNCTION(BlueprintPure)
	int32 GetCurrentSectorIndex() const { return CurrentSectorIndex; }

	UFUNCTION(BlueprintPure)
	int32 GetTotalSectors() const { return Sectors.Num(); }

	UFUNCTION(BlueprintCallable)
	void OnPlayerKilled(AController* Killer, AController* Victim);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	int32 StartingAttackerTickets = 350;

	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	int32 TicketBonusPerSector = 100;

	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	int32 KillTicketCost = 1;

	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	float RespawnDelayAttacker = 8.f;

	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	float RespawnDelayDefender = 12.f;

	UPROPERTY(EditDefaultsOnly, Category = "Breakthrough")
	int32 MaxPlayers = 128;

	UPROPERTY()
	TArray<TObjectPtr<AKBotBreakthroughSector>> Sectors;

	int32 AttackerTickets;
	int32 CurrentSectorIndex = 0;

	void AdvanceToNextSector();
	void OnSectorCaptured(int32 SectorIndex);
	void AttackersWin();
	void DefendersWin();
};
""")

write_file("GameModes/KBotBreakthroughGameMode.cpp", r"""#include "GameModes/KBotBreakthroughGameMode.h"
#include "GameModes/KBotBreakthroughSector.h"
#include "GameModes/KBotGameStateBase.h"
#include "Player/KBotPlayerState.h"
#include "EngineUtils.h"

AKBotBreakthroughGameMode::AKBotBreakthroughGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AKBotBreakthroughGameMode::BeginPlay()
{
	Super::BeginPlay();

	AttackerTickets = StartingAttackerTickets;

	// Discover all sectors and sort by index
	for (TActorIterator<AKBotBreakthroughSector> It(GetWorld()); It; ++It)
	{
		Sectors.Add(*It);
	}

	Sectors.Sort([](const TObjectPtr<AKBotBreakthroughSector>& A, const TObjectPtr<AKBotBreakthroughSector>& B)
	{
		return A->GetSectorIndex() < B->GetSectorIndex();
	});

	// Bind sector captured events
	for (auto& Sector : Sectors)
	{
		Sector->OnSectorCaptured.AddDynamic(this, &AKBotBreakthroughGameMode::OnSectorCaptured);
	}

	// Activate first sector
	if (Sectors.Num() > 0)
	{
		Sectors[0]->ActivateSector();
		CurrentSectorIndex = 0;
	}
}

void AKBotBreakthroughGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AKBotBreakthroughGameMode::OnPlayerKilled(AController* Killer, AController* Victim)
{
	if (!Victim) return;

	AKBotPlayerState* VictimPS = Victim->GetPlayerState<AKBotPlayerState>();
	if (!VictimPS) return;

	VictimPS->AddDeath();

	// Only attackers (team 0) lose tickets on death
	if (VictimPS->GetTeamID() == 0)
	{
		AttackerTickets -= KillTicketCost;
		if (AttackerTickets <= 0)
		{
			DefendersWin();
			return;
		}
	}

	if (Killer && Killer != Victim)
	{
		AKBotPlayerState* KillerPS = Killer->GetPlayerState<AKBotPlayerState>();
		if (KillerPS)
		{
			KillerPS->AddKill();
		}
	}
}

void AKBotBreakthroughGameMode::OnSectorCaptured(int32 SectorIndex)
{
	// Grant bonus tickets to attackers
	AttackerTickets += TicketBonusPerSector;

	AdvanceToNextSector();
}

void AKBotBreakthroughGameMode::AdvanceToNextSector()
{
	CurrentSectorIndex++;

	if (CurrentSectorIndex >= Sectors.Num())
	{
		// All sectors captured — attackers win
		AttackersWin();
		return;
	}

	// Activate next sector
	Sectors[CurrentSectorIndex]->ActivateSector();
}

void AKBotBreakthroughGameMode::AttackersWin()
{
	AKBotGameStateBase* GS = GetGameState<AKBotGameStateBase>();
	if (GS)
	{
		GS->EndMatch(0); // Team 0 (attackers) win
	}
}

void AKBotBreakthroughGameMode::DefendersWin()
{
	AKBotGameStateBase* GS = GetGameState<AKBotGameStateBase>();
	if (GS)
	{
		GS->EndMatch(1); // Team 1 (defenders) win
	}
}
""")

print("  Breakthrough game mode complete.")

# =============================================================================
# WEAPON ATTACHMENT SYSTEM
# =============================================================================

print("\n[3/5] Generating Weapon Attachment System...")

write_file("Weapons/KBotAttachment.h", r"""#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "KBotAttachment.generated.h"

UENUM(BlueprintType)
enum class EAttachmentSlot : uint8
{
	Optic,
	Barrel,
	Underbarrel,
	Magazine,
	Muzzle
};

UENUM(BlueprintType)
enum class EAttachmentType : uint8
{
	// Optics
	RedDot,
	Holographic,
	ACOG_4x,
	Sniper_8x,
	Sniper_12x,

	// Barrels
	HeavyBarrel,
	ShortBarrel,
	LongBarrel,

	// Underbarrel
	VerticalGrip,
	AngledGrip,
	StubbyGrip,
	Bipod,
	GrenadeLauncher,

	// Magazines
	ExtendedMag,
	DrumMag,
	QuickDrawMag,

	// Muzzle
	Suppressor,
	Compensator,
	FlashHider,
	MuzzleBrake
};

USTRUCT(BlueprintType)
struct FAttachmentModifier
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float DamageMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float FireRateMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float RangeMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float SpreadMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float AimSpreadMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float RecoilVerticalMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float RecoilHorizontalMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float ReloadTimeMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	int32 MagazineSizeBonus = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float AimDownSightSpeed = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float ZoomMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	bool bSuppressed = false;
};

UCLASS(BlueprintType)
class KBOT_API UKBotAttachment : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	FString AttachmentName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	EAttachmentSlot Slot;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	EAttachmentType Type;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	FAttachmentModifier Modifier;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	TObjectPtr<UStaticMesh> AttachmentMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	FName AttachSocketName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	FText Description;
};
""")

write_file("Weapons/KBotAttachment.cpp", r"""#include "Weapons/KBotAttachment.h"

// UKBotAttachment is a data asset - no runtime logic needed.
// Create instances in the editor as Data Assets (UPrimaryDataAsset).
// Example workflow:
//   1. Right-click in Content Browser -> Miscellaneous -> Data Asset
//   2. Select KBotAttachment
//   3. Fill in the attachment properties
//   4. Assign to weapons via their Attachment slots
""")

print("  Attachment system complete.")

# =============================================================================
# PATCH WEAPON BASE FOR ATTACHMENTS
# =============================================================================

print("\n[4/5] Patching WeaponBase for Attachment Support...")

# Patch KBotWeaponBase.h - Add forward declaration, attachment map, and methods
patch_file("Weapons/KBotWeaponBase.h",
    "class UAnimMontage;",
    """class UAnimMontage;
class UKBotAttachment;
enum class EAttachmentSlot : uint8;""")

patch_file("Weapons/KBotWeaponBase.h",
    """	UFUNCTION(BlueprintPure)
	const FWeaponStats& GetWeaponStats() const { return Stats; }""",
    """	UFUNCTION(BlueprintPure)
	const FWeaponStats& GetWeaponStats() const { return Stats; }

	UFUNCTION(BlueprintPure)
	FWeaponStats GetModifiedStats() const;

	UFUNCTION(BlueprintCallable)
	void EquipAttachment(UKBotAttachment* Attachment);

	UFUNCTION(BlueprintCallable)
	void RemoveAttachment(EAttachmentSlot Slot);

	UFUNCTION(BlueprintPure)
	UKBotAttachment* GetAttachment(EAttachmentSlot Slot) const;""")

patch_file("Weapons/KBotWeaponBase.h",
    """	UPROPERTY()
	FTimerHandle ReloadTimerHandle;
};""",
    """	UPROPERTY()
	FTimerHandle ReloadTimerHandle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachments")
	TMap<EAttachmentSlot, TObjectPtr<UKBotAttachment>> Attachments;
};""")

# Patch KBotWeaponBase.cpp - Add include and method implementations
patch_file("Weapons/KBotWeaponBase.cpp",
    '#include "Weapons/KBotWeaponBase.h"',
    """#include "Weapons/KBotWeaponBase.h"
#include "Weapons/KBotAttachment.h\"""")

patch_file("Weapons/KBotWeaponBase.cpp",
    "FVector AKBotWeaponBase::CalculateSpread",
    r"""FWeaponStats AKBotWeaponBase::GetModifiedStats() const
{
	FWeaponStats Modified = Stats;

	for (const auto& Pair : Attachments)
	{
		if (!Pair.Value) continue;

		const FAttachmentModifier& Mod = Pair.Value->Modifier;
		Modified.Damage *= Mod.DamageMultiplier;
		Modified.FireRate *= Mod.FireRateMultiplier;
		Modified.Range *= Mod.RangeMultiplier;
		Modified.BulletSpread *= Mod.SpreadMultiplier;
		Modified.AimSpread *= Mod.AimSpreadMultiplier;
		Modified.RecoilVertical *= Mod.RecoilVerticalMultiplier;
		Modified.RecoilHorizontal *= Mod.RecoilHorizontalMultiplier;
		Modified.ReloadTime *= Mod.ReloadTimeMultiplier;
		Modified.MagazineSize += Mod.MagazineSizeBonus;
	}

	return Modified;
}

void AKBotWeaponBase::EquipAttachment(UKBotAttachment* Attachment)
{
	if (!Attachment) return;
	Attachments.Add(Attachment->Slot, Attachment);
}

void AKBotWeaponBase::RemoveAttachment(EAttachmentSlot Slot)
{
	Attachments.Remove(Slot);
}

UKBotAttachment* AKBotWeaponBase::GetAttachment(EAttachmentSlot Slot) const
{
	const TObjectPtr<UKBotAttachment>* Found = Attachments.Find(Slot);
	return Found ? *Found : nullptr;
}

FVector AKBotWeaponBase::CalculateSpread""")

print("  WeaponBase patched.")

# =============================================================================
# SUMMARY
# =============================================================================

print("\n[5/5] Summary")
print("=" * 60)
print(f"\n  Files created:  {len(files_created)}")
for f in files_created:
    print(f"    + Source/KBot/{f}")
print(f"\n  Files modified: {len(files_modified)}")
for f in files_modified:
    print(f"    ~ Source/KBot/{f}")
print(f"\n  Total new C++ classes:")
print(f"    - KBotJet (fixed-wing jet)")
print(f"    - KBotBoat (buoyancy boat)")
print(f"    - KBotIFV (infantry fighting vehicle)")
print(f"    - KBotTransportTruck (transport + supply)")
print(f"    - KBotQuadbike (light vehicle)")
print(f"    - KBotBreakthroughGameMode (attack/defend)")
print(f"    - KBotBreakthroughSector (sector objectives)")
print(f"    - KBotAttachment (weapon customization)")
print(f"\nDone! Open KBot in UE 5.7 to compile.")
