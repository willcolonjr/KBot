#pragma once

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
