#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "KBotDestructionComponent.generated.h"

class UGeometryCollectionComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDestroyed, AActor*, DestroyedActor);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class KBOT_API UKBotDestructionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UKBotDestructionComponent();

	UFUNCTION(BlueprintCallable)
	void ApplyDamage(float DamageAmount, FVector HitLocation, float DamageRadius);

	UFUNCTION(BlueprintPure)
	float GetStructuralIntegrity() const { return CurrentHealth / MaxHealth; }

	UFUNCTION(BlueprintPure)
	bool IsDestroyed() const { return CurrentHealth <= 0.f; }

	UPROPERTY(BlueprintAssignable)
	FOnDestroyed OnStructureDestroyed;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	float MaxHealth = 500.f;

	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	float CurrentHealth;

	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	TObjectPtr<UStaticMesh> DestroyedMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	TObjectPtr<USoundBase> DestructionSound;

	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	bool bGenerateDebris = true;

	void TriggerDestruction(FVector ImpactPoint);
};
