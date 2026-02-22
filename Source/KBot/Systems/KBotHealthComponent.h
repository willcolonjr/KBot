#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "KBotHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnHealthChanged, float, CurrentHealth, float, MaxHealth, float, DamageAmount, AController*, Instigator);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeath, AController*, Instigator);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class KBOT_API UKBotHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UKBotHealthComponent();

	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable)
	void TakeDamage(float DamageAmount, AController* Instigator);

	UFUNCTION(BlueprintCallable)
	void Heal(float HealAmount);

	UFUNCTION(BlueprintCallable)
	void Revive(float HealthPercent = 0.5f);

	UFUNCTION(BlueprintPure)
	float GetHealth() const { return CurrentHealth; }

	UFUNCTION(BlueprintPure)
	float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure)
	float GetHealthPercent() const { return CurrentHealth / MaxHealth; }

	UFUNCTION(BlueprintPure)
	bool IsAlive() const { return CurrentHealth > 0.f; }

	UFUNCTION(BlueprintPure)
	bool IsInDowned() const { return bIsDowned; }

	UPROPERTY(BlueprintAssignable)
	FOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable)
	FOnDeath OnDeath;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Health")
	float MaxHealth = 100.f;

	UPROPERTY(Replicated, BlueprintReadOnly)
	float CurrentHealth;

	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bIsDowned;

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float DownedBleedTime = 30.f;

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	bool bCanBeRevived = true;

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float HealthRegenRate = 5.f;

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float HealthRegenDelay = 5.f;

	FTimerHandle RegenTimerHandle;
	FTimerHandle BleedTimerHandle;

	void StartHealthRegen();
	void RegenTick();
	void BleedOut();
};
