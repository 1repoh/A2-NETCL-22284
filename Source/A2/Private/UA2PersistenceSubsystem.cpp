// @reconstructed
// NOTE: First pass. The real vtable is 0x1484943b0 (decomp/virtuals is wrong: the ctor was inlined).
// NOTE: RPC impls: slot 91 (+0x2D8, called by exec LoadData_Server) = LoadData_Server_Implementation 0x145431d30;
// NOTE: slot 90 = SaveData_Server_Implementation 0x14543da30. Both start with 0x14540a170(NetId, Token, &Out) and go through
// NOTE: native Mothership helpers: LoadData internal 0x145431bb0 (logs at lines 29/43), SaveDataInternal (ref 0x14543d80c, lines 52-77).
// NOTE: Left: everything Mothership. The A2 module has no OnlineSubsystem dependency, and the native result delegate at shipping +0x48
// NOTE: (0x1410b3100: status byte + FString) isn't modeled. Overrides not reconstructed yet: slot 88 Initialize 0x14542eb60,
// NOTE: slot 89 Deinitialize 0x145420f20.
// NOTE: Original source: A2/Private/Persistence/A2PersistenceSubsystem.cpp. Log category LogA2Persistence (verified with logcat).
#include "UA2PersistenceSubsystem.h"

// native thunk 0x1452ef440
// impl 0x145431d30
void UA2PersistenceSubsystem::LoadData_Server_Implementation(const FString& NetId, const FString& Token, const FString& KeyName)
{
	// TODO(ida 0x145431d30): Mothership user-data load. The inner helper 0x145431bb0 logs (LogA2Persistence, Error):
	//   "Attempt to load data with invalid NetId" (result status 3) and
	//   "UA2PersistenceSubsystem::LoadData: Failed to get mothership online subsystem." (status 1).
}

// native thunk 0x1452efec0
// impl 0x14543da30
void UA2PersistenceSubsystem::SaveData_Server_Implementation(const FString& NetId, const FString& Token, const FString& Name, const FString& JsonData)
{
	// TODO(ida 0x14543da30): Mothership user-data save via SaveDataInternal. Its failure logs (LogA2Persistence):
	//   Error   "UA2PersistenceSubsystem::SaveDataInternal: Attempt to save data with invalid NetId."
	//   Error   "UA2PersistenceSubsystem::SaveDataInternal: Attempt to save data with invalid mothership."
	//   Warning "UA2PersistenceSubsystem::SaveDataInternal: length of data is 0, cannot write."
}
