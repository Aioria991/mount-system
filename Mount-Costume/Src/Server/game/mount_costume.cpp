#include "stdafx.h"
#include "char.h"
#include "desc_client.h"
#include "utils.h"
#include "packet.h"
#include "mount_costume.h"

CMountCostume::CMountCostume()
{
}

bool CMountCostume::IsCostumeMountVnum(int mount_vnum)
{
	for (unsigned int i=0; i < sizeof(MountCostumeData)/sizeof(*MountCostumeData); i++)
		if (MountCostumeData[i][0] == mount_vnum)
			return true;
	return false;
}

void CMountCostume::ApplyMountVnum(LPCHARACTER ch, int idx)
{
	if (!ch || !ch->GetDesc())
		return;
	
	if (ch->GetMountCostumeVnum() == MountCostumeData[idx][0])
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("mount_costume_same_mount_vnum"));
		return;
	}
	
	if (idx < 0 || idx >= int(sizeof(MountCostumeData)/sizeof(*MountCostumeData)))
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("mount_costume_not_selected"));
		return;
	}
	
	if (RemoveItemFromCharacter(ch, MountCostumeData[idx][1], MountCostumeData[idx][2]))
	{
		if (ch->IsHorseRiding())
			ch->StopRiding();
		
		ch->SetMountCostumeVnum(MountCostumeData[idx][0]);
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("mount_costume_applied_mount_vnum"));
		
		if(ch->GetHorse())
		{
			ch->HorseSummon(false);
			ch->HorseSummon(true);
		}
		
		ch->SendMountCostumeInfoPacket();
	}
}

void CMountCostume::ApplyMountBonus(LPCHARACTER ch, int idx)
{
	if (!ch || !ch->GetDesc())
		return;
	
	if (ch->GetMountCostumeBonus() == MountCostumeBonusData[idx][0])
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("mount_costume_same_mount_bonus"));
		return;
	}
	
	if (idx < 0 || idx >= int(sizeof(MountCostumeBonusData)/sizeof(*MountCostumeBonusData)))
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("mount_bonus_not_selected"));
		return;
	}
	
	if (RemoveItemFromCharacter(ch, MountCostumeBonusData[idx][2], MountCostumeBonusData[idx][3]))
	{
		if (ch->IsHorseRiding())
			ch->StopRiding();
		
		ch->SetMountCostumeBonus(MountCostumeBonusData[idx][0]);
		ch->SetMountCostumeBonusValue(MountCostumeBonusData[idx][1]);
			
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("mount_costume_applied_mount_bonus"));
		
		if(ch->GetHorse())
		{
			ch->HorseSummon(false);
			ch->HorseSummon(true);
		}
		
		ch->SendMountCostumeInfoPacket();
	}
}

bool CMountCostume::RemoveItemFromCharacter(LPCHARACTER ch, int needed_vnum, int needed_count)
{
	if (!ch || !ch->GetDesc())
		return false;
	
	LPITEM item = ch->FindSpecifyItem(needed_vnum);
	if (item)
	{
		if (ch->CountSpecifyItem(needed_vnum) >= needed_count)
		{
			ch->RemoveSpecifyItem(needed_vnum, needed_count);
			return true;
		}
	}
	ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("mount_costume_no_items"));
	return false;
}
