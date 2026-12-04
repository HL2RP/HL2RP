#ifndef PLAYER_DAO_H
#define PLAYER_DAO_H
#pragma once

#include "idao.h"
#include <hl2_roleplayer_shared.h>

#define PLAYER_DAO_MAIN_COLLECTION_NAME "Player"

class CPlayerLoadDAO : public CLoadDAO
{
	bool MergeFrom(IDAO*) OVERRIDE;
	void HandleCompletion() OVERRIDE;

	uint64 mSteamIdNum;

public:
	CPlayerLoadDAO(CBasePlayer*);
};

class CPlayersMainDataSaveDAO : public CSaveDAO
{
	CRecordNodeDTO* mpMainData;

public:
	CPlayersMainDataSaveDAO(CBasePlayer*); // For external props addition (starts empty)
	CPlayersMainDataSaveDAO(CHL2Roleplayer*, long curTime); // All-props-at-once version, with pre-assigned time value for LST
	CPlayersMainDataSaveDAO(CBasePlayer*, const SUtlField&, EPlayerDBPropType);

	void AddField(const SUtlField&, EPlayerDBPropType);
};

class CPlayersAmmunitionSaveDAO : public CSaveDeleteDAO
{
public:
	CPlayersAmmunitionSaveDAO(CBasePlayer*, int index, int count);
};

class CPlayersWeaponsSaveDAO : public CSaveDeleteDAO
{
public:
	CPlayersWeaponsSaveDAO(CBasePlayer*, CBaseCombatWeapon*, bool save);
};

// NOTE: Must NOT inherit from CLoadDAO, to prevent MustBeRemovedOnLevelShutdown returning true
class COfflinePlayerRefundDAO : public CSaveDAO
{
	bool MergeFrom(IDAO*) OVERRIDE;
	void ExecuteIO(CKeyValuesDriver*) OVERRIDE;
	void ExecuteIO(ISQLDriver*) OVERRIDE;

	template<class T>
	void InternalExecuteIO(T* pDriver);

	void HandleIOLoad();

	CLoadDAO mLoadDAO;
	uint64 mSteamIdNum;
	CPositiveVar<> mAmount;

public:
	COfflinePlayerRefundDAO(uint64 steamIdNum, int amount);
};

#endif // !PLAYER_DAO_H
