// Systeme d'agriculture : une case de champ laboure.

#include "Farming/TilledSoilActor.h"
#include "Farming/CropActor.h"
#include "Farming/CropDataAsset.h"
#include "Farming/FarmPlotSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"

ATilledSoilActor::ATilledSoilActor()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	SoilMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SoilMesh"));
	SoilMesh->SetupAttachment(Root);
	// Pas de collision : le joueur marche dessus, et le registre de la grille suffit pour le retrouver.
	SoilMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ATilledSoilActor::BeginPlay()
{
	Super::BeginPlay();

	if (UFarmPlotSubsystem* Plots = GetWorld()->GetSubsystem<UFarmPlotSubsystem>())
	{
		if (!Plots->RegisterSoil(this))
		{
			// Il y a deja un champ sur cette case : on ne garde pas de doublon.
			Destroy();
		}
	}
}

void ATilledSoilActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		if (UFarmPlotSubsystem* Plots = World->GetSubsystem<UFarmPlotSubsystem>())
		{
			Plots->UnregisterSoil(this);
		}
	}
	// Champ detruit en jeu : la plante part avec lui. (A la fermeture du niveau, Unreal s'en charge.)
	if (EndPlayReason == EEndPlayReason::Destroyed)
	{
		ClearCrop();
	}
	Super::EndPlay(EndPlayReason);
}

bool ATilledSoilActor::CanPlant() const
{
	return Crop == nullptr;
}

bool ATilledSoilActor::PlantCrop(UCropDataAsset* CropData)
{
	if (!CanPlant() || !CropData || CropData->Stages.Num() == 0)
	{
		return false;
	}

	const TSubclassOf<ACropActor> CropClass = CropData->CropActorClass ? CropData->CropActorClass : TSubclassOf<ACropActor>(ACropActor::StaticClass());

	const FTransform SpawnTransform(GetActorRotation(), GetActorLocation() + FVector(0.f, 0.f, CropZOffset));
	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ACropActor* NewCrop = GetWorld()->SpawnActor<ACropActor>(CropClass, SpawnTransform, Params);
	if (!NewCrop)
	{
		return false;
	}

	NewCrop->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
	NewCrop->InitCrop(CropData);
	Crop = NewCrop;

	OnCropPlanted(NewCrop);
	return true;
}

void ATilledSoilActor::ClearCrop()
{
	if (Crop)
	{
		Crop->Destroy();
		Crop = nullptr;
	}
}
