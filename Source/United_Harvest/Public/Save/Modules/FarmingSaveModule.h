// Systeme de sauvegarde : module "Farming" (champs laboures et cultures).

#pragma once

#include "CoreMinimal.h"
#include "Save/SaveModule.h"
#include "FarmingSaveModule.generated.h"

/** Une case labouree, et sa plante si elle en a une. */
USTRUCT()
struct FSavedFarmPlot
{
	GENERATED_BODY()

	/** Classe Blueprint du champ (ex : BP_TilledSoil), en chemin texte. */
	UPROPERTY(SaveGame)
	FString SoilClassPath;

	UPROPERTY(SaveGame)
	FTransform SoilTransform;

	/** Data asset de la plante (ex : DA_Crop_Patate). Vide = pas de plante. */
	UPROPERTY(SaveGame)
	FString CropDataPath;

	UPROPERTY(SaveGame)
	int32 CropStage = 0;
};

/**
 * Lit les ATilledSoilActor du niveau via leurs fonctions publiques (GetCrop, PlantCrop...).
 * Le systeme Farming ne connait pas ce module.
 * Au chargement, tous les champs du niveau sont remplaces par ceux de la sauvegarde.
 * Limite : une plante reprend au debut de son stade (le temps deja ecoule dans le stade n'est pas connu).
 */
UCLASS(meta = (DisplayName = "Farming Save Module"))
class UNITED_HARVEST_API UFarmingSaveModule : public USaveModule
{
	GENERATED_BODY()

public:
	UFarmingSaveModule();

protected:
	virtual void Gather_Implementation() override;
	virtual void Apply_Implementation() override;

	UPROPERTY(SaveGame)
	TArray<FSavedFarmPlot> Plots;
};
