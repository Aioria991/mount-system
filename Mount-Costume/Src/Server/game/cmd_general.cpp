[...]
	
#ifdef ENABLE_MOUNT_COSTUME
#include "mount_costume.h"
ACMD(do_mountcostume)
{
	char arg1[256];
	int mount_costume_idx;
	one_argument(argument, arg1, sizeof(arg1));
	if(!*arg1)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, "Error!");
		return;
	}
	str_to_number(mount_costume_idx, arg1);	
	CMountCostume::instance().ApplyMountVnum(ch, mount_costume_idx);
}

ACMD(do_mountbonus)
{
	char arg1[256];
	int mount_bonus_idx;
	one_argument(argument, arg1, sizeof(arg1));
	if(!*arg1)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, "Error!");
		return;
	}
	str_to_number(mount_bonus_idx, arg1);	
	CMountCostume::instance().ApplyMountBonus(ch, mount_bonus_idx);	
}
#endif
	
[...]