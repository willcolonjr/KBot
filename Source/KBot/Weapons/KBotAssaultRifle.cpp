#include "Weapons/KBotAssaultRifle.h"

AKBotAssaultRifle::AKBotAssaultRifle()
{
	WeaponType = EWeaponType::AssaultRifle;
	FireMode = EFireMode::Auto;

	Stats.Damage = 25.f;
	Stats.HeadshotMultiplier = 2.0f;
	Stats.FireRate = 0.1f;
	Stats.Range = 10000.f;
	Stats.BulletSpread = 1.5f;
	Stats.AimSpread = 0.3f;
	Stats.RecoilVertical = 0.3f;
	Stats.RecoilHorizontal = 0.15f;
	Stats.ReloadTime = 2.5f;
	Stats.MagazineSize = 30;
	Stats.MaxAmmo = 180;
}
