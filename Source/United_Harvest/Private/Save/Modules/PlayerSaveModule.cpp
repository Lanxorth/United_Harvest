// Systeme de sauvegarde : module "Player".

#include "Save/Modules/PlayerSaveModule.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Kismet/GameplayStatics.h"

UPlayerSaveModule::UPlayerSaveModule()
{
	ModuleID = TEXT("Player");
}

void UPlayerSaveModule::Gather_Implementation()
{
	const APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	bHasPawn = Pawn != nullptr;
	if (!Pawn)
	{
		return;
	}

	PawnLocation = Pawn->GetActorLocation();
	PawnRotation = Pawn->GetActorRotation();
	if (const AController* Controller = Pawn->GetController())
	{
		ControlRotation = Controller->GetControlRotation();
	}
}

void UPlayerSaveModule::Apply_Implementation()
{
	APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!bHasPawn || !Pawn)
	{
		return;
	}

	// Teleportation : pas de balayage de collision, la physique ne "traine" pas le pion.
	Pawn->SetActorLocationAndRotation(PawnLocation, PawnRotation, false, nullptr, ETeleportType::TeleportPhysics);

	// Coupe l'elan qu'avait le personnage avant le chargement.
	if (const ACharacter* Character = Cast<ACharacter>(Pawn))
	{
		Character->GetCharacterMovement()->StopMovementImmediately();
	}

	if (AController* Controller = Pawn->GetController())
	{
		Controller->SetControlRotation(ControlRotation);
	}
}
