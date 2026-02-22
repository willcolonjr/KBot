#include "Systems/KBotHealthComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"

UKBotHealthComponent::UKBotHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
	bIsDowned = false;
}

void UKBotHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

void UKBotHealthComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UKBotHealthComponent, CurrentHealth);
	DOREPLIFETIME(UKBotHealthComponent, bIsDowned);
}

void UKBotHealthComponent::TakeDamage(float DamageAmount, AController* Instigator)
{
	if (!IsAlive() || DamageAmount <= 0.f) return;

	CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, DamageAmount, Instigator);

	// Cancel regen on damage
	GetWorld()->GetTimerManager().ClearTimer(RegenTimerHandle);

	if (CurrentHealth <= 0.f)
	{
		if (bCanBeRevived && !bIsDowned)
		{
			// Enter downed state
			bIsDowned = true;
			GetWorld()->GetTimerManager().SetTimer(BleedTimerHandle, this,
				&UKBotHealthComponent::BleedOut, DownedBleedTime, false);
		}
		else
		{
			OnDeath.Broadcast(Instigator);
		}
	}
	else
	{
		// Start regen after delay
		FTimerDelegate RegenDelegate;
		RegenDelegate.BindUObject(this, &UKBotHealthComponent::StartHealthRegen);
		GetWorld()->GetTimerManager().SetTimer(RegenTimerHandle, RegenDelegate, HealthRegenDelay, false);
	}
}

void UKBotHealthComponent::Heal(float HealAmount)
{
	if (!IsAlive() || HealAmount <= 0.f) return;
	CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, -HealAmount, nullptr);
}

void UKBotHealthComponent::Revive(float HealthPercent)
{
	if (!bIsDowned) return;

	bIsDowned = false;
	CurrentHealth = MaxHealth * FMath::Clamp(HealthPercent, 0.1f, 1.f);
	GetWorld()->GetTimerManager().ClearTimer(BleedTimerHandle);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, 0.f, nullptr);
}

void UKBotHealthComponent::StartHealthRegen()
{
	GetWorld()->GetTimerManager().SetTimer(RegenTimerHandle, this,
		&UKBotHealthComponent::RegenTick, 0.5f, true);
}

void UKBotHealthComponent::RegenTick()
{
	if (CurrentHealth >= MaxHealth)
	{
		GetWorld()->GetTimerManager().ClearTimer(RegenTimerHandle);
		return;
	}
	Heal(HealthRegenRate * 0.5f);
}

void UKBotHealthComponent::BleedOut()
{
	bIsDowned = false;
	OnDeath.Broadcast(nullptr);
}
