// Systeme de sauvegarde : module "Inventory".

#include "Save/Modules/InventorySaveModule.h"
#include "Save/SaveSerializer.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Controller.h"
#include "Kismet/GameplayStatics.h"

UInventorySaveModule::UInventorySaveModule()
{
	ModuleID = TEXT("Inventory");
	InventoryComponentClass = TSoftClassPtr<UActorComponent>(FSoftObjectPath(TEXT("/Game/UnitedHarvest/Inventory/C_Inventory.C_Inventory_C")));
}

UActorComponent* UInventorySaveModule::FindInventoryComponent() const
{
	UClass* ComponentClass = InventoryComponentClass.LoadSynchronous();
	const APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!ComponentClass || !Pawn)
	{
		return nullptr;
	}

	if (UActorComponent* Component = Pawn->FindComponentByClass(ComponentClass))
	{
		return Component;
	}
	if (const AController* Controller = Pawn->GetController())
	{
		return Controller->FindComponentByClass(ComponentClass);
	}
	return nullptr;
}

void UInventorySaveModule::Gather_Implementation()
{
	UActorComponent* Inventory = FindInventoryComponent();
	bHasData = Inventory && UHSaveSerializer::WriteProperty(Inventory, InventoryPropertyName, InventoryData);
}

void UInventorySaveModule::Apply_Implementation()
{
	if (!bHasData)
	{
		return;
	}
	if (UActorComponent* Inventory = FindInventoryComponent())
	{
		UHSaveSerializer::ReadProperty(Inventory, InventoryPropertyName, InventoryData);
	}
}
