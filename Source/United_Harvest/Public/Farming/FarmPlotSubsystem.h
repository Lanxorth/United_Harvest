// Systeme d'agriculture : registre des champs laboures, par case de grille.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "FarmPlotSubsystem.generated.h"

class ATilledSoilActor;

/**
 * Sait quelle case de la grille est labouree. Aucun lien avec le joueur ni les items.
 * La grille est la meme que celle du BP_InteractChecker (cases centrees sur les multiples de GridSize).
 */
UCLASS()
class UNITED_HARVEST_API UFarmPlotSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	/** Taille d'une case en cm. Doit valoir le GridSize du BP_InteractChecker (100). */
	UPROPERTY(BlueprintReadWrite, Category = "Farming")
	float GridSize = 100.f;

	UFUNCTION(BlueprintPure, Category = "Farming")
	FIntPoint WorldToCell(const FVector& WorldLocation) const;

	/** Centre de la case en X/Y. Z vaut 0 : la hauteur du sol est trouvee par le FarmingComponent. */
	UFUNCTION(BlueprintPure, Category = "Farming")
	FVector CellToWorld(const FIntPoint& Cell) const;

	UFUNCTION(BlueprintPure, Category = "Farming")
	ATilledSoilActor* FindSoilAtCell(const FIntPoint& Cell) const;

	UFUNCTION(BlueprintPure, Category = "Farming")
	ATilledSoilActor* FindSoilAtLocation(const FVector& WorldLocation) const;

	/** Appele par ATilledSoilActor lui-meme. Retourne faux si la case est deja prise. */
	bool RegisterSoil(ATilledSoilActor* Soil);
	void UnregisterSoil(ATilledSoilActor* Soil);

private:
	TMap<FIntPoint, TWeakObjectPtr<ATilledSoilActor>> SoilByCell;
};
