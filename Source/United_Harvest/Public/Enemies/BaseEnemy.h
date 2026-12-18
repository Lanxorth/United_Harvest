// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Baseenemy.generated.h"

class ABaseenemy;

/** Appele a chaque changement de vie (degats ou soin). Delta est negatif pour des degats. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnenemyHealthChanged, float, NewHealth, float, MaxHealth, float, Delta);

/** Appele une seule fois, quand l'enemi meurt. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnenemyDied, ABaseenemy*, enemy, AActor*, Killer);

/**
 * Classe de base de tous les enemis (parent de BP_Baseenemy).
 * Gere la vie, les degats (via TakeDamage / Apply Damage) et la mort.
 */
UCLASS(Blueprintable)
class UNITED_HARVEST_API ABaseenemy : public APawn
{
	GENERATED_BODY()

public:
	ABaseenemy();

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	/** Rend de la vie, sans depasser MaxHealth. Retourne la vie reellement rendue. */
	UFUNCTION(BlueprintCallable, Category = "enemy|Combat")
	float Heal(float Amount);

	UFUNCTION(BlueprintPure, Category = "enemy|Stats")
	bool IsDead() const { return bIsDead; }

	/** Vie actuelle entre 0 et 1. */
	UFUNCTION(BlueprintPure, Category = "enemy|Stats")
	float GetHealthPercent() const;

	UPROPERTY(BlueprintAssignable, Category = "enemy|Events")
	FOnenemyHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "enemy|Events")
	FOnenemyDied OnDied;

protected:
	virtual void PostInitializeComponents() override;

	/** Declenche la mort (une seule fois). */
	virtual void Die(AActor* Killer);

	/** A surcharger dans le Blueprint : animation de mort, loot, desactiver l'IA... */
	UFUNCTION(BlueprintNativeEvent, Category = "enemy|Combat")
	void OnDeath(AActor* Killer);
	virtual void OnDeath_Implementation(AActor* Killer);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "enemy|Stats", meta = (ClampMin = "1.0"))
	float MaxHealth = 100.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "enemy|Stats")
	float CurrentHealth = 0.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "enemy|Stats")
	bool bIsDead = false;

	/** Degats infliges par une attaque de cet enemi. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "enemy|Combat", meta = (ClampMin = "0.0"))
	float AttackDamage = 10.f;

	/** Delai avant destruction du corps apres la mort, en secondes. 0 = jamais detruit. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "enemy|Combat", meta = (ClampMin = "0.0"))
	float DeathLifeSpan = 5.f;
};
