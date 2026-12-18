// Systeme de sauvegarde : module "Player" (position et orientation du joueur).

#pragma once

#include "CoreMinimal.h"
#include "Save/SaveModule.h"
#include "PlayerSaveModule.generated.h"

/** Sauvegarde ou se trouve le joueur 0 et dans quelle direction il regarde. */
UCLASS(meta = (DisplayName = "Player Save Module"))
class UNITED_HARVEST_API UPlayerSaveModule : public USaveModule
{
	GENERATED_BODY()

public:
	UPlayerSaveModule();

protected:
	virtual void Gather_Implementation() override;
	virtual void Apply_Implementation() override;

	/** Faux si aucun pion n'existait au moment de la sauvegarde (menu principal...). */
	UPROPERTY(SaveGame)
	bool bHasPawn = false;

	UPROPERTY(SaveGame)
	FVector PawnLocation = FVector::ZeroVector;

	UPROPERTY(SaveGame)
	FRotator PawnRotation = FRotator::ZeroRotator;

	/** Orientation de la camera (rotation du controller). */
	UPROPERTY(SaveGame)
	FRotator ControlRotation = FRotator::ZeroRotator;
};
