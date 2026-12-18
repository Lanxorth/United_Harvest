// Systeme d'agriculture : types partages.

#pragma once

#include "CoreMinimal.h"
#include "FarmingTypes.generated.h"

class UStaticMesh;

/** Resultat d'une utilisation d'objet sur le sol (houe, graine...). */
UENUM(BlueprintType)
enum class EFarmingResult : uint8
{
	/** L'objet en main n'est pas un objet d'agriculture : rien n'a ete fait. */
	NotFarmingItem	UMETA(DisplayName = "Pas un objet d'agriculture"),
	/** Un champ laboure vient d'apparaitre. */
	Tilled			UMETA(DisplayName = "Champ laboure"),
	/** Une graine vient d'etre semee. */
	Planted			UMETA(DisplayName = "Graine semee"),
	/** Action impossible ici (deja laboure, pas de sol, obstacle, pas de champ, deja seme...). */
	Failed			UMETA(DisplayName = "Echec")
};

/** Un stade de croissance d'une plante. */
USTRUCT(BlueprintType)
struct FCropGrowthStage
{
	GENERATED_BODY()

	/** Mesh affiche pendant ce stade (ex : SM_Patate_Stade_1_Germe). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crop")
	TObjectPtr<UStaticMesh> Mesh = nullptr;

	/** Temps (en secondes) avant de passer au stade suivant. Ignore pour le dernier stade. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crop", meta = (ClampMin = "0.0"))
	float DurationSeconds = 10.f;
};
