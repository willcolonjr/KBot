#include "Weapons/KBotRocketLauncher.h"
#include "Weapons/KBotProjectile.h"

AKBotRocketLauncher::AKBotRocketLauncher()
{
	WeaponType = EWeaponType::RocketLauncher;
	FireMode = EFireMode::Semi;
	ProjectileClass = AKBotProjectile::StaticClass();

	Stats.Damage = 150.f;
	Stats.HeadshotMultiplier = 1.0f;
	Stats.FireRate = 3.0f;
	Stats.Range = 15000.f;
	Stats.BulletSpread = 0.5f;
	Stats.AimSpread = 0.2f;
	Stats.RecoilVertical = 2.0f;
	Stats.RecoilHorizontal = 0.5f;
	Stats.ReloadTime = 4.0f;
	Stats.MagazineSize = 1;
	Stats.MaxAmmo = 4;
}

void AKBotRocketLauncher::Fire()
{
	if (CurrentAmmo <= 0)
	{
		StopFire();
		Reload();
		return;
	}

	CurrentAmmo--;

	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn) return;

	AController* OwnerController = OwnerPawn->GetController();
	if (!OwnerController) return;

	FVector EyeLocation;
	FRotator EyeRotation;
	OwnerController->GetActorEyesViewPoint(EyeLocation, EyeRotation);

	if (ProjectileClass)
	{
		FVector SpawnLocation = EyeLocation + EyeRotation.Vector() * 100.f;
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = OwnerPawn;
		SpawnParams.Instigator = OwnerPawn;

		AKBotProjectile* Projectile = GetWorld()->SpawnActor<AKBotProjectile>(ProjectileClass, SpawnLocation, EyeRotation, SpawnParams);
		if (Projectile)
		{
			Projectile->ExplosionDamage = Stats.Damage;
		}
	}

	PlayFireEffects();
	HandleRecoil();
}
