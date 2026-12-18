// Systeme d'agriculture : composant a ajouter sur le joueur.

#include "Farming/FarmingComponent.h"
#include "Farming/CropDataAsset.h"
#include "Farming/FarmPlotSubsystem.h"
#include "Farming/TilledSoilActor.h"
#include "CollisionQueryParams.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"

UFarmingComponent::UFarmingComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UFarmingComponent::BeginPlay()
{
	Super::BeginPlay();

	// Le registre de la grille utilise la meme taille de case que ce composant.
	if (UFarmPlotSubsystem* Plots = GetWorld()->GetSubsystem<UFarmPlotSubsystem>())
	{
		Plots->GridSize = GridSize;
	}
}

EFarmingResult UFarmingComponent::UseFarmingItem(TSubclassOf<AActor> HeldItemClass, FVector TargetLocation)
{
	if (!HeldItemClass)
	{
		return EFarmingResult::NotFarmingItem;
	}

	if (IsTillingTool(HeldItemClass))
	{
		return TryTill(TargetLocation);
	}

	if (UCropDataAsset* Crop = FindCropForSeed(HeldItemClass))
	{
		return TryPlant(Crop, TargetLocation);
	}

	return EFarmingResult::NotFarmingItem;
}

EFarmingResult UFarmingComponent::TryTill(FVector TargetLocation)
{
	UFarmPlotSubsystem* Plots = GetWorld()->GetSubsystem<UFarmPlotSubsystem>();
	if (!Plots || !TilledSoilClass)
	{
		return EFarmingResult::Failed;
	}

	// 1. La case est-elle deja labouree ?
	const FIntPoint Cell = Plots->WorldToCell(TargetLocation);
	if (Plots->FindSoilAtCell(Cell))
	{
		return EFarmingResult::Failed;
	}

	// 2. Y a-t-il un sol assez plat sous la case ?
	FVector CellCenter = Plots->CellToWorld(Cell);
	CellCenter.Z = TargetLocation.Z;
	FVector GroundLocation;
	if (!FindGround(CellCenter, GroundLocation))
	{
		return EFarmingResult::Failed;
	}

	// 3. La case est-elle libre (pas d'arbre, de caisse...) ?
	if (bCheckObstacles && IsCellObstructed(GroundLocation))
	{
		return EFarmingResult::Failed;
	}

	// 4. On fait apparaitre le champ. Il s'enregistre lui-meme dans le registre (BeginPlay).
	FActorSpawnParameters Params;
	Params.Owner = GetOwner();
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ATilledSoilActor* Soil = GetWorld()->SpawnActor<ATilledSoilActor>(TilledSoilClass, FTransform(GroundLocation), Params);
	if (!IsValid(Soil))
	{
		return EFarmingResult::Failed;
	}

	OnSoilTilled.Broadcast(Soil);
	return EFarmingResult::Tilled;
}

EFarmingResult UFarmingComponent::TryPlant(UCropDataAsset* CropData, FVector TargetLocation)
{
	UFarmPlotSubsystem* Plots = GetWorld()->GetSubsystem<UFarmPlotSubsystem>();
	if (!Plots || !CropData)
	{
		return EFarmingResult::Failed;
	}

	ATilledSoilActor* Soil = Plots->FindSoilAtLocation(TargetLocation);
	if (!Soil || !Soil->PlantCrop(CropData))
	{
		// Pas de champ laboure ici, ou il y a deja une plante.
		return EFarmingResult::Failed;
	}

	OnSeedPlanted.Broadcast(Soil, CropData);
	return EFarmingResult::Planted;
}

bool UFarmingComponent::IsTillingTool(TSubclassOf<AActor> ItemClass) const
{
	if (!ItemClass)
	{
		return false;
	}
	for (const TSubclassOf<AActor>& ToolClass : TillingToolClasses)
	{
		if (ToolClass && ItemClass->IsChildOf(ToolClass))
		{
			return true;
		}
	}
	return false;
}

UCropDataAsset* UFarmingComponent::FindCropForSeed(TSubclassOf<AActor> ItemClass) const
{
	if (!ItemClass)
	{
		return nullptr;
	}
	for (UCropDataAsset* Crop : KnownCrops)
	{
		if (Crop && Crop->SeedItemClass && ItemClass->IsChildOf(Crop->SeedItemClass))
		{
			return Crop;
		}
	}
	return nullptr;
}

bool UFarmingComponent::FindGround(const FVector& CellCenter, FVector& OutGroundLocation) const
{
	const FVector Start = CellCenter + FVector(0.f, 0.f, 150.f);
	const FVector End = CellCenter - FVector(0.f, 0.f, 300.f);

	FCollisionQueryParams Params(SCENE_QUERY_STAT(FarmingGroundTrace), false);
	TArray<AActor*> Ignored;
	CollectIgnoredActors(Ignored);
	Params.AddIgnoredActors(Ignored);

	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByObjectType(Hit, Start, End, FCollisionObjectQueryParams(ECC_WorldStatic), Params);

	if (bDrawDebug)
	{
		DrawDebugLine(GetWorld(), Start, bHit ? Hit.ImpactPoint : End, bHit ? FColor::Green : FColor::Red, false, 2.f);
	}

	if (!bHit)
	{
		return false;
	}

	// Sol trop en pente ?
	const float MinNormalZ = FMath::Cos(FMath::DegreesToRadians(MaxSlopeDegrees));
	if (Hit.ImpactNormal.Z < MinNormalZ)
	{
		return false;
	}

	OutGroundLocation = Hit.ImpactPoint;
	return true;
}

bool UFarmingComponent::IsCellObstructed(const FVector& GroundLocation) const
{
	// Boite un peu plus petite que la case, posee juste au-dessus du sol pour ne pas toucher le sol lui-meme.
	const FVector HalfExtent(GridSize * 0.4f, GridSize * 0.4f, 40.f);
	const FVector Center = GroundLocation + FVector(0.f, 0.f, HalfExtent.Z + 15.f);

	FCollisionObjectQueryParams ObjectTypes;
	ObjectTypes.AddObjectTypesToQuery(ECC_WorldStatic);
	ObjectTypes.AddObjectTypesToQuery(ECC_WorldDynamic);
	ObjectTypes.AddObjectTypesToQuery(ECC_PhysicsBody);

	FCollisionQueryParams Params(SCENE_QUERY_STAT(FarmingObstacleCheck), false);
	TArray<AActor*> Ignored;
	CollectIgnoredActors(Ignored);
	Params.AddIgnoredActors(Ignored);

	const bool bBlocked = GetWorld()->OverlapAnyTestByObjectType(Center, FQuat::Identity, ObjectTypes, FCollisionShape::MakeBox(HalfExtent), Params);

	if (bDrawDebug)
	{
		DrawDebugBox(GetWorld(), Center, HalfExtent, bBlocked ? FColor::Red : FColor::Green, false, 2.f);
	}
	return bBlocked;
}

void UFarmingComponent::CollectIgnoredActors(TArray<AActor*>& OutActors) const
{
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}
	// Le joueur, l'outil en main et le BP_InteractChecker (tous attaches au joueur).
	OutActors.Add(Owner);
	Owner->GetAttachedActors(OutActors, false, true);
}
