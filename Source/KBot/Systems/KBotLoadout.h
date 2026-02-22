#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Player/KBotCharacter.h"
#include "KBotLoadout.generated.h"

class AKBotWeaponBase;

USTRUCT(BlueprintType)
struct FLoadoutSlot
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AKBotWeaponBase> WeaponClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FString SlotName;
};

UCLASS(BlueprintType)
class KBOT_API UKBotLoadout : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loadout")
	FString LoadoutName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loadout")
	EKBotSoldierClass RequiredClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loadout")
	FLoadoutSlot PrimaryWeapon;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loadout")
	FLoadoutSlot SecondaryWeapon;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loadout")
	FLoadoutSlot Gadget1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loadout")
	FLoadoutSlot Gadget2;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loadout")
	int32 GrenadeCount = 2;
};
