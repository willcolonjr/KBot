#pragma once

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
