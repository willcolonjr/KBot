#pragma once

#include "CoreMinimal.h"
#include "Weapons/KBotWeaponBase.h"
#include "KBotRocketLauncher.generated.h"

class AKBotProjectile;

UCLASS()
class KBOT_API AKBotRocketLauncher : public AKBotWeaponBase
{
	GENERATED_BODY()

public:
	AKBotRocketLauncher();

protected:
	virtual void Fire() override;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSubclassOf<AKBotProjectile> ProjectileClass;
};
