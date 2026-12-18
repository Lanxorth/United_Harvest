// Systeme de sauvegarde : module "Inventory" (contenu du composant d'inventaire du joueur).

#pragma once

#include "CoreMinimal.h"
#include "Save/SaveModule.h"
#include "InventorySaveModule.generated.h"

class UActorComponent;

/**
 * Sauvegarde la variable Inventory du composant Blueprint C_Inventory du joueur.
 * Le module lit la variable par son nom : C_Inventory n'a rien a changer.
 * Si on renomme la variable ou le composant, il suffit de changer les deux reglages ci-dessous.
 *
 * L'UI ne se met pas a jour toute seule : ecouter USaveSubsystem::OnLoadFinished pour la rafraichir.
 */
UCLASS(meta = (DisplayName = "Inventory Save Module"))
class UNITED_HARVEST_API UInventorySaveModule : public USaveModule
{
	GENERATED_BODY()

public:
	UInventorySaveModule();

protected:
	virtual void Gather_Implementation() override;
	virtual void Apply_Implementation() override;

	/** Cherche ce composant sur le pion du joueur, puis sur son controller. */
	UActorComponent* FindInventoryComponent() const;

	/** Classe du composant d'inventaire (par defaut C_Inventory). */
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSoftClassPtr<UActorComponent> InventoryComponentClass;

	/** Nom de la variable a sauvegarder dans ce composant. */
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	FName InventoryPropertyName = TEXT("Inventory");

	UPROPERTY(SaveGame)
	bool bHasData = false;

	/** Contenu complet de la variable, en binaire (UHSaveSerializer::WriteProperty). */
	UPROPERTY(SaveGame)
	TArray<uint8> InventoryData;
};
