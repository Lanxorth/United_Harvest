// Statistiques (PV, stamina) : regles de conversion float -> entier, en un seul endroit.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "StatsMath.generated.h"

/**
 * Le moteur transmet toujours les degats en float (Apply Damage, Event AnyDamage).
 * Toutes les statistiques du jeu etant entieres, chaque float passe par ici
 * pour que la regle d'arrondi soit la meme partout.
 */
UCLASS()
class UNITED_HARVEST_API UStatsMath : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Convertit un montant float (degats, soin) en entier.
	 * Arrondi au plus proche ; un montant strictement positif donne au moins 1,
	 * pour qu'un petit coup ne soit jamais ignore. Un montant <= 0 donne 0.
	 */
	UFUNCTION(BlueprintPure, Category = "Stats")
	static int32 ToStatAmount(float Amount);
};
