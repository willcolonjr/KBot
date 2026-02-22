#include "Weapons/KBotLMG.h"

AKBotLMG::AKBotLMG()
{
	WeaponType = EWeaponType::LMG;
	FireMode = EFireMode::Auto;

	Stats.Damage = 28.f;
	Stats.HeadshotMultiplier = 2.0f;
	Stats.FireRate = 0.09f;
	Stats.Range = 9000.f;
	Stats.BulletSpread = 2.5f;
	Stats.AimSpread = 0.8f;
	Stats.RecoilVertical = 0.5f;
	Stats.RecoilHorizontal = 0.3f;
	Stats.ReloadTime = 4.0f;
	Stats.MagazineSize = 100;
	Stats.MaxAmmo = 300;
}
