// Systeme d'agriculture : composant a ajouter sur le joueur.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Farming/FarmingTypes.h"
#include "FarmingComponent.generated.h"

class ATilledSoilActor;
class UCropDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSoilTilled, ATilledSoilActor*, Soil);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSeedPlanted, ATilledSoilActor*, Soil, UCropDataAsset*, CropData);

/**
 * Ajouter ce composant a BP_Player. Depuis IA_Use, appeler UseFarmingItem avec
 * la classe de l'objet selectionne dans la hotbar et la position du InteractChecker.
 *  - objet = houe  -> fait apparaitre un champ laboure sur la case
 *  - objet = graine -> seme la plante correspondante dans le champ de la case
 * Le composant ne touche pas a l'inventaire : si le resultat est Planted,
 * c'est au Blueprint de retirer 1 graine (RemoveItem).
 */
UCLASS(ClassGroup = (Farming), meta = (BlueprintSpawnableComponent))
class UNITED_HARVEST_API UFarmingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFarmingComponent();

	/** Point d'entree unique : decide quoi faire selon l'objet en main. */
	UFUNCTION(BlueprintCallable, Category = "Farming")
	EFarmingResult UseFarmingItem(TSubclassOf<AActor> HeldItemClass, FVector TargetLocation);

	/** Laboure la case qui contient TargetLocation. */
	UFUNCTION(BlueprintCallable, Category = "Farming")
	EFarmingResult TryTill(FVector TargetLocation);

	/** Seme CropData dans le champ de la case qui contient TargetLocation. */
	UFUNCTION(BlueprintCallable, Category = "Farming")
	EFarmingResult TryPlant(UCropDataAsset* CropData, FVector TargetLocation);

	UFUNCTION(BlueprintPure, Category = "Farming")
	bool IsTillingTool(TSubclassOf<AActor> ItemClass) const;

	/** Retourne la plante qui correspond a cette graine, ou null si ce n'est pas une graine connue. */
	UFUNCTION(BlueprintPure, Category = "Farming")
	UCropDataAsset* FindCropForSeed(TSubclassOf<AActor> ItemClass) const;

	UPROPERTY(BlueprintAssignable, Category = "Farming|Events")
	FOnSoilTilled OnSoilTilled;

	UPROPERTY(BlueprintAssignable, Category = "Farming|Events")
	FOnSeedPlanted OnSeedPlanted;

protected:
	virtual void BeginPlay() override;

	/** Outils qui labourent (BP_Hoe). Les enfants de ces classes marchent aussi. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Farming")
	TArray<TSubclassOf<AActor>> TillingToolClasses;

	/** Toutes les plantes que le joueur peut semer (DA_Crop_Patate...). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Farming")
	TArray<TObjectPtr<UCropDataAsset>> KnownCrops;

	/** Champ a faire apparaitre (BP_TilledSoil). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Farming")
	TSubclassOf<ATilledSoilActor> TilledSoilClass;

	/** Doit valoir le GridSize du BP_InteractChecker. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Farming", meta = (ClampMin = "1.0"))
	float GridSize = 100.f;

	/** Pente maximale du sol pour pouvoir labourer, en degres. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Farming", meta = (ClampMin = "0.0", ClampMax = "90.0"))
	float MaxSlopeDegrees = 30.f;

	/** Refuser de labourer si un objet (arbre, caisse...) est sur la case. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Farming")
	bool bCheckObstacles = true;

	/** Affiche les tests de sol et d'obstacle dans le monde. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Farming|Debug")
	bool bDrawDebug = false;

private:
	/** Cherche le sol sous le centre de la case. */
	bool FindGround(const FVector& CellCenter, FVector& OutGroundLocation) const;
	bool IsCellObstructed(const FVector& GroundLocation) const;
	void CollectIgnoredActors(TArray<AActor*>& OutActors) const;
};
