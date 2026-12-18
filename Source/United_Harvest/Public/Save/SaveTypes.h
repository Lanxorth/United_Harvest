// Systeme de sauvegarde : types partages (infos d'un emplacement, donnees d'un module).

#pragma once

#include "CoreMinimal.h"
#include "SaveTypes.generated.h"

namespace UHSave
{
	/** Version du format du fichier. A augmenter si on change la structure de UUHSaveGame. */
	constexpr int32 FormatVersion = 1;
}

/** Infos lisibles d'une sauvegarde : pour afficher un menu "Charger" sans tout appliquer. */
USTRUCT(BlueprintType)
struct UNITED_HARVEST_API FSaveSlotInfo
{
	GENERATED_BODY()

	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Save")
	FString SlotName;

	/** Date et heure reelles de la sauvegarde. */
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Save")
	FDateTime SaveDate;

	/** Temps de jeu cumule, en secondes. */
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Save")
	float PlayTimeSeconds = 0.f;

	/** Nom court du niveau ouvert au moment de la sauvegarde (ex : Lvl_OverworldMap). */
	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Save")
	FString LevelName;

	UPROPERTY(SaveGame, BlueprintReadOnly, Category = "Save")
	int32 FormatVersion = 0;
};

/** Donnees d'un module : une "boite" opaque, seul le module sait la lire. */
USTRUCT()
struct UNITED_HARVEST_API FSaveModuleRecord
{
	GENERATED_BODY()

	/** ModuleVersion du module au moment de la sauvegarde (pour migrer les vieilles sauvegardes). */
	UPROPERTY(SaveGame)
	int32 ModuleVersion = 0;

	/** Variables SaveGame du module, en binaire. */
	UPROPERTY(SaveGame)
	TArray<uint8> Data;
};
