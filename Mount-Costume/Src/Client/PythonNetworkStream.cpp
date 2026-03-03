[...]

class CMainPacketHeaderMap : public CNetworkPacketHeaderMap
{
	[...]

	public:
		CMainPacketHeaderMap()
		{
			[...]
#ifdef ENABLE_MOUNT_COSTUME
			Set(HEADER_GC_MOUNT_COSTUME, CNetworkPacketHeaderMap::TPacketType(sizeof(TPacketGCMountCostume), STATIC_SIZE_PACKET));
			Set(HEADER_GC_MOUNT_COSTUME_INFO, CNetworkPacketHeaderMap::TPacketType(sizeof(TPacketGCMountCostumeInfo), STATIC_SIZE_PACKET));
#endif

			[...]

		}
};

[...]