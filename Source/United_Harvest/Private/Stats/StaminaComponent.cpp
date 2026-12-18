// Statistiques : stamina entiere.

#include "Stats/StaminaComponent.h"

UStaminaComponent::UStaminaComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UStaminaComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentStamina = MaxStamina;
}

bool UStaminaComponent::TryConsume(int32 Cost)
{
	if (Cost <= 0)
	{
		return true;
	}
	if (CurrentStamina < Cost)
	{
		return false;
	}
	SetStamina(CurrentStamina - Cost);
	return true;
}

int32 UStaminaComponent::Restore(int32 Amount)
{
	if (Amount <= 0)
	{
		return 0;
	}
	return SetStamina(CurrentStamina + Amount);
}

void UStaminaComponent::ResetToMax()
{
	SetStamina(MaxStamina);
}

float UStaminaComponent::GetStaminaPercent() const
{
	return MaxStamina > 0 ? static_cast<float>(CurrentStamina) / static_cast<float>(MaxStamina) : 0.f;
}

int32 UStaminaComponent::SetStamina(int32 NewStamina)
{
	const int32 Old = CurrentStamina;
	CurrentStamina = FMath::Clamp(NewStamina, 0, MaxStamina);
	const int32 Delta = CurrentStamina - Old;
	if (Delta != 0)
	{
		OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina, Delta);
	}
	return Delta;
}
