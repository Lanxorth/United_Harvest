// Fill out your copyright notice in the Description page of Project Settings.

#include "Ennemies/BaseEnnemy.h"
#include "Engine/DamageEvents.h"

ABaseEnnemy::ABaseEnnemy()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ABaseEnnemy::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// Ici plutot que dans BeginPlay : le Blueprint peut surcharger BeginPlay sans appeler le parent.
	CurrentHealth = MaxHealth;
	bIsDead = false;
}

float ABaseEnnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (bIsDead)
	{
		return 0.f;
	}

	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (ActualDamage <= 0.f)
	{
		return 0.f;
	}

	const float OldHealth = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth - ActualDamage, 0.f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, CurrentHealth - OldHealth);

	if (CurrentHealth <= 0.f)
	{
		Die(DamageCauser);
	}

	return ActualDamage;
}

float ABaseEnnemy::Heal(float Amount)
{
	if (bIsDead || Amount <= 0.f)
	{
		return 0.f;
	}

	const float OldHealth = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.f, MaxHealth);

	const float Healed = CurrentHealth - OldHealth;
	if (Healed > 0.f)
	{
		OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, Healed);
	}
	return Healed;
}

float ABaseEnnemy::GetHealthPercent() const
{
	return MaxHealth > 0.f ? CurrentHealth / MaxHealth : 0.f;
}

void ABaseEnnemy::Die(AActor* Killer)
{
	if (bIsDead)
	{
		return;
	}

	bIsDead = true;
	OnDied.Broadcast(this, Killer);
	OnDeath(Killer);
}

void ABaseEnnemy::OnDeath_Implementation(AActor* Killer)
{
	if (DeathLifeSpan > 0.f)
	{
		SetLifeSpan(DeathLifeSpan);
	}
}
