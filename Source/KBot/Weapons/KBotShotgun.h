#pragma once

#include "CoreMinimal.h"
#include "Weapons/KBotWeaponBase.h"
#include "KBotShotgun.generated.h"

UCLASS()
class KBOT_API AKBotShotgun : public AKBotWeaponBase
{
	GENERATED_BODY()

public:
	AKBotShotgun();

protected:
	virtual void Fire() override;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	int32 PelletCount = 8;
};
