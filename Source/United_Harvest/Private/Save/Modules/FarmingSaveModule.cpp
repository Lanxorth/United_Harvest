// Systeme de sauvegarde : module "Farming".

#include "Save/Modules/FarmingSaveModule.h"
#include "Farming/CropActor.h"
#include "Farming/CropDataAsset.h"
#include "Farming/TilledSoilActor.h"
#include "Engine/World.h"
#include "EngineUtils.h"

UFarmingSaveModule::UFarmingSaveModule()
{
	ModuleID = TEXT("Farming");
}

void UFarmingSaveModule::Gather_Implementation()
{
	Plots.Reset();
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	for (TActorIterator<ATilledSoilActor> It(World); It; ++It)
	{
		const ATilledSoilActor* Soil = *It;
		if (!IsValid(Soil))
		{
			continue;
		}

		FSavedFarmPlot& Plot = Plots.AddDefaulted_GetRef();
		Plot.SoilClassPath = Soil->GetClass()->GetPathName();
		Plot.SoilTransform = Soil->GetActorTransform();

		if (const ACropActor* Crop = Soil->GetCrop())
		{
			if (const UCropDataAsset* CropData = Crop->GetCropData())
			{
				Plot.CropDataPath = CropData->GetPathName();
				Plot.CropStage = Crop->GetCurrentStage();
			}
		}
	}
}

void UFarmingSaveModule::Apply_Implementation()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// 1. On retire les champs actuels (leur EndPlay les desinscrit de la grille et detruit leur plante).
	TArray<ATilledSoilActor*> ExistingSoils;
	for (TActorIterator<ATilledSoilActor> It(World); It; ++It)
	{
		ExistingSoils.Add(*It);
	}
	for (ATilledSoilActor* Soil : ExistingSoils)
	{
		Soil->Destroy();
	}

	// 2. On recree ceux de la sauvegarde (leur BeginPlay les inscrit dans la grille).
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	for (const FSavedFarmPlot& Plot : Plots)
	{
		UClass* SoilClass = LoadClass<ATilledSoilActor>(nullptr, *Plot.SoilClassPath);
		if (!SoilClass)
		{
			SoilClass = ATilledSoilActor::StaticClass();
		}

		ATilledSoilActor* Soil = World->SpawnActor<ATilledSoilActor>(SoilClass, Plot.SoilTransform, SpawnParams);
		if (!Soil || Plot.CropDataPath.IsEmpty())
		{
			continue;
		}

		UCropDataAsset* CropData = LoadObject<UCropDataAsset>(nullptr, *Plot.CropDataPath);
		if (CropData && Soil->PlantCrop(CropData))
		{
			Soil->GetCrop()->SetStage(Plot.CropStage);
		}
	}
}
