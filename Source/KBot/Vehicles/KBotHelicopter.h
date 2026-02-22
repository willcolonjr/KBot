#pragma once

#include "CoreMinimal.h"
#include "Vehicles/KBotVehicleBase.h"
#include "KBotHelicopter.generated.h"

UCLASS(Blueprintable)
class KBOT_API AKBotHelicopter : public AKBotVehicleBase
{
	GENERATED_BODY()

public:
	AKBotHelicopter();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void FireWeapon(int32 SeatIndex) override;

	void ThrottleInput(float Value);
	void YawInput(float Value);
	void PitchInput(float Value);
	void RollInput(float Value);

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> MainRotor;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> TailRotor;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float LiftForce = 2000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float MaxSpeed = 5000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float YawSpeed = 100.f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float PitchSpeed = 80.f;

	UPROPERTY(EditDefaultsOnly, Category = "Flight")
	float RollSpeed = 80.f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	float RocketDamage = 200.f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	int32 RocketCount = 14;

	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	TSubclassOf<AActor> RocketProjectileClass;

	float CurrentThrottle = 0.f;
	float RotorSpeed = 0.f;
	int32 RocketsRemaining;
};
