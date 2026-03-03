[...]

CPacketInfoCG::CPacketInfoCG()
{
	[...]
#ifdef ENABLE_MOUNT_COSTUME
	Set(HEADER_CG_MOUNT_COSTUME, sizeof(TPacketCGMountCostume), "MountCostume", true);
#endif

	[...]

}

[...]