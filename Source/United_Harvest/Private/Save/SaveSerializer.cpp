// Systeme de sauvegarde : transforme des variables en octets et inversement.

#include "Save/SaveSerializer.h"
#include "Serialization/MemoryWriter.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/ObjectAndNameAsStringProxyArchive.h"
#include "Serialization/StructuredArchiveAdapters.h"
#include "UObject/UnrealType.h"

namespace UHSaveSerializer
{
	void WriteSaveGameProperties(UObject* Object, TArray<uint8>& OutData)
	{
		OutData.Reset();
		if (!Object)
		{
			return;
		}

		FMemoryWriter Writer(OutData, /*bIsPersistent*/ true);
		// Le proxy ecrit les objets et les FName sous forme de texte : le fichier reste valable d'une session a l'autre.
		FObjectAndNameAsStringProxyArchive Ar(Writer, /*bInLoadIfFindFails*/ false);
		// Filtre : seules les variables cochees SaveGame sont ecrites.
		Ar.ArIsSaveGame = true;
		Object->SerializeScriptProperties(Ar);
	}

	bool ReadSaveGameProperties(UObject* Object, const TArray<uint8>& Data)
	{
		if (!Object || Data.Num() == 0)
		{
			return false;
		}

		FMemoryReader Reader(Data, /*bIsPersistent*/ true);
		// bInLoadIfFindFails = true : charge l'asset reference s'il n'est pas encore en memoire.
		FObjectAndNameAsStringProxyArchive Ar(Reader, /*bInLoadIfFindFails*/ true);
		Ar.ArIsSaveGame = true;
		Object->SerializeScriptProperties(Ar);
		return !Ar.IsError();
	}

	bool WriteProperty(UObject* Owner, FName PropertyName, TArray<uint8>& OutData)
	{
		OutData.Reset();
		FProperty* Property = Owner ? Owner->GetClass()->FindPropertyByName(PropertyName) : nullptr;
		if (!Property)
		{
			return false;
		}

		FMemoryWriter Writer(OutData, true);
		FObjectAndNameAsStringProxyArchive Ar(Writer, false);
		// Pas de filtre SaveGame ici : on veut toute la valeur, champs de structure compris.
		FStructuredArchiveFromArchive Adapter(Ar);
		Property->SerializeItem(Adapter.GetSlot(), Property->ContainerPtrToValuePtr<void>(Owner), nullptr);
		return true;
	}

	bool ReadProperty(UObject* Owner, FName PropertyName, const TArray<uint8>& Data)
	{
		FProperty* Property = Owner ? Owner->GetClass()->FindPropertyByName(PropertyName) : nullptr;
		if (!Property || Data.Num() == 0)
		{
			return false;
		}

		FMemoryReader Reader(Data, true);
		FObjectAndNameAsStringProxyArchive Ar(Reader, true);
		FStructuredArchiveFromArchive Adapter(Ar);
		Property->SerializeItem(Adapter.GetSlot(), Property->ContainerPtrToValuePtr<void>(Owner), nullptr);
		return !Ar.IsError();
	}
}
