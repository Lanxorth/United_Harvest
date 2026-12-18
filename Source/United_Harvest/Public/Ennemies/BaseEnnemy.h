// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BaseEnnemy.generated.h"

class ABaseEnnemy;

/** Appele a chaque changement de vie (degats ou soin). Delta est negatif pour des degats. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnEnnemyHealthChanged, float, NewHealth, float, MaxHealth, float, Delta);

/** Appele une seule fois, quand l'ennemi meurt. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnnemyDied, ABaseEnnemy*, Ennemy, AActor*, Killer);

/**
 * Classe de base de tous les ennemis (parent de BP_BaseEnnemy).
 * Gere la vie, les degats (via TakeDamage / Apply Damage) et la mort.
 */
UCLASS(Blueprintable)
class UNITED_HARVEST_API ABaseEnnemy : public APawn
{
	GENERATED_BODY()

public:
	ABaseEnnemy();

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	/** Rend de la vie, sans depasser MaxHealth. Retourne la vie reellement rendue. */
	UFUNCTION(BlueprintCallable, Category = "Ennemy|Combat")
	float Heal(float Amount);

	UFUNCTION(BlueprintPure, Category = "Ennemy|Stats")
	bool IsDead() const { return bIsDead; }

	/** Vie actuelle entre 0 et 1. */
	UFUNCTION(BlueprintPure, Category = "Ennemy|Stats")
	float GetHealthPercent() const;

	UPROPERTY(BlueprintAssignable, Category = "Ennemy|Events")
	FOnEnnemyHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Ennemy|Events")
	FOnEnnemyDied OnDied;

protected:
	virtual void PostInitializeComponents() override;

	/** Declenche la mort (une seule fois). */
	virtual void Die(AActor* Killer);

	/** A surcharger dans le Blueprint : animation de mort, loot, desactiver l'IA... */
	UFUNCTION(BlueprintNativeEvent, Category = "Ennemy|Combat")
	void OnDeath(AActor* Killer);
	virtual void OnDeath_Implementation(AActor* Killer);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ennemy|Stats", meta = (ClampMin = "1.0"))
	float MaxHealth = 100.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Ennemy|Stats")
	float CurrentHealth = 0.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Ennemy|Stats")
	bool bIsDead = false;

	/** Degats infliges par une attaque de cet ennemi. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ennemy|Combat", meta = (ClampMin = "0.0"))
	float AttackDamage = 10.f;

	/** Delai avant destruction du corps apres la mort, en secondes. 0 = jamais detruit. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ennemy|Combat", meta = (ClampMin = "0.0"))
	float DeathLifeSpan = 5.f;
};
