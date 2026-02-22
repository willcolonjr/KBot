#pragma once

#include "CoreMinimal.h"
#include "Vehicles/KBotVehicleBase.h"
#include "KBotTank.generated.h"

UCLASS(Blueprintable)
class KBOT_API AKBotTank : public AKBotVehicleBase
{
	GENERATED_BODY()

public:
	AKBotTank();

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
	float CannonDamage = 500.f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float CannonReloadTime = 3.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float CoaxialFireRate = 0.08f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float TurretRotationSpeed = 30.f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSubclassOf<AActor> CannonProjectileClass;

	float CurrentTurretYaw = 0.f;
	float CurrentBarrelPitch = 0.f;
	bool bCanFireCannon = true;
	FTimerHandle CannonCooldownHandle;
};
