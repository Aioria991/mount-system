[...]

size_t CreatePlayerSaveQuery(char * pszQuery, size_t querySize, TPlayerTable * pkTab)
{
	size_t queryLen;

	queryLen = snprintf(pszQuery, querySize,
			"UPDATE player%s SET "
			[...]
			"horse_skill_point = %d, "
#ifdef ENABLE_MOUNT_COSTUME
			"mount_costume_vnum = %d, "
			"mount_costume_bonus = %d, "
			"mount_costume_bonus_value = %d, "
#endif
			[...]
			,
		GetTablePostfix(),
		[...]
		pkTab->horse_skill_point,
#ifdef ENABLE_MOUNT_COSTUME
		pkTab->mount_costume_vnum,
		pkTab->mount_costume_bonus,
		pkTab->mount_costume_bonus_value,
#endif
		[...]
		);

	[...]
}

[...]

void CClientManager::QUERY_PLAYER_LOAD(CPeer * peer, DWORD dwHandle, TPlayerLoadPacket * packet)
{
	[...]
	if ((c = GetPlayerCache(packet->player_id)))
	{
		[...]
		else
		[...]
	}
	else
	{
		[...]
		
		snprintf(queryStr, sizeof(queryStr),
				"SELECT "
				[...]
				"UNIX_TIMESTAMP(NOW())-UNIX_TIMESTAMP(last_play),horse_skill_point "
#ifdef ENABLE_MOUNT_COSTUME
				",mount_costume_vnum,mount_costume_bonus,mount_costume_bonus_value "
#endif
				[...]
				"FROM player%s WHERE id=%d",
				GetTablePostfix(), packet->player_id);

		[...]
	}


}

[...]

[...]

bool CreatePlayerTableFromRes(MYSQL_RES * res, TPlayerTable * pkTab)
{
	[...]
	
	str_to_number(pkTab->horse_skill_point, row[col++]);
#ifdef ENABLE_MOUNT_COSTUME
	str_to_number(pkTab->mount_costume_vnum, row[col++]);
	str_to_number(pkTab->mount_costume_bonus, row[col++]);
	str_to_number(pkTab->mount_costume_bonus_value, row[col++]);	
#endif
	
	[...]

	return true;
}

[...]