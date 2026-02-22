#pragma once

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
