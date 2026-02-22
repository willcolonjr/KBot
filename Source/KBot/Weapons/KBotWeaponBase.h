#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KBotWeaponBase.generated.h"

class USkeletalMeshComponent;
class UNiagaraSystem;
class USoundCue;
class UAnimMontage;
class UKBotAttachment;
enum class EAttachmentSlot : uint8;

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	AssaultRifle,
	SMG,
	LMG,
	SniperRifle,
	Shotgun,
	Pistol,
	RocketLauncher,
	GrenadeLauncher
};

UENUM(BlueprintType)
enum class EFireMode : uint8
{
	Auto,
	Semi,
	Burst
};

USTRUCT(BlueprintType)
struct FWeaponStats
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float Damage = 25.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float HeadshotMultiplier = 2.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float FireRate = 0.1f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float Range = 10000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float BulletSpread = 1.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float AimSpread = 0.3f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float RecoilVertical = 0.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float RecoilHorizontal = 0.2f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float ReloadTime = 2.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 MagazineSize = 30;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 MaxAmmo = 180;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float BulletVelocity = 50000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float BulletDrop = 980.f;
};

UCLASS(Abstract, Blueprintable)
class KBOT_API AKBotWeaponBase : public AActor
{
	GENERATED_BODY()

public:
	AKBotWeaponBase();

	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable)
	virtual void StartFire();

	UFUNCTION(BlueprintCallable)
	virtual void StopFire();

	UFUNCTION(BlueprintCallable)
	virtual void Reload();

	UFUNCTION(BlueprintCallable)
	void PlayFireEffects();

	UFUNCTION(BlueprintPure)
	int32 GetCurrentAmmo() const { return CurrentAmmo; }

	UFUNCTION(BlueprintPure)
	int32 GetReserveAmmo() const { return ReserveAmmo; }

	UFUNCTION(BlueprintPure)
	bool IsReloading() const { return bIsReloading; }

	UFUNCTION(BlueprintPure)
	const FWeaponStats& GetWeaponStats() const { return Stats; }

	UFUNCTION(BlueprintPure)
	FWeaponStats GetModifiedStats() const;

	UFUNCTION(BlueprintCallable)
	void EquipAttachment(UKBotAttachment* Attachment);

	UFUNCTION(BlueprintCallable)
	void RemoveAttachment(EAttachmentSlot Slot);

	UFUNCTION(BlueprintPure)
	UKBotAttachment* GetAttachment(EAttachmentSlot Slot) const;

protected:
	virtual void Fire();
	void HandleRecoil();
	FVector CalculateSpread(const FVector& AimDir) const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FWeaponStats Stats;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	EWeaponType WeaponType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	EFireMode FireMode;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TObjectPtr<UNiagaraSystem> MuzzleFlashEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TObjectPtr<UNiagaraSystem> BulletTrailEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TObjectPtr<UNiagaraSystem> ImpactEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TObjectPtr<USoundCue> FireSound;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TObjectPtr<USoundCue> ReloadSound;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> FireMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> ReloadMontage;

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 CurrentAmmo;

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 ReserveAmmo;

	UPROPERTY(Replicated)
	bool bIsReloading;

	UPROPERTY()
	bool bIsFiring;

	UPROPERTY()
	FTimerHandle FireTimerHandle;

	UPROPERTY()
	FTimerHandle ReloadTimerHandle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachments")
	TMap<EAttachmentSlot, TObjectPtr<UKBotAttachment>> Attachments;
};
