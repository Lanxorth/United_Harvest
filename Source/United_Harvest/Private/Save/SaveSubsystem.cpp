// Systeme de sauvegarde : point d'entree (sauvegarder, charger, lister les emplacements).

#include "Save/SaveSubsystem.h"
#include "Save/SaveModule.h"
#include "Save/SaveSerializer.h"
#include "Save/SaveSettings.h"
#include "Save/UHSaveGame.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "UObject/UObjectGlobals.h"

DEFINE_LOG_CATEGORY_STATIC(LogUHSave, Log, All);

namespace
{
	/** Index utilisateur de UGameplayStatics (jeu solo : toujours 0). */
	constexpr int32 UserIndex = 0;
}

void USaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	SessionStartTime = FPlatformTime::Seconds();
	PostLoadMapHandle = FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &USaveSubsystem::HandlePostLoadMap);
}

void USaveSubsystem::Deinitialize()
{
	FCoreUObjectDelegates::PostLoadMapWithWorld.Remove(PostLoadMapHandle);
	PendingLoad = nullptr;
	Super::Deinitialize();
}

// ---------------------------------------------------------------------------
// Sauvegarder
// ---------------------------------------------------------------------------

bool USaveSubsystem::SaveToSlot(const FString& SlotName)
{
	UWorld* World = GetGameWorld();
	if (!World || SlotName.IsEmpty() || IsLoadPending())
	{
		UE_LOG(LogUHSave, Warning, TEXT("Sauvegarde impossible dans '%s' (pas de monde, nom vide ou chargement en cours)."), *SlotName);
		OnSaveFinished.Broadcast(SlotName, false);
		return false;
	}

	UUHSaveGame* Save = Cast<UUHSaveGame>(UGameplayStatics::CreateSaveGameObject(UUHSaveGame::StaticClass()));

	// 1. En-tete
	Save->Info.SlotName = SlotName;
	Save->Info.SaveDate = FDateTime::Now();
	Save->Info.PlayTimeSeconds = GetPlayTimeSeconds();
	Save->Info.LevelName = UGameplayStatics::GetCurrentLevelName(World, /*bRemovePrefixString*/ true);
	Save->Info.FormatVersion = UHSave::FormatVersion;

	// 2. Une boite par module
	for (USaveModule* Module : CreateModules())
	{
		Module->Gather();

		FSaveModuleRecord& Record = Save->Modules.Add(Module->GetModuleID());
		Record.ModuleVersion = Module->GetModuleVersion();
		UHSaveSerializer::WriteSaveGameProperties(Module, Record.Data);
	}

	// 3. Ecriture du fichier (Saved/SaveGames/<SlotName>.sav)
	const bool bSuccess = UGameplayStatics::SaveGameToSlot(Save, SlotName, UserIndex);
	UE_LOG(LogUHSave, Log, TEXT("Sauvegarde '%s' : %s (%d modules)."), *SlotName, bSuccess ? TEXT("OK") : TEXT("ECHEC"), Save->Modules.Num());

	OnSaveFinished.Broadcast(SlotName, bSuccess);
	return bSuccess;
}

bool USaveSubsystem::AutoSave()
{
	return SaveToSlot(GetAutoSaveSlotName());
}

// ---------------------------------------------------------------------------
// Charger
// ---------------------------------------------------------------------------

bool USaveSubsystem::LoadFromSlot(const FString& SlotName)
{
	if (IsLoadPending())
	{
		return false;
	}

	UUHSaveGame* Save = Cast<UUHSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	if (!Save)
	{
		UE_LOG(LogUHSave, Warning, TEXT("Chargement : '%s' introuvable ou illisible."), *SlotName);
		OnLoadFinished.Broadcast(SlotName, false);
		return false;
	}

	if (Save->Info.FormatVersion > UHSave::FormatVersion)
	{
		UE_LOG(LogUHSave, Warning, TEXT("Chargement : '%s' vient d'une version plus recente du jeu."), *SlotName);
		OnLoadFinished.Broadcast(SlotName, false);
		return false;
	}

	UWorld* World = GetGameWorld();
	const FString CurrentLevel = World ? UGameplayStatics::GetCurrentLevelName(World, true) : FString();
	const USaveSettings* Settings = GetDefault<USaveSettings>();

	// Autre niveau : on l'ouvre, et on appliquera une fois qu'il est charge (HandlePostLoadMap).
	if (World && Settings->bOpenSavedLevel && !Save->Info.LevelName.IsEmpty() && Save->Info.LevelName != CurrentLevel)
	{
		PendingLoad = Save;
		PendingSlotName = SlotName;
		UGameplayStatics::OpenLevel(World, FName(*Save->Info.LevelName));
		return true;
	}

	ApplySave(Save, SlotName);
	return true;
}

