[...]

#ifdef ENABLE_MOUNT_COSTUME
ACMD(do_mountcostume);
ACMD(do_mountbonus);
#endif

[...]

struct command_info cmd_info[] =
{
	{ "!RESERVED!",	NULL,			0,			POS_DEAD,	GM_IMPLEMENTOR	}, /* 반드시 이 것이 처음이어야 한다. */
	[...]
#ifdef ENABLE_MOUNT_COSTUME
	{ "mountcostume", do_mountcostume, 0, POS_DEAD, GM_PLAYER },
	{ "mountbonus", do_mountbonus, 0, POS_DEAD, GM_PLAYER },
#endif
	[...]
	{ "\n",		NULL,			0,			POS_DEAD,	GM_IMPLEMENTOR	}  /* 반드시 이 것이 마지막이어야 한다. */
};

[...]