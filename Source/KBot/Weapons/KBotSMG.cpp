#include "Weapons/KBotSMG.h"

AKBotSMG::AKBotSMG()
{
	WeaponType = EWeaponType::SMG;
	FireMode = EFireMode::Auto;

	Stats.Damage = 18.f;
	Stats.HeadshotMultiplier = 1.8f;
	Stats.FireRate = 0.075f;
	Stats.Range = 6000.f;
	Stats.BulletSpread = 2.0f;
	Stats.AimSpread = 0.5f;
	Stats.RecoilVertical = 0.2f;
	Stats.RecoilHorizontal = 0.15f;
	Stats.ReloadTime = 2.0f;
	Stats.MagazineSize = 35;
	Stats.MaxAmmo = 175;
}
