// Systeme d'agriculture : une plante qui pousse dans un champ.

#include "Farming/CropActor.h"
#include "Farming/CropDataAsset.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"

ACropActor::ACropActor()
{
	PrimaryActorTick.bCanEverTick = false;

	CropMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CropMesh"));
	SetRootComponent(CropMesh);
	// Le joueur doit pouvoir traverser les plantes.
	CropMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ACropActor::InitCrop(UCropDataAsset* InCropData)
{
	CropData = InCropData;
	SetStage(0);
}

void ACropActor::SetStage(int32 NewStage)
{
	if (!CropData || CropData->Stages.Num() == 0)
	{
		return;
	}

	CurrentStage = FMath::Clamp(NewStage, 0, CropData->Stages.Num() - 1);
	CropMesh->SetStaticMesh(CropData->Stages[CurrentStage].Mesh);

	OnStageVisualChanged(CurrentStage);
	OnStageChanged.Broadcast(this, CurrentStage);

	if (IsMature())
	{
		GetWorldTimerManager().ClearTimer(GrowthTimer);
		OnMatured.Broadcast(this);
	}
	else
	{
		ScheduleNextStage();
	}
}

bool ACropActor::IsMature() const
{
	return CropData && CropData->Stages.Num() > 0 && CurrentStage >= CropData->Stages.Num() - 1;
}

void ACropActor::ScheduleNextStage()
{
	const float Duration = CropData->Stages[CurrentStage].DurationSeconds;
	if (Duration <= 0.f)
	{
		// Duree nulle : on passe au stade suivant a la frame suivante.
		GetWorldTimerManager().SetTimerForNextTick(this, &ACropActor::AdvanceStage);
		return;
	}
	GetWorldTimerManager().SetTimer(GrowthTimer, this, &ACropActor::AdvanceStage, Duration, false);
}

void ACropActor::AdvanceStage()
{
	SetStage(CurrentStage + 1);
}

void ACropActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(GrowthTimer);
	Super::EndPlay(EndPlayReason);
}
