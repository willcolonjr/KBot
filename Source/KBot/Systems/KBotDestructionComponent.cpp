#include "Systems/KBotDestructionComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"

UKBotDestructionComponent::UKBotDestructionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UKBotDestructionComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

void UKBotDestructionComponent::ApplyDamage(float DamageAmount, FVector HitLocation, float DamageRadius)
{
	if (IsDestroyed()) return;

	CurrentHealth -= DamageAmount;

	if (CurrentHealth <= 0.f)
	{
		TriggerDestruction(HitLocation);
	}
}

void UKBotDestructionComponent::TriggerDestruction(FVector ImpactPoint)
{
	AActor* Owner = GetOwner();
	if (!Owner) return;

	// Swap to destroyed mesh if available
	UStaticMeshComponent* MeshComp = Owner->FindComponentByClass<UStaticMeshComponent>();
	if (MeshComp && DestroyedMesh)
	{
		MeshComp->SetStaticMesh(DestroyedMesh);
	}

	if (DestructionSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, DestructionSound, ImpactPoint);
	}

	OnStructureDestroyed.Broadcast(Owner);

	// Apply radial impulse to nearby physics objects
	if (bGenerateDebris)
	{
		TArray<FHitResult> Hits;
		FCollisionShape Shape = FCollisionShape::MakeSphere(500.f);
		GetWorld()->SweepMultiByChannel(Hits, ImpactPoint, ImpactPoint, FQuat::Identity,
			ECC_PhysicsBody, Shape);

		for (const auto& Hit : Hits)
		{
			UPrimitiveComponent* Comp = Hit.GetComponent();
			if (Comp && Comp->IsSimulatingPhysics())
			{
				FVector Direction = (Comp->GetComponentLocation() - ImpactPoint).GetSafeNormal();
				Comp->AddImpulse(Direction * 50000.f);
			}
		}
	}
}
