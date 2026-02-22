#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KBotBreakthroughSector.generated.h"

class AKBotCapturePoint;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSectorCaptured, int32, SectorIndex);

UCLASS(Blueprintable)
class KBOT_API AKBotBreakthroughSector : public AActor
{
	GENERATED_BODY()

public:
	AKBotBreakthroughSector();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure)
	int32 GetSectorIndex() const { return SectorIndex; }

	UFUNCTION(BlueprintPure)
	bool IsSectorActive() const { return bIsActive; }

	UFUNCTION(BlueprintPure)
	bool IsSectorCaptured() const { return bIsCaptured; }

	UFUNCTION(BlueprintPure)
	int32 GetObjectivesCaptured() const;

	UFUNCTION(BlueprintPure)
	int32 GetTotalObjectives() const { return Objectives.Num(); }

	void ActivateSector();
	void DeactivateSector();

	UPROPERTY(BlueprintAssignable)
	FOnSectorCaptured OnSectorCaptured;

protected:
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Sector")
	int32 SectorIndex = 0;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Sector")
	TArray<TObjectPtr<AKBotCapturePoint>> Objectives;

	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bIsActive = false;

	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bIsCaptured = false;

	void CheckSectorCaptured();
};
