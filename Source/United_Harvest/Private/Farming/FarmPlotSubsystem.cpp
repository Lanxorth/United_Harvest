// Systeme d'agriculture : registre des champs laboures, par case de grille.

#include "Farming/FarmPlotSubsystem.h"
#include "Farming/TilledSoilActor.h"

FIntPoint UFarmPlotSubsystem::WorldToCell(const FVector& WorldLocation) const
{
	// Meme calcul que BP_InteractChecker : Round(X / GridSize).
	return FIntPoint(
		FMath::RoundToInt(WorldLocation.X / GridSize),
		FMath::RoundToInt(WorldLocation.Y / GridSize));
}

FVector UFarmPlotSubsystem::CellToWorld(const FIntPoint& Cell) const
{
	return FVector(Cell.X * GridSize, Cell.Y * GridSize, 0.f);
}

ATilledSoilActor* UFarmPlotSubsystem::FindSoilAtCell(const FIntPoint& Cell) const
{
	if (const TWeakObjectPtr<ATilledSoilActor>* Found = SoilByCell.Find(Cell))
	{
		return Found->Get();
	}
	return nullptr;
}

ATilledSoilActor* UFarmPlotSubsystem::FindSoilAtLocation(const FVector& WorldLocation) const
{
	return FindSoilAtCell(WorldToCell(WorldLocation));
}

bool UFarmPlotSubsystem::RegisterSoil(ATilledSoilActor* Soil)
{
	if (!Soil)
	{
		return false;
	}

	const FIntPoint Cell = WorldToCell(Soil->GetActorLocation());
	ATilledSoilActor* Existing = FindSoilAtCell(Cell);
	if (Existing && Existing != Soil)
	{
		return false;
	}

	SoilByCell.Add(Cell, Soil);
	return true;
}

void UFarmPlotSubsystem::UnregisterSoil(ATilledSoilActor* Soil)
{
	if (!Soil)
	{
		return;
	}

	const FIntPoint Cell = WorldToCell(Soil->GetActorLocation());
	if (FindSoilAtCell(Cell) == Soil)
	{
		SoilByCell.Remove(Cell);
	}
}
