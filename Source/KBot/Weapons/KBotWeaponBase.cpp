#include "Weapons/KBotWeaponBase.h"
#include "Weapons/KBotAttachment.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundCue.h"
#include "NiagaraFunctionLibrary.h"
#include "Engine/DamageEvents.h"
#include "Net/UnrealNetwork.h"
#include "DrawDebugHelpers.h"

AKBotWeaponBase::AKBotWeaponBase()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	RootComponent = WeaponMesh;

	CurrentAmmo = Stats.MagazineSize;
	ReserveAmmo = Stats.MaxAmmo;
	bIsReloading = false;
	bIsFiring = false;
	WeaponType = EWeaponType::AssaultRifle;
	FireMode = EFireMode::Auto;
}

void AKBotWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	CurrentAmmo = Stats.MagazineSize;
	ReserveAmmo = Stats.MaxAmmo;
}

void AKBotWeaponBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AKBotWeaponBase, CurrentAmmo);
	DOREPLIFETIME(AKBotWeaponBase, ReserveAmmo);
	DOREPLIFETIME(AKBotWeaponBase, bIsReloading);
}

void AKBotWeaponBase::StartFire()
{
	if (bIsReloading || CurrentAmmo <= 0) return;

	bIsFiring = true;
	Fire();

	if (FireMode == EFireMode::Auto)
	{
		GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AKBotWeaponBase::Fire, Stats.FireRate, true);
	}
}

void AKBotWeaponBase::StopFire()
{
	bIsFiring = false;
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
}

void AKBotWeaponBase::Fire()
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
	FVector SpreadDir = CalculateSpread(AimDir);
	FVector TraceEnd = EyeLocation + SpreadDir * Stats.Range;

	FHitResult Hit;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(OwnerPawn);
	QueryParams.bTraceComplex = true;
	QueryParams.bReturnPhysicalMaterial = true;

	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, EyeLocation, TraceEnd, ECC_Visibility, QueryParams);

	if (bHit)
	{
		float ActualDamage = Stats.Damage;

		// Headshot detection
		if (Hit.BoneName == FName("head"))
		{
			ActualDamage *= Stats.HeadshotMultiplier;
		}

		FPointDamageEvent DamageEvent(ActualDamage, Hit, SpreadDir, nullptr);
		Hit.GetActor()->TakeDamage(ActualDamage, DamageEvent, OwnerController, this);

		// Debug: bullet trace + impact point
		DrawDebugLine(GetWorld(), EyeLocation, Hit.ImpactPoint, FColor::Yellow, false, 0.5f, 0, 1.f);
		DrawDebugPoint(GetWorld(), Hit.ImpactPoint, 8.f, FColor::Red, false, 0.5f);
	}
	else
	{
		DrawDebugLine(GetWorld(), EyeLocation, TraceEnd, FColor::Cyan, false, 0.5f, 0, 1.f);
	}

	PlayFireEffects();
	HandleRecoil();
}

void AKBotWeaponBase::Reload()
{
	if (bIsReloading || CurrentAmmo == Stats.MagazineSize || ReserveAmmo <= 0) return;

	bIsReloading = true;
	StopFire();

	GetWorldTimerManager().SetTimer(ReloadTimerHandle, [this]()
	{
		int32 AmmoNeeded = Stats.MagazineSize - CurrentAmmo;
		int32 AmmoToReload = FMath::Min(AmmoNeeded, ReserveAmmo);
		CurrentAmmo += AmmoToReload;
		ReserveAmmo -= AmmoToReload;
		bIsReloading = false;
	}, Stats.ReloadTime, false);
}

void AKBotWeaponBase::PlayFireEffects()
{
	if (MuzzleFlashEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), MuzzleFlashEffect,
			WeaponMesh->GetSocketLocation(FName("Muzzle")),
			WeaponMesh->GetSocketRotation(FName("Muzzle")));
	}
	if (FireSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
	}
}

void AKBotWeaponBase::HandleRecoil()
{
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn || !OwnerPawn->IsLocallyControlled()) return;

	float Pitch = -Stats.RecoilVertical + FMath::RandRange(-0.1f, 0.1f);
	float Yaw = FMath::RandRange(-Stats.RecoilHorizontal, Stats.RecoilHorizontal);
	OwnerPawn->AddControllerPitchInput(Pitch);
	OwnerPawn->AddControllerYawInput(Yaw);
}

FWeaponStats AKBotWeaponBase::GetModifiedStats() const
{
	FWeaponStats Modified = Stats;

	for (const auto& Pair : Attachments)
	{
		if (!Pair.Value) continue;

		const FAttachmentModifier& Mod = Pair.Value->Modifier;
		Modified.Damage *= Mod.DamageMultiplier;
		Modified.FireRate *= Mod.FireRateMultiplier;
		Modified.Range *= Mod.RangeMultiplier;
		Modified.BulletSpread *= Mod.SpreadMultiplier;
		Modified.AimSpread *= Mod.AimSpreadMultiplier;
		Modified.RecoilVertical *= Mod.RecoilVerticalMultiplier;
		Modified.RecoilHorizontal *= Mod.RecoilHorizontalMultiplier;
		Modified.ReloadTime *= Mod.ReloadTimeMultiplier;
		Modified.MagazineSize += Mod.MagazineSizeBonus;
	}

	return Modified;
}

void AKBotWeaponBase::EquipAttachment(UKBotAttachment* Attachment)
{
	if (!Attachment) return;
	Attachments.Add(Attachment->Slot, Attachment);
}

void AKBotWeaponBase::RemoveAttachment(EAttachmentSlot Slot)
{
	Attachments.Remove(Slot);
}

UKBotAttachment* AKBotWeaponBase::GetAttachment(EAttachmentSlot Slot) const
{
	const TObjectPtr<UKBotAttachment>* Found = Attachments.Find(Slot);
	return Found ? *Found : nullptr;
}

FVector AKBotWeaponBase::CalculateSpread(const FVector& AimDir) const
{
	// Check if owner is aiming
	float SpreadAngle = Stats.BulletSpread;
	// Use aim spread if applicable (would check character state)

	float SpreadRad = FMath::DegreesToRadians(SpreadAngle * 0.5f);
	return FMath::VRandCone(AimDir, SpreadRad);
}