void USaveSubsystem::ApplySave(UUHSaveGame* Save, const FString& SlotName)
{
	for (USaveModule* Module : CreateModules())
	{
		const FSaveModuleRecord* Record = Save->Modules.Find(Module->GetModuleID());
		if (!Record)
		{
			// Module ajoute apres cette sauvegarde : on laisse le jeu tel quel pour ce systeme.
			continue;
		}

		if (UHSaveSerializer::ReadSaveGameProperties(Module, Record->Data))
		{
			Module->SetLoadedVersion(Record->ModuleVersion);
			Module->Apply();
		}
		else
		{
			UE_LOG(LogUHSave, Warning, TEXT("Chargement : donnees illisibles pour le module '%s'."), *Module->GetModuleID().ToString());
		}
	}

	PlayTimeBase = Save->Info.PlayTimeSeconds;
	SessionStartTime = FPlatformTime::Seconds();

	UE_LOG(LogUHSave, Log, TEXT("Chargement '%s' : OK."), *SlotName);
	OnLoadFinished.Broadcast(SlotName, true);
}

void USaveSubsystem::HandlePostLoadMap(UWorld* LoadedWorld)
{
	if (!PendingLoad || !LoadedWorld || LoadedWorld->GetGameInstance() != GetGameInstance())
	{
		return;
	}
	// On attend une frame : le pion du joueur et ses composants ont alors fini leur BeginPlay.
	LoadedWorld->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &USaveSubsystem::ApplyPendingLoad));
}

void USaveSubsystem::ApplyPendingLoad()
{
	UUHSaveGame* Save = PendingLoad;
	const FString SlotName = PendingSlotName;
	PendingLoad = nullptr;
	PendingSlotName.Reset();

	if (Save)
	{
		ApplySave(Save, SlotName);
	}
}

// ---------------------------------------------------------------------------
// Emplacements
// ---------------------------------------------------------------------------

bool USaveSubsystem::DoesSaveExist(const FString& SlotName) const
{
	return UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex);
}

bool USaveSubsystem::DeleteSave(const FString& SlotName)
{
	return UGameplayStatics::DeleteGameInSlot(SlotName, UserIndex);
}

FString USaveSubsystem::GetSlotName(int32 SlotIndex) const
{
	return GetDefault<USaveSettings>()->SlotPrefix + FString::FromInt(SlotIndex);
}

int32 USaveSubsystem::GetNumSlots() const
{
	return GetDefault<USaveSettings>()->NumSlots;
}

FString USaveSubsystem::GetAutoSaveSlotName() const
{
	return GetDefault<USaveSettings>()->AutoSaveSlotName;
}

bool USaveSubsystem::GetSlotInfo(const FString& SlotName, FSaveSlotInfo& OutInfo) const
{
	if (!DoesSaveExist(SlotName))
	{
		return false;
	}
	if (const UUHSaveGame* Save = Cast<UUHSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex)))
	{
		OutInfo = Save->Info;
		return true;
	}
	return false;
}

// ---------------------------------------------------------------------------
// Temps de jeu
// ---------------------------------------------------------------------------

float USaveSubsystem::GetPlayTimeSeconds() const
{
	return static_cast<float>(PlayTimeBase + (FPlatformTime::Seconds() - SessionStartTime));
}

void USaveSubsystem::ResetPlayTime()
{
	PlayTimeBase = 0.0;
	SessionStartTime = FPlatformTime::Seconds();
}

// ---------------------------------------------------------------------------
// Interne
// ---------------------------------------------------------------------------

TArray<USaveModule*> USaveSubsystem::CreateModules()
{
	TArray<USaveModule*> Result;
	for (const TSoftClassPtr<USaveModule>& ModuleClass : GetDefault<USaveSettings>()->Modules)
	{
		UClass* Class = ModuleClass.LoadSynchronous();
		if (!Class || Class->HasAnyClassFlags(CLASS_Abstract))
		{
			UE_LOG(LogUHSave, Warning, TEXT("Module de sauvegarde invalide : %s"), *ModuleClass.ToString());
			continue;
		}
		// Outer = ce subsystem : le module retrouve ainsi la GameInstance et le monde.
		Result.Add(NewObject<USaveModule>(this, Class));
	}
	return Result;
}

UWorld* USaveSubsystem::GetGameWorld() const
{
	const UGameInstance* GameInstance = GetGameInstance();
	return GameInstance ? GameInstance->GetWorld() : nullptr;
}
