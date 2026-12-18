// Systeme d'agriculture : une plante qui pousse dans un champ.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CropActor.generated.h"

class UCropDataAsset;
class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCropStageChanged, ACropActor*, Crop, int32, NewStage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCropMatured, ACropActor*, Crop);

/**
 * Plante qui passe d'un stade a l'autre avec un timer (pas de Tick).
 * Ne sait rien du champ ni du joueur : elle ne fait que pousser.
 */
UCLASS(Blueprintable)
class UNITED_HARVEST_API ACropActor : public AActor
{
	GENERATED_BODY()

public:
	ACropActor();

	/** A appeler juste apres l'apparition : choisit la plante et lance la croissance. */
	UFUNCTION(BlueprintCallable, Category = "Crop")
	void InitCrop(UCropDataAsset* InCropData);

	/** Force un stade (utile pour les tests ou une future sauvegarde). */
	UFUNCTION(BlueprintCallable, Category = "Crop")
	void SetStage(int32 NewStage);

	UFUNCTION(BlueprintPure, Category = "Crop")
	int32 GetCurrentStage() const { return CurrentStage; }

	UFUNCTION(BlueprintPure, Category = "Crop")
	bool IsMature() const;

	UFUNCTION(BlueprintPure, Category = "Crop")
	UCropDataAsset* GetCropData() const { return CropData; }

	UPROPERTY(BlueprintAssignable, Category = "Crop|Events")
	FOnCropStageChanged OnStageChanged;

	UPROPERTY(BlueprintAssignable, Category = "Crop|Events")
	FOnCropMatured OnMatured;

protected:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** A surcharger dans le Blueprint : particules, son, petit rebond... */
	UFUNCTION(BlueprintImplementableEvent, Category = "Crop")
	void OnStageVisualChanged(int32 NewStage);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Crop")
	TObjectPtr<UStaticMeshComponent> CropMesh;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Crop")
	TObjectPtr<UCropDataAsset> CropData;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Crop")
	int32 CurrentStage = 0;

private:
	void ScheduleNextStage();
	void AdvanceStage();

	FTimerHandle GrowthTimer;
};
