// Systeme de sauvegarde : classe de base d'un module.

#include "Save/SaveModule.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

UWorld* USaveModule::GetWorld() const
{
	// Le CDO doit renvoyer nullptr : c'est ce qui indique a l'editeur Blueprint que la classe a un monde.
	if (HasAnyFlags(RF_ClassDefaultObject))
	{
		return nullptr;
	}
	if (const UGameInstance* GameInstance = GetOwningGameInstance())
	{
		return GameInstance->GetWorld();
	}
	return nullptr;
}

FName USaveModule::GetModuleID() const
{
	return ModuleID.IsNone() ? GetClass()->GetFName() : ModuleID;
}

UGameInstance* USaveModule::GetOwningGameInstance() const
{
	// Les modules sont crees par USaveSubsystem, dont l'Outer est la GameInstance.
	return GetTypedOuter<UGameInstance>();
}

void USaveModule::Gather_Implementation()
{
}

void USaveModule::Apply_Implementation()
{
}
