// Systeme d'agriculture : donnees d'une plante (une par culture : patate, tomate...).

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Farming/FarmingTypes.h"
#include "CropDataAsset.generated.h"

class ACropActor;

/**
 * Decrit une culture. Creer un Data Asset par plante (ex : DA_Crop_Patate).
 * Ajouter ensuite ce Data Asset dans la liste KnownCrops du FarmingComponent du joueur.
 */
UCLASS(BlueprintType)
class UNITED_HARVEST_API UCropDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crop")
	FText CropName;

	/** Classe de l'item graine qui fait pousser cette plante (ex : BP_PotatoSeed). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crop")
	TSubclassOf<AActor> SeedItemClass;

	/** Stades de croissance, du premier (germe) au dernier (maturite). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crop")
	TArray<FCropGrowthStage> Stages;

	/** Acteur a faire apparaitre dans le champ. Vide = ACropActor de base. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crop")
	TSubclassOf<ACropActor> CropActorClass;

	UFUNCTION(BlueprintPure, Category = "Crop")
	int32 GetStageCount() const { return Stages.Num(); }
};
