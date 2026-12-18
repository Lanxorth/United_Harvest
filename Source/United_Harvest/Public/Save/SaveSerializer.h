// Systeme de sauvegarde : transforme des variables en octets et inversement.

#pragma once

#include "CoreMinimal.h"

/**
 * Fonctions utilitaires sans etat, utilisees par le subsystem et par les modules.
 * Les references d'objets (classes, data assets...) sont ecrites sous forme de chemin texte.
 */
namespace UHSaveSerializer
{
	/** Ecrit uniquement les variables cochees "SaveGame" de l'objet. */
	UNITED_HARVEST_API void WriteSaveGameProperties(UObject* Object, TArray<uint8>& OutData);

	/** Relit ce qu'a ecrit WriteSaveGameProperties dans l'objet. */
	UNITED_HARVEST_API bool ReadSaveGameProperties(UObject* Object, const TArray<uint8>& Data);

	/**
	 * Ecrit UNE variable d'un objet, trouvee par son nom, avec tout son contenu
	 * (meme sans la case SaveGame). Sert a lire une variable Blueprint depuis le C++
	 * sans dependre du Blueprint (ex : le tableau Inventory de C_Inventory).
	 */
	UNITED_HARVEST_API bool WriteProperty(UObject* Owner, FName PropertyName, TArray<uint8>& OutData);

	/** Relit ce qu'a ecrit WriteProperty dans la variable du meme nom. */
	UNITED_HARVEST_API bool ReadProperty(UObject* Owner, FName PropertyName, const TArray<uint8>& Data);
}
