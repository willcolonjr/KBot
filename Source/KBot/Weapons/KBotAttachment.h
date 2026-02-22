#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "KBotAttachment.generated.h"

UENUM(BlueprintType)
enum class EAttachmentSlot : uint8
{
	Optic,
	Barrel,
	Underbarrel,
	Magazine,
	Muzzle
};

UENUM(BlueprintType)
enum class EAttachmentType : uint8
{
	// Optics
	RedDot,
	Holographic,
	ACOG_4x,
	Sniper_8x,
	Sniper_12x,

	// Barrels
	HeavyBarrel,
	ShortBarrel,
	LongBarrel,

	// Underbarrel
	VerticalGrip,
	AngledGrip,
	StubbyGrip,
	Bipod,
	GrenadeLauncher,

	// Magazines
	ExtendedMag,
	DrumMag,
	QuickDrawMag,

	// Muzzle
	Suppressor,
	Compensator,
	FlashHider,
	MuzzleBrake
};

USTRUCT(BlueprintType)
struct FAttachmentModifier
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float DamageMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float FireRateMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float RangeMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float SpreadMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float AimSpreadMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float RecoilVerticalMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float RecoilHorizontalMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float ReloadTimeMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	int32 MagazineSizeBonus = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float AimDownSightSpeed = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	float ZoomMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Modifier")
	bool bSuppressed = false;
};

UCLASS(BlueprintType)
class KBOT_API UKBotAttachment : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	FString AttachmentName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	EAttachmentSlot Slot;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	EAttachmentType Type;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	FAttachmentModifier Modifier;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	TObjectPtr<UStaticMesh> AttachmentMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	FName AttachSocketName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attachment")
	FText Description;
};
