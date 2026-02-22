#include "Weapons/KBotPistol.h"

AKBotPistol::AKBotPistol()
{
	WeaponType = EWeaponType::Pistol;
	FireMode = EFireMode::Semi;

	Stats.Damage = 30.f;
	Stats.HeadshotMultiplier = 2.0f;
	Stats.FireRate = 0.2f;
	Stats.Range = 5000.f;
	Stats.BulletSpread = 1.2f;
	Stats.AimSpread = 0.4f;
	Stats.RecoilVertical = 0.4f;
	Stats.RecoilHorizontal = 0.1f;
	Stats.ReloadTime = 1.5f;
	Stats.MagazineSize = 15;
	Stats.MaxAmmo = 60;
}
