// Statistiques : points de vie entiers.

#include "Stats/HealthComponent.h"
#include "Stats/StatsMath.h"
#include "GameFramework/Actor.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;

	if (bListenToEngineDamage)
	{
		if (AActor* Owner = GetOwner())
		{
			Owner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::HandleTakeAnyDamage);
		}
	}
}

void UHealthComponent::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	// Seul endroit ou un float de degats devient un entier.
	ApplyDamage(UStatsMath::ToStatAmount(Damage), DamageCauser);
}

int32 UHealthComponent::ApplyDamage(int32 Amount, AActor* DamageCauser)
{
	if (Amount <= 0 || CurrentHealth <= 0)
	{
		return 0;
	}

	const int32 Removed = -SetHealth(CurrentHealth - Amount);

	if (CurrentHealth <= 0 && !bDepletedBroadcast)
	{
		bDepletedBroadcast = true;
		OnHealthDepleted.Broadcast(DamageCauser);
	}
	return Removed;
}

int32 UHealthComponent::Heal(int32 Amount)
{
	if (Amount <= 0 || CurrentHealth <= 0)
	{
		return 0;
	}
	return SetHealth(CurrentHealth + Amount);
}

void UHealthComponent::ResetToMax()
{
	bDepletedBroadcast = false;
	SetHealth(MaxHealth);
}

float UHealthComponent::GetHealthPercent() const
{
	return MaxHealth > 0 ? static_cast<float>(CurrentHealth) / static_cast<float>(MaxHealth) : 0.f;
}

int32 UHealthComponent::SetHealth(int32 NewHealth)
{
	const int32 Old = CurrentHealth;
	CurrentHealth = FMath::Clamp(NewHealth, 0, MaxHealth);
	const int32 Delta = CurrentHealth - Old;
	if (Delta != 0)
	{
		OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, Delta);
	}
	return Delta;
}
