// Statistiques : stamina entiere (cout des outils, plus tard course, etc.).

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

/** Appele a chaque changement de stamina. Delta est negatif pour une depense. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnStatStaminaChanged, int32, NewStamina, int32, MaxStamina, int32, Delta);

/**
 * Ajouter ce composant a un acteur qui a de la stamina (le joueur).
 * Le composant ne decide pas de la punition quand il n'y a pas assez de stamina :
 * TryConsume renvoie faux et le Blueprint choisit quoi faire.
 */
UCLASS(ClassGroup = (Stats), meta = (BlueprintSpawnableComponent))
class UNITED_HARVEST_API UStaminaComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UStaminaComponent();

	/** Retire Cost si la stamina suffit et renvoie vrai ; sinon ne retire rien et renvoie faux. */
	UFUNCTION(BlueprintCallable, Category = "Stats|Stamina")
	bool TryConsume(int32 Cost);

	/** Rend de la stamina sans depasser MaxStamina. Retourne la stamina reellement rendue. */
	UFUNCTION(BlueprintCallable, Category = "Stats|Stamina")
	int32 Restore(int32 Amount);

	/** Remet la stamina au maximum (respawn, nouvelle journee...). */
	UFUNCTION(BlueprintCallable, Category = "Stats|Stamina")
	void ResetToMax();

	UFUNCTION(BlueprintPure, Category = "Stats|Stamina")
	int32 GetStamina() const { return CurrentStamina; }

	UFUNCTION(BlueprintPure, Category = "Stats|Stamina")
	int32 GetMaxStamina() const { return MaxStamina; }

	UFUNCTION(BlueprintPure, Category = "Stats|Stamina")
	bool HasEnough(int32 Cost) const { return CurrentStamina >= Cost; }

	/** Stamina entre 0 et 1, pour une barre. */
	UFUNCTION(BlueprintPure, Category = "Stats|Stamina")
	float GetStaminaPercent() const;

	UPROPERTY(BlueprintAssignable, Category = "Stats|Stamina")
	FOnStatStaminaChanged OnStaminaChanged;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats|Stamina", meta = (ClampMin = "0"))
	int32 MaxStamina = 100;

private:
	/** Applique un changement, previent les abonnes. Retourne le delta reel. */
	int32 SetStamina(int32 NewStamina);

	UPROPERTY(VisibleInstanceOnly, Category = "Stats|Stamina")
	int32 CurrentStamina = 0;
};
