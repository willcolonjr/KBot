#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KBotCapturePoint.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UMaterialInstanceDynamic;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCaptureStateChanged, int32, NewTeam, float, CaptureProgress);

UCLASS(Blueprintable)
class KBOT_API AKBotCapturePoint : public AActor
{
	GENERATED_BODY()

public:
	AKBotCapturePoint();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure)
	int32 GetOwningTeam() const { return OwningTeam; }

	UFUNCTION(BlueprintPure)
	float GetCaptureProgress() const { return CaptureProgress; }

	UFUNCTION(BlueprintPure)
	FString GetPointName() const { return PointName; }

	UPROPERTY(BlueprintAssignable)
	FOnCaptureStateChanged OnCaptureStateChanged;

protected:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* Other,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Hit);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* Other,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void UpdateCapture(float DeltaTime);
	int32 CountPlayersInZone(int32 TeamID) const;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> CaptureZone;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Capture")
	FString PointName = "A";

	UPROPERTY(EditDefaultsOnly, Category = "Capture")
	float CaptureRadius = 2000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Capture")
	float CaptureSpeed = 10.f;

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 OwningTeam = -1; // -1 = neutral

	UPROPERTY(Replicated, BlueprintReadOnly)
	float CaptureProgress = 0.f; // 0-100

	UPROPERTY(Replicated)
	int32 CapturingTeam = -1;

	UPROPERTY()
	TArray<TObjectPtr<AActor>> OverlappingActors;

	/** Holographic marker mesh above the capture point */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	TObjectPtr<UStaticMeshComponent> HoloMarkerMesh;

	/** Dynamic material for team-colored hologram */
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> HoloMarkerDynMat;

	void UpdateHoloMarkerColor();
};
