#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "KBotCharacter.generated.h"

class UInputMappingContext;
class UInputAction;
class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;
class UMaterialInstanceDynamic;
class UKBotHealthComponent;
class AKBotWeaponBase;

UENUM(BlueprintType)
enum class EKBotSoldierClass : uint8
{
	Assault,
	Medic,
	Support,
	Recon,
	Engineer
};

UCLASS()
class KBOT_API AKBotCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AKBotCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ---- Actions ----
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartSprint();
	void StopSprint();
	void StartCrouch();
	void StopCrouch();
	void StartProne();
	void FirePressed();
	void FireReleased();
	void Reload();
	void AimDownSights();
	void StopAiming();
	void SwitchWeapon();
	void Interact();
	void ThrowGrenade();
	void Melee();
	void ScoreboardPressed();
	void ScoreboardReleased();

	UFUNCTION(BlueprintCallable)
	void EquipWeapon(TSubclassOf<AKBotWeaponBase> WeaponClass);

	UFUNCTION()
	void OnCharacterDeath(AController* KillerController);

	UFUNCTION(Server, Reliable)
	void Server_Fire();

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_FireEffects();

	UFUNCTION(BlueprintPure)
	bool IsAiming() const { return bIsAiming; }

	UFUNCTION(BlueprintPure)
	bool IsSprinting() const { return bIsSprinting; }

	UFUNCTION(BlueprintPure)
	AKBotWeaponBase* GetCurrentWeapon() const { return CurrentWeapon; }

	UFUNCTION(BlueprintPure)
	EKBotSoldierClass GetSoldierClass() const { return SoldierClass; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> BodyMesh;

	/** Dynamic material instance for team-colored sci-fi armor */
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> ArmorDynMat;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	TObjectPtr<UKBotHealthComponent> HealthComponent;

	// Input
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ProneAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> FireAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> AimAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ReloadAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> SwitchWeaponAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> GrenadeAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MeleeAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ScoreboardAction;

	// Weapons
	UPROPERTY(Replicated, BlueprintReadOnly)
	TObjectPtr<AKBotWeaponBase> CurrentWeapon;

	UPROPERTY(Replicated, BlueprintReadOnly)
	TArray<TObjectPtr<AKBotWeaponBase>> WeaponInventory;

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 CurrentWeaponIndex;

	// State
	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bIsAiming;

	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bIsSprinting;

	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bIsProne;

	UPROPERTY(Replicated, EditDefaultsOnly, BlueprintReadOnly, Category = "Class")
	EKBotSoldierClass SoldierClass;

	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float SprintSpeed = 900.f;

	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float WalkSpeed = 600.f;

	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float AimSpeed = 300.f;

private:
	void CreateDefaultInputActions();
};
