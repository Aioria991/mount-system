[...]

enum
{
	HEADER_CG_LOGIN								= 1,
	
	[...]
	
#ifdef ENABLE_MOUNT_COSTUME
	HEADER_CG_MOUNT_COSTUME	= 95,
#endif
    HEADER_CG_REFINE                            = 96,
	
	[...]

	HEADER_GC_CHARACTER_ADD						= 1,
	
	[...]
	
#ifdef ENABLE_MOUNT_COSTUME
	HEADER_GC_MOUNT_COSTUME	= 54,
	HEADER_GC_MOUNT_COSTUME_INFO = 55,
#endif

	[...]
};

[...]

#ifdef ENABLE_MOUNT_COSTUME
typedef struct packet_mount_costume
{
	BYTE	header;
}TPacketGCMountCostume;

typedef struct packet_mount_costume_info
{
	BYTE	header;
	int		current_mount_vnum;
	int		current_mount_bonus_vnum;
	int		current_mount_bonus_value;
}TPacketGCMountCostumeInfo;

typedef struct command_mount_costume
{
	BYTE	header;
}TPacketCGMountCostume;
#endif

[...]