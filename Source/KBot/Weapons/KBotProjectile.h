#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KBotProjectile.generated.h"

class UProjectileMovementComponent;
class USphereComponent;
class UNiagaraSystem;

UCLASS(Blueprintable)
class KBOT_API AKBotProjectile : public AActor
{
	GENERATED_BODY()

public:
	AKBotProjectile();

	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	float ExplosionDamage = 150.f;

	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	float ExplosionRadius = 500.f;

	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	float DirectDamage = 200.f;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	void Explode(const FVector& Location);

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> CollisionComp;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TObjectPtr<UNiagaraSystem> ExplosionEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TObjectPtr<USoundBase> ExplosionSound;
};
