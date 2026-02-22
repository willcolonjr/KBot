#include "Weapons/KBotShotgun.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/DamageEvents.h"
#include "DrawDebugHelpers.h"

AKBotShotgun::AKBotShotgun()
{
	WeaponType = EWeaponType::Shotgun;
	FireMode = EFireMode::Semi;

	Stats.Damage = 15.f;
	Stats.HeadshotMultiplier = 1.5f;
	Stats.FireRate = 0.8f;
	Stats.Range = 3000.f;
	Stats.BulletSpread = 5.0f;
	Stats.AimSpread = 2.5f;
	Stats.RecoilVertical = 1.0f;
	Stats.RecoilHorizontal = 0.4f;
	Stats.ReloadTime = 3.5f;
	Stats.MagazineSize = 6;
	Stats.MaxAmmo = 24;
}

void AKBotShotgun::Fire()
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

	FVector AimDir = EyeRotation.Vector();

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(OwnerPawn);
	QueryParams.bTraceComplex = true;
	QueryParams.bReturnPhysicalMaterial = true;

	for (int32 i = 0; i < PelletCount; i++)
	{
		FVector SpreadDir = CalculateSpread(AimDir);
		FVector TraceEnd = EyeLocation + SpreadDir * Stats.Range;

		FHitResult Hit;
		bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, EyeLocation, TraceEnd, ECC_Visibility, QueryParams);

		if (bHit && Hit.GetActor())
		{
			float ActualDamage = Stats.Damage;
			if (Hit.BoneName == FName("head"))
			{
				ActualDamage *= Stats.HeadshotMultiplier;
			}

			FPointDamageEvent DamageEvent(ActualDamage, Hit, SpreadDir, nullptr);
			Hit.GetActor()->TakeDamage(ActualDamage, DamageEvent, OwnerController, this);

			DrawDebugLine(GetWorld(), EyeLocation, Hit.ImpactPoint, FColor::Yellow, false, 0.3f, 0, 0.5f);
		}
		else
		{
			DrawDebugLine(GetWorld(), EyeLocation, TraceEnd, FColor::Cyan, false, 0.3f, 0, 0.5f);
		}
	}

	PlayFireEffects();
	HandleRecoil();
}
