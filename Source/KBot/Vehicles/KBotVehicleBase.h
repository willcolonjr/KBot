#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "KBotVehicleBase.generated.h"

class UKBotHealthComponent;
class UCameraComponent;
class USpringArmComponent;

UENUM(BlueprintType)
enum class EVehicleType : uint8
{
	Tank,
	IFV,
	TransportTruck,
	AttackHelicopter,
	TransportHelicopter,
	Jet,
	Boat,
	Quadbike
};

USTRUCT(BlueprintType)
struct FVehicleSeatInfo
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	FName SeatSocket;

	UPROPERTY(EditDefaultsOnly)
	bool bIsDriver = false;

	UPROPERTY(EditDefaultsOnly)
	bool bHasWeapon = false;

	UPROPERTY(EditDefaultsOnly)
	FString WeaponName;

	UPROPERTY()
	TObjectPtr<APawn> Occupant;
};

UCLASS(Abstract, Blueprintable)
class KBOT_API AKBotVehicleBase : public APawn
{
	GENERATED_BODY()

public:
	AKBotVehicleBase();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable)
	bool EnterVehicle(APawn* Passenger);

	UFUNCTION(BlueprintCallable)
	void ExitVehicle(APawn* Passenger);

	UFUNCTION(BlueprintCallable)
	void SwitchSeat(APawn* Passenger, int32 NewSeatIndex);

	UFUNCTION(BlueprintCallable)
	virtual void FireWeapon(int32 SeatIndex);

	UFUNCTION(BlueprintPure)
	bool HasAvailableSeat() const;

	UFUNCTION(BlueprintPure)
	int32 GetOccupantCount() const;

	UFUNCTION(Server, Reliable)
	void Server_EnterVehicle(APawn* Passenger);

	UFUNCTION(Server, Reliable)
	void Server_ExitVehicle(APawn* Passenger);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> VehicleMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UCameraComponent> VehicleCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UKBotHealthComponent> HealthComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle")
	EVehicleType VehicleType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle")
	TArray<FVehicleSeatInfo> Seats;

	UPROPERTY(Replicated, BlueprintReadOnly)
	TObjectPtr<APawn> Driver;

	UPROPERTY(EditDefaultsOnly, Category = "Vehicle")
	float MaxHealth = 1000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Vehicle")
	float RespawnTime = 60.f;

	int32 FindEmptySeat() const;
	int32 FindOccupantSeat(APawn* Passenger) const;
};
