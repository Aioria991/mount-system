[...]

#ifdef ENABLE_MOUNT_COSTUME
#include "mount_costume.h"
#endif

[...]

void CHARACTER::CreatePlayerProto(TPlayerTable & tab)
{
	
	[...]
	tab.sRandomSP = m_points.iRandomSP;
#ifdef ENABLE_MOUNT_COSTUME
	tab.mount_costume_vnum = m_points.mount_costume_vnum;
	tab.mount_costume_bonus = m_points.mount_costume_bonus;
	tab.mount_costume_bonus_value = m_points.mount_costume_bonus_value;
#endif

	[...]
}

[...]

void CHARACTER::SetPlayerProto(const TPlayerTable * t)
{
	[...]
	
	m_points.iRandomSP = t->sRandomSP;
#ifdef ENABLE_MOUNT_COSTUME
	m_points.mount_costume_vnum = t->mount_costume_vnum;
	m_points.mount_costume_bonus = t->mount_costume_bonus;
	m_points.mount_costume_bonus_value = t->mount_costume_bonus_value;
#endif
	
	[...]

}

[...]

void CHARACTER::SetProto(const CMob * pkMob)
{
	
	[...]

	if (m_bCharType == CHAR_TYPE_HORSE ||
			GetRaceNum() == 20101 ||
			[...]
			GetRaceNum() == 20109
#ifdef ENABLE_MOUNT_COSTUME
			|| CMountCostume::instance().IsCostumeMountVnum(GetRaceNum())
#endif
	  )
	{
		m_stateIdle.Set(this, &CHARACTER::BeginStateEmpty, &CHARACTER::StateHorse, &CHARACTER::EndStateEmpty);
		m_stateMove.Set(this, &CHARACTER::BeginStateEmpty, &CHARACTER::StateMove, &CHARACTER::EndStateEmpty);
		m_stateBattle.Set(this, &CHARACTER::BeginStateEmpty, &CHARACTER::StateHorse, &CHARACTER::EndStateEmpty);
	}

	[...]
}

[...]

#ifdef ENABLE_MOUNT_COSTUME
void CHARACTER::SendMountCostumeOpenPacket()
{
	if (!GetDesc())
		return;

	TPacketGCMountCostume mount_costume;

	mount_costume.header = HEADER_GC_MOUNT_COSTUME;

	GetDesc()->Packet(&mount_costume, sizeof(TPacketGCMountCostume));
}

void CHARACTER::SendMountCostumeInfoPacket()
{
	if (!GetDesc())
		return;

	TPacketGCMountCostumeInfo mount_costume_info;

	mount_costume_info.header = HEADER_GC_MOUNT_COSTUME_INFO;
	mount_costume_info.current_mount_vnum = GetMountCostumeVnum()?GetMountCostumeVnum():GetMyHorseVnum();
	mount_costume_info.current_mount_bonus_vnum = GetMountCostumeBonus();
	mount_costume_info.current_mount_bonus_value = GetMountCostumeBonusValue();

	GetDesc()->Packet(&mount_costume_info, sizeof(TPacketGCMountCostumeInfo));
}
#endif

[...]