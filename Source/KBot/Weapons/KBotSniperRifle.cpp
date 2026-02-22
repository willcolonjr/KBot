#include "Weapons/KBotSniperRifle.h"

AKBotSniperRifle::AKBotSniperRifle()
{
	WeaponType = EWeaponType::SniperRifle;
	FireMode = EFireMode::Semi;

	Stats.Damage = 75.f;
	Stats.HeadshotMultiplier = 2.5f;
	Stats.FireRate = 1.2f;
	Stats.Range = 20000.f;
	Stats.BulletSpread = 0.2f;
	Stats.AimSpread = 0.05f;
	Stats.RecoilVertical = 1.5f;
	Stats.RecoilHorizontal = 0.3f;
	Stats.ReloadTime = 3.5f;
	Stats.MagazineSize = 5;
	Stats.MaxAmmo = 30;
}
