// Statistiques : points de vie (PV) entiers, pour le joueur, les ennemis ou tout autre acteur.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

/** Appele a chaque changement de PV. Delta est negatif pour des degats. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnStatHealthChanged, int32, NewHealth, int32, MaxHealth, int32, Delta);

/** Appele une seule fois quand les PV atteignent 0 (jusqu'au prochain ResetToMax). */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStatHealthDepleted, AActor*, DamageCauser);

/**
 * Ajouter ce composant a un acteur qui a des PV.
 * Il s'abonne tout seul a OnTakeAnyDamage de son proprietaire : un Apply Damage
 * sur l'acteur retire donc des PV sans aucun noeud dans le Blueprint.
 * Le composant ne decide pas de ce qui se passe a la mort (respawn, destruction...) :
 * le Blueprint ecoute OnHealthDepleted et s'en occupe.
 */
UCLASS(ClassGroup = (Stats), meta = (BlueprintSpawnableComponent))
class UNITED_HARVEST_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHealthComponent();

	/** Retire des PV (montant deja entier). Retourne les PV reellement retires. */
	UFUNCTION(BlueprintCallable, Category = "Stats|Health")
	int32 ApplyDamage(int32 Amount, AActor* DamageCauser = nullptr);

	/** Rend des PV sans depasser MaxHealth. Retourne les PV reellement rendus. Sans effet si PV = 0. */
	UFUNCTION(BlueprintCallable, Category = "Stats|Health")
	int32 Heal(int32 Amount);

	/** Remet les PV au maximum (respawn). Re-autorise OnHealthDepleted. */
	UFUNCTION(BlueprintCallable, Category = "Stats|Health")
	void ResetToMax();

	UFUNCTION(BlueprintPure, Category = "Stats|Health")
	int32 GetHealth() const { return CurrentHealth; }

	UFUNCTION(BlueprintPure, Category = "Stats|Health")
	int32 GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "Stats|Health")
	bool IsDepleted() const { return CurrentHealth <= 0; }

	/** PV entre 0 et 1, pour une barre de vie. */
	UFUNCTION(BlueprintPure, Category = "Stats|Health")
	float GetHealthPercent() const;

	UPROPERTY(BlueprintAssignable, Category = "Stats|Health")
	FOnStatHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Stats|Health")
	FOnStatHealthDepleted OnHealthDepleted;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats|Health", meta = (ClampMin = "1"))
	int32 MaxHealth = 100;

	/** Si vrai, les Apply Damage recus par le proprietaire retirent des PV automatiquement. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats|Health")
	bool bListenToEngineDamage = true;

private:
	UFUNCTION()
	void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);

	/** Applique un changement de PV, previent les abonnes. Retourne le delta reel. */
	int32 SetHealth(int32 NewHealth);

	UPROPERTY(VisibleInstanceOnly, Category = "Stats|Health")
	int32 CurrentHealth = 0;

	bool bDepletedBroadcast = false;
};
