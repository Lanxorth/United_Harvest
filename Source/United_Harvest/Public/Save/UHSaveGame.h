// Systeme de sauvegarde : le contenu d'un fichier .sav.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Save/SaveTypes.h"
#include "UHSaveGame.generated.h"

/**
 * Un fichier de sauvegarde = un en-tete + une boite de donnees par module.
 * Ne contient aucune logique : c'est USaveSubsystem qui le remplit et le lit.
 */
UCLASS()
class UNITED_HARVEST_API UUHSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(SaveGame)
	FSaveSlotInfo Info;

	/** Cle = ModuleID du module (ex : "Farming"). */
	UPROPERTY(SaveGame)
	TMap<FName, FSaveModuleRecord> Modules;
};
