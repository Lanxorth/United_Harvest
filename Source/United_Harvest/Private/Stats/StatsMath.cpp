// Statistiques : regles de conversion float -> entier.

#include "Stats/StatsMath.h"

int32 UStatsMath::ToStatAmount(float Amount)
{
	if (Amount <= 0.f)
	{
		return 0;
	}
	return FMath::Max(1, FMath::RoundToInt(Amount));
}
