// @reconstructed
// NOTE: done: FindOrMakeSubFolder. Virtuals dump only shows the folded UObject ctor (no overrides).
// NOTE: finding: folders are named UObjects (outer = parent folder, name = folder name) with native ParentFolder/FolderName members.
#include "UPrefabFolder.h"

// native thunk 0x1446a5e80
// impl 0x1446d54b0
UPrefabFolder* UPrefabFolder::FindOrMakeSubFolder(const FString& Name)
{
	if (TObjectPtr<UPrefabFolder>* Existing = SubFolderMaps.Find(Name))
	{
		return *Existing;
	}

	UPrefabFolder* NewFolder = NewObject<UPrefabFolder>(this, FName(*Name));
	NewFolder->ParentFolder = this;
	NewFolder->FolderName = Name;
	SubFolderMaps.Add(Name, NewFolder);
	SubFolders.Add(NewFolder);
	return NewFolder;
}
