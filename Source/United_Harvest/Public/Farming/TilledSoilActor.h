// Systeme d'agriculture : une case de champ laboure.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TilledSoilActor.generated.h"

class ACropActor;
class UCropDataAsset;
class UStaticMeshComponent;

/**
 * Case de terre labouree (une case de la grille). On peut y semer une graine.
 * Parent de BP_TilledSoil : le mesh et le materiau se reglent dans le Blueprint.
 * S'enregistre tout seul aupres du UFarmPlotSubsystem : on peut donc aussi
 * en poser a la main dans le niveau.
 */
UCLASS(Blueprintable)
class UNITED_HARVEST_API ATilledSoilActor : public AActor
{
	GENERATED_BODY()

public:
	ATilledSoilActor();

	UFUNCTION(BlueprintPure, Category = "Farming")
	bool CanPlant() const;

	UFUNCTION(BlueprintPure, Category = "Farming")
	bool HasCrop() const { return Crop != nullptr; }

	UFUNCTION(BlueprintPure, Category = "Farming")
	ACropActor* GetCrop() const { return Crop; }

	/** Fait apparaitre la plante sur ce champ. Retourne faux si impossible. */
	UFUNCTION(BlueprintCallable, Category = "Farming")
	bool PlantCrop(UCropDataAsset* CropData);

	/** Retire la plante (recolte, plante arrachee...). Le champ redevient libre. */
	UFUNCTION(BlueprintCallable, Category = "Farming")
	void ClearCrop();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** A surcharger dans le Blueprint : son de labour, poussiere... */
	UFUNCTION(BlueprintImplementableEvent, Category = "Farming")
	void OnCropPlanted(ACropActor* NewCrop);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Farming")
	TObjectPtr<USceneComponent> Root;

	/** Visuel de la terre labouree (sans collision : le joueur marche dessus). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Farming")
	TObjectPtr<UStaticMeshComponent> SoilMesh;

	/** Hauteur ou la plante est posee, par rapport a l'origine du champ. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Farming")
	float CropZOffset = 2.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Farming")
	TObjectPtr<ACropActor> Crop;
};
