#pragma once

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
