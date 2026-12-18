// Systeme de sauvegarde : classe de base d'un module (un module = un systeme du jeu).

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SaveModule.generated.h"

class UGameInstance;

/**
 * Un module sait lire l'etat d'UN systeme (Gather) et le remettre (Apply).
 * Ses variables cochees "SaveGame" sont ecrites automatiquement dans le fichier.
 *
 * Le systeme sauvegarde ne connait pas le module, et le module ne passe que par
 * les fonctions publiques de son systeme : on peut supprimer un module sans rien casser.
 *
 * Pour ajouter un systeme : heriter de cette classe (C++ ou Blueprint), puis
 * l'ajouter dans Project Settings > Game > Save > Modules.
 * Un module est cree neuf a chaque sauvegarde / chargement : ne pas y garder d'etat.
 */
UCLASS(Abstract, Blueprintable, BlueprintType)
class UNITED_HARVEST_API USaveModule : public UObject
{
	GENERATED_BODY()

public:
	/** Donne acces au monde : permet d'utiliser Get Player Pawn, Get All Actors Of Class... dans un module Blueprint. */
	virtual UWorld* GetWorld() const override;

	/** Nom de la boite de ce module dans le fichier. */
	FName GetModuleID() const;

	int32 GetModuleVersion() const { return ModuleVersion; }

	/** Appele par USaveSubsystem juste avant Apply. */
	void SetLoadedVersion(int32 InVersion) { LoadedVersion = InVersion; }

	/** SAUVEGARDE : lire l'etat du jeu et remplir les variables SaveGame du module. */
	UFUNCTION(BlueprintNativeEvent, Category = "Save")
	void Gather();

	/** CHARGEMENT : les variables SaveGame sont deja remplies, il faut les remettre dans le jeu. */
	UFUNCTION(BlueprintNativeEvent, Category = "Save")
	void Apply();

	/** ModuleVersion qui etait en place quand la sauvegarde chargee a ete faite. */
	UFUNCTION(BlueprintPure, Category = "Save")
	int32 GetLoadedVersion() const { return LoadedVersion; }

	UFUNCTION(BlueprintPure, Category = "Save")
	UGameInstance* GetOwningGameInstance() const;

protected:
	/** Nom de la boite dans le fichier. Vide = nom de la classe. Ne plus le changer une fois des sauvegardes faites. */
	UPROPERTY(EditDefaultsOnly, Category = "Save")
	FName ModuleID;

	/** A augmenter quand on change les variables SaveGame du module, pour savoir migrer les vieilles sauvegardes. */
	UPROPERTY(EditDefaultsOnly, Category = "Save")
	int32 ModuleVersion = 1;

private:
	int32 LoadedVersion = 0;
};
