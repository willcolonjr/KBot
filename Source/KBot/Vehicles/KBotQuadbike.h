#pragma once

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
