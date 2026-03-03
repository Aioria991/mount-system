[...]

#include "service.h"

[...]

typedef struct SPlayerTable
{
	[...]
	short	horse_skill_point;
#ifdef ENABLE_MOUNT_COSTUME
	int		mount_costume_vnum;
	int		mount_costume_bonus;
	int		mount_costume_bonus_value;
#endif

	[...]
} TPlayerTable;

[...]